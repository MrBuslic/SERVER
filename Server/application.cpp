#include "application.h" 
#include "application_props.hpp"

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)

QStringList MApplication::client_addresses = QStringList();

int MApplication::get_num_by_name(QString com_name)
{
	bool int_flag;
	//Команду могут передать как в виде условного номера, так и в виде имени
	com_name.toInt(&int_flag);
	if (int_flag)
		return com_name.toInt();
	else
	{
		KIAK_COMMANDS::iterator itr = std::find_if(kiak_commands.begin(), kiak_commands.end(), 
			[&com_name](const KIAK_COMMANDS::value_type& val){return QString(val.second.get<0>().c_str()) == com_name;});
		if (itr == kiak_commands.end())
			return 0;
		return itr->first;
	}
}

void QVariantListToQVariantHash(const QVariantList& m_list, QHash<QString, QVariant>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toString()] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0).toString()] = s_list;
	}
}

void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map)
{
	std::for_each(m_list.begin(), m_list.end(), 
		[m_map](const QVariant& val)
			{
				auto list = val.toList();
				m_map->insert(list.at(0).toString(), list.at(1).toInt());
			}
	);
};

void QVariantListToQVariantMap(const QVariantList& m_list, QMap<int, QVariantList>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toInt()] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0).toInt()] = s_list;
	}
}
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toInt()] = v_list.at(1).toInt();
	}
}

MApplication::MApplication(QObject *parent) : QObject(parent), m_config("Cometa", "СПО МКПА для БКУПИ"), NPK(0), NPK_power(0)
{
 	this->QObject::setObjectName("Сервер МКПА для БКУПИ");
	KU_Mode = "МКО";
	TPOErrorEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	
	connect(signalObj, SIGNAL(toLogs(QString)), this, SIGNAL(toLogs(QString)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(client_list_updated(QStringList)),		this, SIGNAL(client_list_updated(QStringList)), Qt::DirectConnection);
	
	try
	{
		SRMinit::Instance();

		addModule<FOIModule>();
		addModule<KP50Module>();
		addModule<RS422Module>();
		addModule<OLSModule>();
		addModule<MBASEModule>();
		addModule<MDSModule>();
		addModule<MFSKModule>();
		addModule<MN8Module>();
		addModule<MT8K4LModule>();
		addModule<MN3Module>();
		addModule<OSC5Module>();
		addModule<RFSWModule>();
		addModule<ADSModule>();
		addModule<VVKModule>();
		addModule<IS4Module>();
		addModule<PSModule>();
		addModule<RRC101Module>();
		addModule<MKPRMModule>();
		addModule<MSModule>();
		addModule<MBKOIModule>();
		addModule<MBKUPIModule>();
		addModule<RBStdModule>();
		addModule<NRPZModule>();
		addModule<TEST1003Module>();

		startCurrents << 0 << 0 << 0;

		init_pp();

#ifndef SECOND_SERVER
		addModule<CBKModule>(false);
		addModule<LKAModule>(false);
		OMNIBUSModule* tmp_omni = addModule<OMNIBUSModule>();
		getModuleReference<OMNIBUSModule>().setInterrupter(&getModuleReference<FOIModule>());
		tpo_imitator = boost::shared_ptr<TPO_Imitator>(new TPO_Imitator);
		tpo_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
		bu_imitator = boost::shared_ptr<BU_Imitator>(new BU_Imitator);
		bu_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
		OMNIBUSModuleBU* tmp_omni_bu = addModule<OMNIBUSModuleBU>(false);
		ukp_imitator = boost::shared_ptr<UKP_Imitator>(new UKP_Imitator);
		ukp_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());

		tmp_omni_bu->setInterrupter(&getModuleReference<FOIModule>());
		tmp_omni_bu->setDevice(*getModuleReference<OMNIBUSModule>());

		addModule<KPRDModule>(false)->setTransport(&getModuleReference<OMNIBUSModule>());
		addModule<KPRMModule>(false);
		addModule<FRAMEModule>(false);
		addModule<GSCHModule>(false);
#endif
		addModule<STUFFModule>(false);
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
	}
	SErrorLog::Instance().flush();
}

