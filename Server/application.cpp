#include "application.h"

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)

///Функтор для поиска в map-е киаков
class kiak_find : public std::binary_function<std::pair<int, KIAK_COMMAND_PARAMS>, QString, bool>
{
public:
	bool operator()(const std::pair<int, KIAK_COMMAND_PARAMS>& itr, const QString& imya) const
	{	
		return QString(itr.second.get<0>().c_str()) == imya;
	}	
};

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
		KIAK_COMMANDS::iterator itr = std::find_if(kiak_commands.begin(), kiak_commands.end(), std::bind2nd(kiak_find(), com_name));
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

/*
template <class Container>
void QVariantListToQVariantMap(const QVariantList& m_list, Container* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[typename Container::key_type>(v_list.at(0)).Convert()] = typename Container::mapped_type();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[VariantConverter<typename Container::key_type>(v_list.at(0)).Convert()] = s_list;
	}

/*
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0)] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0)] = s_list;
	}
* /
}
*/

MApplication::MApplication(QObject *parent) : QObject(parent), m_config("Cometa", "СПО МКПА для БКУПИ")
{
 	this->QObject::setObjectName("Сервер МКПА для БКУПИ");
	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	connect(signalObj, SIGNAL(toLogs(QString)), this, SIGNAL(toLogs(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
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
		addModule<MT8Module>();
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

#ifndef SECOND_SERVER
		addModule<CBKModule>(false);
		addModule<LKAModule>(false);
		addModule<OMNIBUSModule>();

		connect(&SCBKSignalClass::Instance(), SIGNAL(toLog(QString)), this, SLOT(toLog(QString)));
#endif
		addModule<KPRDModule>(false);
		addModule<KPRMModule>(false);
		addModule<GSCHModule>(false);
		addModule<STUFFModule>(false);
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
	}
	SErrorLog::Instance().flush();
	keepAliveTimer.setInterval(1000);
	connect(&keepAliveTimer, SIGNAL(timeout()), this, SLOT(keepAliveTimerSlot()));
	//keepAliveTimer.start();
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
			SSignalClass::Instance().toProtocol("Цепи выдачи импульсных сигналов на БКПИ находятся в исходном состоянии");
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
	param_str = m_config.GetString("IP_mbk07", "192.168.0.100");
	con_str	  = param_str + "{B50292B7-C942-4FDC-AB73-817A971A2EA0}";
	mbk07_obj->setControl(con_str);
	int ask_code = 0;
	while(mbk07_obj->isNull())
	{
		ask_code = 2;
		emit emitAskReconnect("МБК07 шкаф", ask_code);
		
		if(ask_code == QDialog::Rejected)//кнопка "отмена"
			return false;

		if(ask_code == 2)//кнопка "продолжить"
		{
			toLog("Ошибка при соединении с КПА МБК07");
			break;
		}
		mbk07_obj->setControl(con_str);
	}
	if(ask_code != 2)
	{
		QObject::connect(mbk07_obj.get(), SIGNAL(toLog(QString)),          signalObj, SIGNAL(toLogs(QString)));
		QObject::connect(mbk07_obj.get(), SIGNAL(toProtocols(QString)),          signalObj, SIGNAL(toProtocols(QString)));
		mbk07_obj->connect_kpa();
	}
	return true;
}

bool MApplication::connect_to_monitor()
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	QString con_str;
	QString param_str;
	param_str = m_config.GetString("IP_mon", "192.168.0.11");
	con_str	  = param_str + "{e05be27a-d9b9-4898-9589-5008b0cbed55}";
	int ask_code = 0;
	while(!omni.Init(con_str))
	{
		ask_code = 2;
		emit emitAskReconnect("монитор", ask_code);
		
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
	
		QObject::connect(omni.get_Monitor(), SIGNAL(toLog(QString)),          signalObj, SIGNAL(toLogs(QString)));
		QObject::connect(omni.get_Monitor(), SIGNAL(toLogList(QVariantList)), signalObj, SIGNAL(toLogsList(QVariantList)));
		QObject::connect(omni.get_Monitor(), SIGNAL(gotSmthng(int)), &omni, SLOT(dataReceivedSlot(int)));
		connect(this, SIGNAL(timeStamp(QString&)), omni.get_Monitor(), SLOT(timeStamp(QString&)));
	}

	return true;
}
void MApplication::TestModules(QVariantList modules)
{
	if(modules.isEmpty())
	{
		emit SelfTestComplete("Неверный параметр");
		return;
	}

	QHash<QString, QVariant> tmp_map;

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
	initial_state_test();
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
			toProtocol(QString("Выключены все шины"));
		else
			toProtocol(QString("Выключена шина %1").arg(SHINA));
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
