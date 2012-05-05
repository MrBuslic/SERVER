#include "application.h"
#include <QDialog>

///Функтор для поиска в map-е киаков
class kiak_find : public std::binary_function<std::pair<int, KIAK_COMMAND_PARAMS>, QString, bool>
{
public:
	bool operator()(const std::pair<int, KIAK_COMMAND_PARAMS>& itr, const QString& imya) const
	{	
		return QString(itr.second.get<0>().c_str()) == imya;
	}	
};


void RMinit::fill_map()
{
	dev_map.clear();
	ViStatus stat;
	unsigned long dev_count;
	ViChar first_dev[50];
	//сеанс связи с менеджером ресурсов
	ViSession man_handler;
	//список устройств, получаемый от менеджера
	ViFindList dev_list;

	stat = viOpenDefaultRM(&man_handler);
	if(stat)
		throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с менеджером ресурсов", stat);
		
	//получение списка устройств
	stat = viFindRsrc(man_handler, "?*INSTR", &dev_list, &dev_count, first_dev);
	if(stat)
		throw VISA_Err("Ошибка VISA: ошибка при получении списка устройств", stat);

	for (unsigned long i=1;i<dev_count;i++)
	{
		ViChar dev_name[50];
		stat = viFindNext(dev_list, dev_name);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при поиске очередного устройства", stat);

		int stat;
		int intf_type;
		int device_slot;
		int device_model;

		ViSession dev_handler;
		stat = viOpen(man_handler, dev_name, 0, 0, &dev_handler);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с устройством", stat);
			
		stat = viGetAttribute (dev_handler, VI_ATTR_INTF_TYPE, &intf_type);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при получении типа интерфейса", stat);
		if ((intf_type&0xFF) == VI_INTF_VXI)
		{
			stat = viGetAttribute(dev_handler, VI_ATTR_MODEL_CODE, &device_model); //0x3FFF00DF
			if(stat)//Утечка dev_handler???
				throw VISA_Err("Ошибка VISA: ошибка при получении номера модели", stat);
			stat = viGetAttribute(dev_handler, VI_ATTR_SLOT, &device_slot);//0x3FFF00E8
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при получении номера слота", stat);
		}
		else
		{
			device_model = UNMBASE_MODEL_CODE;
			device_slot = NOT_VXI_SLOT;
		}

		stat = viClose(dev_handler);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при получении номера модели", stat);
		//добавление адреса устройства в вектор с соответствующим ключом - кодом модели устройства
		dev_map[device_model&0x0FFF].push_back(std::make_pair(dev_name, (device_slot&0xFFF)));
	}
	viClose(dev_list);
	viClose(man_handler);
}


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
		addModule<RBStdModule>();

#ifndef SECOND_SERVER
		addModule<CBKModule>();
		addModule<LKAModule>();
		addModule<OMNIBUSModule>();


		connect(&SCBKSignalClass::Instance(), SIGNAL(toLog(QString)), this, SLOT(toLog(QString)));
#endif
		addDepModule<CBKModule>();
		addDepModule<KPRDModule>();
		addDepModule<KPRMModule>();
		addDepModule<GSCHModule>();
		addDepModule<LKAModule>();
		addDepModule<STUFFModule>();
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
	}
	SErrorLog::Instance().flush();

}