void MApplication::init_pp()
{

	pp_chans.insert("ПП1_О", QList<int>() << 111 << 112);
	pp_chans.insert("ПП1_Р", QList<int>() << 113 << 114);
	pp_chans.insert("ПП2_О", QList<int>() << 115 << 116);
	pp_chans.insert("ПП2_Р", QList<int>() << 117 << 118);
	pp_chans.insert("ПП3_О", QList<int>() << 119 << 120);
	pp_chans.insert("ПП3_Р", QList<int>() << 121 << 122);
	pp_chans.insert("ПП4_О", QList<int>() << 123 << 124);
	pp_chans.insert("ПП4_Р", QList<int>() << 125 << 126);

	pp_chans.insert("ПП5_О", QList<int>() << 161 << 162);
	pp_chans.insert("ПП5_Р", QList<int>() << 163 << 164);
	pp_chans.insert("ПП6_О", QList<int>() << 165 << 166);
	pp_chans.insert("ПП6_Р", QList<int>() << 167 << 168);

	pp_chans.insert("ПП7_О", QList<int>() << 169 << 170);
	pp_chans.insert("ПП7_Р", QList<int>() << 171 << 172);
	pp_chans.insert("ПП8_О", QList<int>() << 173 << 174);
	pp_chans.insert("ПП8_Р", QList<int>() << 175 << 176);
	pp_chans.insert("ПП9_О", QList<int>() << 177 << 178);
	pp_chans.insert("ПП9_Р", QList<int>() << 179 << 180);
	pp_chans.insert("ПП10_О", QList<int>() << 181 << 182);
	pp_chans.insert("ПП10_Р", QList<int>() << 183 << 184);

	pp_chans.insert("ПП11_О", QList<int>() << 185 << 186);
	pp_chans.insert("ПП11_Р", QList<int>() << 187 << 188);
	pp_chans.insert("ПП12_О", QList<int>() << 189 << 190);
	pp_chans.insert("ПП12_Р", QList<int>() << 191 << 192);
	pp_chans.insert("ПП13_О", QList<int>() << 193 << 194);
	pp_chans.insert("ПП13_Р", QList<int>() << 195 << 196);
	pp_chans.insert("ПП14_О", QList<int>() << 197 << 198);
	pp_chans.insert("ПП14_Р", QList<int>() << 199 << 200);

	pp_ads_chans.insert("БАЛКА_БКУПИ", QList<int>() << 97 << 98 << 113 << 114);
	pp_ads_chans.insert("ЗЕРКАЛО_БКУПИ", QList<int>() << 99 << 100 << 115 << 116);
	pp_ads_chans.insert("БАЛКА_БРТК", QList<int>() << 101 << 102 << 117 << 118);
	pp_ads_chans.insert("ЗЕРКАЛО1_БРТК", QList<int>() << 103 << 104 << 119 << 120);
	pp_ads_chans.insert("ЗЕРКАЛО2_БРТК", QList<int>() << 105 << 106 << 121 << 122);
	pp_ads_chans.insert("АФАР", QList<int>() << 107 << 108 << 109 << 110 << 123 << 124 << 125 << 126);

	tm_chans.insert("РБ_БКУПИ", QList<int>() << 149);
	tm_chans.insert("РЗ_БКУПИ", QList<int>() << 150);
	tm_chans.insert("ФБ_БКУПИ", QList<int>() << 151);
	tm_chans.insert("РБ_МТ", QList<int>() << 152);
	tm_chans.insert("Р31_МТ", QList<int>() << 153);
	tm_chans.insert("Р32_МТ", QList<int>() << 154);
	tm_chans.insert("ФБ_МТ", QList<int>() << 155);
	tm_chans.insert("РАФАР1", QList<int>() << 156);
	tm_chans.insert("РАФАР2", QList<int>() << 157);
	tm_chans.insert("ФАФАР", QList<int>() << 158);
	tm_chans.insert("ПАФАР", QList<int>() << 159);
	tm_chans.insert("ОБЩ", QList<int>() << 160);

	bau_chans.insert("ВБАУ1", QList<int>() << 141);
	bau_chans.insert("ВБАУ2", QList<int>() << 142);
	bau_chans.insert("ВБАУ3", QList<int>() << 143);
	bau_chans.insert("ВПБАУ1", QList<int>() << 144);
	bau_chans.insert("ВПБАУ2", QList<int>() << 145);
	bau_chans.insert("ВПБАУ3", QList<int>() << 146);
	bau_chans.insert("ОБЩ", QList<int>() << 147);

	ukp_map.insert("ИМ", INF_SUBADR);
	ukp_map.insert("ТМ", TM_SUBADR);
	ukp_map.insert("ТМЦИ", TMCI_SUBADR);
	ukp_map.insert("МИРПК", MIRPK_SUBADR);
}

