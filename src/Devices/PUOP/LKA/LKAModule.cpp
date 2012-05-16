#include "LKAModule.h"

#define PULSE_DELAY 200

static bool CheckLKAOS(const short word)
{
	if (word & 0xF0) // состояние ВЧМ
		return !(word & (1 << 11)); // 11 бит - признак неисправности, стр. 33 ч.2 РЭ ЛКА-6
	else // слово от прочих модулей
		return !(word & 0x0B); // признаки неисправности, стр. 31 ч.2 РЭ ЛКА-6
};

static bool ValidateLKAResponce(const QVariantList& responce)
{
	for (QVariantList::const_iterator it = responce.begin(); it != responce.end(); ++it)
		if (!CheckLKAOS(it->toInt()))
			return false;
	return true;
};

unsigned int LKAModuleDevice::getTele()
{
	switch_devices();
	return SMDSModule::Instance().GetTelemetry(tele_mask);
}

bool LKAModuleDevice::selfTest(QString msg)
{
	OMNIBUSModule& omnibus_handler = SOMNIBUSModule::Instance();
	QVariantList DTS, DTR; // DataToRead/Send

	// П. Е3. Проверить сигналы телеметрии 1-х каналов ВИП и МУ.
	// TODO: implement

	// П. Е4. Прочитать по п\а МУ вектора состояний модулей блока
	DTS.clear(); DTR.clear();
	omnibus_handler.Apply_command("АБЧТАБ", (*omnibus_handler)->getSourceChannel(), m_iAddr, LKA_MU, QVariantList() << s_iLKA6NumModules);
	DTR = (*omnibus_handler)->Data_Received();
	if (DTR.length() != s_iLKA6NumModules)
		return false;

	// проверка ОС
	int resp_OS = (*omnibus_handler)->get_os();
	if (resp_OS & 0x04)	 // неисправность абонента, стр. 31 ч.2 РЭ ЛКА-6
		return false; 

	if (!ValidateLKAResponce(DTR))
		return false;

	// П. Е5. Проверка тракта МКО чтением-записи 32 слов по п/а 30.
	DTS.clear(); DTR.clear();
	for (int i=0; i<32; ++i)
		DTS << i;
	omnibus_handler.Apply_command("АБЗАПАБ", (*omnibus_handler)->getSourceChannel(), m_iAddr, LKA_LOOP, DTS);

	Sleep(100);
	omnibus_handler.Apply_command("АБЧТАБ", (*omnibus_handler)->getSourceChannel(), m_iAddr, LKA_LOOP, QVariantList() << 32);
	DTR = (*omnibus_handler)->Data_Received();
	if (DTR.length() != 32)
		return false;

	// проверка ОС
	if (resp_OS & 0x04)	 // неисправность абонента, стр. 31 ч.2 РЭ ЛКА-6
		return false; 

	for (int i=0; i<32; ++i)
		if (DTS.at(i) != DTR.at(i))
			return false;

	return true;
};

void LKAModuleDevice::switch_devices()
{
	if (addr_map.find("МФСК24") == addr_map.end())
		throw LKA_Err("МФСК24 не назначен", 1);
	SMFSKModule::Instance().switchDevice(addr_map["МФСК24"]);
	if (addr_map.find("МДС32") == addr_map.end())
		throw LKA_Err("МДС32 не назначен", 1);
	SMDSModule::Instance().switchDevice(addr_map["МДС32"]);
}

bool LKAModuleDevice::switch_on(QString chan)
{
	switch_devices();	
	int mask = (chan == "О")?chan1:chan2;
	(*SMFSKModule::Instance())->PulseChannels((1<<mask), PULSE_DELAY);
	return true;
}
bool LKAModuleDevice::switch_off()
{
	switch_devices();	
	(*SMFSKModule::Instance())->PulseChannels((1<<offchan), PULSE_DELAY);
	return true;
}
bool LKAModuleDevice::power_on()
{
	switch_devices();	
	(*SMFSKModule::Instance())->SetChannel(powm);
	(*SMFSKModule::Instance())->SetChannel(powp);
	return true;
}
bool LKAModuleDevice::power_off()
{
	switch_devices();	
	(*SMFSKModule::Instance())->UnsetChannel(powm);
	(*SMFSKModule::Instance())->UnsetChannel(powp);
	return true;
}

LKAModule::LKAModule()
{
	AddDevice<LKAModuleDevice>("ЛКА 14Р732", "2");
	(**this)->chan1 = On732M;
	(**this)->chan2 = On732R;
	(**this)->offchan = Off732;
	(**this)->powp = Powp732;
	(**this)->powm = Powm732;
	AddDevice<LKAModuleDevice>("ЛКА 14Р733", "6");
	(**this)->chan1 = On733M;
	(**this)->chan2 = On733R;
	(**this)->offchan = Off733;
	(**this)->powp = Powp733;
	(**this)->powm = Powm733;
}

HWModule& LKAModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{
	switchDevice(dep_name);
	(**this)->addr_map[dev_name] = rsrc;

	return *this;
}

bool LKAModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	return (**this)->selfTest(err_msg);
}