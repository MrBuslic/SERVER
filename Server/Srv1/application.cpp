#include "application.h" 
#include "application_props.hpp"
#include "comapp1_socket_rpc.h"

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

HMODULE MApplication::MCA_LIB = NULL;

QString MApplication::getXML()
{
	QFile file(QCoreApplication::applicationDirPath() + "/comapp1_directives.xml");

	if (file.open(QFile::ReadOnly | QFile::Text))
		return file.readAll();
	else
		return "";
}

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
	NPK(0),
	NPK_power(0),
	vch_mpsh(true),
	schwarz_found(false),
	new_bu(true),
	errorMCALIBStr("Ошибка библиотека не проинициализирована (выполните оператор ПОДКЛ_К_ЦВК)"),
	cvk_settings(QCoreApplication::applicationDirPath() + "/cvk_settings.txt", QSettings::IniFormat, this),
	isCVK_IBEP(false),
	isCVK(false),
	modules_ready(false),
	mode(MODE::MODE_KSH),
	signal13_thread_running(false)
{
 	this->QObject::setObjectName("Сервер МКПА для МЦА");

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
	//													CustomInfoEntry(L"prod", L"comapp1.exe"),
	//													CustomInfoEntry(L"full_name", QString("%1/comapp1.exe").arg(QApplication::applicationDirPath()).toStdWString().c_str()),
	//													CustomInfoEntry(L"ver", L"1.0"),
	//												};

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

	////int* a = 0;
	////*a = 5;
	////////////////////////////////////////////
	//	
	//////////////////////////////////////////////////////////////////////////////////
	
	TPOErrorEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	ustr_kpi = "КПРД";
	ab_imitators[0] = AB_MAP();
	ab_imitators[1] = AB_MAP();
	signalObj = &SSignalClass::Instance();
	ErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	memset(&shri, 0, sizeof(STRMPSHR));
	
	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	connect(&sync_frames, SIGNAL(stopSendFrameInf()), this, SIGNAL(stopSendFrameInf()), Qt::DirectConnection);
	sync_frames.setMaxWaitFrameTime(35000);

	MCA_LIB = NULL;
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	createCVKSettings();
	
	QString ip_str = m_config.GetString("comapp1_server_ip", "");
	int slot_port = m_config.GetInt("comapp1_server_slot_port", 20001);
	int signal_port = m_config.GetInt("comapp1_server_signal_port", 20002);
	comapp1_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new comapp1_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	comapp1_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new comapp1_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();
	QCoreApplication::processEvents();
	try
	{
		RMinit::Instance();
		//addModule<SCHWARZModule>();
		schwarz_found = SCHWARZModule::found;
		addModule<FOIModule>();
		addModule<RS422Module>();
		addModule<OLSModule>();
		addModule<MBASEModule>();
		addModule<MDSModule>();
		addModule<MFSKModule>();
		addModule<MVI102Module>();
		addModule<MT8K4LModule>();
		addModule<OSC5Module>();
		addModule<RFSWModule>();
		addModule<PSModule>();
		addModule<MSModule>();
		addModule<MBKOIModule>();
		addModule<MBKUPIModule>();

		init_pp();

		addModule<CBKModule>(false);
		addModule<LKAModule>(false);
		addModule<SHRModule>(false);
		addModule<STUFFModule>(false);
		OMNIBUSModule* tmp_omni = addModule<OMNIBUSModule>();
		//(**tmp_omni)->addController(CHANNEL_2);
		//tmp_omni->ForceTPOAbonent(CHANNEL_2);
		getModuleReference<OMNIBUSModule>().setInterrupter(&getModuleReference<FOIModule>());
		tpo_imitator = boost::shared_ptr<TPO_Imitator>(new TPO_Imitator);
		tpo_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
		bu_imitator = boost::shared_ptr<BU_Imitator>(new BU_Imitator);
		bu_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
		OMNIBUSModuleBU* tmp_omni_bu = addModule<OMNIBUSModuleBU>(false);
		ukp_serv = m_config.GetBool("ukp_serv", false);
		if (!ukp_serv)
		{
			ukp_imitator = boost::shared_ptr<UKP_Imitator>(new UKP_Imitator);
			ukp_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
			ukp_imitator->start();
		}
		tmp_omni_bu->setInterrupter(&getModuleReference<FOIModule>());
		tmp_omni_bu->setDevice(*getModuleReference<OMNIBUSModule>());

		addModule<KPRDModule>(false)->setTransport(&getModuleReference<OMNIBUSModule>());
		addModule<KPRMModule>(false);
		addModule<GSCHModule>(false);

		///////////////////////////////
		//QStringList ols_gsch_ist;
		//ols_gsch_ist << "ОЛС слот 2 л.а. VXI::1::INSTR крейт 1" << "ГСЧ";

		//QStringList ols_kprd_ist;
		//ols_kprd_ist << "ОЛС слот 8 л.а. VXI::40::INSTR крейт 1" << "КПРД";

		//QStringList ols_mpsh_ist;
		//ols_mpsh_ist << "ОЛС слот 9 л.а. VXI::50::INSTR крейт 1" << "МПШ МПР";
		//QVariantList ols_list;
		//ols_list << "ОЛС" << QVariant(QVariantList() << QVariant(ols_gsch_ist) << QVariant(ols_kprd_ist) << QVariant(ols_mpsh_ist));
		///////

		//QStringList mds_cbk_ist;
		//mds_cbk_ist << "МДС32 слот 1 носитель НМ слот 7 л.а. VXI::37::INSTR крейт 1" << "ОНА,ЛКА 14Р732";

		//QStringList mds_lka_ist;
		//mds_lka_ist << "МДС32 слот 2 носитель НМ слот 7 л.а. VXI::37::INSTR крейт 1" << "ЦБК,ЛКА 14Р733";

		//QVariantList mds_list;
		//mds_list << "МДС32" << QVariant(QVariantList() << QVariant(mds_cbk_ist) << QVariant(mds_lka_ist));
		///////
		//QStringList mfsk_rbsh_ist;
		//mfsk_rbsh_ist << "МФСК24 слот 1 носитель НМУ слот 3 л.а. VXI::5::INSTR крейт 1" << "РБШ";

		//QStringList mfsk_cbk_list;
		//mfsk_cbk_list << "МФСК24 слот 3 носитель НМ слот 7 л.а. VXI::37::INSTR крейт 1" << "ЦБК,ЛКА 14Р732,ЛКА 14Р733,НИ";

		//QStringList mfsk_z_list;
		//mfsk_z_list << "МФСК24 слот 4 носитель НМ слот 7 л.а. VXI::37::INSTR крейт 1" << "Z сигнал";

		//	
		//QVariantList mfsk_list;
		//mfsk_list << "МФСК24" << QVariant(QVariantList() << QVariant(mfsk_rbsh_ist) << QVariant(mfsk_cbk_list) << QVariant(mfsk_z_list));
		///////
		//SetDepModules(QVariantList() << QVariant(ols_list) << QVariant(mds_list) << QVariant(mfsk_list));
		///////////////////////////////

		connectToIbep();

		BUP_E_9 = 0;
		BUP_E_19 = 0;
		BUP_E_20 = 0;

		////////////////////////////////TRX//////////////////////////////////
		SettingsManager m_config("Cometa", "СПО МКПА МЦА");
		QString ip_str = m_config.GetString("comapp1_server_ip", "");
		TCP_Serv().Set_Network_param(ip_str, 55139);		

	}
	catch (std::exception& err)
	{
		ErrorLog::Instance().writeln(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
	}
	BAOTempControlThread* tmp_bao_temp_ctrl = new BAOTempControlThread(this);
	bao_temp_ctrl = tmp_bao_temp_ctrl;
	connect(tmp_bao_temp_ctrl, &BAOTempControlThread::toProtocol, this, &MApplication::toProtocol);

	temp_ctrl_res = new TempControlResThread();
	connect(temp_ctrl_res, &TempControlResThread::needBSDKData, this, &MApplication::KONTROL_TD_BSDK, Qt::DirectConnection);
	connect(temp_ctrl_res, &TempControlResThread::needUKPData, this, &MApplication::KONTROL_TD_UKP, Qt::DirectConnection);
	connect(temp_ctrl_res, &TempControlResThread::hasNewTdData, this, &MApplication::hasNewTdData);
	connect(temp_ctrl_res, &TempControlResThread::toProtocol, this, &MApplication::toProtocol);

	//saveSpoType(0, CBK_SPO_TYPE_t::TPO);
	//saveSpoType(1, CBK_SPO_TYPE_t::TPO);
	//saveSpoType(2, CBK_SPO_TYPE_t::TPO);
	//saveSpoType(3, CBK_SPO_TYPE_t::TPO);
	loadSpoTypeMap();
	SRPCSignalClass::Instance().toLog("ВМ1 " + getSpoType(0));
	SRPCSignalClass::Instance().toLog("ВМ2 " + getSpoType(1));
	SRPCSignalClass::Instance().toLog("ВМ3 " + getSpoType(2));
	SRPCSignalClass::Instance().toLog("ВМ4 " + getSpoType(3));
	ErrorLog::Instance().flush();
	modules_ready = true;
}

void MApplication::init_pp()
{
	ukp_map.insert("СМ", STATE_SUBADR);
	ukp_map.insert("ИМ", INF_SUBADR);
	ukp_map.insert("ТМ", TM_SUBADR);
	ukp_map.insert("ТМЦИ", TMCI_SUBADR);
	ukp_map.insert("МИРПК", MIRPK_SUBADR);
	bkoi_numbers.clear();
	bkoi_numbers << 1 << 3 << 4 << 5 << 6 << 10 << 12;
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
		ps_handler.switchDevice("ИП Agilent N6700 НИ");
		if (getModuleReference<STUFFModule>().getMFSK("РБШ")->tested && (*ps_handler)->tested)
			SSignalClass::Instance().toProtocol("НИ включен и отключен от обоих входов БКУПИ");
		if ((*getModuleReference<FOIModule>())->tested)
			SSignalClass::Instance().toProtocol("Цепи выдачи импульсных сигналов на БКУПИ находятся в исходном состоянии");
		if ((*getModuleReference<KPRDModule>())->ols()->tested && (*getModuleReference<KPRMModule>())->ols()->tested)
			SSignalClass::Instance().toProtocol("Сняты потенциальные сигналы");

	}
	catch (std::exception& err)
	{
		ErrorLog::Instance().writeln(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
	}
}

bool MApplication::mbk07_connect(const QString& _addr, int _slot_port, int _signal_port)
{
	if (!mbk07_slot_thr.isRunning())
	{
		mbk07_slot_thr.set_connection_params(_addr, _slot_port);
		mbk07_slot_thr.start();
	}
	if (!mbk07_slot_thr.wait_connected(3))
		return false;
	if (!mbk07_signal_thr.isRunning())
	{
		mbk07_signal_thr.set_connection_params(_addr, _signal_port);
		mbk07_signal_thr.start();
	}
	if (!mbk07_signal_thr.wait_connected(3))
		return false;

	return true;
} 

bool MApplication::ukp_con(const QString& _addr, int _slot_port, int _signal_port)
{
	if (!ukp_slot_thr.isRunning())
	{
		ukp_slot_thr.set_connection_params(_addr, _slot_port);
		ukp_slot_thr.start();
	}
	if (!ukp_slot_thr.wait_connected(3))
		return false;
	if (!ukp_signal_thr.isRunning())
	{
		ukp_signal_thr.set_connection_params(_addr, _signal_port);
		ukp_signal_thr.start();
	}
	if (!ukp_signal_thr.wait_connected(3))
		return false;

	return true;
}

bool MApplication::disconnect_ukp()
{
	if (ukp_slot_thr.isRunning())
	{
		ukp_slot_thr.get_obj().get()->stop_thread();
		ukp_slot_thr.quit();
		if (!ukp_slot_thr.wait(3000))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() +
				"stop ukp_server_slot_thr failure");
		}
	}

	if (ukp_signal_thr.isRunning())
	{
		ukp_signal_thr.get_obj().get()->stop_thread();
		ukp_signal_thr.quit();
		if (!ukp_signal_thr.wait(3000))
		{
			SRPCSignalClass::Instance().toLog(this->objectName() +
				"stop ukp_server_signal_thr failure");
		}
	}
	return true;
}
bool MApplication::connect_mbk07()
{
	QString ip_str;
	int slot_port;
	int signal_port;
	ip_str = m_config.GetString("IP_mbk07", "192.168.1.13");
	slot_port = m_config.GetInt("Slot_mbk07", 20009);
	signal_port = m_config.GetInt("Signal_mbk07", 20010);
	int ask_code = CON_SUCCESS;
	changeStatusFunc("РМ МБК07/Соединение","разорвано");
	while (!mbk07_connect(ip_str, slot_port, signal_port))
	{
		ask_code = CON_NEXT;
		emit emitAskReconnect("РМ МБК07", ask_code);
		
		if(ask_code == CON_CANCEL)//кнопка "отмена"
			return false;

		if(ask_code == CON_NEXT)//кнопка "продолжить"
		{
			toLog("Ошибка при соединении с службой РМ МБК07");
			break;
		}
	}
	if(ask_code == CON_SUCCESS)
	{
		mbk07_obj = mbk07_slot_thr.get_mbk07_obj();
		QObject::connect(mbk07_signal_thr.get_obj().get(), SIGNAL(toLog(QString, int)), signalObj, SIGNAL(toLogs(QString, int)));
		QObject::connect(mbk07_signal_thr.get_obj().get(), SIGNAL(toProtocol(QString)), signalObj, SIGNAL(toProtocols(QString)));
		if (mbk07_obj->connect_kpa())
		{
			changeStatusFunc("РМ МБК07/Соединение","установлено");
			changeStatusFunc("РМ МБК07/Режим","ПИ15");
			changeStatusFunc("РМ МБК07/Антенна","ОНА");
			changeStatusFunc("РМ МБК07/Литера","1");
		}
		else
			toLog("Ошибка при соединении с РМ МБК07");
	}
	return true;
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
			emit emitAskReconnect("монитором со стороны первого сервера", ask_code);
		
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

			mon = signalObj->get_Monitor();
			std::shared_ptr<RPC_SIGNAL_Object> mon_signal = signalObj->get_Signal_obj();
			omni.setMonitor(mon);
			try
			{
				auto& spo_bu = getModuleReference<OMNIBUSModuleBU>();
				spo_bu.setMonitor(mon);
				QObject::connect(mon_signal.get(), SIGNAL(KSFound(int, int, QVariantList, int)), &spo_bu, SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
			}
			catch (std::exception& e)
			{
				toProtocol("Ошибка подключения сигналов к модулю OMNIBUSModuleBU!");
			}

			QObject::connect(this,					SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
			QObject::connect(signalObj,			SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
			//QObject::connect(omni.get_Monitor(),	SIGNAL(toLog(QString)),				this,			SIGNAL(toLogs(QString)));
			//QObject::connect(omni.get_Monitor(),	SIGNAL(toLogList(QVariantList)),	this,			SIGNAL(toLogsList(QVariantList)));
			QObject::connect(mon_signal.get(), SIGNAL(NPKError(int, QString)), this, SLOT(SetNPKError(int, QString)));
			QObject::connect(mon_signal.get(), SIGNAL(TpoDataError(QString)), this, SLOT(WaitTPOError(QString)));
			QObject::connect(mon_signal.get(), SIGNAL(keepClientAlive(int&)), this, SLOT(keepClientAlive(int&)));
				
			QObject::connect(mon_signal.get(), SIGNAL(KSFound(int, int, QVariantList, int)), &omni, SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
			if (ukp_serv)
				connect_ukp();
			else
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

bool MApplication::connect_ukp()
{ 

	QString ip_str;
	int slot_port;
	int signal_port;
	ip_str = m_config.GetString("IP_UKP", "127.0.0.1");//?????
	slot_port = m_config.GetInt("Slot_UKP", 20009);//????
	signal_port = m_config.GetInt("Signal_UKP", 20010);//???
	int ask_code = CON_SUCCESS;
	changeStatusFunc("УКП/Соединение", "разорвано");
	while (!ukp_con(ip_str, slot_port, signal_port))
	{
		ask_code = CON_NEXT;
		emit emitAskReconnect("УКП", ask_code);

		if (ask_code == CON_CANCEL)//кнопка "отмена"
			return false;

		if (ask_code == CON_NEXT)//кнопка "продолжить"
		{
			toLog("Ошибка при соединении с службой УКП");
			break;
		}
	}

	if (ask_code == CON_SUCCESS)
	{
		try
		{
			ukp_obj = ukp_slot_thr.get_UKP_obj();
			ukp_obj->connect_to_monitor();
			QObject::connect(ukp_signal_thr.get_obj().get(), SIGNAL(toLog(QString, int)), signalObj, SIGNAL(toLogs(QString, int)));
			QObject::connect(ukp_signal_thr.get_obj().get(), SIGNAL(toProtocol(QString)), signalObj, SIGNAL(toProtocols(QString)));
		//if (ukp_obj->)
		//{
			toLog("Сервер УКП: Соединение с монитором МКО успешно установленно");
			changeStatusFunc("УКП/Соединение", "установлено");
		}
		catch (std::exception& err)
		{
			toLog(QString("Критическая ошибка при соединении УКП с монитором МКО: %1").arg(err.what()).toLocal8Bit());

			return true;
		}
		//else
		//toLog("Ошибка при соединении с РМ МБК07");
	}
	return true;
		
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
		SRPCSignalClass::Instance().toLog(QString("mod_name %1").arg(test_str));
		MODULE_LIST::const_iterator itr = lst_modules.find(mod_itr->toList().at(0).toString().toStdString());//ищем модуль, в котором много одинаковых устройств
		if (itr == lst_modules.end())
			continue;

		QVariantList mod_dep_list = mod_itr->toList().at(1).toList();//получаем список выбранных зависимостей
		if (mod_dep_list.isEmpty())
			continue;

		for(QVariantList::iterator dep_itr = mod_dep_list.begin(); dep_itr != mod_dep_list.end(); ++dep_itr)
		{
			SRPCSignalClass::Instance().toLog(QString("dep_itr %1.:.%2").arg(dep_itr->toStringList().at(0)).arg(dep_itr->toStringList().at(1)));
			if (!itr->second->queryModules().contains(dep_itr->toStringList().at(0)))
				continue;
			HWModule::DEVICE_LIST::iterator dev_itr = itr->second->lst_device.find(dep_itr->toStringList().at(0));
			if (dev_itr == itr->second->lst_device.end())
				continue;
			SRPCSignalClass::Instance().toLog("dev found");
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

QVariantList MApplication::QueryMKOBuf()
{
	QMutexLocker lock(&mko_buf_mutex);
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

// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;


int MApplication::FormRKNKPI32( int adr, int sub_adr, unsigned short data_word )
{
  return 0xC4E8007F|(data_word << 7);
}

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

MApplication::BKOI_LIST MApplication::pmiosCBK(QString FName)
{
	BKOI_PAIR S;
	BKOI_LIST mylist;

	std::string str;
	std::wstring wstr;
	QString qstr;
	std::wstring output;
	std::wstring output2;
	std::string SFName = "C:\\CBK2.fmc";
	using namespace boost::spirit::qi;


	std::ifstream f;
	f.open(FName.toStdString(), std::ios::in);
	if (f)
	{
		while (f.good())
		{
			getline(f, str);
			output =L"";
			output2 = L"";
			qstr = QTextCodec::codecForName("UTF-8")->toUnicode(str.c_str());
			wstr = qs2ws(qstr);

			parse(wstr.begin(), wstr.end(), omit[*(int_ | "." | ":")
				>> "	" >> int_ 
				>> "	" >> standard_wide::alpha 
				>> "	" >> *(standard_wide::alnum | " ")
				>> "	" >> *(standard_wide::alpha | " ")]
			>> raw[*standard_wide::alnum]
			, output);

			parse(wstr.begin(), wstr.end(), omit[*(int_ | "." | ":")
				>> "	" >> int_ 
				>> "	" >> standard_wide::alpha 
				>> "	" >> *(standard_wide::alnum | " ")
				>> "	" >> *(standard_wide::alpha | " ")
			]
			>> omit[*standard_wide::alnum]
			>> omit[*(standard_wide::alpha | " ")
				>> "	" >> *(standard_wide::alnum | " ")]
			>> "	" >> raw[* standard_wide::alnum % lit(" ")]
			, output2);

			if ((output != L"")&&(output2 != L""))
			{
				S.first = QString::fromStdWString(output).toInt();
				QStringList tmp_words = QString::fromStdWString(output2).split(" ");
				QVariantList tmp_words_variant;
				bool tmp_bool;
				for (QStringList::iterator itr = tmp_words.begin(); itr != tmp_words.end(); ++itr)
					tmp_words_variant << itr->toInt(&tmp_bool, 16);
				S.second = tmp_words_variant;
				mylist.push_back(S);
			}
		}
	}
	return mylist;
}

AB_Imitator* MApplication::get_ab_imitator(int MKO, int ADR)
{
	AB_MAP::iterator itr = ab_imitators[MKO].find(ADR);
	if (itr == ab_imitators[MKO].end())
	{
		boost::shared_ptr<AB_Imitator> ab_imitator = boost::shared_ptr<AB_Imitator>(new AB_Imitator(CHANNELS(MKO), ADR));
		ab_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
		std::shared_ptr<RPC_SIGNAL_Object> mon_signal = signalObj->get_Signal_obj();
		QObject::connect(mon_signal.get(), SIGNAL(OnboardTimeTick(int, QDateTime)), ab_imitator.get(), SLOT(BV_Slot(int, QDateTime)), Qt::DirectConnection);
		ab_imitators[MKO].insert(ADR, ab_imitator);
		return ab_imitator.get();
	}
	return itr->get();
}


void MApplication::connectToIbep()
{
	connect(&ibep_thread, SIGNAL(changeIbepStatus(QString)), this, SIGNAL(changeIbepStatus(QString)));
	connect(&ibep_thread, SIGNAL(izolError()),				 this, SLOT(SetIzolError()));
	connect(&ibep_thread, SIGNAL(overPowerError()),			 this, SLOT(SetOverPowerError()));
	connect(&ibep_thread, SIGNAL(toProtocol(QString)),		 this, SIGNAL(toProtocols(QString)));

	emit changeIbepStatus("<font color=\"red\">Нет Соединения</font>");//до подключения к ИБЭП
}

QString MApplication::strByParams(double U, double I, double P, int Rmin, int Rmax)
{
	QString ibep_state = "";
	QString err_color = "<font color=\"red\">";
	QString normal_color = "<font color=\"green\">";

	ibep_state += QString("Напр:%1 %2В</font>; ").arg(((U <= 25) || (U > 30)) ? err_color : normal_color).arg(U, 0, 'g', 5);
	ibep_state += QString("Ток:%1 %2А</font>; ").arg(((I <= 0) || (I > 100)) ? err_color : normal_color).arg(I, 0, 'g', 5);
	ibep_state += QString("Мощ:%1 %2Вт</font>; ").arg((P <= 0) ? err_color : normal_color).arg(P, 0, 'g',5);
	ibep_state += QString("<br>R-:%1 %2КОм</font>; ").arg((Rmin < 0) ? err_color : normal_color, 5).arg(Rmin/1000);
	ibep_state += QString("R+:%1 %2КОм</font>.").arg((Rmax < 0) ? err_color : normal_color, 5).arg(Rmax/1000);
		
	return ibep_state;
}

void MApplication::dataFromFrameSlot(QVariantList frame_data)
{
	sync_frames.receiveNewInf(frame_data);
}
/*
int MApplication::sendIbkupiCommand(QString name, QVariantList arg)
{

}
*/

int MApplication::read_ab(int A, int P_A, int CHSD, QVariantList& res)
{
	int tmp_res = LOGIC_ERROR;
	QMutexLocker lock(&mko_buf_mutex);

	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	QVariantList old_buffer = (*tmp_handler)->Data_Received();

	res.clear();
	try
	{

		switch (mode)
		{
		case MODE::MODE_KSH:
			tmp_res = CHTENIE_AB_NEP(A, P_A, CHSD);
			break;
		case MODE::MODE_TPO:
			tmp_res = CHTENIE_AB_TPO(A, P_A, CHSD);
			break;
		case MODE::MODE_SPO:
			tmp_res = CHT_AB(A, P_A, CHSD);
			break;
		default:
			return LOGIC_ERROR;
		}
		if (tmp_res == SUCCESS)
		{
			res = (*tmp_handler)->Data_Received();
		}
		
	}
	catch (std::exception err)
	{
		toProtocol(err.what());
	}

	(*tmp_handler)->val = old_buffer;

	return tmp_res;

}

int MApplication::write_ab(int A, int P_A, QVariantList data)
{
	int tmp_res = LOGIC_ERROR;
	try
	{

		switch (mode)
		{
			case MODE::MODE_KSH:
				tmp_res = ZAPIS_AB_NEP(A, P_A, data);
				break;
			case MODE::MODE_TPO:
				tmp_res = ZAPIS_AB_TPO(A, P_A, data);
				break;
			case MODE::MODE_SPO:
				tmp_res = ZAP_AB(A, P_A, data);
				break;
			default:
				return LOGIC_ERROR;
		}
	}
	catch (std::exception err)
	{
		toProtocol(err.what());
	}
	return tmp_res;
}

MApplication::MODE MApplication::get_mode()
{
	mode = MODE::MODE_ERR;
	bool flash = false;
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	if (!tmp_handler.hasTPOConnected(CHANNELS::CHANNEL_2))
	{
		mode = MODE::MODE_KSH;
	}
	std::bitset<32> tele = (int)(*getModuleReference<CBKModule>())->getTele();
	for (int i = 0; i < CBK_VM_COUNT; i++)
	{
		if (!tele.test(i + 1))
		{
			if (getSpoType(i) == CBK_SPO_TYPE_t::SPO)
			{
				mode = MODE::MODE_SPO;
			}
			if (getSpoType(i) == CBK_SPO_TYPE_t::TPO)
			{
				mode = MODE::MODE_TPO;
			}
			if (getSpoType(i) == CBK_SPO_TYPE_t::FLASH)
			{
				flash = true;
			}
		}
	}
	if (flash)
		return MODE::MODE_ERR;
	return mode;
}

void MApplication::saveSpoType(int vm_idx, CBK_SPO_TYPE_t spo_type)
{
	vm_spo_map[vm_idx] = spo_type;
	storeSpoTypeMap();
}

MApplication::CBK_SPO_TYPE_t MApplication::getSpoType(int vm_idx)
{
	auto it = vm_spo_map.find(vm_idx);
	if (it == vm_spo_map.end())
		return CBK_SPO_TYPE_t::SPO_UNKNOWN;

	return static_cast<CBK_SPO_TYPE_t>(*it);
}


void MApplication::storeSpoTypeMap()
{
	m_config.SetValue("spo_map_data", vm_spo_map);
}

void MApplication::loadSpoTypeMap()
{
	vm_spo_map = m_config.GetValue<VM_SPO_MAP_t>("spo_map_data");
}

MApplication::CBK_SPO_TYPE_t MApplication::GetSPOTypeForName(const QString& name)
{
	if (!name.toUpper().compare("СПО"))
		return CBK_SPO_TYPE_t::SPO;
	else if (!name.toUpper().compare("ТПО"))
		return CBK_SPO_TYPE_t::TPO;
	else if (!name.toUpper().compare("ПРОШИВКА"))
		return CBK_SPO_TYPE_t::FLASH;
	else
		return CBK_SPO_TYPE_t::OTHER;
}