QList<int> MApplication::make_rek_mid_pyro(int i_1, QList<int>& source)
{
	QList<int> tmp;
	for (int i = i_1; i < source.count(); i++)
		tmp << source[i];
	i_1++;
	if (i_1 != source.count())
		tmp << make_rek_mid_pyro(i_1, source);

	return tmp;
}

void MApplication::initial_state_test()
{
	try
	{
	auto& ps_handler = getModuleReference<PSModule>();
	#ifdef SECOND_SERVER
		ps_handler.switchDevice("ИП Sorensen XTR 40-21");
		if ((*getModuleReference<KP50Module>())->tested && (*ps_handler)->tested)
			SSignalClass::Instance().toProtocol("ИБП включен и отключен от шин БС БКУПИ");

	#else
		ps_handler.switchDevice("ИП Agilent N6700");
		if (getModuleReference<STUFFModule>().getMFSK("РБШ")->tested && (*ps_handler)->tested)
			SSignalClass::Instance().toProtocol("НИ включен и отключен от обоих входов БКУПИ");
		if ((*getModuleReference<FOIModule>())->tested)
			SSignalClass::Instance().toProtocol("Цепи выдачи импульсных сигналов на БКУПИ находятся в исходном состоянии");
		if ((*getModuleReference<KPRDModule>())->ols()->tested && (*getModuleReference<KPRMModule>())->ols()->tested)
			SSignalClass::Instance().toProtocol("Сняты потенциальные сигналы");

	#endif
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
	}
}

bool MApplication::connect_mbk07()
{
	mbk07_obj = boost::shared_ptr<MBK07Lib::MBK07Appl>(new MBK07Lib::MBK07Appl);
	QString con_str;
	QString param_str;
	param_str = m_config.GetString("IP_mbk07", "mkpa@mkpa:192.168.1.223/");
	con_str	  = param_str + "{B50292B7-C942-4FDC-AB73-817A971A2EA0}";
	mbk07_obj->setControl(con_str);
	int ask_code = 0;
	changeStatusFunc("РМ МБК07/Соединение","разорвано");
	while(mbk07_obj->isNull())
	{
		ask_code = 2;
		emit emitAskReconnect("РМ МБК07", ask_code);
		
		if(ask_code == QDialog::Rejected)//кнопка "отмена"
			return false;

		if(ask_code == 2)//кнопка "продолжить"
		{
			toLog("Ошибка при соединении с РМ МБК07");
			break;
		}
		mbk07_obj->setControl(con_str);
	}
	if(ask_code != 2)
	{
		changeStatusFunc("РМ МБК07/Соединение","установлено");
		QObject::connect(mbk07_obj.get(), SIGNAL(toLog(QString)),          signalObj, SIGNAL(toLogs(QString)));
		QObject::connect(mbk07_obj.get(), SIGNAL(toProtocols(QString)),          signalObj, SIGNAL(toProtocols(QString)));
		mbk07_obj->connect_kpa();
		changeStatusFunc("РМ МБК07/Режим","ПИ15");
		changeStatusFunc("РМ МБК07/Антенна","ОНА");
		changeStatusFunc("РМ МБК07/Литера","1");
	}
	return true;
}

