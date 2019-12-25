#include "application.h" 

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)


//#include "client/windows/crash_generation/client_info.h"
//#include "client/windows/handler/exception_handler.h"
//
//#include "client/windows/common/ipc_protocol.h"
//#include "common/scoped_ptr.h"
//#include "google_breakpad/common/minidump_format.h"
//#include "client/windows/crash_generation/crash_generation_client.h"
//

//
//#include "common/windows/string_utils-inl.h"
//#include "common/windows/guid_string.h"
//
//using namespace google_breakpad;


#include "boost/lambda/lambda.hpp"
#include "boost/lambda/bind.hpp"
namespace bl = boost::lambda;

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
	m_config("Cometa", "СПО РМ АТА МКПД")
{
 	this->QObject::setObjectName("ИП PSH-3620");

				////////////////////////////////////////////////////////////////////////////////
		////std::wstring breakpad_command(L"crash_service.exe http://79.111.14.157:8080/breakpad/breakpad_servlet");
		//std::wstring breakpad_command(L"crash_service.exe");
		//
		//STARTUPINFOW         siStartupInfo;
		//PROCESS_INFORMATION piProcessInfo;
		//memset(&siStartupInfo, 0, sizeof(siStartupInfo));
		//siStartupInfo.cb = sizeof(siStartupInfo);
		//memset(&piProcessInfo, 0, sizeof(piProcessInfo));

		///*
		//PROCESSENTRY32 entry;
		//entry.dwSize = sizeof(PROCESSENTRY32);

		//HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);

		//if (Process32First(snapshot, &entry) == TRUE)
		//{
		//	while (Process32Next(snapshot, &entry) == TRUE)
		//	{
		//		if (strcmp(entry.szExeFile, "crash_service.exe") == 0)
		//		{  
		//			HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, entry.th32ProcessID);

		//			TerminateProcess(hProcess, 1);

		//			CloseHandle(hProcess);
		//		}
		//	}
		//}

		//CloseHandle(snapshot);
		//*/

		//
		//if (!CreateProcessW(NULL, const_cast<LPWSTR>(breakpad_command.c_str()), NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &siStartupInfo, &piProcessInfo))
		//{
		//	//lg << MLoggingScope::logSeverity::lsCritical << "ERROR " << "unable to start breakpad service";
		//}

		//static int kCustomInfoCount = 2;
		//static CustomInfoEntry kCustomInfoEntries[] =  {
		//													CustomInfoEntry(L"prod", L"comapp1"),
		//													CustomInfoEntry(L"ver", L"1.0"),
		//												};

		//CustomClientInfo custom_info = {kCustomInfoEntries, kCustomInfoCount};
	
		//CrashGenerationClient* crash_generation_client = new CrashGenerationClient(L"\\\\.\\pipe\\BreakpadCrashServices\\MKPABreakpad", MiniDumpNormal, &custom_info);

		//ExceptionHandler* g_handler = nullptr;
		//int i = 0;
		//for (; i<5; i++)
		//{
		//	if (crash_generation_client->Register())
		//	{
		//		// Registration with the crash generation server succeeded.
		//		// Out-of-process dump generation is guaranteed.
		//		g_handler = new ExceptionHandler(L"", nullptr, nullptr, NULL, ExceptionHandler::HANDLER_ALL, crash_generation_client);
		//		//g_handler->set_handle_debug_exceptions(true);
		//		break;
		//	}
		//	int tmp = GetLastError();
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
	signalObj = &SSignalClass::Instance();
	
	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(timeStamp(QString&)), this, SLOT(time_stamp(QString&)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);

	try
	{
		SRMinit::Instance();

		addModule<MBASEModule>();
		addModule<MFSKModule>();
		addModule<PSH3620Module>();
		first_mfsk = boost::static_pointer_cast <MFSKModuleDevice, HWDevice>( getModuleReference<MFSKModule>().lst_device.begin().value());
		second_mfsk = boost::static_pointer_cast <MFSKModuleDevice, HWDevice>((getModuleReference<MFSKModule>().lst_device.begin()+1).value());
		addModule<STUFFModule>(false);		
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
	}
	SErrorLog::Instance().flush();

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
	test_complete = false;
	foreach(MODULE_LIST::value_type module, lst_modules)//Приличный оверхэд, потом переделать
		FireTestEvent(module.second);
	if (all_tested){
		emit SelfTestComplete("Все модули успешно протестировны!");
	}
	else{
		emit SelfTestComplete("В ходе тестирования возникли ошибки!");
	}
	test_complete = true;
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
			emit SelfTestStart(QString("Начало тестирования устройства %1 модуля %2").arg(device).arg(mod_str));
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

void MApplication::SetCurrent(double current)
{
	getModuleReference<PSH3620Module>().SetCurrent(current);
}

double MApplication::GetCurrent()
{
	return getModuleReference<PSH3620Module>().GetCurrent();
}

void MApplication::SetVoltage(double volt)
{
	getModuleReference<PSH3620Module>().SetVoltage(volt);
}

double MApplication::GetVoltage()
{
	return getModuleReference<PSH3620Module>().GetVoltage();
}

double MApplication::MeasureCurrent()
{
	return getModuleReference<PSH3620Module>().MeasureCurrent();
}

double MApplication::MeasureVoltage()
{
	return getModuleReference<PSH3620Module>().MeasureVoltage();
}

void MApplication::StartOutput()
{
	getModuleReference<PSH3620Module>().SetOutput(true);
}

void MApplication::FinishOutput()
{
	getModuleReference<PSH3620Module>().SetOutput(false);
}

static int QVariantListToMask(const QVariantList& src)
{
	int channelMask = 0;

	for (int i = 0; i < src.count(); ++i)
	{
		int val = src.at(i).toInt();
		if (val > MFSKModuleDevice::CHANNELS)
			throw std::exception("Недопустимое значение элемента массива");
		channelMask |= 1 << (val + 1);
	}

	//for (int nChan = 0; nChan < MFSKModuleDevice::CHANNELS; ++nChan)
	//{
	//	bool ok;
	//	int val = src[nChan].toInt(&ok);
	//	if (!ok || (val < 0) || (val > 1))
	//		throw std::exception("Недопустимое значение элемента массива");

	//	if (val)
	//		channelMask |= 1 << (nChan + 1);
	//}

	return channelMask;

}

int MApplication::KOM_MFSK24E(QVariantList MASKA, int line, int T)
{
	if (T <= 0)
		LOG_AND_RETURN("Неверное значение времени", ARGUMENT_ERROR);

	int channelMask = QVariantListToMask(MASKA);
	
	if (line & 1)
		first_mfsk->PulseChannelsAsync(channelMask, T);
	if (line & 2)
		second_mfsk->PulseChannelsAsync(channelMask, T);


	return SUCCESS;
}


int MApplication::KOMUT_MFSK24E(QVariantList MASKA, int line, bool _state)
{
	int channelMask = QVariantListToMask(MASKA);

	if (_state)
	{
		if (line & 1)
			first_mfsk->SetChannels(channelMask);
		if (line & 2)
			second_mfsk->SetChannels(channelMask);

	}
	else
	{
		if (line & 1)
			first_mfsk->UnsetChannels(channelMask);
		if (line & 2)
			second_mfsk->UnsetChannels(channelMask);
	}

	return SUCCESS;
}

void TestThread::run()
{
	app->TestAllModules();
}

// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;