bool MApplication::connect_to_monitor()
{
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	monitor = boost::shared_ptr<commonLib::MonAppl>(new commonLib::MonAppl);

	QString con_str;
	QString param_str;
	//QSettings mon_set_rus("Cometa", "СПО МКПА для БКУПИ");
	//QString tmp_str_rus = mon_set_rus.value("IP_mon").toString();
	//QSettings connection_settings(QApplication::applicationDirPath() + QString("/connection.ini"), QSettings::IniFormat, NULL);
	//param_str = connection_settings.value("connection").toString();
	param_str = m_config.GetString("IP_mon"); //m_config.value("IP_mon").toString();
	con_str	  = param_str + "{e05be27a-d9b9-4898-9589-5008b0cbed55}";

	
#ifdef FAST_CONNECT_MONITOR
	monitor->setControl(con_str);
#else
	if ((param_str != QString())&& monitor->isNull())
		monitor->setControl(con_str);
#endif

	while(monitor->isNull())
	{
		int ask_code = 2;
		emit emitAskReconnect("монитор", ask_code);
		if(ask_code == QDialog::Rejected)//кнопка "отмена"
			return false;
		if(ask_code == 2)//кнопка "продолжить"
			break;

		monitor->setControl(con_str);
	}

	if(monitor->isNull())
	{
		toLog("Ошибка при соединении с монитором МКО");
		return true;
	}

	changeStatusFunc("МКО/МКО-0","МОН");
	changeStatusFunc("МКО/МКО-1","МОН");
	
	toLog("Соединение с монитором МКО успешно установленно");
	
	signalObj = &SSignalClass::Instance();
	QObject::connect(monitor.get(),SIGNAL(toLog(QString)),signalObj,SIGNAL(toLogs(QString)));
	QObject::connect(monitor.get(),SIGNAL(toLogList(QVariantList)),signalObj,SIGNAL(toLogsList(QVariantList)));
	return true;
}
void MApplication::TestModules(QVariantList modules)
{
	if(modules.isEmpty())
	{
		emit SelfTestFailed("Модули не заданы", "Неизвестны устройства", "Неверный параметр");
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
}

void MApplication::SetDepModules(QVariantList modules)
{
	/*
	 * modules: список модулей
	 * формат:  
	 *
	 *
	 */
	for (QVariantList::iterator mod_itr = modules.begin(); mod_itr != modules.end(); ++mod_itr)
	{	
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
			QStringList option_items = dep_itr->toStringList().at(1).split(",", QString::SkipEmptyParts);//Список в строке, т.к. одно устройство крейта может быть присоединено к нескольким устройствам БКУПИ
			for (MODULE_LIST::iterator opt_dep_itr = dep_list.begin(); opt_dep_itr != dep_list.end(); ++opt_dep_itr)//Ищем в модулях проставленную зависимость
			{
				std::string mod_name = opt_dep_itr->first;
				if (option_items.contains(opt_dep_itr->first.c_str()))//если зависимость идет на весь модуль, то сразу передаем ее
				{
					opt_dep_itr->second->CreateDep(QString(), itr->first.c_str(), dep_itr->toStringList().at(0));
					continue;
				}
				QStringList tmp_list = opt_dep_itr->second->queryModules();
				for (QStringList::iterator opt_dev_itr = tmp_list.begin(); opt_dev_itr!=tmp_list.end(); ++opt_dev_itr)
					if (option_items.contains(*opt_dev_itr))//если зависимость на конкретный девайс, то при создании зависимости передаем имя этого девайса
						opt_dep_itr->second->CreateDep(*opt_dev_itr, itr->first.c_str(), dep_itr->toStringList().at(0));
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
	void (MApplication::*TestResult)(QString, QString, QString);

	QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&bl::_1)->*&MODULE_LIST::value_type::second == module))->first.c_str();

	foreach(const QString& device, devices)
	{
		if(module->lst_device.find(device)!=module->lst_device.end())
		{
		if(module->selfTest(device))
			TestResult = &MApplication::SelfTestPassed;
		else
			TestResult = &MApplication::SelfTestFailed;


		
		emit (this->*TestResult)(mod_str, device, time_stamp() + module->getErrorMsg());
	}
}
}

QVariantList MApplication::QueryTestList()
{
	QVariantList v_list;

	MODULE_LIST::const_iterator itr = lst_modules.begin();

	for(; itr != lst_modules.end(); itr++)
	{
		QVariantList tmp_lst;
		tmp_lst.push_back(itr->first.c_str());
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

int MApplication::LogAndReturn(const QString& msg, int code)
{
	toProtocol(msg);
	return code;
};