bool MApplication::connect_to_monitor()
{
	try
	{
		QString con_str;
		QString param_str;
		param_str = m_config.GetString("IP_mon", "mkpa@mkpa:192.168.1.11/");
		con_str	  = param_str + "{e05be27a-d9b9-4898-9589-5008b0cbed55}";
		int ask_code = 0;

#ifdef SECOND_SERVER
		mon.reset();
		mon = boost::shared_ptr<commonLib::MonAppl>(new commonLib::MonAppl);

		mon->setControl(con_str);

		while (mon->isNull())
		{
			mon->setControl(con_str);

			ask_code = 2;
			emit emitAskReconnect("монитором со стороны второго сервера", ask_code);
		
			if(ask_code == QDialog::Rejected)//кнопка "отмена"
				return false;

			if(ask_code == 2)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с монитором МКО");
				break;
			}

		}
		if(ask_code != 2)
		{
			changeStatusFunc("МКО/МКО-0","МОН");
			changeStatusFunc("МКО/МКО-1","МОН");
	
			toLog("Соединение с монитором МКО успешно установленно");
			toProtocol("Установлен режим мониторинга шина МКО0 и МКО1.");
			signalObj = &SSignalClass::Instance();

			QObject::connect(this,					SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
		}
		return true;
#else
		OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();

		while(!omni.Init(con_str))
		{
			ask_code = 2;
			emit emitAskReconnect("монитором со стороны первого сервера", ask_code);
		
			if(ask_code == QDialog::Rejected)//кнопка "отмена"
				return false;

			if(ask_code == 2)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с монитором МКО");
				break;
			}
		}
		if(ask_code != 2)
		{
			changeStatusFunc("МКО/МКО-0","МОН");
			changeStatusFunc("МКО/МКО-1","МОН");
	
			toLog("Соединение с монитором МКО успешно установленно");
			toProtocol("Установлен режим мониторинга шина МКО0 и МКО1.");
			signalObj = &SSignalClass::Instance();

			//QObject::connect(omni.get_Monitor(),	SIGNAL(toLog(QString)),				this,			SIGNAL(toLogs(QString)));
			//QObject::connect(omni.get_Monitor(),	SIGNAL(toLogList(QVariantList)),	this,			SIGNAL(toLogsList(QVariantList)));
			QObject::connect(omni.get_Monitor(),	SIGNAL(NPKError(int, QString)),		this,			SLOT(SetNPKError (int, QString)));
			QObject::connect(omni.get_Monitor(),	SIGNAL(TpoDataError (QString)),		this,			SLOT(WaitTPOError(QString)));
			QObject::connect(this,					SIGNAL(timeStamp(QString&)),		omni.get_Monitor(), SLOT(timeStamp(QString&)));
			QObject::connect(omni.get_Monitor(), SIGNAL(keepClientAlive(int&)), this, SLOT(keepClientAlive(int&)));
			getModuleReference<OMNIBUSModuleBU>().setMonitor(omni.get_Monitor());
			QObject::connect(omni.get_Monitor(), SIGNAL(KSFound(int, QVariantList)), &getModuleReference<OMNIBUSModuleBU>(), SLOT(KSFound(int, QVariantList)), Qt::DirectConnection);
			ukp_imitator->setMonitor(omni.get_Monitor());
			QObject::connect(omni.get_Monitor(), SIGNAL(KSFound(int, QVariantList)), ukp_imitator.get(), SLOT(KSFound(int, QVariantList)), Qt::DirectConnection);
			QObject::connect(omni.get_Monitor(), SIGNAL(OnboardTimeTick(int, QVariant)), ukp_imitator.get(), SLOT(BV_Slot(int, QVariant)), Qt::DirectConnection);
		}
		return true;
#endif
	}
	catch(std::exception& err)
	{
		toLog(QString("Критическая ошибка при соединении с монитором МКО: %1").arg(err.what()).toLocal8Bit());
		return true;
	}
}

void MApplication::keepClientAlive(int& _code)
{
	_code = 1;
	_code++;
}


void MApplication::TestModules(QVariantList modules)
{
	if(modules.isEmpty())
	{
		emit SelfTestComplete("Неверный параметр");
		return;
	}

	QHash<QString, QVariant> tmp_map;
	all_tested = true;
	QVariantListToQVariantHash(modules, &tmp_map);
	for(QHash<QString, QVariant>::iterator map_itr = tmp_map.begin(); map_itr != tmp_map.end(); map_itr++)
	{
		MODULE_LIST::const_iterator itr = lst_modules.find(map_itr.key().toStdString());
		QStringList devices = map_itr.value().toStringList();
		if(devices.isEmpty())
			continue;
		if(itr != lst_modules.end())//Если нашли модуль с таким именем
			FireTestEvent((*itr).second, map_itr.value().toStringList());
		//else
		//	emit SelfTestFailed(map_itr.key(), "Неизвестное устройство", "Модуль не найден");
	}
	if (all_tested)
		toProtocol("Тестирование успешно завершено");
	else
		toProtocol("В ходе тестирования возникли ошибки");
	initial_state_test();
}

