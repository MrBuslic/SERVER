#include "application.h" 
#include "bkoi1_socket_rpc.h"

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)

#include "BKOIOLSModule.h"
#include "client/windows/crash_generation/client_info.h"
#include "client/windows/handler/exception_handler.h"

#include "client/windows/common/ipc_protocol.h"
#include "common/scoped_ptr.h"
#include "google_breakpad/common/minidump_format.h"
#include "client/windows/crash_generation/crash_generation_client.h"

#include "common/windows/string_utils-inl.h"
#include "common/windows/guid_string.h"

using namespace google_breakpad;

HMODULE MApplication::MCA_LIB = NULL;

QString MApplication::time_stamp()
{
	if (SSignalClass::Instance().get_Monitor() != std::shared_ptr<RPC_monitor_SLOT_Object>())
	{
		QString tmp;
		emit timeStamp(tmp);
		return tmp;
	}
	else
		return QTime::currentTime().toString("hh:mm:ss.zzz ");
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

QString MApplication::settings_fname = "settings.txt";

MApplication::MApplication(QObject *parent) 
	: QObject(parent), 
	m_config("Cometa", "СПО КСОИ БКОИ"), modules_ready(false)
{
 	this->QObject::setObjectName("Сервер КСОИ БКОИ 1");

				////////////////////////////////////////////////////////////////////////////////
		////std::wstring breakpad_command(L"crash_service.exe http://79.111.14.157:8080/breakpad/breakpad_servlet");
		std::wstring breakpad_command(L"crash_service.exe");
		
		STARTUPINFOW         siStartupInfo;
		PROCESS_INFORMATION piProcessInfo;
		memset(&siStartupInfo, 0, sizeof(siStartupInfo));
		siStartupInfo.cb = sizeof(siStartupInfo);
		memset(&piProcessInfo, 0, sizeof(piProcessInfo));

		/*
		PROCESSENTRY32 entry;
		entry.dwSize = sizeof(PROCESSENTRY32);

		HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);

		if (Process32First(snapshot, &entry) == TRUE)
		{
			while (Process32Next(snapshot, &entry) == TRUE)
			{
				if (strcmp(entry.szExeFile, "crash_service.exe") == 0)
				{  
					HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, entry.th32ProcessID);

					TerminateProcess(hProcess, 1);

					CloseHandle(hProcess);
				}
			}
		}

		CloseHandle(snapshot);
		*/

		
		if (!CreateProcessW(NULL, const_cast<LPWSTR>(breakpad_command.c_str()), NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &siStartupInfo, &piProcessInfo))
		{
			//lg << MLoggingScope::logSeverity::lsCritical << "ERROR " << "unable to start breakpad service";
		}

		static int kCustomInfoCount = 2;
		static CustomInfoEntry kCustomInfoEntries[] =  {
															CustomInfoEntry(L"prod", L"comapp1"),
															CustomInfoEntry(L"ver", L"1.0"),
														};

		CustomClientInfo custom_info = {kCustomInfoEntries, kCustomInfoCount};
	
		CrashGenerationClient* crash_generation_client = new CrashGenerationClient(L"\\\\.\\pipe\\BreakpadCrashServices\\MKPABreakpad", MiniDumpNormal, &custom_info);

		ExceptionHandler* g_handler = nullptr;
		int i = 0;
		for (; i<5; i++)
		{
			if (crash_generation_client->Register())
			{
				// Registration with the crash generation server succeeded.
				// Out-of-process dump generation is guaranteed.
				g_handler = new ExceptionHandler(L"", nullptr, nullptr, NULL, ExceptionHandler::HANDLER_ALL, crash_generation_client);
				//g_handler->set_handle_debug_exceptions(true);
				break;
			}
			int tmp = GetLastError();
			Sleep(500);
		}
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

	signalObj = &SSignalClass::Instance();
	ErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	
	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);

	QString ip_str = m_config.GetString("bkoi1_server_ip", "");
	int slot_port = m_config.GetInt("bkoi1_server_slot_port", 20015);
	int signal_port = m_config.GetInt("bkoi1_server_signal_port", 20016);
	bkoi1_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new bkoi1_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	bkoi1_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new bkoi1_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();
	
	try
	{
		OMNIBUSModule* tmp_omni = addModule<OMNIBUSModule>();
		//getModuleReference<OMNIBUSModule>().setInterrupter(&getModuleReference<FOIModule>());
		OMNIBUSModuleBU* tmp_omni_bu = addModule<OMNIBUSModuleBU>(false);

		//mon_thread = new Monitor_Thread(**tmp_omni);
		//connect(mon_thread, &Monitor_Thread::toLogsList, this, &MApplication::toLogsList, Qt::BlockingQueuedConnection);
		//mon_thread->start();

		SRMinit::Instance();
		//addModule<SCHWARZModule>();
		//addModule<FOIModule>();
		addModule<OLSModule>();
		QStringList tmp_list = getModuleReference<OLSModule>().lst_device.keys();
		SRPCSignalClass::Instance().toLog(tmp_list.join(","));
		addModule<MBASEModule>();
		addModule<MFSKModule>();
		addModule<BKOIOLSModule>(false);

		addModule<STUFFModule>(false);
		connect(&bkoi_receiver, &BKOIReceiver::toFramesLog, this, &MApplication::toLog);
	}
	catch (std::exception& err)
	{
		ErrorLog::Instance().writeln(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
		SRPCSignalClass::Instance().toLog(QString(err.what()));
	}
	catch (...)
	{
		ErrorLog::Instance().writeln("Критическая ошибка в application");
		SRPCSignalClass::Instance().toLog("Критическая ошибка в application");
	}
	modules_ready = true;
	ErrorLog::Instance().flush();

}



bool MApplication::connect_to_monitor()
{
	try
	{
		QString ip_str;
		int slot_port;
		int signal_port;
		ip_str = m_config.GetString("IP_mon", "127.0.0.1");
		slot_port = m_config.GetInt("Slot_mon", 20007);
		signal_port = m_config.GetInt("Signal_mon", 20008);
		int ask_code = CON_SUCCESS;

		OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
		while (!signalObj->Init(ip_str, slot_port, signal_port))
		{
			ask_code = CON_NEXT;
			emit emitAskReconnect("монитором со стороны первого сервера ксои бкои", ask_code);
		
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
			changeStatusFunc("МКО/МКО-0","МОН");
			changeStatusFunc("МКО/МКО-1","МОН");
	
			signalObj = &SSignalClass::Instance();
			toLog("Сервер 1: Соединение с монитором МКО успешно установленно");
			toProtocol("Установлен режим мониторинга шина МКО0 и МКО1.");

			std::shared_ptr<RPC_monitor_SLOT_Object> mon = signalObj->get_Monitor();
			std::shared_ptr<RPC_SIGNAL_Object> mon_signal = signalObj->get_Signal_obj();
			omni.setMonitor(mon);

			QObject::connect(signalObj,			SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
			QObject::connect(this, SIGNAL(timeStamp(QString&)), mon.get(), SLOT(timeStamp(QString&)));
			//QObject::connect(omni.get_Monitor(),	SIGNAL(toLog(QString)),				this,			SIGNAL(toLogs(QString)));
			//QObject::connect(omni.get_Monitor(),	SIGNAL(toLogList(QVariantList)),	this,			SIGNAL(toLogsList(QVariantList)));
			//QObject::connect(mon,	SIGNAL(keepClientAlive(int&)),		this,				SLOT(keepClientAlive(int&)));
			//	
			QObject::connect(mon_signal.get(), SIGNAL(KSFound(int, int, QVariantList, int)), &omni, SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
			//
			//// слот перехвата ПУПСов, КПИ и СЧБК на МКО1
			//QObject::connect(mon, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)), Qt::DirectConnection);
			//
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

	for (auto it = startupErrors.begin(); it != startupErrors.end(); ++it)
	{
		toProtocol(*it);
	}
	startupErrors.clear();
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
	QStringList names_list;
	QVariantList v_list;
	while (!modules_ready)
		Sleep(100);
	MODULE_LIST::const_iterator itr = lst_modules.begin();
	for(; itr != lst_modules.end(); itr++)
	{
		if (!itr->second->getTestShow())
			continue;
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

int MApplication::maxFrames(const QString& mode)
{
	int default_val = MAX_FRAMES_IN_MEMORY_BKOI;

	QSettings settings(QCoreApplication::applicationDirPath() + "/" + settings_fname,
		QSettings::IniFormat);

	QString key = "max_frames";
	if (!settings.contains(key))
	{
		settings.setValue(key, default_val);
		settings.sync();
	}
	int val = settings.value(key, default_val).toInt();
	if (val <= 0)
		val = default_val;
	if (mode == "ПИ15")
	{
		if (val > MAX_FRAMES_IN_MEMORY_BKOI)
			val = MAX_FRAMES_IN_MEMORY_BKOI;
	}
	else
	{
		if ((mode == "ВТФ") && (val > 3000))
			val = 3000;
	}
	if (val > 22000)
		val = 22000;


	return val;
}

void VciDataInQ10Header(const VideoCadrInfo* vci, const int q10_header_size, QByteArray& ba)
{
	std::fill_n(ba.begin(), q10_header_size, 0);
	BA_Inserter::numberIntoBA<quint32>(ba, vci->count_number, 1);
	BA_Inserter::numberIntoBA<quint32>(ba, vci->string_number, 5);

	int i = q10_header_size - 1;
	foreach(quint16 val, vci->array_video)
	{
		ba[++i] = char(val);
		ba[++i] = char(val >> 8);
	}
}

bool MApplication::convertFrameToQ10(const QByteArray& ba, const QString& fname,
	const QString& out_path)
{
	bool res = true;

	ProcessFrameInf& pfi = bkoi_receiver.getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
	QFile file(fname);
	QFileInfo fi(file);
	QLinkedList<VideoCadrInfo*> tmp_vect;
	QString tmp_str = "";
	if (!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, tmp_vect))
	{
		toProtocol(tmp_str);
		res = false;
	}

	foreach(VideoCadrInfo* vci, tmp_vect)
	{
		QString tmp_name = QString("%1/%2_%3.q10").arg(out_path).arg(fi.completeBaseName()).arg(vci->type);
		QFile file(tmp_name);
		file.open(QIODevice::WriteOnly);
		const int q10_header_size = bkoi_desc.getQ10HeaderSize();
		QByteArray ret_ba;
		ret_ba.resize(q10_header_size + vci->array_video.count() * 2);
		VciDataInQ10Header(vci, q10_header_size, ret_ba);

		file.write(ret_ba);
		file.close();

		QString mask_name = QString("%1/%2_%3_mask.bin").arg(out_path).arg(fi.completeBaseName()).arg(vci->type);
		QFile M_file(mask_name);
		M_file.open(QIODevice::WriteOnly);
		M_file.write(vci->mask);
		M_file.close();
	}
	bkoi_desc.clearVideoInf();

	return res;
}

int MApplication::PREOBRAZ_KADR_V_KU10_With_Max_Limit(QString& IMYA_VX_DIR,
	QString& IMYA_VYX_DIR,
	int max)
{
	int res = SUCCESS;
	if (!FrameConverter::checkDirPath(IMYA_VX_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_VX_DIR));
		return LOGIC_ERROR;
	}

	if (!FrameConverter::checkDirPath(IMYA_VYX_DIR))
		QDir(QCoreApplication::applicationDirPath()).mkpath(IMYA_VYX_DIR);

	QDir vyx_dir(IMYA_VYX_DIR);

	QFileInfo dir_info(IMYA_VX_DIR);
	QStringList files;
	QString in_path;
	bool is_dir = false;
	if (dir_info.isFile())
	{
		in_path = dir_info.absolutePath();
		files << dir_info.fileName();
	}
	else
	{
		files = dir_info.dir().entryList(QStringList() << QString("*frame*.bin"),
			QDir::NoDotAndDotDot | QDir::Files);
		is_dir = true;
		in_path = dir_info.dir().absolutePath();
	}

	int end = ((max == -1) || (files.count() < max)) ? files.count() : max;
	for (int i = 0; i < end; ++i)
	{
		const QString& fname = files.at(i);
		QString tmp_fname = QString("%1/%2").arg(in_path).arg(fname);
		toProtocol(QString("Преобразование файла %1 в q10...").arg(tmp_fname));
		QFile file(tmp_fname);
		if (!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(fname));
			res = LOGIC_ERROR;
			continue;
		}
		if (!convertFrameToQ10(file.readAll(), file.fileName(), IMYA_VYX_DIR))
		{
			toProtocol(QString("Ошибка преобразования файла %1").arg(fname));
			res = LOGIC_ERROR;
		}
	}

	return res;
}

///Для удаления временных папок в операторе КОНТРОЛЬ_СИ_БАО
bool removeDir(const QString & dirName)
{
	bool result = true;
	QDir dir(dirName);

	if (dir.exists(dirName))
	{
		Q_FOREACH(QFileInfo info, dir.entryInfoList(QDir::NoDotAndDotDot | QDir::System
			| QDir::Hidden | QDir::AllDirs | QDir::Files, QDir::DirsFirst))
		{
			if (info.isDir())
				result = removeDir(info.absoluteFilePath());
			else
				result = QFile::remove(info.absoluteFilePath());

			if (!result)
				return result;
		}
		result = dir.rmdir(dirName);
	}
	return result;
}

QString MApplication::getPathForQ10Files(const QString& path)
{
	QDir dir(path);
	QStringList files = dir.entryList(QStringList() << QString("*.q10"), QDir::NoDotAndDotDot | QDir::Files);
	if (files.count())
		return path;

	QString q10_path = QCoreApplication::applicationDirPath() + "/tmp_dir_for_convert_Q10";
	removeDir(q10_path);
	QString tmp_path = path;
	PREOBRAZ_KADR_V_KU10_With_Max_Limit(tmp_path, q10_path);

	return q10_path;
}

void MApplication::setDefaultPath(const QString& path)
{
	bool res = false;
	try
	{
		res = bkoi_receiver.setDefaultPath(path);
	}
	catch (std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + "(Кадровый сервер). " + err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестная ошибка в Кадровом сервере в setDefaultPath %1:%2").arg(__FILE__).arg(__LINE__));
	}

	if (res)
		toProtocol(QString("Текущий путь приема кадров по умолчанию %1").arg(path));
	else
		toProtocol(QString("Ошибка смены директории приема кадров по умолчанию: невозможно создать путь %1")
		.arg(path));
}



// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;


