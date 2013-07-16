#include "STUFFModule.h"
#include "ADSModule.h"
#include "OLSModule.h"
#include <QSettings>

STUFFModule::STUFFModule()
{
	AddDevice<STUFFModuleDevice>("РБШ", "1");
	AddDevice<STUFFModuleDevice>("КУ и МКУ", "1");
	AddDevice<STUFFModuleDevice>("Z сигнал", "1");
	AddDevice<STUFFModuleDevice>("АИ", "1");
	AddDevice<ADSSTUFFModuleDevice>("АДС128 №1", "1");
	AddDevice<ADSSTUFFModuleDevice>("АДС128 №2", "1");
	AddDevice<GSCHSTUFFModuleDevice>("ГСЧ", "1");
	AddDevice<OSCSTUFFModuleDevice>("БКОИ", "1");
	AddDevice<OSCSTUFFModuleDevice>("СМ", "1");
	AddDevice<MDSSTUFFModuleDevice>("ОНА", "1");
	AddDevice<MT8K4LSTUFFModuleDevice>("Термодатчики ОНА", "1");
	AddDevice<MT8K4LSTUFFModuleDevice>("Термодатчики БСДК", "1");
	AddDevice<MT8K4LSTUFFModuleDevice>("Термодатчики УКП", "1");
}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	if (dep_name.contains("АДС"))
		SADSModule::Instance().set_dev_num(dep_name.right(1).toInt(), _dev);
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	return *this;
}

bool STUFFModule::rbsh_on()
{
	switchDevice("РБШ");	
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->SetChannel(RBSH_CHAN);
	return true;
}

bool STUFFModule::rbsh_off()
{
	switchDevice("РБШ");	
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->UnsetChannel(RBSH_CHAN);
	return true;
}

bool STUFFModule::selfTest(const QString &device)
{
	return true;
}

bool STUFFModule::MVKU_UKP_On(int mask)
{
	/*
	В маске важны младшие 4 бита, установка битов в которых соответствует каналам МФСК. 
	0..3 - 17..20 каналы.
	*/
	switchDevice("АИ");
	mask &= 0x0F;  // фильтрация только младших битов
	mask = mask << (17-1); // отображение на 17 канал + сдвиг - номера каналов в битовой маске МФСК начинаются с 1
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->SetChannels(mask);

	return true;
};
	
bool STUFFModule::MVKU_UKP_Off()
{
	switchDevice("АИ");
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->UnsetChannels((**this)->MVKU_Group);
	return true;
};

bool STUFFModule::MVKU_Poll()
{
	switchDevice("АИ");
	return (**this)->wanted_device<MFSKModuleDevice>("МФСК24")->PollChannels2((**this)->MVKU_Group);
}

OSCSTUFFModuleDevice::OSCSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr), def_osc5_opt(20e-9, 6e-6, 1.0, 2048e-7, 10.0, 5e-7,1e-6, 64e-6)
{
	wanted_list.clear();
	wanted_list.insert("ОСЦ5", boost::shared_ptr<HWDevice>());
	defaultBRTKOSCOptionsToFile(QCoreApplication::applicationDirPath() + "/osc5_options.ini");
}

OSC5Options OSCSTUFFModuleDevice::getBRTKOSC5OptionsByFile(QString fname)
{
	QString group_name = "BRTK";
	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);
	osc_settings.beginGroup(group_name);
	OSC5Options ret_opt(osc_settings.value("DT", def_osc5_opt.dt).toDouble(), 
						osc_settings.value("DELAY", def_osc5_opt.delay).toDouble(), 
						osc_settings.value("EVALUATE_LEVEL", def_osc5_opt.ev_lvl).toDouble(),
						osc_settings.value("TIME", def_osc5_opt.time).toDouble(),
						osc_settings.value("INPUT_RANGE", def_osc5_opt.input_range).toDouble(),
						osc_settings.value("DIVERGENCE", def_osc5_opt.div).toDouble(),
						osc_settings.value(QString("MIN_VAL"), def_osc5_opt.min_time).toDouble(),
						osc_settings.value(QString("MAX_VAL"), def_osc5_opt.max_time).toDouble());
	osc_settings.endGroup();
	return ret_opt;
};

void OSCSTUFFModuleDevice::defaultBRTKOSCOptionsToFile(QString fname)
{
	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);

	osc_settings.beginGroup("BRTK");
	if(!osc_settings.contains("DT"))
		osc_settings.setValue("DT", def_osc5_opt.dt);
	if(!osc_settings.contains("DELAY"))
		osc_settings.setValue("DELAY", def_osc5_opt.delay);
	if(!osc_settings.contains("EVALUATE_LEVEL"))
		osc_settings.setValue("EVALUATE_LEVEL", def_osc5_opt.ev_lvl);
	if(!osc_settings.contains("TIME"))
		osc_settings.setValue("TIME", def_osc5_opt.time);
	if(!osc_settings.contains("INPUT_RANGE"))
		osc_settings.setValue("INPUT_RANGE", def_osc5_opt.input_range);

	if(!osc_settings.contains("DIVERGENCE"))
		osc_settings.setValue("DIVERGENCE", def_osc5_opt.div);

	if(!osc_settings.contains(QString("MIN_VAL")))
		osc_settings.setValue(QString("MIN_VAL"), def_osc5_opt.min_time);

	if(!osc_settings.contains(QString("MAX_VAL")))
		osc_settings.setValue(QString("MAX_VAL"), def_osc5_opt.max_time);

	osc_settings.endGroup();
	osc_settings.sync();
}

void STUFFModuleDevice::init(){}
void STUFFModuleDevice::deinit(){}