void MApplication::ReconfigModules(QVariantList modules)
{
	if(modules.isEmpty())
		return;

	QHash<QString, QVariant> tmp_map;
	QVariantListToQVariantHash(modules, &tmp_map);
	for(QHash<QString, QVariant>::iterator map_itr = tmp_map.begin(); map_itr != tmp_map.end(); map_itr++)
	{
		MODULE_LIST::const_iterator itr = lst_modules.find(map_itr.key().toStdString());
		QStringList devices = map_itr.value().toStringList();
		if(devices.isEmpty())
			continue;
		if(itr != lst_modules.end())//Если нашли модуль с таким именем
		{
			HWModule* sel_module = (*itr).second;
			QStringList sel_devices = map_itr.value().toStringList();
			QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&bl::_1)->*&MODULE_LIST::value_type::second == sel_module))->first.c_str();

			foreach(const QString& device, devices)
			{
				HWModule::DEVICE_LIST::iterator sel_dev_itr = sel_module->lst_device.find(device);
				if(sel_dev_itr!=sel_module->lst_device.end())
				{
					(*sel_dev_itr)->deinit();
					(*sel_dev_itr)->init();
				}
			}
		}
	}

}

void MApplication::SetDepModules(QVariantList modules)
{
	/*
	 * modules: список модулей
	 * формат:  
	 * 
	 * [имя модуля с несколькими устройствами][[имя устройства, привязка]]
	 например: [RS422][[VXI::8::INSTR , ЦБК] [VXI::9::INSTR , ЛКА 14Р732] [VXI::10::INSTR , ЛКА 14Р733]]
	 */
	for (QVariantList::iterator mod_itr = modules.begin(); mod_itr != modules.end(); ++mod_itr)
	{	
		QString test_str = mod_itr->toList().at(0).toString();
		MODULE_LIST::const_iterator itr = lst_modules.find(mod_itr->toList().at(0).toString().toStdString());//ищем модуль, в котором много одинаковых устройств
		if (itr == lst_modules.end())
			continue;

		QVariantList mod_dep_list = mod_itr->toList().at(1).toList();//получаем список выбранных зависимостей
		if (mod_dep_list.isEmpty())
			continue;

		for(QVariantList::iterator dep_itr = mod_dep_list.begin(); dep_itr != mod_dep_list.end(); ++dep_itr)
		{
			if (!itr->second->queryModules().contains(dep_itr->toStringList().at(0)))
				continue;
			HWModule::DEVICE_LIST::iterator dev_itr = itr->second->lst_device.find(dep_itr->toStringList().at(0));
			if (dev_itr == itr->second->lst_device.end())
				continue;
			boost::shared_ptr<HWDevice> tmp_dev = dev_itr.value(); 

			QStringList option_items = dep_itr->toStringList().at(1).split(",", QString::SkipEmptyParts);//Список в строке, т.к. одно устройство крейта может быть присоединено к нескольким устройствам БКУПИ
			
			
			for (MODULE_LIST::iterator opt_dep_itr = lst_modules.begin(); opt_dep_itr != lst_modules.end(); ++opt_dep_itr)//Ищем в модулях проставленную зависимость
			{
				std::string mod_name = opt_dep_itr->first;
				if (option_items.contains(opt_dep_itr->first.c_str()))//если зависимость идет на весь модуль, то сразу передаем ее
				{
					opt_dep_itr->second->CreateDep(QString(), itr->first.c_str(), tmp_dev);
					continue;
				}
				QStringList tmp_list = opt_dep_itr->second->queryModules();
				for (QStringList::iterator opt_dev_itr = tmp_list.begin(); opt_dev_itr!=tmp_list.end(); ++opt_dev_itr)
					if (option_items.contains(*opt_dev_itr))//если зависимость на конкретный девайс, то при создании зависимости передаем имя этого девайса
						opt_dep_itr->second->CreateDep(*opt_dev_itr, itr->first.c_str(), tmp_dev);
			}
		}
	}
}

