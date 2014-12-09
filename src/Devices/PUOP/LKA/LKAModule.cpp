#include "LKAModule.h"

boost::shared_ptr<MFSKModuleDevice> LKAModuleDevice::mfsk()
{
	return wanted_device<MFSKModuleDevice>("МФСК24");
}


boost::shared_ptr<MDSModuleDevice> LKAModuleDevice::mds()
{
	return wanted_device<MDSModuleDevice>("МДС32");
}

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
	return mds()->GetTelemetry(tele_mask);
}

bool LKAModuleDevice::selfTest(QString msg)
{
	OMNIBUSModule& omnibus_handler = SOMNIBUSModule::Instance();
	QVariantList DTS, DTR; // DataToRead/Send

	// П. Е3. Проверить сигналы телеметрии 1-х каналов ВИП и МУ.
	// TODO: implement

	// П. Е4. Прочитать по п\а МУ вектора состояний модулей блока
	omnibus_handler.Apply_command("АБЧТАБ", m_iAddr, LKA_MU, QVariantList() << s_iLKA6NumModules);
	DTR = (*omnibus_handler)->Data_Received();
	if (DTR.length() != s_iLKA6NumModules)
		return false;

	if (!ValidateLKAResponce(DTR))
		return false;

	// П. Е5. Проверка тракта МКО чтением-записи 32 слов по п/а 30.
	DTS.clear(); DTR.clear();
	for (int i=0; i<32; ++i)
		DTS << i;
	omnibus_handler.Apply_command("АБЗАПАБ", m_iAddr, LKA_LOOP, DTS);

	Sleep(100);
	omnibus_handler.Apply_command("АБЧТАБ", m_iAddr, LKA_LOOP, QVariantList() << 32);
	DTR = (*omnibus_handler)->Data_Received();

	if (DTR.length() != 32)
		return false;

	return DTS == DTR;
};


void LKAModuleDevice::init()
{}

void LKAModuleDevice::deinit()
{}

bool LKAModuleDevice::switch_on(QString chan)
{
	int mask = (chan == "О")?chan1:chan2;
	mfsk()->PulseChannels((1<<mask)+(1<<comchan), pulse_len);
	return true;
}
bool LKAModuleDevice::switch_off()
{
	mfsk()->PulseChannels((1<<offchan)+(1<<comchan), pulse_len);
	return true;
}
bool LKAModuleDevice::power_on()
{
	mfsk()->SetChannel(powm);
	mfsk()->SetChannel(powp);
	return true;
}
bool LKAModuleDevice::power_off()
{
	mfsk()->UnsetChannel(powm);
	mfsk()->UnsetChannel(powp);
	return true;
}

LKAModuleDevice::LKAModuleDevice(char* mko_addr) : m_iAddr (mko_addr[0])
{
	wanted_list.insert("МДС32", boost::shared_ptr<HWDevice>());
	wanted_list.insert("МФСК24", boost::shared_ptr<HWDevice>());

	// FIXME: Oleg: boost::assign
	tele_chan_map["ПП"] = telePP;
	tele_chan_map["Г_О"] = teleGO;
	tele_chan_map["ВП_О"] = teleVPO;
	tele_chan_map["ВП_Р"] = teleVPR;
	tele_chan_map["Г_Р"] = teleGR;
}

LKAModule::LKAModule()
{
	AddDevice<LKAModuleDevice>("ЛКА 14Р732", "2");
	(**this)->chan1 = On732M;
	(**this)->chan2 = On732R;
	(**this)->offchan = Off732;
	(**this)->comchan = Com732;
	(**this)->powp = Powp732;
	(**this)->powm = Powm732;
	AddDevice<LKAModuleDevice>("ЛКА 14Р733", "6");
	(**this)->chan1 = On733M;
	(**this)->chan2 = On733R;
	(**this)->offchan = Off733;
	(**this)->comchan = Com733;
	(**this)->powp = Powp733;
	(**this)->powm = Powm733;
}

bool LKAModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	return (**this)->selfTest(err_msg);
}