	#include "comapp2_socket_rpc.h"

int comapp2_Socket_RPC_SLOT_Object::obj_num = 0;
int comapp2_Socket_RPC_SIGNAL_Object::obj_num = 0;
int comapp2_Socket_RPC_SIGNAL_Object::call_number = 0;
int comapp2_Socket_RPC_SLOT_Thread::obj_num = 0;

	comapp2_Socket_RPC_SIGNAL_Thread::comapp2_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("comapp2_Socket_RPC_SIGNAL_Thread");
	}

	void comapp2_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new comapp2_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("comapp2 signal thread started");
		exec();
	}

	comapp2_Socket_RPC_SIGNAL_Server::comapp2_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void comapp2_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("comapp2 signal client connected");
		std::shared_ptr<comapp2_Socket_RPC_SIGNAL_Object> tmp_obj(new comapp2_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	comapp2_Socket_RPC_SLOT_Server_Thread::comapp2_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	comapp2_Socket_RPC_SLOT_Server::comapp2_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void comapp2_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new comapp2_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("comapp2 slot thread started");
		exec();
	}

	void comapp2_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<comapp2_Socket_RPC_SLOT_Object>(new comapp2_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	comapp2_Socket_RPC_SLOT_Thread::comapp2_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("comapp2_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void comapp2_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("comapp2 slot client connected");
		std::shared_ptr<comapp2_Socket_RPC_SLOT_Thread> tmp_obj(new comapp2_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	comapp2_Socket_RPC_SLOT_Object::comapp2_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("comapp2_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &comapp2_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["set_i_ctrl(bool)"] = &comapp2_Socket_RPC_SLOT_Object::set_i_ctrl;
		operators_map["SetNPKError(int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::SetNPKError;
		operators_map["WaitTPOError(QString)"] = &comapp2_Socket_RPC_SLOT_Object::WaitTPOError;
		operators_map["SetAIError()"] = &comapp2_Socket_RPC_SLOT_Object::SetAIError;
		operators_map["stopWorking()"] = &comapp2_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &comapp2_Socket_RPC_SLOT_Object::is_alive;
		operators_map["keepClientAlive(int&)"] = &comapp2_Socket_RPC_SLOT_Object::keepClientAlive;
		operators_map["time_stamp()"] = &comapp2_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["changeStatusFunc(QString, QString)"] = &comapp2_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["TestModules(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::TestModules;
		operators_map["SetDepModules(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::SetDepModules;
		operators_map["ReconfigModules(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::ReconfigModules;
		operators_map["TestAllModules()"] = &comapp2_Socket_RPC_SLOT_Object::TestAllModules;
		operators_map["getXML()"] = &comapp2_Socket_RPC_SLOT_Object::getXML;
		operators_map["VREMYA_TEST1003()"] = &comapp2_Socket_RPC_SLOT_Object::VREMYA_TEST1003;
		operators_map["SAMOKONTROL_TEST1003()"] = &comapp2_Socket_RPC_SLOT_Object::SAMOKONTROL_TEST1003;
		operators_map["SBROS_TEST1003()"] = &comapp2_Socket_RPC_SLOT_Object::SBROS_TEST1003;
		operators_map["PROGRAMMA_TEST1003(int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::PROGRAMMA_TEST1003;
		operators_map["PUSK_TEST1003(int, int)"] = &comapp2_Socket_RPC_SLOT_Object::PUSK_TEST1003;
		operators_map["STOP_TEST1003()"] = &comapp2_Socket_RPC_SLOT_Object::STOP_TEST1003;
		operators_map["ZAPROS_TEST1003()"] = &comapp2_Socket_RPC_SLOT_Object::ZAPROS_TEST1003;
		operators_map["USTANOVIT_NPK_AI(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::USTANOVIT_NPK_AI;
		operators_map["SNYAT_NPK_AI(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::SNYAT_NPK_AI;
		operators_map["NACHAT_KONTROL_AI(int)"] = &comapp2_Socket_RPC_SLOT_Object::NACHAT_KONTROL_AI;
		operators_map["KONTROL_AI(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_AI;
		operators_map["NACHAT_KONTROL_AI_ADS(int)"] = &comapp2_Socket_RPC_SLOT_Object::NACHAT_KONTROL_AI_ADS;
		operators_map["KONTROL_AI_ADS(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_AI_ADS;
		operators_map["KONTROL_AI_LINIYA(QString, QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_AI_LINIYA;
		operators_map["kontrol_ai_local(QVariantList, int)"] = &comapp2_Socket_RPC_SLOT_Object::kontrol_ai_local;
		operators_map["PRIZNAK_KOM_BKUPI(int)"] = &comapp2_Socket_RPC_SLOT_Object::PRIZNAK_KOM_BKUPI;
		operators_map["KONTROL_STYKOVKI_MCA()"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_STYKOVKI_MCA;
		operators_map["KONTROL_STYKOVKI_BKUPI(int, int)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_STYKOVKI_BKUPI;
		operators_map["KONTROL_STYKOVKI_PUOP(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_STYKOVKI_PUOP;
		operators_map["KONTROL_BS_RX120()"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_BS_RX120;
		operators_map["NACHAT_KONTROL_PODRYVA(double, double)"] = &comapp2_Socket_RPC_SLOT_Object::NACHAT_KONTROL_PODRYVA;
		operators_map["KONTROL_PODRYVA(QString, QString)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_PODRYVA;
		operators_map["KONTROL_PIROPATRONOV(QVariantList, double, double, int, int, QVariantList&, QVariantList&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_PIROPATRONOV;
		operators_map["KONTROL_PIROPATRONOV_4P(QVariantList, double, double, int, int, QVariantList&, QVariantList&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_PIROPATRONOV_4P;
		operators_map["KONTROL_DOZ_BSDK(double, QVariantList&, QVariantList&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_DOZ_BSDK;
		operators_map["KONTROL_TM_AFS(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_TM_AFS;
		operators_map["KONTROL_TM_BAU(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_TM_BAU;
		operators_map["SAMOKONTROL_MKPA_PIRO(double, double, int, int, QVariantList&, QVariantList&)"] = &comapp2_Socket_RPC_SLOT_Object::SAMOKONTROL_MKPA_PIRO;
		operators_map["KONTROL_CHASTOTY(int, int, int, int, double&, double&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_CHASTOTY;
		operators_map["VKLYUCHIT_IBP(double, int)"] = &comapp2_Socket_RPC_SLOT_Object::VKLYUCHIT_IBP;
		operators_map["IZMERENIE_NAPRYAZHENIYA_IBP(double&)"] = &comapp2_Socket_RPC_SLOT_Object::IZMERENIE_NAPRYAZHENIYA_IBP;
		operators_map["OTKL_IBP()"] = &comapp2_Socket_RPC_SLOT_Object::OTKL_IBP;
		operators_map["PODAT_BS_BKUPI(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::PODAT_BS_BKUPI;
		operators_map["SNYAT_BS_BKUPI(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::SNYAT_BS_BKUPI;
		operators_map["KONTROL_MOSHHNOSTI_BKUPI(int, int)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_MOSHHNOSTI_BKUPI;
		operators_map["KONTROL_IZOLYACII_BKUPI(int, double&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_IZOLYACII_BKUPI;
		operators_map["KONTROL_ZAMYKANIYA_BS()"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_ZAMYKANIYA_BS;
		operators_map["CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList&)"] = &comapp2_Socket_RPC_SLOT_Object::CHTENIE_SOSTOYANIYA_PITANIYA;
		operators_map["VKL_OPROS_KP100()"] = &comapp2_Socket_RPC_SLOT_Object::VKL_OPROS_KP100;
		operators_map["VYKL_OPROS_KP100()"] = &comapp2_Socket_RPC_SLOT_Object::VYKL_OPROS_KP100;
		operators_map["PODKLYUCHIT_NAGRUZKI_KU(QString)"] = &comapp2_Socket_RPC_SLOT_Object::PODKLYUCHIT_NAGRUZKI_KU;
		operators_map["OTKLYUCHIT_NAG_KU()"] = &comapp2_Socket_RPC_SLOT_Object::OTKLYUCHIT_NAG_KU;
		operators_map["USTANOVIT_POROG_AI(double, double, double, double)"] = &comapp2_Socket_RPC_SLOT_Object::USTANOVIT_POROG_AI;
		operators_map["PODAT_BS_UKP_LKA05(int)"] = &comapp2_Socket_RPC_SLOT_Object::PODAT_BS_UKP_LKA05;
		operators_map["SNYAT_BS_UKP_LKA05()"] = &comapp2_Socket_RPC_SLOT_Object::SNYAT_BS_UKP_LKA05;
		operators_map["IZMERIT_SOPR_UT_KSOI()"] = &comapp2_Socket_RPC_SLOT_Object::IZMERIT_SOPR_UT_KSOI;
		operators_map["VYDAT_KU_S_MCA_SH(int, int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::VYDAT_KU_S_MCA_SH;
		operators_map["VYDAT_RKU_S_MCA_SH(int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::VYDAT_RKU_S_MCA_SH;
		operators_map["N9010A_SBROS_NASTROEK()"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_SBROS_NASTROEK;
		operators_map["N9010A_UST_DIAPAZON_CHASTOT(double, QString, double, QString)"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_UST_DIAPAZON_CHASTOT;
		operators_map["N9010A_UST_POLOSY_CHASTOT(double, QString)"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_UST_POLOSY_CHASTOT;
		operators_map["N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA()"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA;
		operators_map["N9010A_SNIMOK_EKRANA(QString)"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_SNIMOK_EKRANA;
		operators_map["N9010A_UST_ED_IZMER_VERT_SHKALY(QString)"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_UST_ED_IZMER_VERT_SHKALY;
		operators_map["N9010A_IZMERIT_UROVEN_SIGNALA(double&)"] = &comapp2_Socket_RPC_SLOT_Object::N9010A_IZMERIT_UROVEN_SIGNALA;
		operators_map["VKL_KONTROL_SOPR_UTECHKI()"] = &comapp2_Socket_RPC_SLOT_Object::VKL_KONTROL_SOPR_UTECHKI;
		operators_map["OTKL_KONTROL_SOPR_UTECHKI()"] = &comapp2_Socket_RPC_SLOT_Object::OTKL_KONTROL_SOPR_UTECHKI;
		operators_map["RAZRESH_KONTROL_SOPR_UTECHKI(bool)"] = &comapp2_Socket_RPC_SLOT_Object::RAZRESH_KONTROL_SOPR_UTECHKI;
		operators_map["VKL_KONTROL_NAPR_UTECHKI()"] = &comapp2_Socket_RPC_SLOT_Object::VKL_KONTROL_NAPR_UTECHKI;
		operators_map["UST_KONTROL_NAPR_UTECHKI(double)"] = &comapp2_Socket_RPC_SLOT_Object::UST_KONTROL_NAPR_UTECHKI;
		operators_map["OTKL_KONTROL_NAPR_UTECHKI()"] = &comapp2_Socket_RPC_SLOT_Object::OTKL_KONTROL_NAPR_UTECHKI;
		operators_map["RAZRESH_KONTROL_NAPR_UTECHKI(bool)"] = &comapp2_Socket_RPC_SLOT_Object::RAZRESH_KONTROL_NAPR_UTECHKI;
		operators_map["SOXR_SOPR_UTECHKI_PUOP(int, int)"] = &comapp2_Socket_RPC_SLOT_Object::SOXR_SOPR_UTECHKI_PUOP;
		operators_map["PARAMETRY_SOPR_UTECHKI(int, int, double)"] = &comapp2_Socket_RPC_SLOT_Object::PARAMETRY_SOPR_UTECHKI;
		operators_map["OSCIL_AVTOUSTANOVKA()"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_AVTOUSTANOVKA;
		operators_map["OSCIL_MASHTAB_GORIZONTALNO(int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_MASHTAB_GORIZONTALNO;
		operators_map["OSCIL_MASHTAB_VERTIKALNO(int, int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_MASHTAB_VERTIKALNO;
		operators_map["OSCIL_UROVEN(int, int, QString)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_UROVEN;
		operators_map["OSCIL_ODINOCHNYJ_ZAPUSK()"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_ODINOCHNYJ_ZAPUSK;
		operators_map["OSCIL_SOXRANIT_SIGNAL(QString, int)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_SOXRANIT_SIGNAL;
		operators_map["OSCIL_ZAXVAT_SXS(int)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_ZAXVAT_SXS;
		operators_map["OSCIL_SNIMOK_EKRANA(QString)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_SNIMOK_EKRANA;
		operators_map["OSCIL_VYBOR_KANALA(QString, int)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_VYBOR_KANALA;
		operators_map["OSCIL_STOP_PUSK(QString)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_STOP_PUSK;
		operators_map["OSCIL_NASTR_PO_UMOLCH()"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_NASTR_PO_UMOLCH;
		operators_map["OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(int)"] = &comapp2_Socket_RPC_SLOT_Object::OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA;
		operators_map["SCHITAT_MIN_ZNACH_SOPR_UTECHKI(QVariantList&, QVariantList&, QString, QString)"] = &comapp2_Socket_RPC_SLOT_Object::SCHITAT_MIN_ZNACH_SOPR_UTECHKI;
		operators_map["SCHITAT_MAKS_ZNACH_NAPR_UTECHKI(QVariantList&, QString, QString)"] = &comapp2_Socket_RPC_SLOT_Object::SCHITAT_MAKS_ZNACH_NAPR_UTECHKI;
		operators_map["VKLYUCHIT_STANDART()"] = &comapp2_Socket_RPC_SLOT_Object::VKLYUCHIT_STANDART;
		operators_map["VYKLYUCHIT_STANDART()"] = &comapp2_Socket_RPC_SLOT_Object::VYKLYUCHIT_STANDART;
		operators_map["KONTROL_Rvx_RM_MBK07(double&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_Rvx_RM_MBK07;
		operators_map["KONTROL_Rvyx_KPRD(double&)"] = &comapp2_Socket_RPC_SLOT_Object::KONTROL_Rvyx_KPRD;
		operators_map["ZADAT_IMIT_SP(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_SP;
		operators_map["ZADAT_IMIT_SCHBK(int)"] = &comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_SCHBK;
		operators_map["ZADAT_IMIT_SCHBI(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_SCHBI;
		operators_map["ZADAT_IMIT_KVIT(QString)"] = &comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_KVIT;
		operators_map["ZADAT_IMIT_INF_CBK(QVariantList)"] = &comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_INF_CBK;
		operators_map["VKLYUCHIT_IMIT_KADR()"] = &comapp2_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_KADR;
		operators_map["SOSTOYANIE_IMIT_KADR()"] = &comapp2_Socket_RPC_SLOT_Object::SOSTOYANIE_IMIT_KADR;
		operators_map["OTKLYUCHIT_IMIT_KADR()"] = &comapp2_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_KADR;
		operators_map["OCHISTIT_IMIT_KADR()"] = &comapp2_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_KADR;
		operators_map["REZHIM_IMIT_KADR(QString)"] = &comapp2_Socket_RPC_SLOT_Object::REZHIM_IMIT_KADR;
		operators_map["PSP_IMIT_KADR(int)"] = &comapp2_Socket_RPC_SLOT_Object::PSP_IMIT_KADR;
		operators_map["FAJL_IMIT_KADR(QString)"] = &comapp2_Socket_RPC_SLOT_Object::FAJL_IMIT_KADR;
		operators_map["ZAGRUZKA_IMIT_BKOI(QString, QString)"] = &comapp2_Socket_RPC_SLOT_Object::ZAGRUZKA_IMIT_BKOI;
		operators_map["ZAPUSK_IMIT_BKOI(double, int)"] = &comapp2_Socket_RPC_SLOT_Object::ZAPUSK_IMIT_BKOI;
		operators_map["SBROS_IMIT_BKOI()"] = &comapp2_Socket_RPC_SLOT_Object::SBROS_IMIT_BKOI;
		operators_map["OPROS_IMIT_BKOI(int&)"] = &comapp2_Socket_RPC_SLOT_Object::OPROS_IMIT_BKOI;
		operators_map["STOP_IMIT_BKOI()"] = &comapp2_Socket_RPC_SLOT_Object::STOP_IMIT_BKOI;
		operators_map["getStatus()"] = &comapp2_Socket_RPC_SLOT_Object::getStatus;
		operators_map["connect_to_monitor()"] = &comapp2_Socket_RPC_SLOT_Object::connect_to_monitor;
		operators_map["connect_kpa_mch()"] = &comapp2_Socket_RPC_SLOT_Object::connect_kpa_mch;
		operators_map["newPI8datas(QVariant)"] = &comapp2_Socket_RPC_SLOT_Object::newPI8datas;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["Modules()"] = &comapp2_Socket_RPC_SLOT_Object::Modules;
		operators_map["AI_U_MINUS()"] = &comapp2_Socket_RPC_SLOT_Object::AI_U_MINUS;
		operators_map["AI_U_PLUS()"] = &comapp2_Socket_RPC_SLOT_Object::AI_U_PLUS;
		operators_map["AI_t()"] = &comapp2_Socket_RPC_SLOT_Object::AI_t;
		operators_map["NORMA_NPK_MOSCH()"] = &comapp2_Socket_RPC_SLOT_Object::NORMA_NPK_MOSCH;
		operators_map["NORMA_NPK_AI()"] = &comapp2_Socket_RPC_SLOT_Object::NORMA_NPK_AI;
		operators_map["TOKI()"] = &comapp2_Socket_RPC_SLOT_Object::TOKI;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	comapp2_Socket_RPC_SIGNAL_Object::comapp2_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("comapp2_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void comapp2_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void comapp2_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void comapp2_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void comapp2_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(u_utechki_fail(double)), this, SLOT(u_utechki_fail(double)));
		disconnect(app, SIGNAL(u_utechki_current(double, double)), this, SLOT(u_utechki_current(double, double)));
		disconnect(app, SIGNAL(resistMeasureErr()), this, SLOT(resistMeasureErr()));
		disconnect(app, SIGNAL(resistChanged(double, double, double, double)), this, SLOT(resistChanged(double, double, double, double)));
		disconnect(app, SIGNAL(imitInfUpdated(QVariantList, int)), this, SLOT(imitInfUpdated(QVariantList, int)));
		disconnect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)));
		disconnect(app, SIGNAL(dataReady()), this, SLOT(dataReady()));
		disconnect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)));
		disconnect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)));
		disconnect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)));
		disconnect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)));
		disconnect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)));
		disconnect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)));
		disconnect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(client_list_updated(QStringList)), this, SLOT(client_list_updated(QStringList)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
		disconnect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)));
		disconnect(app, SIGNAL(kp100_u(double)), this, SLOT(kp100_u(double)));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(u_utechki_fail(double)), this, SLOT(u_utechki_fail(double)), Qt::DirectConnection);
		data_map.insert("u_utechki_fail(double)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(u_utechki_current(double, double)), this, SLOT(u_utechki_current(double, double)), Qt::DirectConnection);
		data_map.insert("u_utechki_current(double, double)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(resistMeasureErr()), this, SLOT(resistMeasureErr()), Qt::DirectConnection);
		data_map.insert("resistMeasureErr()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(resistChanged(double, double, double, double)), this, SLOT(resistChanged(double, double, double, double)), Qt::DirectConnection);
		data_map.insert("resistChanged(double, double, double, double)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(imitInfUpdated(QVariantList, int)), this, SLOT(imitInfUpdated(QVariantList, int)), Qt::DirectConnection);
		data_map.insert("imitInfUpdated(QVariantList, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)), Qt::DirectConnection);
		data_map.insert("timeStamp(QString&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(dataReady()), this, SLOT(dataReady()), Qt::DirectConnection);
		data_map.insert("dataReady()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)), Qt::DirectConnection);
		data_map.insert("SelfTestStart(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)), Qt::DirectConnection);
		data_map.insert("SelfTestComplete(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)), Qt::DirectConnection);
		data_map.insert("QueryOption(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)), Qt::DirectConnection);
		data_map.insert("toProtocols(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)), Qt::DirectConnection);
		data_map.insert("toLogs(QString, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)), Qt::DirectConnection);
		data_map.insert("toLogsList(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)), Qt::DirectConnection);
		data_map.insert("changeStatus(QString, QString, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)), Qt::DirectConnection);
		data_map.insert("emitAskReconnect(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(client_list_updated(QStringList)), this, SLOT(client_list_updated(QStringList)), Qt::DirectConnection);
		data_map.insert("client_list_updated(QStringList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList&, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)), Qt::DirectConnection);
		data_map.insert("NPKError(int, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(kp100_u(double)), this, SLOT(kp100_u(double)), Qt::DirectConnection);
		data_map.insert("kp100_u(double)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void comapp2_Socket_RPC_SLOT_Object::read_data()
	{
		//LARGE_INTEGER _freq;
		//LARGE_INTEGER tmp1;
		//LARGE_INTEGER tmp2;
		int tmp_size;
		int tmp_bytes = rpc_socket->bytesAvailable();
		if (tmp_bytes < 4)
			return;
		QByteArray tmp_size_arr = rpc_socket->read(4);
		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
		tmp_size_stream >> tmp_size;
		while (1)
		{
			tmp_bytes = rpc_socket->bytesAvailable();
			if (tmp_bytes >= tmp_size)
			break;
			rpc_socket->waitForReadyRead(500);
		}
		SRPCSignalClass::Instance().toLog(QString(" %1 new data %2 bytes").arg(objectName()).arg(tmp_size));
		QByteArray tmp_arr = rpc_socket->read(tmp_size);
		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
		int call_n;
		tmp_stream >> call_n;
		QString op_name;
		tmp_stream >> op_name;
		SRPCSignalClass::Instance().toLog(QString("%1 op_name %2 call_n %3").arg(objectName()).arg(op_name).arg(call_n));
		OPERATORS_MAP::iterator op_itr = operators_map.find(op_name);
		QVariant res = 1;
		with_return = false;
		QVariantList var_list;
		tmp_stream >> var_list;
		if (op_itr != operators_map.end())
			res = (this->*op_itr.value())(var_list);
		//QueryPerformanceCounter(&tmp2);
		//double tmp_time = (tmp2.QuadPart-tmp1.QuadPart)*1e6/_freq.QuadPart;
		//qDebug() << tmp_time;
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		if (!with_return)
		{
			tmp_stream2 << QString("response");
			tmp_stream2 << res;
		}
		else
		{
			tmp_stream2 << QString("response_return");
			tmp_stream2 << res;
			tmp_stream2 << var_list;
		}
		QByteArray tmp_arr3;
		QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
		tmp_stream3 << tmp_arr2.size();
		rpc_socket->write(tmp_arr3+tmp_arr2);
		for (int i = 0; i<3; ++i)
		{
			if (rpc_socket->waitForBytesWritten(3000))
				break; 
			else
				SRPCSignalClass::Instance().toLog(QString(" == == == == == == == == == == == == == = %1 response wait failed %2").arg(objectName()).arg(rpc_socket->errorString()));
		}
		SRPCSignalClass::Instance().toLog(QString(" %1 %2 call_n %3 response sent %4 %5 %6").arg(objectName()).arg(op_name).arg(call_n).arg(tmp_arr2.size()).arg(tmp_arr3.size()).arg(tmp_arr3.data())); 
	}

	void comapp2_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void comapp2_Socket_RPC_SIGNAL_Object::read_data()
	{
		int tmp_size;
		while (rpc_socket->bytesAvailable())
		{
			int tmp_bytes = rpc_socket->bytesAvailable();
			while (tmp_bytes < 4)
			{
				rpc_socket->waitForReadyRead(100);
				tmp_bytes = rpc_socket->bytesAvailable();
			}
			QByteArray tmp_size_arr = rpc_socket->read(4);
			QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
			tmp_size_stream >> tmp_size;
			while (1)
			{
				tmp_bytes = rpc_socket->bytesAvailable();
				if (tmp_bytes >= tmp_size)
					break;
				rpc_socket->waitForReadyRead(100);
			}
			QByteArray tmp_arr = rpc_socket->read(tmp_size);
			QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
			QVariantList signal_data;
			QString signal_name;
			tmp_stream >> signal_name;
			if (signal_name == "connect")
			{
				tmp_stream >> signal_name;
				if (!data_map.contains(signal_name))
					return;
				SRPCSignalClass::Instance().toLog(QString("%1 connect signal %2").arg(objectName()).arg(signal_name));
				data_map[signal_name]->signal_needed = true;
			}
			else
			if (signal_name == "disconnect")
			{
				tmp_stream >> signal_name;
				if (!data_map.contains(signal_name))
					return;
				SRPCSignalClass::Instance().toLog(QString("%1 disconnect signal %2").arg(objectName()).arg(signal_name));
				data_map[signal_name]->signal_needed = false;
			}
			else
			{
				if (!data_map.contains(signal_name))
					return;
				auto& descriptor = *data_map[signal_name].get();
				SRPCSignalClass::Instance().toLog(QString("%1 signal %2 received data").arg(objectName()).arg(signal_name));
				if (signal_name.toLocal8Bit().size() != tmp_size)
					tmp_stream >> signal_data;
				descriptor.signal_data = signal_data;
//				data_map[signal_name]->cond.wakeAll();
				descriptor.mutex.unlock();
			}
		}
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	void comapp2_Socket_RPC_SIGNAL_Object::u_utechki_fail(double v)
	{
		auto& descriptor = *data_map["u_utechki_fail(double)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("u_utechki_fail(double)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal u_utechki_fail  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << v;
		SRPCSignalClass::Instance().toLog(QString("u_utechki_fail  call_number %2 v =  %1").arg(RPCSignalClass::QVariantToString(v)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal u_utechki_fail sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal u_utechki_fail finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::u_utechki_current(double v, double u_et)
	{
		auto& descriptor = *data_map["u_utechki_current(double, double)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("u_utechki_current(double, double)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal u_utechki_current  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << v;
		SRPCSignalClass::Instance().toLog(QString("u_utechki_current  call_number %2 v =  %1").arg(RPCSignalClass::QVariantToString(v)).arg(call_number));
		tmp_stream << u_et;
		SRPCSignalClass::Instance().toLog(QString("u_utechki_current  call_number %2 u_et =  %1").arg(RPCSignalClass::QVariantToString(u_et)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal u_utechki_current sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal u_utechki_current finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::resistMeasureErr()
	{
		auto& descriptor = *data_map["resistMeasureErr()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("resistMeasureErr()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal resistMeasureErr  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal resistMeasureErr sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal resistMeasureErr finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::resistChanged(double Rp, double Rm, double et_p, double et_m)
	{
		auto& descriptor = *data_map["resistChanged(double, double, double, double)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("resistChanged(double, double, double, double)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal resistChanged  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << Rp;
		SRPCSignalClass::Instance().toLog(QString("resistChanged  call_number %2 Rp =  %1").arg(RPCSignalClass::QVariantToString(Rp)).arg(call_number));
		tmp_stream << Rm;
		SRPCSignalClass::Instance().toLog(QString("resistChanged  call_number %2 Rm =  %1").arg(RPCSignalClass::QVariantToString(Rm)).arg(call_number));
		tmp_stream << et_p;
		SRPCSignalClass::Instance().toLog(QString("resistChanged  call_number %2 et_p =  %1").arg(RPCSignalClass::QVariantToString(et_p)).arg(call_number));
		tmp_stream << et_m;
		SRPCSignalClass::Instance().toLog(QString("resistChanged  call_number %2 et_m =  %1").arg(RPCSignalClass::QVariantToString(et_m)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal resistChanged sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal resistChanged finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::imitInfUpdated(QVariantList new_cbk_inf, int inf_type)
	{
		auto& descriptor = *data_map["imitInfUpdated(QVariantList, int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("imitInfUpdated(QVariantList, int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal imitInfUpdated  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << new_cbk_inf;
		SRPCSignalClass::Instance().toLog(QString("imitInfUpdated  call_number %2 new_cbk_inf =  %1").arg(RPCSignalClass::QVariantToString(new_cbk_inf)).arg(call_number));
		tmp_stream << inf_type;
		SRPCSignalClass::Instance().toLog(QString("imitInfUpdated  call_number %2 inf_type =  %1").arg(RPCSignalClass::QVariantToString(inf_type)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal imitInfUpdated sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal imitInfUpdated finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
	{
		auto& descriptor = *data_map["timeStamp(QString&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("timeStamp(QString&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal timeStamp  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << tim_str;
		SRPCSignalClass::Instance().toLog(QString("timeStamp  call_number %2 tim_str =  %1").arg(RPCSignalClass::QVariantToString(tim_str)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal timeStamp sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		tim_str = data_map["timeStamp(QString&)"]->signal_data.at(0).toString();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal timeStamp finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::dataReady()
	{
		auto& descriptor = *data_map["dataReady()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("dataReady()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal dataReady  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal dataReady sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal dataReady finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::SelfTestStart(QString msg)
	{
		auto& descriptor = *data_map["SelfTestStart(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("SelfTestStart(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal SelfTestStart  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("SelfTestStart  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestStart sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestStart finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::SelfTestComplete(QString msg)
	{
		auto& descriptor = *data_map["SelfTestComplete(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("SelfTestComplete(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal SelfTestComplete  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("SelfTestComplete  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestComplete sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestComplete finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
	{
		auto& descriptor = *data_map["QueryOption(QString, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("QueryOption(QString, int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal QueryOption  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("QueryOption  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		tmp_stream << accepted;
		SRPCSignalClass::Instance().toLog(QString("QueryOption  call_number %2 accepted =  %1").arg(RPCSignalClass::QVariantToString(accepted)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal QueryOption sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		accepted = data_map["QueryOption(QString, int&)"]->signal_data.at(1).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal QueryOption finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
	{
		auto& descriptor = *data_map["toProtocols(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toProtocols(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toProtocols  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toProtocols  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocols sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocols finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::toLogs(QString message, int message_type)
	{
		auto& descriptor = *data_map["toLogs(QString, int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLogs(QString, int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLogs  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toLogs  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		tmp_stream << message_type;
		SRPCSignalClass::Instance().toLog(QString("toLogs  call_number %2 message_type =  %1").arg(RPCSignalClass::QVariantToString(message_type)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogs sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogs finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
	{
		auto& descriptor = *data_map["toLogsList(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLogsList(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLogsList  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message_list;
		SRPCSignalClass::Instance().toLog(QString("toLogsList  call_number %2 message_list =  %1").arg(RPCSignalClass::QVariantToString(message_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogsList sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogsList finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
	{
		auto& descriptor = *data_map["changeStatus(QString, QString, QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("changeStatus(QString, QString, QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal changeStatus  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << key;
		SRPCSignalClass::Instance().toLog(QString("changeStatus  call_number %2 key =  %1").arg(RPCSignalClass::QVariantToString(key)).arg(call_number));
		tmp_stream << status;
		SRPCSignalClass::Instance().toLog(QString("changeStatus  call_number %2 status =  %1").arg(RPCSignalClass::QVariantToString(status)).arg(call_number));
		tmp_stream << time;
		SRPCSignalClass::Instance().toLog(QString("changeStatus  call_number %2 time =  %1").arg(RPCSignalClass::QVariantToString(time)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeStatus sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeStatus finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
	{
		auto& descriptor = *data_map["emitAskReconnect(QString, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("emitAskReconnect(QString, int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal emitAskReconnect  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << service_name;
		SRPCSignalClass::Instance().toLog(QString("emitAskReconnect  call_number %2 service_name =  %1").arg(RPCSignalClass::QVariantToString(service_name)).arg(call_number));
		tmp_stream << return_code;
		SRPCSignalClass::Instance().toLog(QString("emitAskReconnect  call_number %2 return_code =  %1").arg(RPCSignalClass::QVariantToString(return_code)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitAskReconnect sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		return_code = data_map["emitAskReconnect(QString, int&)"]->signal_data.at(1).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitAskReconnect finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::client_list_updated(QStringList addr_list)
	{
		auto& descriptor = *data_map["client_list_updated(QStringList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("client_list_updated(QStringList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal client_list_updated  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << addr_list;
		SRPCSignalClass::Instance().toLog(QString("client_list_updated  call_number %2 addr_list =  %1").arg(RPCSignalClass::QVariantToString(addr_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal client_list_updated sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal client_list_updated finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList& args, int& res)
	{
		auto& descriptor = *data_map["emitRemoteCall(QString, QVariantList&, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("emitRemoteCall(QString, QVariantList&, int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal emitRemoteCall  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << name;
		SRPCSignalClass::Instance().toLog(QString("emitRemoteCall  call_number %2 name =  %1").arg(RPCSignalClass::QVariantToString(name)).arg(call_number));
		tmp_stream << args;
		SRPCSignalClass::Instance().toLog(QString("emitRemoteCall  call_number %2 args =  %1").arg(RPCSignalClass::QVariantToString(args)).arg(call_number));
		tmp_stream << res;
		SRPCSignalClass::Instance().toLog(QString("emitRemoteCall  call_number %2 res =  %1").arg(RPCSignalClass::QVariantToString(res)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitRemoteCall sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		args = data_map["emitRemoteCall(QString, QVariantList&, int&)"]->signal_data.at(1).toList();
		res = data_map["emitRemoteCall(QString, QVariantList&, int&)"]->signal_data.at(2).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitRemoteCall finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::keepAlive()
	{
		auto& descriptor = *data_map["keepAlive()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("keepAlive()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal keepAlive  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal keepAlive sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal keepAlive finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::NPKError(int code, QString msg)
	{
		auto& descriptor = *data_map["NPKError(int, QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("NPKError(int, QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal NPKError  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << code;
		SRPCSignalClass::Instance().toLog(QString("NPKError  call_number %2 code =  %1").arg(RPCSignalClass::QVariantToString(code)).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("NPKError  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal NPKError sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal NPKError finished").arg(objectName()));
	}
	void comapp2_Socket_RPC_SIGNAL_Object::kp100_u(double u)
	{
		auto& descriptor = *data_map["kp100_u(double)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("kp100_u(double)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal kp100_u  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << u;
		SRPCSignalClass::Instance().toLog(QString("kp100_u  call_number %2 u =  %1").arg(RPCSignalClass::QVariantToString(u)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal kp100_u sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal kp100_u finished").arg(objectName()));
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant comapp2_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant comapp2_Socket_RPC_SLOT_Object::set_i_ctrl(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool _ctrl = _values.at(0).value<bool>();
			app->set_i_ctrl(_ctrl);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SetNPKError(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int code = _values.at(0).value<int>();
			QString err = _values.at(1).value<QString>();
			app->SetNPKError(code, err);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::WaitTPOError(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString msg = _values.at(0).value<QString>();
			app->WaitTPOError(msg);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SetAIError(QVariantList& _values)
	{
		try
		{
			app->SetAIError();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
	{
		try
		{
			app->stopWorking();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
	{
		try
		{
			bool res = app->is_alive();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return false;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return false;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::keepClientAlive(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _code = _values.at(0).value<int>();
			app->keepClientAlive(_code);
			_values[0] = _code;
			SRPCSignalClass::Instance().toLog(QString("%1 _code = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
	{
		try
		{
			QString res = app->time_stamp();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return QString();
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return QString();
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString key = _values.at(0).value<QString>();
			QString status = _values.at(1).value<QString>();
			app->changeStatusFunc(key, status);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::TestModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->TestModules(modules);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SetDepModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->SetDepModules(modules);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ReconfigModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->ReconfigModules(modules);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::TestAllModules(QVariantList& _values)
	{
		try
		{
			app->TestAllModules();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::getXML(QVariantList& _values)
	{
		try
		{
			QString res = app->getXML();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return QString();
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return QString();
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VREMYA_TEST1003(QVariantList& _values)
	{
		try
		{
			int res = app->VREMYA_TEST1003();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SAMOKONTROL_TEST1003(QVariantList& _values)
	{
		try
		{
			int res = app->SAMOKONTROL_TEST1003();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SBROS_TEST1003(QVariantList& _values)
	{
		try
		{
			int res = app->SBROS_TEST1003();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PROGRAMMA_TEST1003(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			QString IMYA = _values.at(1).value<QString>();
			int res = app->PROGRAMMA_TEST1003(N, IMYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PUSK_TEST1003(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int CIKL = _values.at(1).value<int>();
			int res = app->PUSK_TEST1003(NOMER, CIKL);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::STOP_TEST1003(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_TEST1003();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZAPROS_TEST1003(QVariantList& _values)
	{
		try
		{
			int res = app->ZAPROS_TEST1003();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::USTANOVIT_NPK_AI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList UN1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_NPK_AI(UN1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SNYAT_NPK_AI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList UN1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_NPK_AI(UN1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::NACHAT_KONTROL_AI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int DLIT = _values.at(0).value<int>();
			int res = app->NACHAT_KONTROL_AI(DLIT);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_AI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_AI(NOMER1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::NACHAT_KONTROL_AI_ADS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int DLIT = _values.at(0).value<int>();
			int res = app->NACHAT_KONTROL_AI_ADS(DLIT);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_AI_ADS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_AI_ADS(NOMER1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_AI_LINIYA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString LINIYA = _values.at(0).value<QString>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_AI_LINIYA(LINIYA, NOMER1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::kontrol_ai_local(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER1 = _values.at(0).value<QVariantList>();
			int line = _values.at(1).value<int>();
			int res = app->kontrol_ai_local(NOMER1, line);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PRIZNAK_KOM_BKUPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_KOMANDY = _values.at(0).value<int>();
			int res = app->PRIZNAK_KOM_BKUPI(NOMER_KOMANDY);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_STYKOVKI_MCA(QVariantList& _values)
	{
		try
		{
			int res = app->KONTROL_STYKOVKI_MCA();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_STYKOVKI_BKUPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ETALON1 = _values.at(0).value<int>();
			int ETALON2 = _values.at(1).value<int>();
			int res = app->KONTROL_STYKOVKI_BKUPI(ETALON1, ETALON2);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_STYKOVKI_PUOP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ETALON1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_STYKOVKI_PUOP(ETALON1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_BS_RX120(QVariantList& _values)
	{
		try
		{
			int res = app->KONTROL_BS_RX120();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::NACHAT_KONTROL_PODRYVA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPR_NIZH = _values.at(0).value<double>();
			double NAPR_VERX = _values.at(1).value<double>();
			int res = app->NACHAT_KONTROL_PODRYVA(NAPR_NIZH, NAPR_VERX);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_PODRYVA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_GRUPPY = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			int res = app->KONTROL_PODRYVA(IMYA_GRUPPY, REZHIM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_PIROPATRONOV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList PP1 = _values.at(0).value<QVariantList>();
			double SPP_NIZH = _values.at(1).value<double>();
			double SPP_VERX = _values.at(2).value<double>();
			int SIZ = _values.at(3).value<int>();
			int SPPRAZ = _values.at(4).value<int>();
			QVariantList SPP_VYX = _values.at(5).value<QVariantList>();
			QVariantList SIZ_VYX = _values.at(6).value<QVariantList>();
			int res = app->KONTROL_PIROPATRONOV(PP1, SPP_NIZH, SPP_VERX, SIZ, SPPRAZ, SPP_VYX, SIZ_VYX);
			_values[5] = SPP_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SPP_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[5])));
			_values[6] = SIZ_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SIZ_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[6])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_PIROPATRONOV_4P(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList PP1 = _values.at(0).value<QVariantList>();
			double SPP_NIZH = _values.at(1).value<double>();
			double SPP_VERX = _values.at(2).value<double>();
			int SIZ = _values.at(3).value<int>();
			int SPPRAZ = _values.at(4).value<int>();
			QVariantList SPP_VYX = _values.at(5).value<QVariantList>();
			QVariantList SIZ_VYX = _values.at(6).value<QVariantList>();
			int res = app->KONTROL_PIROPATRONOV_4P(PP1, SPP_NIZH, SPP_VERX, SIZ, SPPRAZ, SPP_VYX, SIZ_VYX);
			_values[5] = SPP_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SPP_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[5])));
			_values[6] = SIZ_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SIZ_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[6])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_DOZ_BSDK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPR_VERX = _values.at(0).value<double>();
			QVariantList NAPR_VYX = _values.at(1).value<QVariantList>();
			QVariantList SOPR_VYX = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_DOZ_BSDK(NAPR_VERX, NAPR_VYX, SOPR_VYX);
			_values[1] = NAPR_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 NAPR_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			_values[2] = SOPR_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SOPR_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_TM_AFS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1_ZNACHENIE1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TM_AFS(IMYA1_ZNACHENIE1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_TM_BAU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1_ZNACHENIE1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TM_BAU(IMYA1_ZNACHENIE1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SAMOKONTROL_MKPA_PIRO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double SPP_NIZH = _values.at(0).value<double>();
			double SPP_VERX = _values.at(1).value<double>();
			int SIZ = _values.at(2).value<int>();
			int SPPRAZ = _values.at(3).value<int>();
			QVariantList SPP_VYX = _values.at(4).value<QVariantList>();
			QVariantList SIZ_VYX = _values.at(5).value<QVariantList>();
			int res = app->SAMOKONTROL_MKPA_PIRO(SPP_NIZH, SPP_VERX, SIZ, SPPRAZ, SPP_VYX, SIZ_VYX);
			_values[4] = SPP_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SPP_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[4])));
			_values[5] = SIZ_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SIZ_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[5])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_CHASTOTY(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int T = _values.at(1).value<int>();
			int DOP1 = _values.at(2).value<int>();
			int DOP2 = _values.at(3).value<int>();
			double IMYA1 = _values.at(4).value<double>();
			double IMYA2 = _values.at(5).value<double>();
			int res = app->KONTROL_CHASTOTY(N, T, DOP1, DOP2, IMYA1, IMYA2);
			_values[4] = IMYA1;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA1 = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[4])));
			_values[5] = IMYA2;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA2 = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[5])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VKLYUCHIT_IBP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPRYAZHENIE = _values.at(0).value<double>();
			int PRIZNAK_VYKLYUCHENIYA_KP100_30 = _values.at(1).value<int>();
			int res = app->VKLYUCHIT_IBP(NAPRYAZHENIE, PRIZNAK_VYKLYUCHENIYA_KP100_30);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::IZMERENIE_NAPRYAZHENIYA_IBP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPRYAZHENIE = _values.at(0).value<double>();
			int res = app->IZMERENIE_NAPRYAZHENIYA_IBP(NAPRYAZHENIE);
			_values[0] = NAPRYAZHENIE;
			SRPCSignalClass::Instance().toLog(QString("%1 NAPRYAZHENIE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OTKL_IBP(QVariantList& _values)
	{
		try
		{
			int res = app->OTKL_IBP();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PODAT_BS_BKUPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SH1 = _values.at(0).value<QVariantList>();
			int res = app->PODAT_BS_BKUPI(SH1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SNYAT_BS_BKUPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SH1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_BS_BKUPI(SH1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_MOSHHNOSTI_BKUPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MOSHH1 = _values.at(0).value<int>();
			int MOSHH2 = _values.at(1).value<int>();
			int res = app->KONTROL_MOSHHNOSTI_BKUPI(MOSHH1, MOSHH2);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_IZOLYACII_BKUPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MSI = _values.at(0).value<int>();
			double IMYA_PEREM = _values.at(1).value<double>();
			int res = app->KONTROL_IZOLYACII_BKUPI(MSI, IMYA_PEREM);
			_values[1] = IMYA_PEREM;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_PEREM = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_ZAMYKANIYA_BS(QVariantList& _values)
	{
		try
		{
			int res = app->KONTROL_ZAMYKANIYA_BS();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_SOSTOYANIYA_PITANIYA(IMYA);
			_values[0] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VKL_OPROS_KP100(QVariantList& _values)
	{
		try
		{
			int res = app->VKL_OPROS_KP100();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VYKL_OPROS_KP100(QVariantList& _values)
	{
		try
		{
			int res = app->VYKL_OPROS_KP100();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PODKLYUCHIT_NAGRUZKI_KU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TIP = _values.at(0).value<QString>();
			int res = app->PODKLYUCHIT_NAGRUZKI_KU(TIP);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OTKLYUCHIT_NAG_KU(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_NAG_KU();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::USTANOVIT_POROG_AI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double L0P = _values.at(0).value<double>();
			double L1P = _values.at(1).value<double>();
			double L0M = _values.at(2).value<double>();
			double L1M = _values.at(3).value<double>();
			int res = app->USTANOVIT_POROG_AI(L0P, L1P, L0M, L1M);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PODAT_BS_UKP_LKA05(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD = _values.at(0).value<int>();
			int res = app->PODAT_BS_UKP_LKA05(KOD);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SNYAT_BS_UKP_LKA05(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_BS_UKP_LKA05();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::IZMERIT_SOPR_UT_KSOI(QVariantList& _values)
	{
		try
		{
			int res = app->IZMERIT_SOPR_UT_KSOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VYDAT_KU_S_MCA_SH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PSHM = _values.at(0).value<int>();
			int MSHM = _values.at(1).value<int>();
			QString VYX = _values.at(2).value<QString>();
			int res = app->VYDAT_KU_S_MCA_SH(PSHM, MSHM, VYX);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VYDAT_RKU_S_MCA_SH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int RSH = _values.at(0).value<int>();
			QString VYX = _values.at(1).value<QString>();
			int res = app->VYDAT_RKU_S_MCA_SH(RSH, VYX);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_SBROS_NASTROEK(QVariantList& _values)
	{
		try
		{
			int res = app->N9010A_SBROS_NASTROEK();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_UST_DIAPAZON_CHASTOT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NACH_CHASTOTA = _values.at(0).value<double>();
			QString ED_IZM1 = _values.at(1).value<QString>();
			double KONECH_CHASTOTA = _values.at(2).value<double>();
			QString ED_IZM2 = _values.at(3).value<QString>();
			int res = app->N9010A_UST_DIAPAZON_CHASTOT(NACH_CHASTOTA, ED_IZM1, KONECH_CHASTOTA, ED_IZM2);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_UST_POLOSY_CHASTOT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double ZNACHENIE = _values.at(0).value<double>();
			QString ED_IZM = _values.at(1).value<QString>();
			int res = app->N9010A_UST_POLOSY_CHASTOT(ZNACHENIE, ED_IZM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA(QVariantList& _values)
	{
		try
		{
			int res = app->N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_SNIMOK_EKRANA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA = _values.at(0).value<QString>();
			int res = app->N9010A_SNIMOK_EKRANA(IMYA_FAJLA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_UST_ED_IZMER_VERT_SHKALY(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ED_IZM = _values.at(0).value<QString>();
			int res = app->N9010A_UST_ED_IZMER_VERT_SHKALY(ED_IZM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::N9010A_IZMERIT_UROVEN_SIGNALA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double UR_SIG = _values.at(0).value<double>();
			int res = app->N9010A_IZMERIT_UROVEN_SIGNALA(UR_SIG);
			_values[0] = UR_SIG;
			SRPCSignalClass::Instance().toLog(QString("%1 UR_SIG = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VKL_KONTROL_SOPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			int res = app->VKL_KONTROL_SOPR_UTECHKI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OTKL_KONTROL_SOPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKL_KONTROL_SOPR_UTECHKI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::RAZRESH_KONTROL_SOPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool RAZRESH = _values.at(0).value<bool>();
			int res = app->RAZRESH_KONTROL_SOPR_UTECHKI(RAZRESH);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VKL_KONTROL_NAPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			int res = app->VKL_KONTROL_NAPR_UTECHKI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::UST_KONTROL_NAPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPR = _values.at(0).value<double>();
			int res = app->UST_KONTROL_NAPR_UTECHKI(NAPR);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OTKL_KONTROL_NAPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKL_KONTROL_NAPR_UTECHKI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::RAZRESH_KONTROL_NAPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool RAZRESH = _values.at(0).value<bool>();
			int res = app->RAZRESH_KONTROL_NAPR_UTECHKI(RAZRESH);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SOXR_SOPR_UTECHKI_PUOP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int SOPR_MINUS = _values.at(0).value<int>();
			int SOPR_PLYUS = _values.at(1).value<int>();
			int res = app->SOXR_SOPR_UTECHKI_PUOP(SOPR_MINUS, SOPR_PLYUS);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PARAMETRY_SOPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ETALON = _values.at(0).value<int>();
			int VREMYA = _values.at(1).value<int>();
			double SOPR_IZM = _values.at(2).value<double>();
			int res = app->PARAMETRY_SOPR_UTECHKI(ETALON, VREMYA, SOPR_IZM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_AVTOUSTANOVKA(QVariantList& _values)
	{
		try
		{
			int res = app->OSCIL_AVTOUSTANOVKA();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_MASHTAB_GORIZONTALNO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ZNACHENIE = _values.at(0).value<int>();
			QString ED_IZM = _values.at(1).value<QString>();
			int res = app->OSCIL_MASHTAB_GORIZONTALNO(ZNACHENIE, ED_IZM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_MASHTAB_VERTIKALNO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KANAL = _values.at(0).value<int>();
			int ZNACHENIE = _values.at(1).value<int>();
			QString ED_IZM = _values.at(2).value<QString>();
			int res = app->OSCIL_MASHTAB_VERTIKALNO(KANAL, ZNACHENIE, ED_IZM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_UROVEN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KANAL = _values.at(0).value<int>();
			int ZNACHENIE = _values.at(1).value<int>();
			QString ED_IZM = _values.at(2).value<QString>();
			int res = app->OSCIL_UROVEN(KANAL, ZNACHENIE, ED_IZM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_ODINOCHNYJ_ZAPUSK(QVariantList& _values)
	{
		try
		{
			int res = app->OSCIL_ODINOCHNYJ_ZAPUSK();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_SOXRANIT_SIGNAL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int ISTOCHNIK = _values.at(1).value<int>();
			int res = app->OSCIL_SOXRANIT_SIGNAL(IMYA, ISTOCHNIK);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_ZAXVAT_SXS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int TRIGER = _values.at(0).value<int>();
			int res = app->OSCIL_ZAXVAT_SXS(TRIGER);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_SNIMOK_EKRANA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA = _values.at(0).value<QString>();
			int res = app->OSCIL_SNIMOK_EKRANA(IMYA_FAJLA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_VYBOR_KANALA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SOSTOYANIE = _values.at(0).value<QString>();
			int KANAL = _values.at(1).value<int>();
			int res = app->OSCIL_VYBOR_KANALA(SOSTOYANIE, KANAL);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_STOP_PUSK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SOSTOYANIE = _values.at(0).value<QString>();
			int res = app->OSCIL_STOP_PUSK(SOSTOYANIE);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_NASTR_PO_UMOLCH(QVariantList& _values)
	{
		try
		{
			int res = app->OSCIL_NASTR_PO_UMOLCH();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ZNACHENIE = _values.at(0).value<int>();
			int res = app->OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(ZNACHENIE);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SCHITAT_MIN_ZNACH_SOPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SOPR_PLUS = _values.at(0).value<QVariantList>();
			QVariantList SOPR_MINUS = _values.at(1).value<QVariantList>();
			QString DATA_NACHALA = _values.at(2).value<QString>();
			QString DATA_OKONCHANIYA = _values.at(3).value<QString>();
			int res = app->SCHITAT_MIN_ZNACH_SOPR_UTECHKI(SOPR_PLUS, SOPR_MINUS, DATA_NACHALA, DATA_OKONCHANIYA);
			_values[0] = SOPR_PLUS;
			SRPCSignalClass::Instance().toLog(QString("%1 SOPR_PLUS = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = SOPR_MINUS;
			SRPCSignalClass::Instance().toLog(QString("%1 SOPR_MINUS = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SCHITAT_MAKS_ZNACH_NAPR_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NAPR_UTECHKI = _values.at(0).value<QVariantList>();
			QString DATA_NACHALA = _values.at(1).value<QString>();
			QString DATA_OKONCHANIYA = _values.at(2).value<QString>();
			int res = app->SCHITAT_MAKS_ZNACH_NAPR_UTECHKI(NAPR_UTECHKI, DATA_NACHALA, DATA_OKONCHANIYA);
			_values[0] = NAPR_UTECHKI;
			SRPCSignalClass::Instance().toLog(QString("%1 NAPR_UTECHKI = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VKLYUCHIT_STANDART(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_STANDART();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VYKLYUCHIT_STANDART(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_STANDART();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_Rvx_RM_MBK07(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double IMYA_PEREM = _values.at(0).value<double>();
			int res = app->KONTROL_Rvx_RM_MBK07(IMYA_PEREM);
			_values[0] = IMYA_PEREM;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_PEREM = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::KONTROL_Rvyx_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double IMYA_PEREM = _values.at(0).value<double>();
			int res = app->KONTROL_Rvyx_KPRD(IMYA_PEREM);
			_values[0] = IMYA_PEREM;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_PEREM = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ETALON1 = _values.at(0).value<QVariantList>();
			int res = app->ZADAT_IMIT_SP(ETALON1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_SCHBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int SCHBK = _values.at(0).value<int>();
			int res = app->ZADAT_IMIT_SCHBK(SCHBK);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_SCHBI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SCHBI1 = _values.at(0).value<QVariantList>();
			int res = app->ZADAT_IMIT_SCHBI(SCHBI1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_KVIT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->ZADAT_IMIT_KVIT(IMYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZADAT_IMIT_INF_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->ZADAT_IMIT_INF_CBK(IMYA1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_IMIT_KADR();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SOSTOYANIE_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			int res = app->SOSTOYANIE_IMIT_KADR();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_KADR();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			int res = app->OCHISTIT_IMIT_KADR();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::REZHIM_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZH = _values.at(0).value<QString>();
			int res = app->REZHIM_IMIT_KADR(REZH);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::PSP_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PSP = _values.at(0).value<int>();
			int res = app->PSP_IMIT_KADR(PSP);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::FAJL_IMIT_KADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->FAJL_IMIT_KADR(IMYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZAGRUZKA_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			int res = app->ZAGRUZKA_IMIT_BKOI(IMYA, REZHIM);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::ZAPUSK_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double VYX_NAPR = _values.at(0).value<double>();
			int CIKL = _values.at(1).value<int>();
			int res = app->ZAPUSK_IMIT_BKOI(VYX_NAPR, CIKL);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::SBROS_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->SBROS_IMIT_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::OPROS_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int SOST = _values.at(0).value<int>();
			int res = app->OPROS_IMIT_BKOI(SOST);
			_values[0] = SOST;
			SRPCSignalClass::Instance().toLog(QString("%1 SOST = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::STOP_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_IMIT_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::getStatus(QVariantList& _values)
	{
		try
		{
			app->getStatus();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)
	{
		try
		{
			bool res = app->connect_to_monitor();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return false;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return false;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::connect_kpa_mch(QVariantList& _values)
	{
		try
		{
			bool res = app->connect_kpa_mch();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return false;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return false;
		}
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::newPI8datas(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariant new_data = _values.at(0).value<QVariant>();
			app->newPI8datas(new_data);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
	QVariant comapp2_Socket_RPC_SLOT_Object::Modules(QVariantList& _values)
	{
		return app->QueryTestList();
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::AI_U_MINUS(QVariantList& _values)
	{
		return app->getAI_U_minus();
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::AI_U_PLUS(QVariantList& _values)
	{
		return app->getAI_U_plus();
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::AI_t(QVariantList& _values)
	{
		return app->getAI_t();
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::NORMA_NPK_MOSCH(QVariantList& _values)
	{
		return app->getNPK_power();
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::NORMA_NPK_AI(QVariantList& _values)
	{
		return app->getNPK_ai();
	}
	QVariant comapp2_Socket_RPC_SLOT_Object::TOKI(QVariantList& _values)
	{
		return app->getStartCurrents();
	}