void MApplication::TestAllModules()
{
	foreach(MODULE_LIST::value_type module, lst_modules)//Приличный оверхэд, потом переделать
		FireTestEvent(module.second);
}

void MApplication::FireTestEvent(HWModule* module)
{
	QStringList devices = module->queryModules();
	FireTestEvent(module, devices);
}

void MApplication::FireTestEvent(HWModule* module, const QStringList& devices)
{
	QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&bl::_1)->*&MODULE_LIST::value_type::second == module))->first.c_str();

	foreach(const QString& device, devices)
	{
		if(module->lst_device.find(device)!=module->lst_device.end())
		{
			emit SelfTestStart(QString("%1Начало тестирования устройства %2 модуля %3").arg(time_stamp()).arg(device).arg(mod_str));
			if(module->selfTest(device))
				module->switch_tested(device);
			else
				all_tested = false;
			emit SelfTestComplete(time_stamp() + module->getErrorMsg());
		}
	}
}

QVariantList MApplication::QueryTestList()
{
	SRMinit::Instance().fill_map();
	QStringList names_list;
	QVariantList v_list;

	MODULE_LIST::const_iterator itr = lst_modules.begin();
	SMBASEModule::Instance().RenewDevices();
	for(; itr != lst_modules.end(); itr++)
	{
		if (!itr->second->getTestShow())
			continue;
		itr->second->RenewDevices();
		QVariantList tmp_lst;
		tmp_lst.push_back(itr->first.c_str());
		names_list.push_back(itr->first.c_str());
		//if(itr->second->queryFullList().isEmpty())
		//	continue;
		tmp_lst.push_back(QVariant(itr->second->queryFullList()));
		tmp_lst.push_back(QVariant(itr->second->dep_list));
		v_list.push_back(tmp_lst);
	}

	return v_list;
}

QVariantList MApplication::QueryMKOBuf()
{
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	return (*tmp_handler)->Data_Received();
}

int MApplication::get_OS()
{
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	return (*tmp_handler)->get_os();
}

bool MApplication::get_exchange_flag()
{
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	return (*tmp_handler)->get_exchange_flag();
}

void MApplication::write_OS(int _os)
{
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	(*tmp_handler)->set_os(_os);
}

void MApplication::set_exchange_flag(bool _flag)
{
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	(*tmp_handler)->set_exchange_flag(_flag);
}

QString MApplication::QueryReceiveMode()
{
	MKPRMModule& tmp_handler = getModuleReference<MKPRMModule>();
	return (*tmp_handler)->get_mode();
}

void MApplication::getStatus()
{
	MODULE_LIST::iterator itr = lst_modules.begin();

	for(; itr != lst_modules.end(); ++itr)
		for(QMap<QString, QString>::iterator map_itr = itr->second->status.begin(); map_itr != itr->second->status.end(); ++map_itr)
			changeStatusFunc(map_itr.key(), map_itr.value());
}
bool MApplication::ask_user(QString message)
{
	int flag = -1;
	emit QueryOption(message, flag);
	
	if (flag > 0)
		toProtocol(tr("Прервано по запросу оператора."));
	return (flag==0);
}

// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;

int MApplication::OTKL_BKUPI(QString SHINA)//+
{
	int res = 0;

	try
	{
		SHINA = SHINA.toUpper();
		KP50Module& kp50_handler = getModuleReference<KP50Module>();
	
		KP50_CHANNELS cur_chan = (*kp50_handler)->get_chan_nom(SHINA.toLocal8Bit());
		res = cur_chan;
		(*kp50_handler)->ThrowExceptions(false);
		(*kp50_handler)->switch_chan(cur_chan, false);
		Sleep(100);
		(*kp50_handler)->FormExceptionOnErrors();
		if(SHINA == "ВСЕ")
		{
			startCurrents.clear();
			startCurrents << 0 << 0 << 0;
			toProtocol(QString("Выключены все шины"));
		}
		else
		{
			startCurrents[cur_chan-1] = 0;
			toProtocol(QString("Выключена шина %1").arg(SHINA));
		}
		res = 0;
	}
	catch(std::exception& err)
	{
		toProtocol(err.what());
	}

	return res;
}

int MApplication::FormRKNKPI32( int adr, int sub_adr, unsigned short data_word )
{
  return 0xC4E8007F|(data_word << 7);
}
