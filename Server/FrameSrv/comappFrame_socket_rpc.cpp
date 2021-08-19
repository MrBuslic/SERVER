	#include "comappFrame_socket_rpc.h"

int comappFrame_Socket_RPC_SLOT_Object::obj_num = 0;
int comappFrame_Socket_RPC_SIGNAL_Object::obj_num = 0;
int comappFrame_Socket_RPC_SIGNAL_Object::call_number = 0;
int comappFrame_Socket_RPC_SLOT_Thread::obj_num = 0;

	comappFrame_Socket_RPC_SIGNAL_Thread::comappFrame_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("comappFrame_Socket_RPC_SIGNAL_Thread");
	}

	void comappFrame_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new comappFrame_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("comappFrame signal thread started");
		exec();
	}

	comappFrame_Socket_RPC_SIGNAL_Server::comappFrame_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void comappFrame_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("comappFrame signal client connected");
		std::shared_ptr<comappFrame_Socket_RPC_SIGNAL_Object> tmp_obj(new comappFrame_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	comappFrame_Socket_RPC_SLOT_Server_Thread::comappFrame_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	comappFrame_Socket_RPC_SLOT_Server::comappFrame_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void comappFrame_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new comappFrame_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("comappFrame slot thread started");
		exec();
	}

	void comappFrame_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<comappFrame_Socket_RPC_SLOT_Object>(new comappFrame_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	comappFrame_Socket_RPC_SLOT_Thread::comappFrame_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("comappFrame_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void comappFrame_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("comappFrame slot client connected");
		std::shared_ptr<comappFrame_Socket_RPC_SLOT_Thread> tmp_obj(new comappFrame_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	comappFrame_Socket_RPC_SLOT_Object::comappFrame_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("comappFrame_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &comappFrame_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["is_alive()"] = &comappFrame_Socket_RPC_SLOT_Object::is_alive;
		operators_map["keepClientAlive(int&)"] = &comappFrame_Socket_RPC_SLOT_Object::keepClientAlive;
		operators_map["toProtocol(QString&)"] = &comappFrame_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["TestModules(QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::TestModules;
		operators_map["SetDepModules(QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::SetDepModules;
		operators_map["ReconfigModules(QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::ReconfigModules;
		operators_map["TestAllModules()"] = &comappFrame_Socket_RPC_SLOT_Object::TestAllModules;
		operators_map["BV_OnboardTimeSlot(int, QDateTime)"] = &comappFrame_Socket_RPC_SLOT_Object::BV_OnboardTimeSlot;
		operators_map["getXML()"] = &comappFrame_Socket_RPC_SLOT_Object::getXML;
		operators_map["RCVS_NACHAT_PRIYOM_CVS(QString, int)"] = &comappFrame_Socket_RPC_SLOT_Object::RCVS_NACHAT_PRIYOM_CVS;
		operators_map["RCVS_STOP_PRIYOM_CVS()"] = &comappFrame_Socket_RPC_SLOT_Object::RCVS_STOP_PRIYOM_CVS;
		operators_map["RCVS_OPROS(int&)"] = &comappFrame_Socket_RPC_SLOT_Object::RCVS_OPROS;
		operators_map["VKLYUCHIT_NI_RTRCVS()"] = &comappFrame_Socket_RPC_SLOT_Object::VKLYUCHIT_NI_RTRCVS;
		operators_map["VYKLYUCHIT_NI_RTRCVS()"] = &comappFrame_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI_RTRCVS;
		operators_map["ISPOLZOVAT_NI_RTRCVS(QString, QString, QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::ISPOLZOVAT_NI_RTRCVS;
		operators_map["VKLYUCHIT_REG_RTRCVS(QString, QString, QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::VKLYUCHIT_REG_RTRCVS;
		operators_map["ISTOCHNIK_RTRCVS(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::ISTOCHNIK_RTRCVS;
		operators_map["DOSTAVKA_RTRCVS(QString)"] = &comappFrame_Socket_RPC_SLOT_Object::DOSTAVKA_RTRCVS;
		operators_map["CHTENIE_MASSIVA_MKO(QString, QString, QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_MKO;
		operators_map["CHTENIE_MASSIVA_MKO_SD(QString, QString, QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_MKO_SD;
		operators_map["CHTENIE_MASSIVA_VCH_SD(QString, QString, QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_VCH_SD;
		operators_map["CHTENIE_MASSIVA_UFK(QString, QString, QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_UFK;
		operators_map["CHTENIE_MASSIVA_UFK_SD(QString, QString, QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_UFK_SD;
		operators_map["KONTROL_MASSIVA_MKO(QString, QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_MKO;
		operators_map["KONTROL_MASSIVA_MKO_ZNACH(QString, QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_MKO_ZNACH;
		operators_map["KONTROL_MASSIVA_UFK(QString, QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_UFK;
		operators_map["SRAVNIT_MASSIV_MKO_UFK(QString, QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::SRAVNIT_MASSIV_MKO_UFK;
		operators_map["KONTROL_UKP_VREMYA(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_VREMYA;
		operators_map["KONTROL_UKP_UPR_INF(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_UPR_INF;
		operators_map["KONTROL_UKP_NAVIGACIYA(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_NAVIGACIYA;
		operators_map["KONTROL_UKP_ORIENTACIYA(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_ORIENTACIYA;
		operators_map["KONTROL_UKP_KORREKCII(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_KORREKCII;
		operators_map["KONTROL_ASN_NAVIGACIYA(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_ASN_NAVIGACIYA;
		operators_map["KONTROL_UKP_TM(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_TM;
		operators_map["KONTROL_UKP_SM(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_SM;
		operators_map["KONTROL_UKP_IM(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_IM;
		operators_map["KONTROL_UKP_MIRPK(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_MIRPK;
		operators_map["KONTROL_UKP_TMCI(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_TMCI;
		operators_map["PRINYAT_KADR_BRTK(int)"] = &comappFrame_Socket_RPC_SLOT_Object::PRINYAT_KADR_BRTK;
		operators_map["REZHIM_KONTR_KADRA(QString)"] = &comappFrame_Socket_RPC_SLOT_Object::REZHIM_KONTR_KADRA;
		operators_map["PRINYAT_VCH(int)"] = &comappFrame_Socket_RPC_SLOT_Object::PRINYAT_VCH;
		operators_map["KONTROL_SP(int, int, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SP;
		operators_map["KONTROL_SCHBI(int, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SCHBI;
		operators_map["CHTENIE_SCHBI(QVariantList&, int)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_SCHBI;
		operators_map["KONTROL_SCHBK(int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SCHBK;
		operators_map["CHT_SCHBK(QVariantList&, int)"] = &comappFrame_Socket_RPC_SLOT_Object::CHT_SCHBK;
		operators_map["KONTROL_KADR_KVIT(int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_KADR_KVIT;
		operators_map["KONTROL_INF_CBK(int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_INF_CBK;
		operators_map["KONTROL_DTK(int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_DTK;
		operators_map["KONTROL_KFK(int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_KFK;
		operators_map["KONTROL_SHI(int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SHI;
		operators_map["KONTROL_INFORMACII_BRTK(int, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_INFORMACII_BRTK;
		operators_map["POKAZAT_KADR(int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::POKAZAT_KADR;
		operators_map["NACHAT_PRIEM_VCH(int, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::NACHAT_PRIEM_VCH;
		operators_map["STOP_PRIEM_VCH()"] = &comappFrame_Socket_RPC_SLOT_Object::STOP_PRIEM_VCH;
		operators_map["POLUCHIT_STROKI_KADRA(int, int, int, QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::POLUCHIT_STROKI_KADRA;
		operators_map["VYDAT_PARAM_MKPRM(QString, int, QVariant&)"] = &comappFrame_Socket_RPC_SLOT_Object::VYDAT_PARAM_MKPRM;
		operators_map["CHTENIE_FAJLOV_KADRA(QString, QString, int)"] = &comappFrame_Socket_RPC_SLOT_Object::CHTENIE_FAJLOV_KADRA;
		operators_map["STOP_CHTENIE_FAJLOV_KADRA()"] = &comappFrame_Socket_RPC_SLOT_Object::STOP_CHTENIE_FAJLOV_KADRA;
		operators_map["KONTROL_SP_TEST(int, int, int, int, int, QVariantList, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SP_TEST;
		operators_map["KONTROL_SP_TEST_FAJL(int, int, int, int, int, QString, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SP_TEST_FAJL;
		operators_map["STOP_PRIEM_MKPRM()"] = &comappFrame_Socket_RPC_SLOT_Object::STOP_PRIEM_MKPRM;
		operators_map["MASSIV_PRINYATYX_BV(QVariantList&)"] = &comappFrame_Socket_RPC_SLOT_Object::MASSIV_PRINYATYX_BV;
		operators_map["TEK_REZHIM_PRIEMA_INF(QString&)"] = &comappFrame_Socket_RPC_SLOT_Object::TEK_REZHIM_PRIEMA_INF;
		operators_map["KONTROL_STR_GAS(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_STR_GAS;
		operators_map["KONTROL_SI_BAO(QString, QString, QString, double, double, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SI_BAO;
		operators_map["KONTROL_SI_SPO_BO(QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_SI_SPO_BO;
		operators_map["KONTROL_R1(QString, QString, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_R1;
		operators_map["KONTROL_BAO_DEFEKT(QString, QVariantList, QVariantList, int, int, int, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_BAO_DEFEKT;
		operators_map["PREOBRAZ_KADR_V_KU10(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::PREOBRAZ_KADR_V_KU10;
		operators_map["POBIT_SRAVN_KADR(QString, QString, QString, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::POBIT_SRAVN_KADR;
		operators_map["RASCHET_MASKA_DEFEKTY_BAO(QString, QString, QString, double, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::RASCHET_MASKA_DEFEKTY_BAO;
		operators_map["OBRABOTKA_SI_BAO(QString, QString, QString, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::OBRABOTKA_SI_BAO;
		operators_map["SRAVNIT_SI_BAO(QString, QString, QString, double, double, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::SRAVNIT_SI_BAO;
		operators_map["VYVESTI_VCH(QString)"] = &comappFrame_Socket_RPC_SLOT_Object::VYVESTI_VCH;
		operators_map["KONTROL_INF_KADRA(int, int, QVariantList, QVariantList, int)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_INF_KADRA;
		operators_map["SRAVN_SI_BKOI(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::SRAVN_SI_BKOI;
		operators_map["PREOBRAZ_KIA_BAO_V_KU10(QString, QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::PREOBRAZ_KIA_BAO_V_KU10;
		operators_map["POSTR_SPEKTR_SI_BAO(QString, QString, QString, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::POSTR_SPEKTR_SI_BAO;
		operators_map["SRAVN_SPEKTR_SI_BAO(QString, QString, QString, double, double, double)"] = &comappFrame_Socket_RPC_SLOT_Object::SRAVN_SPEKTR_SI_BAO;
		operators_map["POSTR_SPEKTR_SI_BAO_ETALON(QString, QString, QString, int, int, int)"] = &comappFrame_Socket_RPC_SLOT_Object::POSTR_SPEKTR_SI_BAO_ETALON;
		operators_map["SRAVN_SPEKTR_SI_BAO_ETALON(QString, QString, QString, double, double, double)"] = &comappFrame_Socket_RPC_SLOT_Object::SRAVN_SPEKTR_SI_BAO_ETALON;
		operators_map["SRAVN_SPEKTR_SI_BAO_ETALON2(QString, QString, QString, double, double, double)"] = &comappFrame_Socket_RPC_SLOT_Object::SRAVN_SPEKTR_SI_BAO_ETALON2;
		operators_map["KONTROL_MCHI(QString, QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_MCHI;
		operators_map["KONTROL_MASSIVA_VCH(QString, QString, QString, QVariantList, int&)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_VCH;
		operators_map["KONTROL_MASSIVA_UFK_VCH(QString, QString, QVariantList)"] = &comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_UFK_VCH;
		operators_map["PODKLYUCHIT_MKI()"] = &comappFrame_Socket_RPC_SLOT_Object::PODKLYUCHIT_MKI;
		operators_map["OTKLYUCHIT_MKI()"] = &comappFrame_Socket_RPC_SLOT_Object::OTKLYUCHIT_MKI;
		operators_map["UST_REZH_KADR_MKI(QString)"] = &comappFrame_Socket_RPC_SLOT_Object::UST_REZH_KADR_MKI;
		operators_map["SNYAT_REZH_KADR_MKI()"] = &comappFrame_Socket_RPC_SLOT_Object::SNYAT_REZH_KADR_MKI;
		operators_map["NACHAT_PRIEM_MKPRM(int, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::NACHAT_PRIEM_MKPRM;
		operators_map["SOBYTIYA_KB_VCH(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::SOBYTIYA_KB_VCH;
		operators_map["ZAPROS_PRINYATYX_MD_CBK(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::ZAPROS_PRINYATYX_MD_CBK;
		operators_map["CIKLOGRAMMA_VCH_KONTROL(QString, QString)"] = &comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_KONTROL;
		operators_map["CIKLOGRAMMA_VCH_STOP()"] = &comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_STOP;
		operators_map["CIKLOGRAMMA_VCH_OPROS()"] = &comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_OPROS;
		operators_map["CIKLOGRAMMA_VCH_SHAGI_OPROS(QString)"] = &comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_SHAGI_OPROS;
		operators_map["CIKLOGRAMMA_VCH_BLOK_OPROS(QString)"] = &comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_BLOK_OPROS;
		operators_map["setDefaultPath(QString&)"] = &comappFrame_Socket_RPC_SLOT_Object::setDefaultPath;
		operators_map["stopSendFrameInf()"] = &comappFrame_Socket_RPC_SLOT_Object::stopSendFrameInf;
		operators_map["kpiSended()"] = &comappFrame_Socket_RPC_SLOT_Object::kpiSended;
		operators_map["connect_to_monitor()"] = &comappFrame_Socket_RPC_SLOT_Object::connect_to_monitor;
		operators_map["infToFile(QString, bool)"] = &comappFrame_Socket_RPC_SLOT_Object::infToFile;
		operators_map["time_stamp()"] = &comappFrame_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["imitInfUpdate(QVariantList, int)"] = &comappFrame_Socket_RPC_SLOT_Object::imitInfUpdate;
		operators_map["get_CHBN()"] = &comappFrame_Socket_RPC_SLOT_Object::get_CHBN;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["Modules()"] = &comappFrame_Socket_RPC_SLOT_Object::Modules;
		operators_map["prop_RECEIVE_MKI_FRAMES_COUNT()"] = &comappFrame_Socket_RPC_SLOT_Object::prop_RECEIVE_MKI_FRAMES_COUNT;
		operators_map["CHBN()"] = &comappFrame_Socket_RPC_SLOT_Object::CHBN;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	comappFrame_Socket_RPC_SIGNAL_Object::comappFrame_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("comappFrame_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void comappFrame_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void comappFrame_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void comappFrame_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void comappFrame_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(toFrameLog(QString)), this, SLOT(toFrameLog(QString)));
		disconnect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)));
		disconnect(app, SIGNAL(dataFromFrame(QVariantList)), this, SLOT(dataFromFrame(QVariantList)));
		disconnect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)));
		disconnect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)));
		disconnect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)));
		disconnect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
	}
	void comappFrame_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(toFrameLog(QString)), this, SLOT(toFrameLog(QString)), Qt::DirectConnection);
		data_map.insert("toFrameLog(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)), Qt::DirectConnection);
		data_map.insert("timeStamp(QString&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(dataFromFrame(QVariantList)), this, SLOT(dataFromFrame(QVariantList)), Qt::DirectConnection);
		data_map.insert("dataFromFrame(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)), Qt::DirectConnection);
		data_map.insert("SelfTestStart(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)), Qt::DirectConnection);
		data_map.insert("SelfTestComplete(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)), Qt::DirectConnection);
		data_map.insert("toProtocols(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)), Qt::DirectConnection);
		data_map.insert("toLogs(QString, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)), Qt::DirectConnection);
		data_map.insert("emitAskReconnect(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList&, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));

	}

	void comappFrame_Socket_RPC_SLOT_Object::read_data()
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

	void comappFrame_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void comappFrame_Socket_RPC_SIGNAL_Object::read_data()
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

	void comappFrame_Socket_RPC_SIGNAL_Object::toFrameLog(QString str)
	{
		auto& descriptor = *data_map["toFrameLog(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toFrameLog(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toFrameLog  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << str;
		SRPCSignalClass::Instance().toLog(QString("toFrameLog  call_number %2 str =  %1").arg(RPCSignalClass::QVariantToString(str)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toFrameLog sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toFrameLog finished").arg(objectName()));
	}
	void comappFrame_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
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
	void comappFrame_Socket_RPC_SIGNAL_Object::dataFromFrame(QVariantList frame_data)
	{
		auto& descriptor = *data_map["dataFromFrame(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("dataFromFrame(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal dataFromFrame  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << frame_data;
		SRPCSignalClass::Instance().toLog(QString("dataFromFrame  call_number %2 frame_data =  %1").arg(RPCSignalClass::QVariantToString(frame_data)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal dataFromFrame sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal dataFromFrame finished").arg(objectName()));
	}
	void comappFrame_Socket_RPC_SIGNAL_Object::SelfTestStart(QString msg)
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
	void comappFrame_Socket_RPC_SIGNAL_Object::SelfTestComplete(QString msg)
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
	void comappFrame_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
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
	void comappFrame_Socket_RPC_SIGNAL_Object::toLogs(QString message, int msgType)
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
		tmp_stream << msgType;
		SRPCSignalClass::Instance().toLog(QString("toLogs  call_number %2 msgType =  %1").arg(RPCSignalClass::QVariantToString(msgType)).arg(call_number));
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
	void comappFrame_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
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
	void comappFrame_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList& args, int& res)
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
	void comappFrame_Socket_RPC_SIGNAL_Object::keepAlive()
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
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant comappFrame_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant comappFrame_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::keepClientAlive(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString message = _values.at(0).value<QString>();
			app->toProtocol(message);
			_values[0] = message;
			SRPCSignalClass::Instance().toLog(QString("%1 message = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::TestModules(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SetDepModules(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::ReconfigModules(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::TestAllModules(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::BV_OnboardTimeSlot(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int bv = _values.at(0).value<int>();
			QDateTime UTC = _values.at(1).value<QDateTime>();
			app->BV_OnboardTimeSlot(bv, UTC);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::getXML(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::RCVS_NACHAT_PRIYOM_CVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PUT = _values.at(0).value<QString>();
			int CHIS_CVS = _values.at(1).value<int>();
			int res = app->RCVS_NACHAT_PRIYOM_CVS(PUT, CHIS_CVS);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::RCVS_STOP_PRIYOM_CVS(QVariantList& _values)
	{
		try
		{
			int res = app->RCVS_STOP_PRIYOM_CVS();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::RCVS_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int REZ = _values.at(0).value<int>();
			int res = app->RCVS_OPROS(REZ);
			_values[0] = REZ;
			SRPCSignalClass::Instance().toLog(QString("%1 REZ = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::VKLYUCHIT_NI_RTRCVS(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_NI_RTRCVS();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI_RTRCVS(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_NI_RTRCVS();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::ISPOLZOVAT_NI_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString FZU1 = _values.at(0).value<QString>();
			QString FZU2 = _values.at(1).value<QString>();
			QString FZU3 = _values.at(2).value<QString>();
			QString FZU4 = _values.at(3).value<QString>();
			int res = app->ISPOLZOVAT_NI_RTRCVS(FZU1, FZU2, FZU3, FZU4);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::VKLYUCHIT_REG_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SHPK_OSN = _values.at(0).value<QString>();
			QString SHPK_REZ = _values.at(1).value<QString>();
			QString UPK_OSN = _values.at(2).value<QString>();
			QString UPK_REZ = _values.at(3).value<QString>();
			int res = app->VKLYUCHIT_REG_RTRCVS(SHPK_OSN, SHPK_REZ, UPK_OSN, UPK_REZ);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::ISTOCHNIK_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REAL_IMIT = _values.at(0).value<QString>();
			QString RPR_RFS_IMIT = _values.at(1).value<QString>();
			int res = app->ISTOCHNIK_RTRCVS(REAL_IMIT, RPR_RFS_IMIT);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::DOSTAVKA_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString DOSTAVKA = _values.at(0).value<QString>();
			int res = app->DOSTAVKA_RTRCVS(DOSTAVKA);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList vals = _values.at(2).value<QVariantList>();
			int res = app->CHTENIE_MASSIVA_MKO(BV, M, vals);
			_values[2] = vals;
			SRPCSignalClass::Instance().toLog(QString("%1 vals = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_MKO_SD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList vals = _values.at(2).value<QVariantList>();
			int res = app->CHTENIE_MASSIVA_MKO_SD(BV, M, vals);
			_values[2] = vals;
			SRPCSignalClass::Instance().toLog(QString("%1 vals = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_VCH_SD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList vals = _values.at(2).value<QVariantList>();
			int res = app->CHTENIE_MASSIVA_VCH_SD(BV, M, vals);
			_values[2] = vals;
			SRPCSignalClass::Instance().toLog(QString("%1 vals = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_UFK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList vals = _values.at(2).value<QVariantList>();
			int res = app->CHTENIE_MASSIVA_UFK(BV, M, vals);
			_values[2] = vals;
			SRPCSignalClass::Instance().toLog(QString("%1 vals = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_MASSIVA_UFK_SD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList vals = _values.at(2).value<QVariantList>();
			int res = app->CHTENIE_MASSIVA_UFK_SD(BV, M, vals);
			_values[2] = vals;
			SRPCSignalClass::Instance().toLog(QString("%1 vals = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_MASSIVA_MKO(BV, M, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_MKO_ZNACH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_MASSIVA_MKO_ZNACH(BV, M, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_UFK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_MASSIVA_UFK(BV, M, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SRAVNIT_MASSIV_MKO_UFK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString M = _values.at(1).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->SRAVNIT_MASSIV_MKO_UFK(BV, M, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_VREMYA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_VREMYA(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_UPR_INF(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_UPR_INF(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_NAVIGACIYA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_NAVIGACIYA(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_ORIENTACIYA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_ORIENTACIYA(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_KORREKCII(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_KORREKCII(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_ASN_NAVIGACIYA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_ASN_NAVIGACIYA(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_TM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_TM(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_SM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_SM(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_IM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_IM(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_MIRPK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_MIRPK(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_UKP_TMCI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_UKP_TMCI(BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::PRINYAT_KADR_BRTK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->PRINYAT_KADR_BRTK(N);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::REZHIM_KONTR_KADRA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int res = app->REZHIM_KONTR_KADRA(REZHIM);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::PRINYAT_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->PRINYAT_VCH(N);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int CHBN = _values.at(1).value<int>();
			QVariantList ETALON1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_SP(N, CHBN, ETALON1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SCHBI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			QVariantList ETALON1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_SCHBI(N, ETALON1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_SCHBI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SCHBI = _values.at(0).value<QVariantList>();
			int N = _values.at(1).value<int>();
			int res = app->CHTENIE_SCHBI(SCHBI, N);
			_values[0] = SCHBI;
			SRPCSignalClass::Instance().toLog(QString("%1 SCHBI = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SCHBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->KONTROL_SCHBK(N);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHT_SCHBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SCHBK = _values.at(0).value<QVariantList>();
			int N = _values.at(1).value<int>();
			int res = app->CHT_SCHBK(SCHBK, N);
			_values[0] = SCHBK;
			SRPCSignalClass::Instance().toLog(QString("%1 SCHBK = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_KADR_KVIT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->KONTROL_KADR_KVIT(N);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_INF_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int M = _values.at(1).value<int>();
			int CHBN = _values.at(2).value<int>();
			int res = app->KONTROL_INF_CBK(N, M, CHBN);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_DTK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->KONTROL_DTK(N);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_KFK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int M = _values.at(1).value<int>();
			int res = app->KONTROL_KFK(N, M);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SHI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int NOMER = _values.at(1).value<int>();
			int res = app->KONTROL_SHI(N, NOMER);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_INFORMACII_BRTK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int TAKT1 = _values.at(0).value<int>();
			int TAKT2 = _values.at(1).value<int>();
			int TAKT3 = _values.at(2).value<int>();
			int DANNYE = _values.at(3).value<int>();
			int res = app->KONTROL_INFORMACII_BRTK(TAKT1, TAKT2, TAKT3, DANNYE);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::POKAZAT_KADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int ST = _values.at(1).value<int>();
			int B = _values.at(2).value<int>();
			int res = app->POKAZAT_KADR(N, ST, B);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::NACHAT_PRIEM_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			QString IMYA_PAPKI = _values.at(1).value<QString>();
			int res = app->NACHAT_PRIEM_VCH(N, IMYA_PAPKI);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::STOP_PRIEM_VCH(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_PRIEM_VCH();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::POLUCHIT_STROKI_KADRA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_KADRA = _values.at(0).value<int>();
			int I = _values.at(1).value<int>();
			int J = _values.at(2).value<int>();
			QVariantList DANNYE = _values.at(3).value<QVariantList>();
			int res = app->POLUCHIT_STROKI_KADRA(NOMER_KADRA, I, J, DANNYE);
			_values[3] = DANNYE;
			SRPCSignalClass::Instance().toLog(QString("%1 DANNYE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[3])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::VYDAT_PARAM_MKPRM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			QVariant IMYA_PARAM = _values.at(2).value<QVariant>();
			int res = app->VYDAT_PARAM_MKPRM(REZHIM, NOMER, IMYA_PARAM);
			_values[2] = IMYA_PARAM;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_PARAM = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHTENIE_FAJLOV_KADRA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			QString PUT = _values.at(1).value<QString>();
			int IMIT_PRIEMA = _values.at(2).value<int>();
			int res = app->CHTENIE_FAJLOV_KADRA(REZHIM, PUT, IMIT_PRIEMA);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::STOP_CHTENIE_FAJLOV_KADRA(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_CHTENIE_FAJLOV_KADRA();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SP_TEST(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KADR_NACH = _values.at(0).value<int>();
			int KADR_KON = _values.at(1).value<int>();
			int STR_NACH = _values.at(2).value<int>();
			int STR_KON = _values.at(3).value<int>();
			int CHBN = _values.at(4).value<int>();
			QVariantList ETALON1 = _values.at(5).value<QVariantList>();
			int TAKT = _values.at(6).value<int>();
			int res = app->KONTROL_SP_TEST(KADR_NACH, KADR_KON, STR_NACH, STR_KON, CHBN, ETALON1, TAKT);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SP_TEST_FAJL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KADR_NACH = _values.at(0).value<int>();
			int KADR_KON = _values.at(1).value<int>();
			int STR_NACH = _values.at(2).value<int>();
			int STR_KON = _values.at(3).value<int>();
			int CHBN = _values.at(4).value<int>();
			QString IMYA_FAJLA = _values.at(5).value<QString>();
			int TAKT = _values.at(6).value<int>();
			int res = app->KONTROL_SP_TEST_FAJL(KADR_NACH, KADR_KON, STR_NACH, STR_KON, CHBN, IMYA_FAJLA, TAKT);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::STOP_PRIEM_MKPRM(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_PRIEM_MKPRM();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::MASSIV_PRINYATYX_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ZNACHENIYA = _values.at(0).value<QVariantList>();
			int res = app->MASSIV_PRINYATYX_BV(ZNACHENIYA);
			_values[0] = ZNACHENIYA;
			SRPCSignalClass::Instance().toLog(QString("%1 ZNACHENIYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::TEK_REZHIM_PRIEMA_INF(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int res = app->TEK_REZHIM_PRIEMA_INF(REZHIM);
			_values[0] = REZHIM;
			SRPCSignalClass::Instance().toLog(QString("%1 REZHIM = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_STR_GAS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString ETALON = _values.at(1).value<QString>();
			int res = app->KONTROL_STR_GAS(IMYA_DIR, ETALON);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SI_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString ET_SHPK = _values.at(1).value<QString>();
			QString ET_UPK = _values.at(2).value<QString>();
			double MO_POGRESH = _values.at(3).value<double>();
			double SKO_POGRESH = _values.at(4).value<double>();
			QString IMYA_FAJLA_GAS = _values.at(5).value<QString>();
			int res = app->KONTROL_SI_BAO(IMYA_DIR, ET_SHPK, ET_UPK, MO_POGRESH, SKO_POGRESH, IMYA_FAJLA_GAS);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_SI_SPO_BO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QVariantList ETALON1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_SI_SPO_BO(IMYA_DIR, ETALON1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_R1(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			int POROG_KANALA = _values.at(2).value<int>();
			int START_KADR = _values.at(3).value<int>();
			int KOLICHESTVO_KADROV = _values.at(4).value<int>();
			int res = app->KONTROL_R1(IMYA_DIR, REZHIM, POROG_KANALA, START_KADR, KOLICHESTVO_KADROV);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_BAO_DEFEKT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QVariantList D_SHPK1 = _values.at(1).value<QVariantList>();
			QVariantList D_UPK1 = _values.at(2).value<QVariantList>();
			int STOLB = _values.at(3).value<int>();
			int STR = _values.at(4).value<int>();
			int AMP = _values.at(5).value<int>();
			QString IMYA_FAJLA_GAS = _values.at(6).value<QString>();
			int res = app->KONTROL_BAO_DEFEKT(IMYA_DIR, D_SHPK1, D_UPK1, STOLB, STR, AMP, IMYA_FAJLA_GAS);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::PREOBRAZ_KADR_V_KU10(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_VX_DIR = _values.at(0).value<QString>();
			QString IMYA_VYX_DIR = _values.at(1).value<QString>();
			int res = app->PREOBRAZ_KADR_V_KU10(IMYA_VX_DIR, IMYA_VYX_DIR);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::POBIT_SRAVN_KADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_KADRA = _values.at(0).value<QString>();
			QString ETALON_SHPK = _values.at(1).value<QString>();
			QString ETALON_UPK = _values.at(2).value<QString>();
			int N = _values.at(3).value<int>();
			int PK = _values.at(4).value<int>();
			int PK_ET = _values.at(5).value<int>();
			int res = app->POBIT_SRAVN_KADR(IMYA_KADRA, ETALON_SHPK, ETALON_UPK, N, PK, PK_ET);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::RASCHET_MASKA_DEFEKTY_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString REZIM = _values.at(1).value<QString>();
			QString GAS = _values.at(2).value<QString>();
			double N_SIGMA = _values.at(3).value<double>();
			int KONTUR_STOLBEC = _values.at(4).value<int>();
			int KONTUR_STROKA = _values.at(5).value<int>();
			int PERCENTILE = _values.at(6).value<int>();
			int res = app->RASCHET_MASKA_DEFEKTY_BAO(IMYA_DIR, REZIM, GAS, N_SIGMA, KONTUR_STOLBEC, KONTUR_STROKA, PERCENTILE);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::OBRABOTKA_SI_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString GAS = _values.at(1).value<QString>();
			QString REZIM = _values.at(2).value<QString>();
			int AMIN = _values.at(3).value<int>();
			int AMAX = _values.at(4).value<int>();
			int PERCENTILE = _values.at(5).value<int>();
			int res = app->OBRABOTKA_SI_BAO(IMYA_DIR, GAS, REZIM, AMIN, AMAX, PERCENTILE);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SRAVNIT_SI_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR1 = _values.at(0).value<QString>();
			QString IMYA_DIR2 = _values.at(1).value<QString>();
			QString REZHIM = _values.at(2).value<QString>();
			double MO = _values.at(3).value<double>();
			double SKO = _values.at(4).value<double>();
			int NESRAV_MERTV = _values.at(5).value<int>();
			int NESRAV_MO = _values.at(6).value<int>();
			int NESRAV_SKO = _values.at(7).value<int>();
			int res = app->SRAVNIT_SI_BAO(IMYA_DIR1, IMYA_DIR2, REZHIM, MO, SKO, NESRAV_MERTV, NESRAV_MO, NESRAV_SKO);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::VYVESTI_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SOOBSHHENIE = _values.at(0).value<QString>();
			int res = app->VYVESTI_VCH(SOOBSHHENIE);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_INF_KADRA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KADR_NACH = _values.at(0).value<int>();
			int KADR_KON = _values.at(1).value<int>();
			QVariantList TIP_INF1 = _values.at(2).value<QVariantList>();
			QVariantList ETALON1 = _values.at(3).value<QVariantList>();
			int CHBN = _values.at(4).value<int>();
			int res = app->KONTROL_INF_KADRA(KADR_NACH, KADR_KON, TIP_INF1, ETALON1, CHBN);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SRAVN_SI_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString FAJL_ETALON = _values.at(0).value<QString>();
			QString PUT_K_KADRAM = _values.at(1).value<QString>();
			int res = app->SRAVN_SI_BKOI(FAJL_ETALON, PUT_K_KADRAM);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::PREOBRAZ_KIA_BAO_V_KU10(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_VX_FAIL = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			QString IMYA_VYX_DIR = _values.at(2).value<QString>();
			int res = app->PREOBRAZ_KIA_BAO_V_KU10(IMYA_VX_FAIL, REZHIM, IMYA_VYX_DIR);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::POSTR_SPEKTR_SI_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			QString IMYA_FAJLA_GAS = _values.at(2).value<QString>();
			int N_STR = _values.at(3).value<int>();
			int N_OTS = _values.at(4).value<int>();
			int res = app->POSTR_SPEKTR_SI_BAO(IMYA_DIR, REZHIM, IMYA_FAJLA_GAS, N_STR, N_OTS);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SRAVN_SPEKTR_SI_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR1 = _values.at(0).value<QString>();
			QString IMYA_DIR2 = _values.at(1).value<QString>();
			QString REZHIM = _values.at(2).value<QString>();
			double MIN_CHAST = _values.at(3).value<double>();
			double MAX_CHAST = _values.at(4).value<double>();
			double OTL = _values.at(5).value<double>();
			int res = app->SRAVN_SPEKTR_SI_BAO(IMYA_DIR1, IMYA_DIR2, REZHIM, MIN_CHAST, MAX_CHAST, OTL);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::POSTR_SPEKTR_SI_BAO_ETALON(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			QString IMYA_FAJLA_GAS = _values.at(2).value<QString>();
			int N_STR = _values.at(3).value<int>();
			int N_OTS = _values.at(4).value<int>();
			int N_KADR_SERIYA = _values.at(5).value<int>();
			int res = app->POSTR_SPEKTR_SI_BAO_ETALON(IMYA_DIR, REZHIM, IMYA_FAJLA_GAS, N_STR, N_OTS, N_KADR_SERIYA);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SRAVN_SPEKTR_SI_BAO_ETALON(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR_ETALON = _values.at(0).value<QString>();
			QString IMYA_DIR_EKSPERIMENT = _values.at(1).value<QString>();
			QString REZHIM = _values.at(2).value<QString>();
			double MIN_CHAST = _values.at(3).value<double>();
			double MAKS_CHAST = _values.at(4).value<double>();
			double N_SIGMA = _values.at(5).value<double>();
			int res = app->SRAVN_SPEKTR_SI_BAO_ETALON(IMYA_DIR_ETALON, IMYA_DIR_EKSPERIMENT, REZHIM, MIN_CHAST, MAKS_CHAST, N_SIGMA);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SRAVN_SPEKTR_SI_BAO_ETALON2(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR_ETALON = _values.at(0).value<QString>();
			QString IMYA_DIR_EKSPERIMENT = _values.at(1).value<QString>();
			QString REZHIM = _values.at(2).value<QString>();
			double MIN_CHAST = _values.at(3).value<double>();
			double MAKS_CHAST = _values.at(4).value<double>();
			double N_SIGMA = _values.at(5).value<double>();
			int res = app->SRAVN_SPEKTR_SI_BAO_ETALON2(IMYA_DIR_ETALON, IMYA_DIR_EKSPERIMENT, REZHIM, MIN_CHAST, MAKS_CHAST, N_SIGMA);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_MCHI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			QVariantList NOM_PAR1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_MCHI(BV, REZHIM, NOM_PAR1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV_NACH = _values.at(0).value<QString>();
			QString BV_KON = _values.at(1).value<QString>();
			QString IMYA_MASSIVA = _values.at(2).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(3).value<QVariantList>();
			int TIP_OSHIBKI = _values.at(4).value<int>();
			int res = app->KONTROL_MASSIVA_VCH(BV_NACH, BV_KON, IMYA_MASSIVA, NOM1_ZNACH1, TIP_OSHIBKI);
			_values[4] = TIP_OSHIBKI;
			SRPCSignalClass::Instance().toLog(QString("%1 TIP_OSHIBKI = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[4])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::KONTROL_MASSIVA_UFK_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_MASSIVA = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_MASSIVA_UFK_VCH(IMYA_MASSIVA, BV, NOM1_ZNACH1);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::PODKLYUCHIT_MKI(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_MKI();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::OTKLYUCHIT_MKI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_MKI();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::UST_REZH_KADR_MKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int res = app->UST_REZH_KADR_MKI(REZHIM);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SNYAT_REZH_KADR_MKI(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_REZH_KADR_MKI();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::NACHAT_PRIEM_MKPRM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			QString IMYA_PAPKI = _values.at(1).value<QString>();
			int res = app->NACHAT_PRIEM_MKPRM(N, IMYA_PAPKI);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::SOBYTIYA_KB_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QString VID = _values.at(1).value<QString>();
			int res = app->SOBYTIYA_KB_VCH(BV, VID);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::ZAPROS_PRINYATYX_MD_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TBV_NACH = _values.at(0).value<QString>();
			QString TBV_KON = _values.at(1).value<QString>();
			int res = app->ZAPROS_PRINYATYX_MD_CBK(TBV_NACH, TBV_KON);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_KONTROL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString SHAGI = _values.at(1).value<QString>();
			int res = app->CIKLOGRAMMA_VCH_KONTROL(IMYA, SHAGI);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_STOP(QVariantList& _values)
	{
		try
		{
			int res = app->CIKLOGRAMMA_VCH_STOP();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_OPROS(QVariantList& _values)
	{
		try
		{
			int res = app->CIKLOGRAMMA_VCH_OPROS();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_SHAGI_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SHAGI = _values.at(0).value<QString>();
			int res = app->CIKLOGRAMMA_VCH_SHAGI_OPROS(SHAGI);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::CIKLOGRAMMA_VCH_BLOK_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BLOK = _values.at(0).value<QString>();
			int res = app->CIKLOGRAMMA_VCH_BLOK_OPROS(BLOK);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::setDefaultPath(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString path = _values.at(0).value<QString>();
			app->setDefaultPath(path);
			_values[0] = path;
			SRPCSignalClass::Instance().toLog(QString("%1 path = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::stopSendFrameInf(QVariantList& _values)
	{
		try
		{
			app->stopSendFrameInf();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::kpiSended(QVariantList& _values)
	{
		try
		{
			app->kpiSended();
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::infToFile(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString str = _values.at(0).value<QString>();
			bool with_time_mark = _values.at(1).value<bool>();
			app->infToFile(str, with_time_mark);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::imitInfUpdate(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList new_inf = _values.at(0).value<QVariantList>();
			int type = _values.at(1).value<int>();
			app->imitInfUpdate(new_inf, type);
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
	QVariant comappFrame_Socket_RPC_SLOT_Object::get_CHBN(QVariantList& _values)
	{
		try
		{
			int res = app->get_CHBN();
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
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
	QVariant comappFrame_Socket_RPC_SLOT_Object::Modules(QVariantList& _values)
	{
		return app->QueryTestList();
	}
	QVariant comappFrame_Socket_RPC_SLOT_Object::prop_RECEIVE_MKI_FRAMES_COUNT(QVariantList& _values)
	{
		return app->get_receive_frames_count();
	}
	QVariant comappFrame_Socket_RPC_SLOT_Object::CHBN(QVariantList& _values)
	{
		return app->get_CHBN();
	}

