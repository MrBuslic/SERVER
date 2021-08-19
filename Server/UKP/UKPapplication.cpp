#include "UKPapplication.h" 
#include "ukp_socket_rpc.h"

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)


#include "client/windows/crash_generation/client_info.h"
#include "client/windows/handler/exception_handler.h"

#include "client/windows/common/ipc_protocol.h"
#include "common/scoped_ptr.h"
#include "google_breakpad/common/minidump_format.h"
#include "client/windows/crash_generation/crash_generation_client.h"

#include "common/windows/string_utils-inl.h"
#include "common/windows/guid_string.h"

using namespace google_breakpad;



QVariantList MApplication::getAbImitatorsList()
{
	ab_imitators_state.clear();
	for(AB_FULL_MAP::iterator full_itr = ab_imitators.begin(); full_itr != ab_imitators.end(); ++full_itr)
		for (AB_MAP::iterator itr = full_itr->begin(); itr != full_itr->end(); ++itr)
		{
			if (!itr.value()->is_on())
				continue;
			QVariantList tmp_list;
			tmp_list << itr.key();
			tmp_list << itr.value()->get_channel();
			int tmp_state;
			if (itr.value()->is_empty())
				tmp_state = 0;
			else
				tmp_state = 2;
			if (itr.value()->is_working())
				tmp_state = 1;
			tmp_list << tmp_state;
			toProtocol(QString("Имитатор для адреса %1 находится в состоянии %2").arg(itr.key()).arg(tmp_state));
			ab_imitators_state << QVariant(tmp_list);
		}
		/*
		for (QVariantList::iterator ab_itr = ab_imitators_state.begin(); ab_itr != ab_imitators_state.end(); ++ab_itr)
		{
			toProtocol(QString("send imit adr %1 state %2").arg(ab_itr->toList().at(0).toInt()).arg(ab_itr->toList().at(1).toInt()));
		}
		
*/
	return ab_imitators_state;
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

MApplication::MApplication(QObject *parent)
	: QObject(parent),
	m_config("Cometa", "СПО МКПА МЦА"),
	modules_ready(false)
{
	this->QObject::setObjectName("Сервер имитации УКП");

	////////////////////////////////////////////////////////////////////////////////
	////std::wstring breakpad_command(L"crash_service.exe http://79.111.14.157:8080/breakpad/breakpad_servlet");
	//std::wstring breakpad_command(L"crash_service.exe");
	//SRPCSignalClass::Instance().toLog("before crash start");
	//QProcess::startDetached("crash_service.exe");
	//SRPCSignalClass::Instance().toLog("after crash start");


	////if (!CreateProcessW(NULL, const_cast<LPWSTR>(breakpad_command.c_str()), NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &siStartupInfo, &piProcessInfo))
	////{
	////	//lg << MLoggingScope::logSeverity::lsCritical << "ERROR " << "unable to start breakpad service";
	////}

	//static int kCustomInfoCount = 2;
	//static CustomInfoEntry kCustomInfoEntries[] =  {
										//				CustomInfoEntry(L"prod", L"UKP.exe"),
										//				CustomInfoEntry(L"full_name", QString("%1/UKP.exe").arg(QApplication::applicationDirPath()).toStdWString().c_str()),
										//			CustomInfoEntry(L"ver", L"1.0"),
										//		};

	//CustomClientInfo custom_info = {kCustomInfoEntries, kCustomInfoCount};
	//
	//CrashGenerationClient* crash_generation_client = new CrashGenerationClient(L"\\\\.\\pipe\\BreakpadCrashServices\\MKPABreakpad", MiniDumpNormal, &custom_info);

	//ExceptionHandler* g_handler = nullptr;
	//int i = 0;
	//for (; i<5; i++)
	//{
	//	if (crash_generation_client->Register())
	//	{
	//		SRPCSignalClass::Instance().toLog("crash connected");
	//		// Registration with the crash generation server succeeded.
	//		// Out-of-process dump generation is guaranteed.
	//		g_handler = new ExceptionHandler(L"", nullptr, nullptr, NULL, ExceptionHandler::HANDLER_ALL, crash_generation_client);
	//		//g_handler->set_handle_debug_exceptions(true);
	//		break;
	//	}
	//	int tmp = GetLastError();
	//	SRPCSignalClass::Instance().toLog(QString("crash connect failed %1").arg(tmp));
	//	Sleep(500);
	//}
	/*
	if (i==5)
		lg << MLoggingScope::logSeverity::lsCritical << "ERROR " << "unable to connect to breakpad";
	*/
	//////////////////////////////////////////
	//for breakpad debugging

	//int* a = 0;
	//*a = 5;
	//////////////////////////////////////////
		
	////////////////////////////////////////////////////////////////////////////////
	
	ab_imitators[0] = AB_MAP();
	ab_imitators[1] = AB_MAP();
	signalObj = &SSignalClass::Instance();
	//ErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	//memset(&shri, 0, sizeof(STRMPSHR));
	
	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
//	connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	//connect(&sync_frames, SIGNAL(stopSendFrameInf()), this, SIGNAL(stopSendFrameInf()), Qt::DirectConnection);
	//sync_frames.setMaxWaitFrameTime(35000);

	
	QString ip_str = m_config.GetString("ukp_server_ip", "127.0.0.1");
	int slot_port = m_config.GetInt("ukp_server_slot_port", 20009);
	int signal_port = m_config.GetInt("ukp_server_signal_port", 20010);
	UKP_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new UKP_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	UKP_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new UKP_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();
	QCoreApplication::processEvents();
	try
	{
		//SRMinit::Instance();
		//addModule<FOIModule>();

		OMNIBUSModule* tmp_omni = addModule<OMNIBUSModule>();
		(**tmp_omni)->addController(CHANNEL_2);
		tmp_omni->ForceTPOAbonent(CHANNEL_2);
		//getModuleReference<OMNIBUSModule>().setInterrupter(&getModuleReference<FOIModule>());
		ukp_imitator = boost::shared_ptr<UKP_Imitator>(new UKP_Imitator);
		ukp_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
		ukp_imitator->start();


	}
	catch (std::exception& err)
	{
		ErrorLog::Instance().writeln(QString(err.what()));
	}

	ErrorLog::Instance().flush();
	modules_ready = true;
	init_arr_names();
}

void MApplication::init_arr_names()
{
	ukp_map.insert("СМ", STATE_SUBADR);
	ukp_map.insert("ИМ", INF_SUBADR);
	ukp_map.insert("ТМ", TM_SUBADR);
	ukp_map.insert("ТМЦИ", TMCI_SUBADR);
	ukp_map.insert("МИРПК", MIRPK_SUBADR);

}

bool MApplication::connect_to_monitor()
{
	try
	{
		while (!modules_ready)
			Sleep(100);
		QString ip_str;
		int slot_port;
		int signal_port;
		ip_str = m_config.GetString("IP_mon", "192.168.1.11");
		slot_port = m_config.GetInt("Slot_mon", 20007);
		signal_port = m_config.GetInt("Signal_mon", 20008);
		int ask_code = CON_SUCCESS;

		OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
		while (!signalObj->Init(ip_str, slot_port, signal_port))
		{
			ask_code = CON_NEXT;
			emit emitAskReconnect("монитором со стороны сервера УКП", ask_code);
		
			if(ask_code == CON_CANCEL)//кнопка "отмена"
				return false;

			if(ask_code == CON_NEXT)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с монитором МКО");
				break;
			}
		}
		if(ask_code == CON_SUCCESS)
		{
			signalObj = &SSignalClass::Instance();
			toLog("Сервер УКП: Соединение с монитором МКО успешно установленно");
			
			mon = signalObj->get_Monitor();
			std::shared_ptr<RPC_SIGNAL_Object> mon_signal = signalObj->get_Signal_obj();
			omni.setMonitor(mon);

			QObject::connect(this,					SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
			QObject::connect(signalObj,			SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
			
			QObject::connect(mon_signal.get(), SIGNAL(keepClientAlive(int&)), this, SLOT(keepClientAlive(int&)));
				
			QObject::connect(mon_signal.get(), SIGNAL(KSFound(int, int, QVariantList, int)), &omni, SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
			
			if (ukp_imitator)
			{
				ukp_imitator->setMonitorSignal(mon_signal);
				ukp_imitator->setMonitorSlot(signalObj->get_Slot_obj());
				QObject::connect(mon_signal.get(), SIGNAL(OnboardTimeTick(int, QDateTime)), ukp_imitator.get(), SLOT(BV_Slot(int, QDateTime)), Qt::DirectConnection);
				QObject::connect(mon_signal.get(), SIGNAL(KSFound(int, int, QVariantList, int)), ukp_imitator.get(), SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
			}

			// слот перехвата ПУПСов, КПИ и СЧБК на МКО1
			QObject::connect(mon_signal.get(), SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)), Qt::DirectConnection);
			
			QObject::connect(mon_signal.get(), SIGNAL(OnboardTimeTick(int, QDateTime)), this, SLOT(BV_OnboardTimeSlot(int, QDateTime)), Qt::DirectConnection);
		}
		return true;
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

void MApplication::initial_state_test()
{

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
	//SRMinit::Instance().fill_map();
	QStringList names_list;
	QVariantList v_list;
	while (!modules_ready)
		Sleep(100);
	MODULE_LIST::const_iterator itr = lst_modules.begin();
	//SMBASEModule::Instance().RenewDevices();
	for(; itr != lst_modules.end(); itr++)
	{
		if (!itr->second->getTestShow())
			continue;
		//itr->second->RenewDevices();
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


void MApplication::getStatus()
{
	MODULE_LIST::iterator itr = lst_modules.begin();

	for(; itr != lst_modules.end(); ++itr)
		for(QMap<QString, QString>::iterator map_itr = itr->second->status.begin(); map_itr != itr->second->status.end(); ++map_itr)
			changeStatusFunc(map_itr.key(), map_itr.value());
}

bool MApplication::ask_user(QString message, int _default)
{
	int flag = _default;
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



void MApplication::BV_OnboardTimeSlot( int bv, QDateTime UTC )
{
	latest_UTC = UTC;
	latest_bv = bv;
}

QString MApplication::get_bv()
{
	QString tmp = QTime(0,0,0,0).addSecs(latest_bv * 4).toString("hh:mm:ss");
	return tmp;
}

QString MApplication::get_utc()
{
	return latest_UTC.isValid() ? latest_UTC.toString("yyyy.MM.dd hh:mm:ss") : "неверная метка UTC";
}


