	#include "comapp1_socket_rpc.h"

int comapp1_Socket_RPC_SLOT_Object::obj_num = 0;
int comapp1_Socket_RPC_SIGNAL_Object::obj_num = 0;
int comapp1_Socket_RPC_SIGNAL_Object::call_number = 0;
int comapp1_Socket_RPC_SLOT_Thread::obj_num = 0;

	comapp1_Socket_RPC_SIGNAL_Thread::comapp1_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("comapp1_Socket_RPC_SIGNAL_Thread");
	}

	void comapp1_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new comapp1_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("comapp1 signal thread started");
		exec();
	}

	comapp1_Socket_RPC_SIGNAL_Server::comapp1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void comapp1_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("comapp1 signal client connected");
		std::shared_ptr<comapp1_Socket_RPC_SIGNAL_Object> tmp_obj(new comapp1_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	comapp1_Socket_RPC_SLOT_Server_Thread::comapp1_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	comapp1_Socket_RPC_SLOT_Server::comapp1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void comapp1_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new comapp1_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("comapp1 slot thread started");
		exec();
	}

	void comapp1_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<comapp1_Socket_RPC_SLOT_Object>(new comapp1_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	comapp1_Socket_RPC_SLOT_Thread::comapp1_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("comapp1_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void comapp1_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("comapp1 slot client connected");
		std::shared_ptr<comapp1_Socket_RPC_SLOT_Thread> tmp_obj(new comapp1_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	comapp1_Socket_RPC_SLOT_Object::comapp1_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("comapp1_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &comapp1_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["set_imit_inf_schbk(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::set_imit_inf_schbk;
		operators_map["set_imit_inf_cbk(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::set_imit_inf_cbk;
		operators_map["get_imit_kvit_word(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::get_imit_kvit_word;
		operators_map["SetNPKError(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::SetNPKError;
		operators_map["WaitTPOError(QString)"] = &comapp1_Socket_RPC_SLOT_Object::WaitTPOError;
		operators_map["SetAIError()"] = &comapp1_Socket_RPC_SLOT_Object::SetAIError;
		operators_map["stopWorking()"] = &comapp1_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &comapp1_Socket_RPC_SLOT_Object::is_alive;
		operators_map["keepClientAlive(int&)"] = &comapp1_Socket_RPC_SLOT_Object::keepClientAlive;
		operators_map["time_stamp()"] = &comapp1_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["toProtocol(QString&)"] = &comapp1_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["toLog(QString&)"] = &comapp1_Socket_RPC_SLOT_Object::toLog;
		operators_map["changeStatusFunc(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["TestModules(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::TestModules;
		operators_map["SetDepModules(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SetDepModules;
		operators_map["ReconfigModules(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ReconfigModules;
		operators_map["TestAllModules()"] = &comapp1_Socket_RPC_SLOT_Object::TestAllModules;
		operators_map["BV_OnboardTimeSlot(int, QDateTime)"] = &comapp1_Socket_RPC_SLOT_Object::BV_OnboardTimeSlot;
		operators_map["getXML()"] = &comapp1_Socket_RPC_SLOT_Object::getXML;
		operators_map["VYDAT_KOMANDU_V_MBK07(QString, QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KOMANDU_V_MBK07;
		operators_map["USTANOVIT_RM_MBK07_PI8(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_PI8;
		operators_map["USTANOVIT_RM_MBK07_VTF()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_VTF;
		operators_map["USTANOVIT_RM_MBK07_IM()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_IM;
		operators_map["USTANOVIT_RM_MBK07_VXOD(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_VXOD;
		operators_map["USTANOVIT_RM_MBK07_LIT(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_LIT;
		operators_map["USTANOVIT_RM_MBK07_PI8BRTK(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_PI8BRTK;
		operators_map["USTANOVIT_KPRM_LIT(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_KPRM_LIT;
		operators_map["SBROS_KOD_DEKOD_RM_MBK07()"] = &comapp1_Socket_RPC_SLOT_Object::SBROS_KOD_DEKOD_RM_MBK07;
		operators_map["USTANOVIT_MOSHHNOST_KPRD(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MOSHHNOST_KPRD;
		operators_map["USTANOVIT_USTROJSTVO_KPI(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_USTROJSTVO_KPI;
		operators_map["USTANOVIT_USTROJSTVO_IK(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_USTROJSTVO_IK;
		operators_map["PODKLYUCHIT_KPRD_VXOD(QString)"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_KPRD_VXOD;
		operators_map["IMYA_DISKA_KPRD(QString)"] = &comapp1_Socket_RPC_SLOT_Object::IMYA_DISKA_KPRD;
		operators_map["SFORMIROVAT_LITERY_KPRD(int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::SFORMIROVAT_LITERY_KPRD;
		operators_map["USTANOVIT_KPRD_CHASTOTA(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_KPRD_CHASTOTA;
		operators_map["USTANOVIT_RM_MBK07_PI15()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_PI15;
		operators_map["MKPA_KSH(int)"] = &comapp1_Socket_RPC_SLOT_Object::MKPA_KSH;
		operators_map["MKPA_OU(int)"] = &comapp1_Socket_RPC_SLOT_Object::MKPA_OU;
		operators_map["MKPA_AB(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::MKPA_AB;
		operators_map["MKPA_UDAL_AB(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::MKPA_UDAL_AB;
		operators_map["SAMOKONTROL_MKPA_RK1()"] = &comapp1_Socket_RPC_SLOT_Object::SAMOKONTROL_MKPA_RK1;
		operators_map["SAMOKONTROL_MKPA_RK2()"] = &comapp1_Socket_RPC_SLOT_Object::SAMOKONTROL_MKPA_RK2;
		operators_map["PODKL_ATTEN_VXOD(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::PODKL_ATTEN_VXOD;
		operators_map["UST_ATTEN_OSL(QString, double)"] = &comapp1_Socket_RPC_SLOT_Object::UST_ATTEN_OSL;
		operators_map["UST_PRED_MOSHH(QString, double, double)"] = &comapp1_Socket_RPC_SLOT_Object::UST_PRED_MOSHH;
		operators_map["IZMER_MOSHH_MVI(QString, double&)"] = &comapp1_Socket_RPC_SLOT_Object::IZMER_MOSHH_MVI;
		operators_map["VKLYUCHIT_BECH(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_BECH;
		operators_map["VYDAT_DIR(QVariantList, QVariantList, int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_DIR;
		operators_map["ZADAT_DANNYE(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE;
		operators_map["ZADAT_DANNYE_OS(int, int, QVariantList, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_OS;
		operators_map["USTANOVIT_OBMEN_MKO(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_OBMEN_MKO;
		operators_map["USTANOVIT_LINIYA_MKO(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_LINIYA_MKO;
		operators_map["USTANOVIT_ISKAZHENIYA_MKO(QString, int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO;
		operators_map["SNYAT_ISKAZHENIYA_MKO()"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_ISKAZHENIYA_MKO;
		operators_map["USTANOVIT_VREMYA_OTVETA(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_VREMYA_OTVETA;
		operators_map["ZAPIS_AB_NEP(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP;
		operators_map["ZAPIS_AB_NEP_FAJL(int, int, QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP_FAJL;
		operators_map["CHTENIE_AB_NEP(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_AB_NEP;
		operators_map["VYDAT_OU_NEP(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_OU_NEP;
		operators_map["VYDAT_NEP_SP(QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_NEP_SP;
		operators_map["VYDAT_NEP_KOM(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_NEP_KOM;
		operators_map["ZAPIS_AB_TPO(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAPIS_AB_TPO;
		operators_map["CHTENIE_AB_TPO(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_AB_TPO;
		operators_map["VYDAT_OU_TPO(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_OU_TPO;
		operators_map["VYDAT_TPO_SP(QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_TPO_SP;
		operators_map["VYDAT_TPO_KOM(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_TPO_KOM;
		operators_map["NOMER_KU(QVariantList, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::NOMER_KU;
		operators_map["IMYA_KU(QVariantList, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::IMYA_KU;
		operators_map["ZADAT_NAPRYAZHENIE(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_NAPRYAZHENIE;
		operators_map["PEREZAGRUZIT_MONITOR()"] = &comapp1_Socket_RPC_SLOT_Object::PEREZAGRUZIT_MONITOR;
		operators_map["PODKL_KPA_ASN()"] = &comapp1_Socket_RPC_SLOT_Object::PODKL_KPA_ASN;
		operators_map["VYPOLNIT_KPA_ASN(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYPOLNIT_KPA_ASN;
		operators_map["OTKLYUCHIT_KPA_ASN(QString)"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_KPA_ASN;
		operators_map["VKLYUCHIT_MBK02(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK02;
		operators_map["VYKLYUCHIT_MBK02()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK02;
		operators_map["VKLYUCHIT_14R732(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_14R732;
		operators_map["VYKLYUCHIT_FM_14R732()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_FM_14R732;
		operators_map["USTANOVIT_MBK02_LITERA(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK02_LITERA;
		operators_map["VKLYUCHIT_ASN(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_ASN;
		operators_map["VYKLYUCHIT_ASN()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_ASN;
		operators_map["VKLYUCHIT_MBK04(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK04;
		operators_map["VYKLYUCHIT_MBK04()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK04;
		operators_map["VKLYUCHIT_LKA05(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_LKA05;
		operators_map["VYKLYUCHIT_FM_LKA05()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_FM_LKA05;
		operators_map["VKLYUCHIT_14R733(int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_14R733;
		operators_map["VYKLYUCHIT_14R733(int)"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_14R733;
		operators_map["VKLYUCHIT_MBK07(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK07;
		operators_map["VYKLYUCHIT_MBK07()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK07;
		operators_map["VKLYUCHIT_BUP_AFS(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_BUP_AFS;
		operators_map["VYKLYUCHIT_BUP_AFS()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_BUP_AFS;
		operators_map["USTANOVIT_MBK07_LIT(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_LIT;
		operators_map["USTANOVIT_MBK04_PI15()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK04_PI15;
		operators_map["USTANOVIT_MBK04_PI8()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK04_PI8;
		operators_map["USTANOVIT_MBK04_VTF()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK04_VTF;
		operators_map["USTANOVIT_14R733_PI15(int, int, int, int, int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_14R733_PI15;
		operators_map["USTANOVIT_14R733_PI8(int, int, int, int, int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_14R733_PI8;
		operators_map["USTANOVIT_14R733_VTF(int, int, int, int, int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_14R733_VTF;
		operators_map["USTANOVIT_MBK07_PI15()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_PI15;
		operators_map["USTANOVIT_MBK07_PI8(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_PI8;
		operators_map["USTANOVIT_MBK07_VTF()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_VTF;
		operators_map["USTANOVIT_MBK07_IM()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_IM;
		operators_map["USTANOVIT_MBK07_VYXOD(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_VYXOD;
		operators_map["NOMER_OK(QVariantList, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::NOMER_OK;
		operators_map["IMYA_OK(QVariantList, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::IMYA_OK;
		operators_map["KONTROL_OK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OK;
		operators_map["USTANOVIT_OK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_OK;
		operators_map["KONTROL_OK_MKO(QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OK_MKO;
		operators_map["CHTENIE_OK_MKO(QString, QVariantList&, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_OK_MKO;
		operators_map["USTANOVIT_NPK_OK_MON(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_OK_MON;
		operators_map["SNYAT_NPK_OK_MON(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_OK_MON;
		operators_map["USTANOVIT_NPK_KOMAND(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_KOMAND;
		operators_map["SNYAT_NPK_KOMAND(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_KOMAND;
		operators_map["CIKLOGRAMMA_SBROS_BV()"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_SBROS_BV;
		operators_map["OZHIDANIE_BV(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::OZHIDANIE_BV;
		operators_map["CIKLOGRAMMA_KONTROL(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_KONTROL;
		operators_map["CIKLOGRAMMA_STOP()"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_STOP;
		operators_map["CIKLOGRAMMA_OPROS()"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_OPROS;
		operators_map["CIKLOGRAMMA_SOOBSHHENIYA()"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_SOOBSHHENIYA;
		operators_map["CIKLOGRAMMA_SHAGI_OPROS(QString)"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_SHAGI_OPROS;
		operators_map["CIKLOGRAMMA_BLOK_OPROS(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_BLOK_OPROS;
		operators_map["KONTROL_OKK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OKK;
		operators_map["KONTROL_OK_CO(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OK_CO;
		operators_map["CHTENIE_OK(QVariantList&, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_OK;
		operators_map["KONTROL_OKK_CO(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OKK_CO;
		operators_map["CHTENIE_OKK(QVariantList&, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_OKK;
		operators_map["CHTENIE_OK_CO(QVariantList&, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_OK_CO;
		operators_map["CHTENIE_OKK_CO(QVariantList&, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_OKK_CO;
		operators_map["CHTENIE_ARU_MBK02(int, QString, int&)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_ARU_MBK02;
		operators_map["CHTENIE_OKA_MBK07(QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_OKA_MBK07;
		operators_map["KONTROL_OKA_MBK07(QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OKA_MBK07;
		operators_map["KONTROL_OKA_BECH_E()"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OKA_BECH_E;
		operators_map["KONTROL_KIAK(QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_KIAK;
		operators_map["KONTROL_KIAK_NEP(QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_KIAK_NEP;
		operators_map["KONTROL_ZAPROS(int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_ZAPROS;
		operators_map["KONTROL_ZAPROS0(int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_ZAPROS0;
		operators_map["KONTROL_ZAPROS5(int, int, QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_ZAPROS5;
		operators_map["KONTROL_SM(QString, QString, double, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_SM;
		operators_map["KONTROL_FSHV(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_FSHV;
		operators_map["KONTROL_FINIK(int, QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_FINIK;
		operators_map["KONTROL_OS(int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_OS;
		operators_map["KONTROL_SD(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_SD;
		operators_map["KONTROL_NET_OS()"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_NET_OS;
		operators_map["RAZRESHIT_PRERYV(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::RAZRESHIT_PRERYV;
		operators_map["VYDAT_PRERYV(int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_PRERYV;
		operators_map["PODKLYUCHIT_VYX_BRTK(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_VYX_BRTK;
		operators_map["KONTROL_VYX_BRTK(QVariantList&, QVariantList, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_VYX_BRTK;
		operators_map["KONTR_SINXR_BKOI(int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTR_SINXR_BKOI;
		operators_map["KONTROL_TM_CBK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_CBK;
		operators_map["KONTROL_TM_14R732(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_14R732;
		operators_map["KONTROL_TM_14R733(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_14R733;
		operators_map["KONTROL_TM_ONA(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_ONA;
		operators_map["KONTROL_GSCH_14R733(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_GSCH_14R733;
		operators_map["KONTROL_NALICHIYA_GSCH(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_NALICHIYA_GSCH;
		operators_map["REZHIM_ZAPROS6(int)"] = &comapp1_Socket_RPC_SLOT_Object::REZHIM_ZAPROS6;
		operators_map["KONTROL_TERMODATCHIKOV(int, int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TERMODATCHIKOV;
		operators_map["KONTROL_TD_BSDK(double, double, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TD_BSDK;
		operators_map["KONTROL_TD_UKP(double, double, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TD_UKP;
		operators_map["KONTROL_NAGREVATELEJ(int, int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_NAGREVATELEJ;
		operators_map["KONTROL_TD_BAO(int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_TD_BAO;
		operators_map["ZADAT_TIP_BAO(QString)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_TIP_BAO;
		operators_map["KONTROL_ANALOGOVYX_TD(int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_ANALOGOVYX_TD;
		operators_map["VKLYUCHIT_REG_SP13(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_REG_SP13;
		operators_map["OTKLYUCHIT_REG_SP13()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_REG_SP13;
		operators_map["USTANOVIT_REZHIM_KPI(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_REZHIM_KPI;
		operators_map["USTANOVIT_SKOROST_KPI(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SKOROST_KPI;
		operators_map["USTANOVIT_DLINA_KPI(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_DLINA_KPI;
		operators_map["USTANOVIT_ISKAZHENIE_KPI(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIE_KPI;
		operators_map["USTANOVIT_NORMA_KPI()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NORMA_KPI;
		operators_map["USTANOVIT_NKL_SINXR(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NKL_SINXR;
		operators_map["USTANOVIT_NKP_SINXR(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NKP_SINXR;
		operators_map["USTANOVIT_NVS_SINXR(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NVS_SINXR;
		operators_map["USTANOVIT_SCHZK_SINXR(int, int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SCHZK_SINXR;
		operators_map["USTANOVIT_NK_KPI(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NK_KPI;
		operators_map["AVTO_SINXR(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::AVTO_SINXR;
		operators_map["USTANOVIT_PK1()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_PK1;
		operators_map["USTANOVIT_PK2(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_PK2;
		operators_map["PEREDAT_PK1()"] = &comapp1_Socket_RPC_SLOT_Object::PEREDAT_PK1;
		operators_map["PEREDAT_PK2()"] = &comapp1_Socket_RPC_SLOT_Object::PEREDAT_PK2;
		operators_map["KONTROL_KPI1(QString, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_KPI1;
		operators_map["KONTROL_KPI2(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_KPI2;
		operators_map["KONTROL_NET_SCHZK(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_NET_SCHZK;
		operators_map["KONTROL_NET_KPI(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_NET_KPI;
		operators_map["KONTROL_KPI2_DINAMIKA(QString, QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_KPI2_DINAMIKA;
		operators_map["KONTROL_RKN(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_RKN;
		operators_map["VYDAT_VX1_RKN(QString, int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_VX1_RKN;
		operators_map["VYDAT_KPRD(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KPRD;
		operators_map["VYDAT_KPI_NEPRER(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI_NEPRER;
		operators_map["VYDAT_KPI(int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI;
		operators_map["VYDAT_KPI_TEXN(int, int, QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI_TEXN;
		operators_map["KONFIG_PAUZA_KPRD(int)"] = &comapp1_Socket_RPC_SLOT_Object::KONFIG_PAUZA_KPRD;
		operators_map["CHTENIE_PARAMETROV_KPI(QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_KPI;
		operators_map["CHTENIE_PARAMETROV_SINXR(QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_SINXR;
		operators_map["CHTENIE_NK(int&)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_NK;
		operators_map["KONTROL_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::KONTROL_CBK;
		operators_map["CHT_CBK(QString, int, int, int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_CBK;
		operators_map["VVOD_CBK(QString, QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VVOD_CBK;
		operators_map["VVOD_CBK_MKO_VM(QString, QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VVOD_CBK_MKO_VM;
		operators_map["VVOD_CBK_MKO_VM_MMO(QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VVOD_CBK_MKO_VM_MMO;
		operators_map["SRAVNIT_CBK(QString, QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SRAVNIT_CBK;
		operators_map["STERET_CBK(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::STERET_CBK;
		operators_map["VKLYUCHIT_VM_CBK(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_VM_CBK;
		operators_map["VYKLYUCHIT_VM_CBK(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_VM_CBK;
		operators_map["ZAMENA_VM_MKO(QString)"] = &comapp1_Socket_RPC_SLOT_Object::ZAMENA_VM_MKO;
		operators_map["ZHDAT_SOOBSHHENIE_CBK(int, QString, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZHDAT_SOOBSHHENIE_CBK;
		operators_map["POLUCHIT_KONFIG_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::POLUCHIT_KONFIG_CBK;
		operators_map["REKONFIG_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::REKONFIG_CBK;
		operators_map["IZMENIT_ZAGRUZCHIK_CBK(QString)"] = &comapp1_Socket_RPC_SLOT_Object::IZMENIT_ZAGRUZCHIK_CBK;
		operators_map["SCHITAT_ZAGRUZCHIK_CBK(QString&)"] = &comapp1_Socket_RPC_SLOT_Object::SCHITAT_ZAGRUZCHIK_CBK;
		operators_map["PUSK_NARABOTKI(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::PUSK_NARABOTKI;
		operators_map["PUSK(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::PUSK;
		operators_map["PUSK_TAJMER(QString, int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::PUSK_TAJMER;
		operators_map["OSTANOV(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::OSTANOV;
		operators_map["OSTANOV_NARABOTKI(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::OSTANOV_NARABOTKI;
		operators_map["OZHIDANIE(double, QString)"] = &comapp1_Socket_RPC_SLOT_Object::OZHIDANIE;
		operators_map["OBNULENIE_SCHETCHIKA(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::OBNULENIE_SCHETCHIKA;
		operators_map["CHTENIE_SCHETCHIKA(QString, int&)"] = &comapp1_Socket_RPC_SLOT_Object::CHTENIE_SCHETCHIKA;
		operators_map["USTANOVIT_NPK_MKO(int&, int, int, int, int, QString, QString, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_MKO;
		operators_map["USTANOVIT_NPK_MKO_OS(int&, int, int, int, int, QString, QString, int, QVariantList, int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_MKO_OS;
		operators_map["SNYAT_NPK_MKO(int)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_MKO;
		operators_map["DA_NPK_MKO(int)"] = &comapp1_Socket_RPC_SLOT_Object::DA_NPK_MKO;
		operators_map["NET_NPK_MKO(int)"] = &comapp1_Socket_RPC_SLOT_Object::NET_NPK_MKO;
		operators_map["POLUCHIT_SD_NPK_MKO(int, QVariant&)"] = &comapp1_Socket_RPC_SLOT_Object::POLUCHIT_SD_NPK_MKO;
		operators_map["POLUCHIT_VSE_SD_NPK_MKO(int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::POLUCHIT_VSE_SD_NPK_MKO;
		operators_map["VKLYUCHIT_NI()"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_NI;
		operators_map["VYKLYUCHIT_NI()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI;
		operators_map["VKLYUCHIT_NI_BKOI(double, int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_NI_BKOI;
		operators_map["VYKLYUCHIT_NI_BKOI()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI_BKOI;
		operators_map["PODKLYUCHIT_NI(QString)"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_NI;
		operators_map["OTKLYUCHIT_NI()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_NI;
		operators_map["VKLYUCHIT_S_14R732(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_S_14R732;
		operators_map["VKLYUCHIT_S_LKA_14R733(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_S_LKA_14R733;
		operators_map["OTKLYUCHIT_S_14R732()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_S_14R732;
		operators_map["OTKLYUCHIT_S_LKA_14R733()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_S_LKA_14R733;
		operators_map["VKLYUCHIT_RBSH_14R733()"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_RBSH_14R733;
		operators_map["OTKLYUCHIT_RBSH_14R733()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_RBSH_14R733;
		operators_map["VKLYUCHIT_S_CBK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_S_CBK;
		operators_map["OTKLYUCHIT_S_CBK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_S_CBK;
		operators_map["ZAZHAT_CBK(int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAZHAT_CBK;
		operators_map["ZAZHAT_CBK_VM(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAZHAT_CBK_VM;
		operators_map["VYDAT_KU_S_MCA(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KU_S_MCA;
		operators_map["VYDAT_KU_S(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KU_S;
		operators_map["USTANOVIT_IMIT_SP(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_IMIT_SP;
		operators_map["PARAMETRY_IMIT_SP(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::PARAMETRY_IMIT_SP;
		operators_map["VKLYUCHIT_IMIT_SP(int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_SP;
		operators_map["OTKLYUCHIT_IMIT_SP()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_SP;
		operators_map["USTANOVIT_SCHBK(int)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SCHBK;
		operators_map["USTANOVIT_SCHBI(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SCHBI;
		operators_map["VKLYUCHIT_IMIT_SCHBK()"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_SCHBK;
		operators_map["OTKLYUCHIT_IMIT_SCHBK()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_SCHBK;
		operators_map["USTANOVIT_IMIT_KVIT(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_IMIT_KVIT;
		operators_map["VKLYUCHIT_IMIT_KVIT()"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_KVIT;
		operators_map["OTKLYUCHIT_IMIT_KVIT()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_KVIT;
		operators_map["USTANOVIT_IMIT_INF_CBK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_IMIT_INF_CBK;
		operators_map["VKLYUCHIT_IMIT_INF_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_INF_CBK;
		operators_map["OTKLYUCHIT_IMIT_INF_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_INF_CBK;
		operators_map["VKLYUCHIT_IMIT_KADR_TAKTY(double, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_KADR_TAKTY;
		operators_map["PEREDAT_MASSIVY_BKOI(QString)"] = &comapp1_Socket_RPC_SLOT_Object::PEREDAT_MASSIVY_BKOI;
		operators_map["OCHISTIT_MASSIVY_BKOI()"] = &comapp1_Socket_RPC_SLOT_Object::OCHISTIT_MASSIVY_BKOI;
		operators_map["SOSTOYANIE_IMIT_BKOI(QVariant&)"] = &comapp1_Socket_RPC_SLOT_Object::SOSTOYANIE_IMIT_BKOI;
		operators_map["VKLYUCHIT_IMIT_BKOI()"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_BKOI;
		operators_map["VYKLYUCHIT_IMIT_BKOI()"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_IMIT_BKOI;
		operators_map["VKLYUCHIT_CIKLICHESKIJ_OPROS(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_CIKLICHESKIJ_OPROS;
		operators_map["VYKLYUCHIT_CIKLICHESKIJ_OPROS(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_CIKLICHESKIJ_OPROS;
		operators_map["USTANOVIT_NPK_PR(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_PR;
		operators_map["SNYAT_NPK_PR(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_PR;
		operators_map["USTANOVIT_NPK_ZAMYK()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_ZAMYK;
		operators_map["SNYAT_NPK_ZAMYK()"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_ZAMYK;
		operators_map["USTANOVIT_NPK_MKO1(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_MKO1;
		operators_map["SNYAT_NPK_MKO1(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_MKO1;
		operators_map["USTANOVIT_NPK_OK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_OK;
		operators_map["SNYAT_NPK_OK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_OK;
		operators_map["USTANOVIT_NPK_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_CBK;
		operators_map["SNYAT_NPK_CBK()"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_CBK;
		operators_map["PODKLYUCHIT_IMIT_TPO()"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IMIT_TPO;
		operators_map["OTKLYUCHIT_IMIT_TPO()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_TPO;
		operators_map["ZAPUSTIT_IMIT_TPO()"] = &comapp1_Socket_RPC_SLOT_Object::ZAPUSTIT_IMIT_TPO;
		operators_map["ZADAT_DANNYE_IMIT_TPO(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_TPO;
		operators_map["ZADAT_PAUZA_IMIT_TPO(int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_PAUZA_IMIT_TPO;
		operators_map["ZADAT_PRERYV_IMIT_TPO()"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_PRERYV_IMIT_TPO;
		operators_map["OCHISTIT_IMIT_TPO()"] = &comapp1_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_TPO;
		operators_map["PODKLYUCHIT_IMIT_SPO_BU()"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IMIT_SPO_BU;
		operators_map["OTKLYUCHIT_IMIT_SPO_BU()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_SPO_BU;
		operators_map["ZAPUSTIT_IMIT_SPO_BU()"] = &comapp1_Socket_RPC_SLOT_Object::ZAPUSTIT_IMIT_SPO_BU;
		operators_map["ZADAT_CHTENIE_IMIT_SPO_BU(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_CHTENIE_IMIT_SPO_BU;
		operators_map["ZADAT_DANNYE_IMIT_SPO_BU(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_SPO_BU;
		operators_map["ZADAT_PAUZA_IMIT_SPO_BU(int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_PAUZA_IMIT_SPO_BU;
		operators_map["ZADAT_PRERYV_IMIT_SPO_BU()"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_PRERYV_IMIT_SPO_BU;
		operators_map["OCHISTIT_IMIT_SPO_BU()"] = &comapp1_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_SPO_BU;
		operators_map["PODKLYUCHIT_IMIT_AB(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IMIT_AB;
		operators_map["OTKLYUCHIT_IMIT_AB(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_AB;
		operators_map["ZAPUSTIT_IMIT_AB(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAPUSTIT_IMIT_AB;
		operators_map["ZADAT_DANNYE_IMIT_AB(int, int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB;
		operators_map["ZADAT_DANNYE_IMIT_AB_BV(int, int, int, QVariantList, QString)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB_BV;
		operators_map["ZADAT_PAUZA_IMIT_AB(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_PAUZA_IMIT_AB;
		operators_map["OCHISTIT_IMIT_AB(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_AB;
		operators_map["OBNARUZHIT_AB(int, int, int&)"] = &comapp1_Socket_RPC_SLOT_Object::OBNARUZHIT_AB;
		operators_map["IMITACIYA_UKP(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::IMITACIYA_UKP;
		operators_map["ZADAT_DANNYE_IMIT_UKP(QString, QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_UKP;
		operators_map["ZADAT_DANNYE_IMIT_UKP_FAJL(QString)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_UKP_FAJL;
		operators_map["OPROS_IMIT_UKP(int&)"] = &comapp1_Socket_RPC_SLOT_Object::OPROS_IMIT_UKP;
		operators_map["IGNOR_VREMYA_UKP()"] = &comapp1_Socket_RPC_SLOT_Object::IGNOR_VREMYA_UKP;
		operators_map["ZADAT_DANNYE_IMIT_AB_OS(int, int, int, QVariantList, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB_OS;
		operators_map["ZADAT_DANNYE_IMIT_AB_OS_BV(int, int, int, QVariantList, int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB_OS_BV;
		operators_map["STARAYA_IMITACIYA_UKP(int)"] = &comapp1_Socket_RPC_SLOT_Object::STARAYA_IMITACIYA_UKP;
		operators_map["VYDAT_SK(QVariantList, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_SK;
		operators_map["VYDAT_KU(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KU;
		operators_map["VYDAT_KU_VCH(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KU_VCH;
		operators_map["VYDAT_MASSIV_KU_VCH(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_MASSIV_KU_VCH;
		operators_map["REZHIM_KOMAND_VCH(QString)"] = &comapp1_Socket_RPC_SLOT_Object::REZHIM_KOMAND_VCH;
		operators_map["USTANOVIT_FORMAT_KOMAND(QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_FORMAT_KOMAND;
		operators_map["UST_BV(QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_BV;
		operators_map["UST_BV_VCH(QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_BV_VCH;
		operators_map["STOP_BV()"] = &comapp1_Socket_RPC_SLOT_Object::STOP_BV;
		operators_map["PUSK_BV()"] = &comapp1_Socket_RPC_SLOT_Object::PUSK_BV;
		operators_map["ZAP_M(QString, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_M;
		operators_map["UE_M(QString, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::UE_M;
		operators_map["UN_M(QString, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::UN_M;
		operators_map["CHT_PZU(int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_PZU;
		operators_map["CHT_OZU(int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_OZU;
		operators_map["CHT_M(QString, int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_M;
		operators_map["KU_F4(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::KU_F4;
		operators_map["VS_MCA()"] = &comapp1_Socket_RPC_SLOT_Object::VS_MCA;
		operators_map["REAL_MIP(int)"] = &comapp1_Socket_RPC_SLOT_Object::REAL_MIP;
		operators_map["ZAP_CHKU(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHKU;
		operators_map["UE_CHKU(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::UE_CHKU;
		operators_map["UN_CHKU(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::UN_CHKU;
		operators_map["ZAP_ABN(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_ABN;
		operators_map["ZAP_CHIS(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHIS;
		operators_map["ZAP_CHKO(int, double)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHKO;
		operators_map["ZAP_CHKD(int, double)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHKD;
		operators_map["MIP(QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::MIP;
		operators_map["ZAP_CHMP(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHMP;
		operators_map["UST_0_BV(QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_0_BV;
		operators_map["UST_UTC(QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_UTC;
		operators_map["ISX_VV_VS()"] = &comapp1_Socket_RPC_SLOT_Object::ISX_VV_VS;
		operators_map["CHT_AB(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_AB;
		operators_map["ZAP_AB(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_AB;
		operators_map["MCHT_AB(int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::MCHT_AB;
		operators_map["MZAP_AB(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::MZAP_AB;
		operators_map["ZAP_CHMBO(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBO;
		operators_map["ZAP_CHMBR(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBR;
		operators_map["VK_ZAP(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VK_ZAP;
		operators_map["VKO_ZAP(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKO_ZAP;
		operators_map["VK_STIR(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR;
		operators_map["VK_STIR_ADR(int)"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_ADR;
		operators_map["VK_STIR_KMD(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_KMD;
		operators_map["VK_STIR_VSE()"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_VSE;
		operators_map["_CHT_PZU(int, QVariantList&, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_CHT_PZU;
		operators_map["_CHT_OZU(int, QVariantList&, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_CHT_OZU;
		operators_map["_CHT_M(QString, int, QVariantList&, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_CHT_M;
		operators_map["_KU_F4(int, QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_KU_F4;
		operators_map["_VS_MCA(bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VS_MCA;
		operators_map["_REAL_MIP(int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_REAL_MIP;
		operators_map["_ZAP_CHKU(int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHKU;
		operators_map["_UE_CHKU(int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_UE_CHKU;
		operators_map["_UN_CHKU(int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_UN_CHKU;
		operators_map["_ZAP_ABN(int, int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_ABN;
		operators_map["_ZAP_CHIS(int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHIS;
		operators_map["_ZAP_CHKO(int, double, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHKO;
		operators_map["_ZAP_CHKD(int, double, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHKD;
		operators_map["_MIP(QString, QVariantList, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_MIP;
		operators_map["_ZAP_CHMP(int, QVariantList, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHMP;
		operators_map["_UST_0_BV(QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_UST_0_BV;
		operators_map["_UST_UTC(QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_UST_UTC;
		operators_map["_CHT_AB(int, int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_CHT_AB;
		operators_map["_ZAP_AB(int, int, QVariantList, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_AB;
		operators_map["_ZAP_CHMBO(int, QVariantList, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHMBO;
		operators_map["_ZAP_CHMBR(int, QVariantList, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAP_CHMBR;
		operators_map["_RAZRESH_MIP(int, int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_RAZRESH_MIP;
		operators_map["_ZAPRET_MIP(int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_ZAPRET_MIP;
		operators_map["_OTKL_VM_CBK(QVariantList, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_OTKL_VM_CBK;
		operators_map["_VK_ZAP(QString, QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VK_ZAP;
		operators_map["_VKO_ZAP(QString, QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VKO_ZAP;
		operators_map["_VK_STIR(QString, QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VK_STIR;
		operators_map["_VK_STIR_ADR(int, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VK_STIR_ADR;
		operators_map["_VK_STIR_KMD(QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VK_STIR_KMD;
		operators_map["_VK_STIR_VSE(bool)"] = &comapp1_Socket_RPC_SLOT_Object::_VK_STIR_VSE;
		operators_map["_UST_BV(QString, bool)"] = &comapp1_Socket_RPC_SLOT_Object::_UST_BV;
		operators_map["CHT_PZU_VCH(int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_PZU_VCH;
		operators_map["CHT_OZU_VCH(int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_OZU_VCH;
		operators_map["CHT_M_VCH(QString, int, QVariantList&)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_M_VCH;
		operators_map["KU_F4_VCH(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::KU_F4_VCH;
		operators_map["VS_MCA_VCH()"] = &comapp1_Socket_RPC_SLOT_Object::VS_MCA_VCH;
		operators_map["REAL_MIP_VCH(int)"] = &comapp1_Socket_RPC_SLOT_Object::REAL_MIP_VCH;
		operators_map["ZAP_CHKU_VCH(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHKU_VCH;
		operators_map["UE_CHKU_VCH(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::UE_CHKU_VCH;
		operators_map["UN_CHKU_VCH(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::UN_CHKU_VCH;
		operators_map["ZAP_ABN_VCH(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_ABN_VCH;
		operators_map["ZAP_CHIS_VCH(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHIS_VCH;
		operators_map["ZAP_CHKO_VCH(int, double)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHKO_VCH;
		operators_map["ZAP_CHKD_VCH(int, double)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHKD_VCH;
		operators_map["MIP_VCH(QString, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::MIP_VCH;
		operators_map["ZAP_CHMP_VCH(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHMP_VCH;
		operators_map["UST_0_BV_VCH(QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_0_BV_VCH;
		operators_map["UST_UTC_VCH(QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_UTC_VCH;
		operators_map["CHT_AB_VCH(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::CHT_AB_VCH;
		operators_map["ZAP_AB_VCH(int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_AB_VCH;
		operators_map["ZAP_CHMBO_VCH(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBO_VCH;
		operators_map["ZAP_CHMBR_VCH(int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBR_VCH;
		operators_map["RAZRESH_MIP(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::RAZRESH_MIP;
		operators_map["RAZRESH_MIP_VCH(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::RAZRESH_MIP_VCH;
		operators_map["ZAPRET_MIP(int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAPRET_MIP;
		operators_map["ZAPRET_MIP_VCH(int)"] = &comapp1_Socket_RPC_SLOT_Object::ZAPRET_MIP_VCH;
		operators_map["OTKL_VM_CBK(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::OTKL_VM_CBK;
		operators_map["OTKL_VM_CBK_VCH(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::OTKL_VM_CBK_VCH;
		operators_map["VK_ZAP_VCH(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VK_ZAP_VCH;
		operators_map["VKO_ZAP_VCH(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VKO_ZAP_VCH;
		operators_map["VK_STIR_VCH(QString, QString)"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_VCH;
		operators_map["VK_STIR_ADR_VCH(int)"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_ADR_VCH;
		operators_map["VK_STIR_KMD_VCH(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_KMD_VCH;
		operators_map["VK_STIR_VSE_VCH()"] = &comapp1_Socket_RPC_SLOT_Object::VK_STIR_VSE_VCH;
		operators_map["PERIOD_TOKA_UTECHKI(int)"] = &comapp1_Socket_RPC_SLOT_Object::PERIOD_TOKA_UTECHKI;
		operators_map["VKL_KONTROL_TOKA_UTECHKI()"] = &comapp1_Socket_RPC_SLOT_Object::VKL_KONTROL_TOKA_UTECHKI;
		operators_map["OTKL_KONTROL_TOKA_UTECHKI()"] = &comapp1_Socket_RPC_SLOT_Object::OTKL_KONTROL_TOKA_UTECHKI;
		operators_map["PODKL_K_CVK()"] = &comapp1_Socket_RPC_SLOT_Object::PODKL_K_CVK;
		operators_map["OTKL_CVK()"] = &comapp1_Socket_RPC_SLOT_Object::OTKL_CVK;
		operators_map["SNYAT_NPK_MOSHH()"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_MOSHH;
		operators_map["USTANOVIT_NPK_IZOLYACII(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_IZOLYACII;
		operators_map["SNYAT_NPK_IZOLYACII()"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_IZOLYACII;
		operators_map["PODKLYUCHIT_MPSH(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_MPSH;
		operators_map["OTKLYUCHIT_MPSH()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_MPSH;
		operators_map["PODKLYUCHIT_MPR(int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_MPR;
		operators_map["OTKLYUCHIT_MPR()"] = &comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_MPR;
		operators_map["VOJTI_SINXR(int, int, int, int, int, int, int, int)"] = &comapp1_Socket_RPC_SLOT_Object::VOJTI_SINXR;
		operators_map["VYDAT_KPI_MCA(int, int, int, int, int, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI_MCA;
		operators_map["REZHIM_PRIEMA_MCA(QString)"] = &comapp1_Socket_RPC_SLOT_Object::REZHIM_PRIEMA_MCA;
		operators_map["ZAVERSHENIE_SEANSA_MPSH()"] = &comapp1_Socket_RPC_SLOT_Object::ZAVERSHENIE_SEANSA_MPSH;
		operators_map["ZADANIE_RAB_KA(int, int)"] = &comapp1_Socket_RPC_SLOT_Object::ZADANIE_RAB_KA;
		operators_map["VYBOR_UST_UPR_MPSH_MPR(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYBOR_UST_UPR_MPSH_MPR;
		operators_map["VYBOR_UST_UPR_IBEP(QString)"] = &comapp1_Socket_RPC_SLOT_Object::VYBOR_UST_UPR_IBEP;
		operators_map["UST_SIGNAL_MPSH_MPR(QString, int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::UST_SIGNAL_MPSH_MPR;
		operators_map["SNYAT_SIGNAL_MPSH_MPR(QString, int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::SNYAT_SIGNAL_MPSH_MPR;
		operators_map["SCHIT_SOST_LINIJ_MPSH_MPR(QString, int)"] = &comapp1_Socket_RPC_SLOT_Object::SCHIT_SOST_LINIJ_MPSH_MPR;
		operators_map["VYDAT_KMD_MPSH_MPR(int, int, QString, int, QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::VYDAT_KMD_MPSH_MPR;
		operators_map["slotWaitMsg(int, int, QVariantList, int)"] = &comapp1_Socket_RPC_SLOT_Object::slotWaitMsg;
		operators_map["slotIBEPIncl()"] = &comapp1_Socket_RPC_SLOT_Object::slotIBEPIncl;
		operators_map["ExecuteASNCmd(int, QString)"] = &comapp1_Socket_RPC_SLOT_Object::ExecuteASNCmd;
		operators_map["Interupt()"] = &comapp1_Socket_RPC_SLOT_Object::Interupt;
		operators_map["getStatus()"] = &comapp1_Socket_RPC_SLOT_Object::getStatus;
		operators_map["connect_to_monitor()"] = &comapp1_Socket_RPC_SLOT_Object::connect_to_monitor;
		operators_map["connect_mbk07()"] = &comapp1_Socket_RPC_SLOT_Object::connect_mbk07;
		operators_map["connect_ukp()"] = &comapp1_Socket_RPC_SLOT_Object::connect_ukp;
		operators_map["disconnect_ukp()"] = &comapp1_Socket_RPC_SLOT_Object::disconnect_ukp;
		operators_map["dataFromFrameSlot(QVariantList)"] = &comapp1_Socket_RPC_SLOT_Object::dataFromFrameSlot;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["Modules()"] = &comapp1_Socket_RPC_SLOT_Object::Modules;
		operators_map["NORMA_NPK()"] = &comapp1_Socket_RPC_SLOT_Object::NORMA_NPK;
		operators_map["MKO_buf()"] = &comapp1_Socket_RPC_SLOT_Object::MKO_buf;
		operators_map["prop_OS()"] = &comapp1_Socket_RPC_SLOT_Object::prop_OS;
		operators_map["prop_EXCHANGE_FLAG()"] = &comapp1_Socket_RPC_SLOT_Object::prop_EXCHANGE_FLAG;
		operators_map["prop_TBV()"] = &comapp1_Socket_RPC_SLOT_Object::prop_TBV;
		operators_map["prop_UTC()"] = &comapp1_Socket_RPC_SLOT_Object::prop_UTC;
		operators_map["Ab_Imitators()"] = &comapp1_Socket_RPC_SLOT_Object::Ab_Imitators;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	comapp1_Socket_RPC_SIGNAL_Object::comapp1_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("comapp1_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void comapp1_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void comapp1_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void comapp1_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void comapp1_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(imitInfUpdated(QVariantList, int)), this, SLOT(imitInfUpdated(QVariantList, int)));
		disconnect(app, SIGNAL(stopSendFrameInf()), this, SLOT(stopSendFrameInf()));
		disconnect(app, SIGNAL(changeIbepStatus(QString)), this, SLOT(changeIbepStatus(QString)));
		disconnect(app, SIGNAL(kpiSend()), this, SLOT(kpiSend()));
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
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
		disconnect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)));
		disconnect(app, SIGNAL(AbImitatorsListUpdate(QVariantList)), this, SLOT(AbImitatorsListUpdate(QVariantList)));
		disconnect(app, SIGNAL(hasNewTdData(QVariantList)), this, SLOT(hasNewTdData(QVariantList)));
	}
	void comapp1_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(imitInfUpdated(QVariantList, int)), this, SLOT(imitInfUpdated(QVariantList, int)), Qt::DirectConnection);
		data_map.insert("imitInfUpdated(QVariantList, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(stopSendFrameInf()), this, SLOT(stopSendFrameInf()), Qt::DirectConnection);
		data_map.insert("stopSendFrameInf()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeIbepStatus(QString)), this, SLOT(changeIbepStatus(QString)), Qt::DirectConnection);
		data_map.insert("changeIbepStatus(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(kpiSend()), this, SLOT(kpiSend()), Qt::DirectConnection);
		data_map.insert("kpiSend()", std::shared_ptr<SignalData>(new SignalData()));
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
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList&, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)), Qt::DirectConnection);
		data_map.insert("NPKError(int, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(AbImitatorsListUpdate(QVariantList)), this, SLOT(AbImitatorsListUpdate(QVariantList)), Qt::DirectConnection);
		data_map.insert("AbImitatorsListUpdate(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(hasNewTdData(QVariantList)), this, SLOT(hasNewTdData(QVariantList)), Qt::DirectConnection);
		data_map.insert("hasNewTdData(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void comapp1_Socket_RPC_SLOT_Object::read_data()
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

	void comapp1_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void comapp1_Socket_RPC_SIGNAL_Object::read_data()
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

	void comapp1_Socket_RPC_SIGNAL_Object::imitInfUpdated(QVariantList new_cbk_inf, int inf_type)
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
	void comapp1_Socket_RPC_SIGNAL_Object::stopSendFrameInf()
	{
		auto& descriptor = *data_map["stopSendFrameInf()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("stopSendFrameInf()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal stopSendFrameInf  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal stopSendFrameInf sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal stopSendFrameInf finished").arg(objectName()));
	}
	void comapp1_Socket_RPC_SIGNAL_Object::changeIbepStatus(QString state_str)
	{
		auto& descriptor = *data_map["changeIbepStatus(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("changeIbepStatus(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal changeIbepStatus  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << state_str;
		SRPCSignalClass::Instance().toLog(QString("changeIbepStatus  call_number %2 state_str =  %1").arg(RPCSignalClass::QVariantToString(state_str)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeIbepStatus sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeIbepStatus finished").arg(objectName()));
	}
	void comapp1_Socket_RPC_SIGNAL_Object::kpiSend()
	{
		auto& descriptor = *data_map["kpiSend()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("kpiSend()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal kpiSend  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal kpiSend sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal kpiSend finished").arg(objectName()));
	}
	void comapp1_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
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
	void comapp1_Socket_RPC_SIGNAL_Object::dataReady()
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
	void comapp1_Socket_RPC_SIGNAL_Object::SelfTestStart(QString msg)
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
	void comapp1_Socket_RPC_SIGNAL_Object::SelfTestComplete(QString msg)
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
	void comapp1_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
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
	void comapp1_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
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
	void comapp1_Socket_RPC_SIGNAL_Object::toLogs(QString message, int msgType)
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
	void comapp1_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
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
	void comapp1_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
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
	void comapp1_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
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
	void comapp1_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList& args, int& res)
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
	void comapp1_Socket_RPC_SIGNAL_Object::keepAlive()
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
	void comapp1_Socket_RPC_SIGNAL_Object::NPKError(int code, QString msg)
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
	void comapp1_Socket_RPC_SIGNAL_Object::AbImitatorsListUpdate(QVariantList ab_list)
	{
		auto& descriptor = *data_map["AbImitatorsListUpdate(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("AbImitatorsListUpdate(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal AbImitatorsListUpdate  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << ab_list;
		SRPCSignalClass::Instance().toLog(QString("AbImitatorsListUpdate  call_number %2 ab_list =  %1").arg(RPCSignalClass::QVariantToString(ab_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal AbImitatorsListUpdate sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal AbImitatorsListUpdate finished").arg(objectName()));
	}
	void comapp1_Socket_RPC_SIGNAL_Object::hasNewTdData(QVariantList data)
	{
		auto& descriptor = *data_map["hasNewTdData(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("hasNewTdData(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal hasNewTdData  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << data;
		SRPCSignalClass::Instance().toLog(QString("hasNewTdData  call_number %2 data =  %1").arg(RPCSignalClass::QVariantToString(data)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal hasNewTdData sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal hasNewTdData finished").arg(objectName()));
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant comapp1_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant comapp1_Socket_RPC_SLOT_Object::set_imit_inf_schbk(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList _schbk = _values.at(0).value<QVariantList>();
			app->set_imit_inf_schbk(_schbk);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::set_imit_inf_cbk(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList _inf = _values.at(0).value<QVariantList>();
			app->set_imit_inf_cbk(_inf);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::get_imit_kvit_word(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList _kvit = _values.at(0).value<QVariantList>();
			app->get_imit_kvit_word(_kvit);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SetNPKError(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::WaitTPOError(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SetAIError(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::keepClientAlive(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::toLog(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString message = _values.at(0).value<QString>();
			app->toLog(message);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::TestModules(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SetDepModules(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ReconfigModules(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::TestAllModules(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::BV_OnboardTimeSlot(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::getXML(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KOMANDU_V_MBK07(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BLOK = _values.at(0).value<QString>();
			QString KOMANDA = _values.at(1).value<QString>();
			QString REZHIM = _values.at(2).value<QString>();
			int res = app->VYDAT_KOMANDU_V_MBK07(BLOK, KOMANDA, REZHIM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_PI8(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int FM = _values.at(0).value<int>();
			int PSP = _values.at(1).value<int>();
			int res = app->USTANOVIT_RM_MBK07_PI8(FM, PSP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_VTF(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_RM_MBK07_VTF();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_IM(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_RM_MBK07_IM();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_VXOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ANTENNA = _values.at(0).value<QString>();
			int res = app->USTANOVIT_RM_MBK07_VXOD(ANTENNA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_LIT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int REZHIM = _values.at(1).value<int>();
			int res = app->USTANOVIT_RM_MBK07_LIT(NOMER, REZHIM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_PI8BRTK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PRIZNAK = _values.at(0).value<int>();
			int res = app->USTANOVIT_RM_MBK07_PI8BRTK(PRIZNAK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_KPRM_LIT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int REZHIM = _values.at(1).value<int>();
			int res = app->USTANOVIT_KPRM_LIT(NOMER, REZHIM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SBROS_KOD_DEKOD_RM_MBK07(QVariantList& _values)
	{
		try
		{
			int res = app->SBROS_KOD_DEKOD_RM_MBK07();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MOSHHNOST_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MOSHH = _values.at(0).value<int>();
			int res = app->USTANOVIT_MOSHHNOST_KPRD(MOSHH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_USTROJSTVO_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString USTR = _values.at(0).value<QString>();
			int res = app->USTANOVIT_USTROJSTVO_KPI(USTR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_USTROJSTVO_IK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString USTR = _values.at(0).value<QString>();
			int res = app->USTANOVIT_USTROJSTVO_IK(USTR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_KPRD_VXOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ANT = _values.at(0).value<QString>();
			int res = app->PODKLYUCHIT_KPRD_VXOD(ANT);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IMYA_DISKA_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DISKA = _values.at(0).value<QString>();
			int res = app->IMYA_DISKA_KPRD(IMYA_DISKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SFORMIROVAT_LITERY_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD_0 = _values.at(0).value<int>();
			int SHAG = _values.at(1).value<int>();
			int SDVIG_0 = _values.at(2).value<int>();
			int SDVIG_1 = _values.at(3).value<int>();
			int res = app->SFORMIROVAT_LITERY_KPRD(KOD_0, SHAG, SDVIG_0, SDVIG_1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_KPRD_CHASTOTA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_LITERY = _values.at(0).value<int>();
			QString RASSTROJKA = _values.at(1).value<QString>();
			int res = app->USTANOVIT_KPRD_CHASTOTA(NOMER_LITERY, RASSTROJKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_RM_MBK07_PI15(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_RM_MBK07_PI15();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MKPA_KSH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOM = _values.at(0).value<int>();
			int res = app->MKPA_KSH(NOM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MKPA_OU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOM = _values.at(0).value<int>();
			int res = app->MKPA_OU(NOM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MKPA_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int NOM = _values.at(1).value<int>();
			int res = app->MKPA_AB(ADR, NOM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MKPA_UDAL_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int NOM = _values.at(1).value<int>();
			int res = app->MKPA_UDAL_AB(ADR, NOM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SAMOKONTROL_MKPA_RK1(QVariantList& _values)
	{
		try
		{
			int res = app->SAMOKONTROL_MKPA_RK1();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SAMOKONTROL_MKPA_RK2(QVariantList& _values)
	{
		try
		{
			int res = app->SAMOKONTROL_MKPA_RK2();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKL_ATTEN_VXOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			QString RAZ = _values.at(1).value<QString>();
			int res = app->PODKL_ATTEN_VXOD(NAPR, RAZ);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_ATTEN_OSL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			double OSL = _values.at(1).value<double>();
			int res = app->UST_ATTEN_OSL(NAPR, OSL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_PRED_MOSHH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			double NIZH = _values.at(1).value<double>();
			double VERX = _values.at(2).value<double>();
			int res = app->UST_PRED_MOSHH(NAPR, NIZH, VERX);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IZMER_MOSHH_MVI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			double MOSHH = _values.at(1).value<double>();
			int res = app->IZMER_MOSHH_MVI(NAPR, MOSHH);
			_values[1] = MOSHH;
			SRPCSignalClass::Instance().toLog(QString("%1 MOSHH = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_BECH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_BECH(KONF);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_DIR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SK1 = _values.at(0).value<QVariantList>();
			QVariantList SD1 = _values.at(1).value<QVariantList>();
			int VREMYA = _values.at(2).value<int>();
			int res = app->VYDAT_DIR(SK1, SD1, VREMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QVariantList SDN_ = _values.at(2).value<QVariantList>();
			int res = app->ZADAT_DANNYE(A, P_A, SDN_);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_OS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QVariantList SDN_ = _values.at(2).value<QVariantList>();
			int OS = _values.at(3).value<int>();
			int res = app->ZADAT_DANNYE_OS(A, P_A, SDN_, OS);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_OBMEN_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int res = app->USTANOVIT_OBMEN_MKO(NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_LINIYA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString LINIYA = _values.at(0).value<QString>();
			int res = app->USTANOVIT_LINIYA_MKO(LINIYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int ZNACH = _values.at(1).value<int>();
			int CHISLO = _values.at(2).value<int>();
			int POZ = _values.at(3).value<int>();
			int BIT = _values.at(4).value<int>();
			int res = app->USTANOVIT_ISKAZHENIYA_MKO(IMYA, ZNACH, CHISLO, POZ, BIT);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_ISKAZHENIYA_MKO(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_ISKAZHENIYA_MKO();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_VREMYA_OTVETA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int MKO = _values.at(1).value<int>();
			int T = _values.at(2).value<int>();
			int res = app->USTANOVIT_VREMYA_OTVETA(A, MKO, T);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QVariantList SD1 = _values.at(2).value<QVariantList>();
			int res = app->ZAPIS_AB_NEP(A, P_A, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP_FAJL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QString IMYA_FAILA = _values.at(2).value<QString>();
			int ZAD = _values.at(3).value<int>();
			int res = app->ZAPIS_AB_NEP_FAJL(A, P_A, IMYA_FAILA, ZAD);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_AB_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			int CHSD = _values.at(2).value<int>();
			int res = app->CHTENIE_AB_NEP(A, P_A, CHSD);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_OU_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int A = _values.at(1).value<int>();
			int res = app->VYDAT_OU_NEP(IMYA, A);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_NEP_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QVariantList SD1_ZNACHENIE1 = _values.at(1).value<QVariantList>();
			int res = app->VYDAT_NEP_SP(IMYA, SD1_ZNACHENIE1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_NEP_KOM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KS = _values.at(0).value<int>();
			QVariantList SD1 = _values.at(1).value<QVariantList>();
			int res = app->VYDAT_NEP_KOM(KS, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPIS_AB_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QVariantList SD1 = _values.at(2).value<QVariantList>();
			int res = app->ZAPIS_AB_TPO(A, P_A, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_AB_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			int CHSD = _values.at(2).value<int>();
			int res = app->CHTENIE_AB_TPO(A, P_A, CHSD);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_OU_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int A = _values.at(1).value<int>();
			int res = app->VYDAT_OU_TPO(IMYA, A);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_TPO_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QVariantList SD1_ZNACHENIE1 = _values.at(1).value<QVariantList>();
			int res = app->VYDAT_TPO_SP(IMYA, SD1_ZNACHENIE1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_TPO_KOM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KS = _values.at(0).value<int>();
			QVariantList SD1 = _values.at(1).value<QVariantList>();
			int res = app->VYDAT_TPO_KOM(KS, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::NOMER_KU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			QVariantList NOMER = _values.at(1).value<QVariantList>();
			int res = app->NOMER_KU(IMYA1, NOMER);
			_values[1] = NOMER;
			SRPCSignalClass::Instance().toLog(QString("%1 NOMER = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IMYA_KU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER1 = _values.at(0).value<QVariantList>();
			QVariantList IMYA = _values.at(1).value<QVariantList>();
			int res = app->IMYA_KU(NOMER1, IMYA);
			_values[1] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_NAPRYAZHENIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int voltage = _values.at(0).value<int>();
			int chan = _values.at(1).value<int>();
			int res = app->ZADAT_NAPRYAZHENIE(voltage, chan);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PEREZAGRUZIT_MONITOR(QVariantList& _values)
	{
		try
		{
			int res = app->PEREZAGRUZIT_MONITOR();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKL_KPA_ASN(QVariantList& _values)
	{
		try
		{
			int res = app->PODKL_KPA_ASN();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYPOLNIT_KPA_ASN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString kom = _values.at(0).value<QString>();
			int res = app->VYPOLNIT_KPA_ASN(kom);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_KPA_ASN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TEKST = _values.at(0).value<QString>();
			int res = app->OTKLYUCHIT_KPA_ASN(TEKST);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_MBK02(KONF);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK02(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_MBK02();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_14R732(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int Tmu = _values.at(1).value<int>();
			int Tvchm = _values.at(2).value<int>();
			int res = app->VKLYUCHIT_14R732(KONF, Tmu, Tvchm);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_FM_14R732(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_FM_14R732();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK02_LITERA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_LITERY = _values.at(0).value<int>();
			int res = app->USTANOVIT_MBK02_LITERA(NOMER_LITERY);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_ASN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_ASN(KONF);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_ASN(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_ASN();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK04(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_MBK04(KONF);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK04(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_MBK04();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_LKA05(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int Tmu = _values.at(1).value<int>();
			int res = app->VKLYUCHIT_LKA05(KONF, Tmu);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_FM_LKA05(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_FM_LKA05();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_14R733(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF1 = _values.at(0).value<int>();
			int KONF2 = _values.at(1).value<int>();
			int Tmu = _values.at(2).value<int>();
			int Tvchm = _values.at(3).value<int>();
			int res = app->VKLYUCHIT_14R733(KONF1, KONF2, Tmu, Tvchm);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_14R733(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VREMYA_OZH_MU = _values.at(0).value<int>();
			int res = app->VYKLYUCHIT_14R733(VREMYA_OZH_MU);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK07(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_MBK07(KONF);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK07(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_MBK07();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_BUP_AFS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KONF = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_BUP_AFS(KONF);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_BUP_AFS(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_BUP_AFS();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_LIT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int res = app->USTANOVIT_MBK07_LIT(NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK04_PI15(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_MBK04_PI15();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK04_PI8(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_MBK04_PI8();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK04_VTF(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_MBK04_VTF();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_14R733_PI15(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int V1 = _values.at(0).value<int>();
			int V2 = _values.at(1).value<int>();
			int V3 = _values.at(2).value<int>();
			int V4 = _values.at(3).value<int>();
			int PKV = _values.at(4).value<int>();
			int NSCHBI = _values.at(5).value<int>();
			int NK = _values.at(6).value<int>();
			int PI = _values.at(7).value<int>();
			int res = app->USTANOVIT_14R733_PI15(V1, V2, V3, V4, PKV, NSCHBI, NK, PI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_14R733_PI8(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int V1 = _values.at(0).value<int>();
			int V2 = _values.at(1).value<int>();
			int V3 = _values.at(2).value<int>();
			int V4 = _values.at(3).value<int>();
			int PKV = _values.at(4).value<int>();
			int NSCHBI = _values.at(5).value<int>();
			int NK = _values.at(6).value<int>();
			int PI = _values.at(7).value<int>();
			int res = app->USTANOVIT_14R733_PI8(V1, V2, V3, V4, PKV, NSCHBI, NK, PI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_14R733_VTF(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int V1 = _values.at(0).value<int>();
			int V2 = _values.at(1).value<int>();
			int V3 = _values.at(2).value<int>();
			int V4 = _values.at(3).value<int>();
			int PKV = _values.at(4).value<int>();
			int NSCHBI = _values.at(5).value<int>();
			int NK = _values.at(6).value<int>();
			int PI = _values.at(7).value<int>();
			int res = app->USTANOVIT_14R733_VTF(V1, V2, V3, V4, PKV, NSCHBI, NK, PI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_PI15(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_MBK07_PI15();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_PI8(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int FM = _values.at(0).value<int>();
			int PSP = _values.at(1).value<int>();
			int res = app->USTANOVIT_MBK07_PI8(FM, PSP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_VTF(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_MBK07_VTF();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_IM(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_MBK07_IM();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_MBK07_VYXOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ANTENNA = _values.at(0).value<QString>();
			int res = app->USTANOVIT_MBK07_VYXOD(ANTENNA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::NOMER_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			QVariantList NOMER = _values.at(1).value<QVariantList>();
			int res = app->NOMER_OK(IMYA1, NOMER);
			_values[1] = NOMER;
			SRPCSignalClass::Instance().toLog(QString("%1 NOMER = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IMYA_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER1 = _values.at(0).value<QVariantList>();
			QVariantList IMYA = _values.at(1).value<QVariantList>();
			int res = app->IMYA_OK(NOMER1, IMYA);
			_values[1] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_OK(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_OK(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_OK_MKO(BV, NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_OK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			QVariantList NOMER1 = _values.at(2).value<QVariantList>();
			int res = app->CHTENIE_OK_MKO(BV, IMYA_MASSIVA, NOMER1);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_OK_MON(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_NPK_OK_MON(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_OK_MON(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_NPK_OK_MON(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_KOMAND(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_NPK_KOMAND(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_KOMAND(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_NPK_KOMAND(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_SBROS_BV(QVariantList& _values)
	{
		try
		{
			int res = app->CIKLOGRAMMA_SBROS_BV();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OZHIDANIE_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			int TAJMAUT = _values.at(1).value<int>();
			int res = app->OZHIDANIE_BV(BV, TAJMAUT);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_KONTROL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString SHAG1 = _values.at(1).value<QString>();
			int res = app->CIKLOGRAMMA_KONTROL(IMYA, SHAG1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_STOP(QVariantList& _values)
	{
		try
		{
			int res = app->CIKLOGRAMMA_STOP();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_OPROS(QVariantList& _values)
	{
		try
		{
			int res = app->CIKLOGRAMMA_OPROS();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_SOOBSHHENIYA(QVariantList& _values)
	{
		try
		{
			int res = app->CIKLOGRAMMA_SOOBSHHENIYA();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_SHAGI_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SHAGI = _values.at(0).value<QString>();
			int res = app->CIKLOGRAMMA_SHAGI_OPROS(SHAGI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CIKLOGRAMMA_BLOK_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList BLOK1 = _values.at(0).value<QVariantList>();
			int res = app->CIKLOGRAMMA_BLOK_OPROS(BLOK1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OKK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_OKK(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OK_CO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_OK_CO(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_OK(IMYA_MASSIVA, NOMER1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OKK_CO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_OKK_CO(NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_OKK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_OKK(IMYA_MASSIVA, NOMER1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_OK_CO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_OK_CO(IMYA_MASSIVA, NOMER1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_OKK_CO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_OKK_CO(IMYA_MASSIVA, NOMER1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_ARU_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOM = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int IMYA = _values.at(2).value<int>();
			int res = app->CHTENIE_ARU_MBK02(NOM, LIN, IMYA);
			_values[2] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_OKA_MBK07(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList OKA_MBK = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_OKA_MBK07(OKA_MBK);
			_values[0] = OKA_MBK;
			SRPCSignalClass::Instance().toLog(QString("%1 OKA_MBK = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OKA_MBK07(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PAR = _values.at(0).value<QString>();
			int res = app->KONTROL_OKA_MBK07(PAR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OKA_BECH_E(QVariantList& _values)
	{
		try
		{
			int res = app->KONTROL_OKA_BECH_E();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_KIAK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->KONTROL_KIAK(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_KIAK_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->KONTROL_KIAK_NEP(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_ZAPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->KONTROL_ZAPROS(N);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_ZAPROS0(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int T = _values.at(0).value<int>();
			int VREM_OZH = _values.at(1).value<int>();
			int DOPUSK = _values.at(2).value<int>();
			int KONTROL_VREMENI_MKO = _values.at(3).value<int>();
			int res = app->KONTROL_ZAPROS0(T, VREM_OZH, DOPUSK, KONTROL_VREMENI_MKO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_ZAPROS5(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int T = _values.at(0).value<int>();
			int DOPUSK = _values.at(1).value<int>();
			QString PRIZNAK_FSHV = _values.at(2).value<QString>();
			QString PRIZNAK_FINIK = _values.at(3).value<QString>();
			int res = app->KONTROL_ZAPROS5(T, DOPUSK, PRIZNAK_FSHV, PRIZNAK_FINIK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_SM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_SM = _values.at(0).value<QString>();
			QString L = _values.at(1).value<QString>();
			double MIN = _values.at(2).value<double>();
			int T = _values.at(3).value<int>();
			int DOP = _values.at(4).value<int>();
			int res = app->KONTROL_SM(IMYA_SM, L, MIN, T, DOP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_FSHV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int T = _values.at(0).value<int>();
			int DOP = _values.at(1).value<int>();
			int res = app->KONTROL_FSHV(T, DOP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_FINIK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int T = _values.at(0).value<int>();
			QString SM = _values.at(1).value<QString>();
			int DOP = _values.at(2).value<int>();
			int res = app->KONTROL_FINIK(T, SM, DOP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_OS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ZNACHENIE = _values.at(0).value<int>();
			int res = app->KONTROL_OS(ZNACHENIE);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_SD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int ZNACHENIE = _values.at(1).value<int>();
			int MASKA = _values.at(2).value<int>();
			int res = app->KONTROL_SD(NOMER, ZNACHENIE, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_NET_OS(QVariantList& _values)
	{
		try
		{
			int res = app->KONTROL_NET_OS();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::RAZRESHIT_PRERYV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList N1 = _values.at(0).value<QVariantList>();
			int res = app->RAZRESHIT_PRERYV(N1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_PRERYV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int n = _values.at(0).value<int>();
			int res = app->VYDAT_PRERYV(n);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_VYX_BRTK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VYX = _values.at(0).value<int>();
			QString SREDSTVO = _values.at(1).value<QString>();
			int res = app->PODKLYUCHIT_VYX_BRTK(VYX, SREDSTVO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_VYX_BRTK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA_ZAPISI = _values.at(0).value<QVariantList>();
			QVariantList MASSIV_MIN1 = _values.at(1).value<QVariantList>();
			QVariantList MASSIV_MAKS1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_VYX_BRTK(IMYA_MASSIVA_ZAPISI, MASSIV_MIN1, MASSIV_MAKS1);
			_values[0] = IMYA_MASSIVA_ZAPISI;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA_ZAPISI = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTR_SINXR_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VX = _values.at(0).value<int>();
			int res = app->KONTR_SINXR_BKOI(VX);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1_ZNACHENIE1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TM_CBK(IMYA1_ZNACHENIE1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_14R732(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1_ZNACHENIE1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TM_14R732(IMYA1_ZNACHENIE1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_14R733(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1_ZNACHENIE1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TM_14R733(IMYA1_ZNACHENIE1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TM_ONA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1_ZNACHENIE1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TM_ONA(IMYA1_ZNACHENIE1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_GSCH_14R733(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NK = _values.at(0).value<int>();
			QVariantList K1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_GSCH_14R733(NK, K1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_NALICHIYA_GSCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NALICHIE = _values.at(0).value<int>();
			int NK = _values.at(1).value<int>();
			QVariantList K1 = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_NALICHIYA_GSCH(NALICHIE, NK, K1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::REZHIM_ZAPROS6(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int N = _values.at(0).value<int>();
			int res = app->REZHIM_ZAPROS6(N);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TERMODATCHIKOV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int STD_NIZH = _values.at(0).value<int>();
			int STD_VERX = _values.at(1).value<int>();
			QVariantList STD_VYX = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_TERMODATCHIKOV(STD_NIZH, STD_VERX, STD_VYX);
			_values[2] = STD_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 STD_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TD_BSDK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double STD_NIZH = _values.at(0).value<double>();
			double STD_VERX = _values.at(1).value<double>();
			QVariantList STD_VYX = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_TD_BSDK(STD_NIZH, STD_VERX, STD_VYX);
			_values[2] = STD_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 STD_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TD_UKP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double STD_NIZH = _values.at(0).value<double>();
			double STD_VERX = _values.at(1).value<double>();
			QVariantList STD_VYX = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_TD_UKP(STD_NIZH, STD_VERX, STD_VYX);
			_values[2] = STD_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 STD_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_NAGREVATELEJ(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int SNAG_NIZH = _values.at(0).value<int>();
			int SNAG_VERX = _values.at(1).value<int>();
			QVariantList SNAG_VYX = _values.at(2).value<QVariantList>();
			int res = app->KONTROL_NAGREVATELEJ(SNAG_NIZH, SNAG_VERX, SNAG_VYX);
			_values[2] = SNAG_VYX;
			SRPCSignalClass::Instance().toLog(QString("%1 SNAG_VYX = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_TD_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int FLAG = _values.at(0).value<int>();
			int res = app->KONTROL_TD_BAO(FLAG);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_TIP_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TIP = _values.at(0).value<QString>();
			int res = app->ZADAT_TIP_BAO(TIP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_ANALOGOVYX_TD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int FLAG = _values.at(0).value<int>();
			int res = app->KONTROL_ANALOGOVYX_TD(FLAG);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_REG_SP13(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString chanel = _values.at(0).value<QString>();
			int res = app->VKLYUCHIT_REG_SP13(chanel);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_REG_SP13(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_REG_SP13();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_REZHIM_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZH = _values.at(0).value<QString>();
			int res = app->USTANOVIT_REZHIM_KPI(REZH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SKOROST_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SK = _values.at(0).value<QString>();
			int res = app->USTANOVIT_SKOROST_KPI(SK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_DLINA_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString D = _values.at(0).value<QString>();
			int res = app->USTANOVIT_DLINA_KPI(D);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIE_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NR = _values.at(0).value<int>();
			int res = app->USTANOVIT_ISKAZHENIE_KPI(NR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NORMA_KPI(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_NORMA_KPI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NKL_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NKL = _values.at(0).value<int>();
			int res = app->USTANOVIT_NKL_SINXR(NKL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NKP_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NKP = _values.at(0).value<int>();
			int res = app->USTANOVIT_NKP_SINXR(NKP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NVS_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NVS = _values.at(0).value<int>();
			int res = app->USTANOVIT_NVS_SINXR(NVS);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SCHZK_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int S1 = _values.at(0).value<int>();
			int S2 = _values.at(1).value<int>();
			int S3 = _values.at(2).value<int>();
			int S4 = _values.at(3).value<int>();
			int S5 = _values.at(4).value<int>();
			int res = app->USTANOVIT_SCHZK_SINXR(S1, S2, S3, S4, S5);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NK_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NK = _values.at(0).value<int>();
			int res = app->USTANOVIT_NK_KPI(NK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::AVTO_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PK = _values.at(0).value<QString>();
			int K = _values.at(1).value<int>();
			int res = app->AVTO_SINXR(PK, K);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_PK1(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_PK1();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_PK2(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int K = _values.at(0).value<int>();
			int res = app->USTANOVIT_PK2(K);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PEREDAT_PK1(QVariantList& _values)
	{
		try
		{
			int res = app->PEREDAT_PK1();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PEREDAT_PK2(QVariantList& _values)
	{
		try
		{
			int res = app->PEREDAT_PK2();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_KPI1(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VID = _values.at(0).value<QString>();
			int KPI = _values.at(1).value<int>();
			int KOD_DONESENIA = _values.at(2).value<int>();
			int res = app->KONTROL_KPI1(VID, KPI, KOD_DONESENIA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_KPI2(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VS = _values.at(0).value<QString>();
			int SLOVO = _values.at(1).value<int>();
			int res = app->KONTROL_KPI2(VS, SLOVO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_NET_SCHZK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PR = _values.at(0).value<QString>();
			QString SOB = _values.at(1).value<QString>();
			int res = app->KONTROL_NET_SCHZK(PR, SOB);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_NET_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString KPI = _values.at(0).value<QString>();
			QString SOB = _values.at(1).value<QString>();
			int res = app->KONTROL_NET_KPI(KPI, SOB);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_KPI2_DINAMIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			QString VS = _values.at(1).value<QString>();
			int SLOVO = _values.at(2).value<int>();
			int res = app->KONTROL_KPI2_DINAMIKA(NAPR, VS, SLOVO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_RKN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString PR = _values.at(1).value<QString>();
			int res = app->KONTROL_RKN(IMYA, PR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_VX1_RKN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int NK = _values.at(1).value<int>();
			QString PR_VNUTR = _values.at(2).value<QString>();
			int res = app->VYDAT_VX1_RKN(IMYA, NK, PR_VNUTR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ZNACH = _values.at(0).value<QString>();
			int res = app->VYDAT_KPRD(ZNACH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI_NEPRER(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int S1 = _values.at(0).value<int>();
			int Tv = _values.at(1).value<int>();
			int res = app->VYDAT_KPI_NEPRER(S1, Tv);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int p1 = _values.at(0).value<int>();
			int p2 = _values.at(1).value<int>();
			int p3 = _values.at(2).value<int>();
			int p4 = _values.at(3).value<int>();
			int res = app->VYDAT_KPI(p1, p2, p3, p4);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI_TEXN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int CHISLO = _values.at(0).value<int>();
			int Tz = _values.at(1).value<int>();
			QString SIMV = _values.at(2).value<QString>();
			int Tv = _values.at(3).value<int>();
			int res = app->VYDAT_KPI_TEXN(CHISLO, Tz, SIMV, Tv);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONFIG_PAUZA_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int CHISLO = _values.at(0).value<int>();
			int res = app->KONFIG_PAUZA_KPRD(CHISLO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_PARAMETROV_KPI(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_PARAMETROV_SINXR(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_NK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int IMYA = _values.at(0).value<int>();
			int res = app->CHTENIE_NK(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KONTROL_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->KONTROL_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VM = _values.at(0).value<QString>();
			int PROGR = _values.at(1).value<int>();
			int ADRES = _values.at(2).value<int>();
			int DLINA = _values.at(3).value<int>();
			QVariantList DANNYE = _values.at(4).value<QVariantList>();
			int res = app->CHT_CBK(VM, PROGR, ADRES, DLINA, DANNYE);
			_values[4] = DANNYE;
			SRPCSignalClass::Instance().toLog(QString("%1 DANNYE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[4])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VVOD_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TIP = _values.at(0).value<QString>();
			QString IMYA = _values.at(1).value<QString>();
			QVariantList VM1 = _values.at(2).value<QVariantList>();
			int res = app->VVOD_CBK(TIP, IMYA, VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VVOD_CBK_MKO_VM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TIP = _values.at(0).value<QString>();
			QString IMYA = _values.at(1).value<QString>();
			QVariantList VM1 = _values.at(2).value<QVariantList>();
			int res = app->VVOD_CBK_MKO_VM(TIP, IMYA, VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VVOD_CBK_MKO_VM_MMO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QVariantList VM1 = _values.at(1).value<QVariantList>();
			int res = app->VVOD_CBK_MKO_VM_MMO(IMYA, VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SRAVNIT_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString TIP = _values.at(0).value<QString>();
			QString IMYA = _values.at(1).value<QString>();
			QVariantList VM1 = _values.at(2).value<QVariantList>();
			int res = app->SRAVNIT_CBK(TIP, IMYA, VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::STERET_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VM = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			int res = app->STERET_CBK(VM, NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_VM_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->VKLYUCHIT_VM_CBK(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_VM_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->VYKLYUCHIT_VM_CBK(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAMENA_VM_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->ZAMENA_VM_MKO(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZHDAT_SOOBSHHENIE_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD = _values.at(0).value<int>();
			QString INFO = _values.at(1).value<QString>();
			int PADR = _values.at(2).value<int>();
			int SKOLKO = _values.at(3).value<int>();
			int res = app->ZHDAT_SOOBSHHENIE_CBK(KOD, INFO, PADR, SKOLKO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::POLUCHIT_KONFIG_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->POLUCHIT_KONFIG_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::REKONFIG_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->REKONFIG_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IZMENIT_ZAGRUZCHIK_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA = _values.at(0).value<QString>();
			int res = app->IZMENIT_ZAGRUZCHIK_CBK(IMYA_FAJLA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SCHITAT_ZAGRUZCHIK_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA = _values.at(0).value<QString>();
			int res = app->SCHITAT_ZAGRUZCHIK_CBK(IMYA_FAJLA);
			_values[0] = IMYA_FAJLA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_FAJLA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PUSK_NARABOTKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->PUSK_NARABOTKI(IMYA1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PUSK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString EI = _values.at(1).value<QString>();
			int res = app->PUSK(IMYA, EI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PUSK_TAJMER(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int T = _values.at(1).value<int>();
			QString EI = _values.at(2).value<QString>();
			int res = app->PUSK_TAJMER(IMYA, T, EI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OSTANOV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->OSTANOV(IMYA1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OSTANOV_NARABOTKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->OSTANOV_NARABOTKI(IMYA1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OZHIDANIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double T = _values.at(0).value<double>();
			QString ED = _values.at(1).value<QString>();
			int res = app->OZHIDANIE(T, ED);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OBNULENIE_SCHETCHIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->OBNULENIE_SCHETCHIKA(IMYA1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHTENIE_SCHETCHIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_SCH = _values.at(0).value<QString>();
			int IMYA_PER = _values.at(1).value<int>();
			int res = app->CHTENIE_SCHETCHIKA(IMYA_SCH, IMYA_PER);
			_values[1] = IMYA_PER;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_PER = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			int LINIYA = _values.at(1).value<int>();
			int ADR = _values.at(2).value<int>();
			int PADR = _values.at(3).value<int>();
			int NAPR = _values.at(4).value<int>();
			QString BV_NACHALO = _values.at(5).value<QString>();
			QString BV_KONEC = _values.at(6).value<QString>();
			int DLIT = _values.at(7).value<int>();
			QVariantList MASS1 = _values.at(8).value<QVariantList>();
			int res = app->USTANOVIT_NPK_MKO(ID, LINIYA, ADR, PADR, NAPR, BV_NACHALO, BV_KONEC, DLIT, MASS1);
			_values[0] = ID;
			SRPCSignalClass::Instance().toLog(QString("%1 ID = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_MKO_OS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			int LINIYA = _values.at(1).value<int>();
			int ADR = _values.at(2).value<int>();
			int PADR = _values.at(3).value<int>();
			int NAPR = _values.at(4).value<int>();
			QString BV_NACHALO = _values.at(5).value<QString>();
			QString BV_KONEC = _values.at(6).value<QString>();
			int DLIT = _values.at(7).value<int>();
			QVariantList MASS1 = _values.at(8).value<QVariantList>();
			int OS = _values.at(9).value<int>();
			int res = app->USTANOVIT_NPK_MKO_OS(ID, LINIYA, ADR, PADR, NAPR, BV_NACHALO, BV_KONEC, DLIT, MASS1, OS);
			_values[0] = ID;
			SRPCSignalClass::Instance().toLog(QString("%1 ID = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			int res = app->SNYAT_NPK_MKO(ID);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::DA_NPK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			int res = app->DA_NPK_MKO(ID);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::NET_NPK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			int res = app->NET_NPK_MKO(ID);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::POLUCHIT_SD_NPK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			QVariant DANNYE = _values.at(1).value<QVariant>();
			int res = app->POLUCHIT_SD_NPK_MKO(ID, DANNYE);
			_values[1] = DANNYE;
			SRPCSignalClass::Instance().toLog(QString("%1 DANNYE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::POLUCHIT_VSE_SD_NPK_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ID = _values.at(0).value<int>();
			QVariantList DANNYE = _values.at(1).value<QVariantList>();
			int res = app->POLUCHIT_VSE_SD_NPK_MKO(ID, DANNYE);
			_values[1] = DANNYE;
			SRPCSignalClass::Instance().toLog(QString("%1 DANNYE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_NI(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_NI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_NI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_NI_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPR = _values.at(0).value<double>();
			int REG = _values.at(1).value<int>();
			int res = app->VKLYUCHIT_NI_BKOI(NAPR, REG);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_NI_BKOI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_NI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString USTR = _values.at(0).value<QString>();
			int res = app->PODKLYUCHIT_NI(USTR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_NI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_NI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_S_14R732(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString K = _values.at(0).value<QString>();
			int res = app->VKLYUCHIT_S_14R732(K);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_S_LKA_14R733(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString K = _values.at(0).value<QString>();
			int res = app->VKLYUCHIT_S_LKA_14R733(K);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_S_14R732(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_S_14R732();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_S_LKA_14R733(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_S_LKA_14R733();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_RBSH_14R733(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_RBSH_14R733();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_RBSH_14R733(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_RBSH_14R733();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_S_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList VM1 = _values.at(0).value<QVariantList>();
			int res = app->VKLYUCHIT_S_CBK(VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_S_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList VM1 = _values.at(0).value<QVariantList>();
			int res = app->OTKLYUCHIT_S_CBK(VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAZHAT_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MASKA = _values.at(0).value<int>();
			int res = app->ZAZHAT_CBK(MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAZHAT_CBK_VM(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList VM1 = _values.at(0).value<QVariantList>();
			int res = app->ZAZHAT_CBK_VM(VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KU_S_MCA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString VYX = _values.at(1).value<QString>();
			int res = app->VYDAT_KU_S_MCA(IMYA, VYX);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KU_S(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString VYX = _values.at(1).value<QString>();
			int res = app->VYDAT_KU_S(IMYA, VYX);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_IMIT_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ETALON1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_IMIT_SP(ETALON1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PARAMETRY_IMIT_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VX = _values.at(0).value<int>();
			QVariantList VYX1 = _values.at(1).value<QVariantList>();
			int res = app->PARAMETRY_IMIT_SP(VX, VYX1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_SP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PRIZNAK_CIKLA = _values.at(0).value<int>();
			int res = app->VKLYUCHIT_IMIT_SP(PRIZNAK_CIKLA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_SP(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_SP();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SCHBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int SCHBK = _values.at(0).value<int>();
			int res = app->USTANOVIT_SCHBK(SCHBK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_SCHBI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SCHBI1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_SCHBI(SCHBI1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_SCHBK(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_IMIT_SCHBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_SCHBK(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_SCHBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_IMIT_KVIT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_IMIT_KVIT(IMYA1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_KVIT(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_IMIT_KVIT();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_KVIT(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_KVIT();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_IMIT_INF_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_IMIT_INF_CBK(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_INF_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_IMIT_INF_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_INF_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_INF_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_KADR_TAKTY(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double CHASTOTA = _values.at(0).value<double>();
			int PERIODY = _values.at(1).value<int>();
			int DLINA = _values.at(2).value<int>();
			int FRONT = _values.at(3).value<int>();
			int res = app->VKLYUCHIT_IMIT_KADR_TAKTY(CHASTOTA, PERIODY, DLINA, FRONT);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PEREDAT_MASSIVY_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA = _values.at(0).value<QString>();
			int res = app->PEREDAT_MASSIVY_BKOI(IMYA_FAJLA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OCHISTIT_MASSIVY_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->OCHISTIT_MASSIVY_BKOI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SOSTOYANIE_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariant SOST = _values.at(0).value<QVariant>();
			int res = app->SOSTOYANIE_IMIT_BKOI(SOST);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_IMIT_BKOI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_IMIT_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_IMIT_BKOI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKLYUCHIT_CIKLICHESKIJ_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->VKLYUCHIT_CIKLICHESKIJ_OPROS(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYKLYUCHIT_CIKLICHESKIJ_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->VYKLYUCHIT_CIKLICHESKIJ_OPROS(IMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_PR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList N1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_NPK_PR(N1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_PR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList N1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_NPK_PR(N1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_ZAMYK(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_NPK_ZAMYK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_ZAMYK(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_NPK_ZAMYK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_MKO1(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ADR1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_NPK_MKO1(ADR1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_MKO1(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ADR1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_NPK_MKO1(ADR1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList N1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_NPK_OK(N1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList N1 = _values.at(0).value<QVariantList>();
			int res = app->SNYAT_NPK_OK(N1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_NPK_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_CBK(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_NPK_CBK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_IMIT_TPO();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_TPO();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPUSTIT_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			int res = app->ZAPUSTIT_IMIT_TPO();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PODADR = _values.at(0).value<int>();
			QVariantList SD1 = _values.at(1).value<QVariantList>();
			int res = app->ZADAT_DANNYE_IMIT_TPO(PODADR, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_PAUZA_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PAUZA = _values.at(0).value<int>();
			int res = app->ZADAT_PAUZA_IMIT_TPO(PAUZA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_PRERYV_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			int res = app->ZADAT_PRERYV_IMIT_TPO();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_TPO(QVariantList& _values)
	{
		try
		{
			int res = app->OCHISTIT_IMIT_TPO();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_IMIT_SPO_BU();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IMIT_SPO_BU();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPUSTIT_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			int res = app->ZAPUSTIT_IMIT_SPO_BU();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_CHTENIE_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PODADR = _values.at(1).value<int>();
			int CHISLO_SD = _values.at(2).value<int>();
			int res = app->ZADAT_CHTENIE_IMIT_SPO_BU(ADR, PODADR, CHISLO_SD);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PODADR = _values.at(1).value<int>();
			QVariantList SD1 = _values.at(2).value<QVariantList>();
			int res = app->ZADAT_DANNYE_IMIT_SPO_BU(ADR, PODADR, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_PAUZA_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int PAUZA = _values.at(0).value<int>();
			int res = app->ZADAT_PAUZA_IMIT_SPO_BU(PAUZA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_PRERYV_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			int res = app->ZADAT_PRERYV_IMIT_SPO_BU();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_SPO_BU(QVariantList& _values)
	{
		try
		{
			int res = app->OCHISTIT_IMIT_SPO_BU();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IMIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int res = app->PODKLYUCHIT_IMIT_AB(MKO, ADR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int res = app->OTKLYUCHIT_IMIT_AB(MKO, ADR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPUSTIT_IMIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int res = app->ZAPUSTIT_IMIT_AB(MKO, ADR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int PODADR = _values.at(2).value<int>();
			QVariantList SD1 = _values.at(3).value<QVariantList>();
			int res = app->ZADAT_DANNYE_IMIT_AB(MKO, ADR, PODADR, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int PODADR = _values.at(2).value<int>();
			QVariantList SD1 = _values.at(3).value<QVariantList>();
			QString VREMYA = _values.at(4).value<QString>();
			int res = app->ZADAT_DANNYE_IMIT_AB_BV(MKO, ADR, PODADR, SD1, VREMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_PAUZA_IMIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int PAUZA = _values.at(2).value<int>();
			int res = app->ZADAT_PAUZA_IMIT_AB(MKO, ADR, PAUZA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OCHISTIT_IMIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int res = app->OCHISTIT_IMIT_AB(MKO, ADR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OBNARUZHIT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int REZ = _values.at(2).value<int>();
			int res = app->OBNARUZHIT_AB(MKO, ADR, REZ);
			_values[2] = REZ;
			SRPCSignalClass::Instance().toLog(QString("%1 REZ = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IMITACIYA_UKP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VKL = _values.at(0).value<int>();
			QString BV = _values.at(1).value<QString>();
			int res = app->IMITACIYA_UKP(VKL, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_UKP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString MASSIV = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			QVariantList NOM1_ZNACH1 = _values.at(2).value<QVariantList>();
			int res = app->ZADAT_DANNYE_IMIT_UKP(MASSIV, BV, NOM1_ZNACH1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_UKP_FAJL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString FAJL = _values.at(0).value<QString>();
			int res = app->ZADAT_DANNYE_IMIT_UKP_FAJL(FAJL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OPROS_IMIT_UKP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int SOST = _values.at(0).value<int>();
			int res = app->OPROS_IMIT_UKP(SOST);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::IGNOR_VREMYA_UKP(QVariantList& _values)
	{
		try
		{
			int res = app->IGNOR_VREMYA_UKP();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB_OS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int PODADR = _values.at(2).value<int>();
			QVariantList SD1 = _values.at(3).value<QVariantList>();
			int OS = _values.at(4).value<int>();
			int res = app->ZADAT_DANNYE_IMIT_AB_OS(MKO, ADR, PODADR, SD1, OS);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADAT_DANNYE_IMIT_AB_OS_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MKO = _values.at(0).value<int>();
			int ADR = _values.at(1).value<int>();
			int PODADR = _values.at(2).value<int>();
			QVariantList SD1 = _values.at(3).value<QVariantList>();
			int OS = _values.at(4).value<int>();
			QString VREMYA = _values.at(5).value<QString>();
			int res = app->ZADAT_DANNYE_IMIT_AB_OS_BV(MKO, ADR, PODADR, SD1, OS, VREMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::STARAYA_IMITACIYA_UKP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VKL = _values.at(0).value<int>();
			int res = app->STARAYA_IMITACIYA_UKP(VKL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_SK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SLOVO1 = _values.at(0).value<QVariantList>();
			QString KANAL = _values.at(1).value<QString>();
			int res = app->VYDAT_SK(SLOVO1, KANAL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString KOMANDA = _values.at(0).value<QString>();
			int res = app->VYDAT_KU(KOMANDA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString KOMANDA = _values.at(0).value<QString>();
			int res = app->VYDAT_KU_VCH(KOMANDA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_MASSIV_KU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList KOMANDA1_BV1 = _values.at(0).value<QVariantList>();
			int res = app->VYDAT_MASSIV_KU_VCH(KOMANDA1_BV1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::REZHIM_KOMAND_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int res = app->REZHIM_KOMAND_VCH(REZHIM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_FORMAT_KOMAND(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString FORMAT = _values.at(0).value<QString>();
			int res = app->USTANOVIT_FORMAT_KOMAND(FORMAT);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			int res = app->UST_BV(BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_BV_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			int res = app->UST_BV_VCH(BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::STOP_BV(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_BV();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PUSK_BV(QVariantList& _values)
	{
		try
		{
			int res = app->PUSK_BV();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_M(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString M = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			QVariantList SD1 = _values.at(2).value<QVariantList>();
			int res = app->ZAP_M(M, NOMER, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UE_M(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString M = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			int MASKA = _values.at(2).value<int>();
			int res = app->UE_M(M, NOMER, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UN_M(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString M = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			int MASKA = _values.at(2).value<int>();
			int res = app->UN_M(M, NOMER, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_PZU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			int res = app->CHT_PZU(ADR, IMYA_MASSIVA);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_OZU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			int res = app->CHT_OZU(ADR, IMYA_MASSIVA);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_M(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString M = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			QVariantList SOOBSHHENIE = _values.at(2).value<QVariantList>();
			int res = app->CHT_M(M, NOMER, SOOBSHHENIE);
			_values[2] = SOOBSHHENIE;
			SRPCSignalClass::Instance().toLog(QString("%1 SOOBSHHENIE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KU_F4(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QString KOMANDA = _values.at(1).value<QString>();
			int res = app->KU_F4(ADR, KOMANDA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VS_MCA(QVariantList& _values)
	{
		try
		{
			int res = app->VS_MCA();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::REAL_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MIP = _values.at(0).value<int>();
			int res = app->REAL_MIP(MIP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKU = _values.at(0).value<int>();
			int UPR_SLOVO = _values.at(1).value<int>();
			int res = app->ZAP_CHKU(NOMER_CHKU, UPR_SLOVO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UE_CHKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKU = _values.at(0).value<int>();
			int MASKA = _values.at(1).value<int>();
			int res = app->UE_CHKU(NOMER_CHKU, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UN_CHKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKU = _values.at(0).value<int>();
			int MASKA = _values.at(1).value<int>();
			int res = app->UN_CHKU(NOMER_CHKU, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_ABN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			int BAJT_DANNYX = _values.at(2).value<int>();
			int res = app->ZAP_ABN(ADR, PADR, BAJT_DANNYX);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHIS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHIS = _values.at(0).value<int>();
			int INFORMACIYA = _values.at(1).value<int>();
			int res = app->ZAP_CHIS(NOMER_CHIS, INFORMACIYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKO = _values.at(0).value<int>();
			double SLOVO_CHKO = _values.at(1).value<double>();
			int res = app->ZAP_CHKO(NOMER_CHKO, SLOVO_CHKO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHKD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKD = _values.at(0).value<int>();
			double CHISLO = _values.at(1).value<double>();
			int res = app->ZAP_CHKD(NOMER_CHKD, CHISLO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IZDELIE = _values.at(0).value<QString>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->MIP(IZDELIE, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHMP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHMP = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->ZAP_CHMP(NOMER_CHMP, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_0_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VREMYA_UTC = _values.at(0).value<QString>();
			int res = app->UST_0_BV(VREMYA_UTC);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_UTC(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VREMYA_UTC = _values.at(0).value<QString>();
			int res = app->UST_UTC(VREMYA_UTC);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ISX_VV_VS(QVariantList& _values)
	{
		try
		{
			int res = app->ISX_VV_VS();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			int CHISLO_SLOV = _values.at(2).value<int>();
			int res = app->CHT_AB(ADR, PADR, CHISLO_SLOV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			QVariantList SLOVO1 = _values.at(2).value<QVariantList>();
			int res = app->ZAP_AB(ADR, PADR, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MCHT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			int CHISLO_SLOV = _values.at(2).value<int>();
			int CIKL = _values.at(3).value<int>();
			int res = app->MCHT_AB(ADR, PADR, CHISLO_SLOV, CIKL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MZAP_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			QVariantList SLOVO1 = _values.at(2).value<QVariantList>();
			int res = app->MZAP_AB(ADR, PADR, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->ZAP_CHMBO(NOMER, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->ZAP_CHMBR(NOMER, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_ZAP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			int res = app->VK_ZAP(NOM_KOM, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKO_ZAP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			int res = app->VKO_ZAP(NOM_KOM, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			int res = app->VK_STIR(NOM_KOM, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_ADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int res = app->VK_STIR_ADR(ADR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_KMD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			int res = app->VK_STIR_KMD(NOM_KOM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_VSE(QVariantList& _values)
	{
		try
		{
			int res = app->VK_STIR_VSE();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_CHT_PZU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_CHT_PZU(ADR, IMYA_MASSIVA, _VCH);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_CHT_OZU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_CHT_OZU(ADR, IMYA_MASSIVA, _VCH);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_CHT_M(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString M = _values.at(0).value<QString>();
			int _NOMER = _values.at(1).value<int>();
			QVariantList SOOBSHHENIE = _values.at(2).value<QVariantList>();
			bool _VCH = _values.at(3).value<bool>();
			int res = app->_CHT_M(M, _NOMER, SOOBSHHENIE, _VCH);
			_values[2] = SOOBSHHENIE;
			SRPCSignalClass::Instance().toLog(QString("%1 SOOBSHHENIE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_KU_F4(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _ADR = _values.at(0).value<int>();
			QString KOMANDA = _values.at(1).value<QString>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_KU_F4(_ADR, KOMANDA, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VS_MCA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool _VCH = _values.at(0).value<bool>();
			int res = app->_VS_MCA(_VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_REAL_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MIP = _values.at(0).value<int>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_REAL_MIP(MIP, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHKU = _values.at(0).value<int>();
			int _UPR_SLOVO = _values.at(1).value<int>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHKU(_NOMER_CHKU, _UPR_SLOVO, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_UE_CHKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHKU = _values.at(0).value<int>();
			int _MASKA = _values.at(1).value<int>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_UE_CHKU(_NOMER_CHKU, _MASKA, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_UN_CHKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHKU = _values.at(0).value<int>();
			int _MASKA = _values.at(1).value<int>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_UN_CHKU(_NOMER_CHKU, _MASKA, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_ABN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _ADR = _values.at(0).value<int>();
			int _PADR = _values.at(1).value<int>();
			int _BAJT_DANNYX = _values.at(2).value<int>();
			bool _VCH = _values.at(3).value<bool>();
			int res = app->_ZAP_ABN(_ADR, _PADR, _BAJT_DANNYX, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHIS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHIS = _values.at(0).value<int>();
			int _INFORMACIYA = _values.at(1).value<int>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHIS(_NOMER_CHIS, _INFORMACIYA, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHKO = _values.at(0).value<int>();
			double SLOVO_CHKO = _values.at(1).value<double>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHKO(_NOMER_CHKO, SLOVO_CHKO, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHKD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHKD = _values.at(0).value<int>();
			double CHISLO = _values.at(1).value<double>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHKD(_NOMER_CHKD, CHISLO, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IZDELIE = _values.at(0).value<QString>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_MIP(IZDELIE, SLOVO1, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHMP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER_CHMP = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHMP(_NOMER_CHMP, SLOVO1, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_UST_0_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VREMYA_UTC = _values.at(0).value<QString>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_UST_0_BV(VREMYA_UTC, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_UST_UTC(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VREMYA_UTC = _values.at(0).value<QString>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_UST_UTC(VREMYA_UTC, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_CHT_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _ADR = _values.at(0).value<int>();
			int _PADR = _values.at(1).value<int>();
			int _CHISLO_SLOV = _values.at(2).value<int>();
			bool _VCH = _values.at(3).value<bool>();
			int res = app->_CHT_AB(_ADR, _PADR, _CHISLO_SLOV, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_AB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _ADR = _values.at(0).value<int>();
			int _PADR = _values.at(1).value<int>();
			QVariantList SLOVO1 = _values.at(2).value<QVariantList>();
			bool _VCH = _values.at(3).value<bool>();
			int res = app->_ZAP_AB(_ADR, _PADR, SLOVO1, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHMBO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHMBO(_NOMER, SLOVO1, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAP_CHMBR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _NOMER = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_ZAP_CHMBR(_NOMER, SLOVO1, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_RAZRESH_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR_PPZU = _values.at(0).value<int>();
			int NOMER = _values.at(1).value<int>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_RAZRESH_MIP(ADR_PPZU, NOMER, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_ZAPRET_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_ZAPRET_MIP(NOMER, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_OTKL_VM_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList VM1 = _values.at(0).value<QVariantList>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_OTKL_VM_CBK(VM1, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VK_ZAP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_VK_ZAP(NOM_KOM, BV, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VKO_ZAP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_VKO_ZAP(NOM_KOM, BV, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VK_STIR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			bool _VCH = _values.at(2).value<bool>();
			int res = app->_VK_STIR(NOM_KOM, BV, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VK_STIR_ADR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _ADR = _values.at(0).value<int>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_VK_STIR_ADR(_ADR, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VK_STIR_KMD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			bool _VCH = _values.at(1).value<bool>();
			int res = app->_VK_STIR_KMD(NOM_KOM, _VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_VK_STIR_VSE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool _VCH = _values.at(0).value<bool>();
			int res = app->_VK_STIR_VSE(_VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::_UST_BV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString BV = _values.at(0).value<QString>();
			bool VCH = _values.at(1).value<bool>();
			int res = app->_UST_BV(BV, VCH);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_PZU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			int res = app->CHT_PZU_VCH(ADR, IMYA_MASSIVA);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_OZU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QVariantList IMYA_MASSIVA = _values.at(1).value<QVariantList>();
			int res = app->CHT_OZU_VCH(ADR, IMYA_MASSIVA);
			_values[1] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_M_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString M = _values.at(0).value<QString>();
			int NOMER = _values.at(1).value<int>();
			QVariantList SOOBSHHENIE = _values.at(2).value<QVariantList>();
			int res = app->CHT_M_VCH(M, NOMER, SOOBSHHENIE);
			_values[2] = SOOBSHHENIE;
			SRPCSignalClass::Instance().toLog(QString("%1 SOOBSHHENIE = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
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
	QVariant comapp1_Socket_RPC_SLOT_Object::KU_F4_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			QString KOMANDA = _values.at(1).value<QString>();
			int res = app->KU_F4_VCH(ADR, KOMANDA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VS_MCA_VCH(QVariantList& _values)
	{
		try
		{
			int res = app->VS_MCA_VCH();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::REAL_MIP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MIP = _values.at(0).value<int>();
			int res = app->REAL_MIP_VCH(MIP);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHKU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKU = _values.at(0).value<int>();
			int UPR_SLOVO = _values.at(1).value<int>();
			int res = app->ZAP_CHKU_VCH(NOMER_CHKU, UPR_SLOVO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UE_CHKU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKU = _values.at(0).value<int>();
			int MASKA = _values.at(1).value<int>();
			int res = app->UE_CHKU_VCH(NOMER_CHKU, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UN_CHKU_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKU = _values.at(0).value<int>();
			int MASKA = _values.at(1).value<int>();
			int res = app->UN_CHKU_VCH(NOMER_CHKU, MASKA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_ABN_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			int BAJT_DANNYX = _values.at(2).value<int>();
			int res = app->ZAP_ABN_VCH(ADR, PADR, BAJT_DANNYX);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHIS_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHIS = _values.at(0).value<int>();
			int INFORMACIYA = _values.at(1).value<int>();
			int res = app->ZAP_CHIS_VCH(NOMER_CHIS, INFORMACIYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHKO_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKO = _values.at(0).value<int>();
			double SLOVO_CHKO = _values.at(1).value<double>();
			int res = app->ZAP_CHKO_VCH(NOMER_CHKO, SLOVO_CHKO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHKD_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHKD = _values.at(0).value<int>();
			double CHISLO = _values.at(1).value<double>();
			int res = app->ZAP_CHKD_VCH(NOMER_CHKD, CHISLO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::MIP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IZDELIE = _values.at(0).value<QString>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->MIP_VCH(IZDELIE, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHMP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_CHMP = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->ZAP_CHMP_VCH(NOMER_CHMP, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_0_BV_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VREMYA_UTC = _values.at(0).value<QString>();
			int res = app->UST_0_BV_VCH(VREMYA_UTC);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_UTC_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VREMYA_UTC = _values.at(0).value<QString>();
			int res = app->UST_UTC_VCH(VREMYA_UTC);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::CHT_AB_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			int CHISLO_SLOV = _values.at(2).value<int>();
			int res = app->CHT_AB_VCH(ADR, PADR, CHISLO_SLOV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_AB_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PADR = _values.at(1).value<int>();
			QVariantList SLOVO1 = _values.at(2).value<QVariantList>();
			int res = app->ZAP_AB_VCH(ADR, PADR, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBO_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->ZAP_CHMBO_VCH(NOMER, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAP_CHMBR_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			QVariantList SLOVO1 = _values.at(1).value<QVariantList>();
			int res = app->ZAP_CHMBR_VCH(NOMER, SLOVO1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::RAZRESH_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR_PPZU = _values.at(0).value<int>();
			int NOMER = _values.at(1).value<int>();
			int res = app->RAZRESH_MIP(ADR_PPZU, NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::RAZRESH_MIP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR_PPZU = _values.at(0).value<int>();
			int NOMER = _values.at(1).value<int>();
			int res = app->RAZRESH_MIP_VCH(ADR_PPZU, NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPRET_MIP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int res = app->ZAPRET_MIP(NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAPRET_MIP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int res = app->ZAPRET_MIP_VCH(NOMER);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKL_VM_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList VM1 = _values.at(0).value<QVariantList>();
			int res = app->OTKL_VM_CBK(VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKL_VM_CBK_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList VM1 = _values.at(0).value<QVariantList>();
			int res = app->OTKL_VM_CBK_VCH(VM1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_ZAP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			int res = app->VK_ZAP_VCH(NOM_KOM, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKO_ZAP_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			int res = app->VKO_ZAP_VCH(NOM_KOM, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			QString BV = _values.at(1).value<QString>();
			int res = app->VK_STIR_VCH(NOM_KOM, BV);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_ADR_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int res = app->VK_STIR_ADR_VCH(ADR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_KMD_VCH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NOM_KOM = _values.at(0).value<QString>();
			int res = app->VK_STIR_KMD_VCH(NOM_KOM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VK_STIR_VSE_VCH(QVariantList& _values)
	{
		try
		{
			int res = app->VK_STIR_VSE_VCH();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PERIOD_TOKA_UTECHKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VREMYA = _values.at(0).value<int>();
			int res = app->PERIOD_TOKA_UTECHKI(VREMYA);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VKL_KONTROL_TOKA_UTECHKI(QVariantList& _values)
	{
		try
		{
			int res = app->VKL_KONTROL_TOKA_UTECHKI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKL_KONTROL_TOKA_UTECHKI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKL_KONTROL_TOKA_UTECHKI();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKL_K_CVK(QVariantList& _values)
	{
		try
		{
			int res = app->PODKL_K_CVK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKL_CVK(QVariantList& _values)
	{
		try
		{
			int res = app->OTKL_CVK();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_MOSHH(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_NPK_MOSHH();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::USTANOVIT_NPK_IZOLYACII(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int R = _values.at(0).value<int>();
			QString PR = _values.at(1).value<QString>();
			int res = app->USTANOVIT_NPK_IZOLYACII(R, PR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_NPK_IZOLYACII(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_NPK_IZOLYACII();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_MPSH(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KR = _values.at(0).value<int>();
			int MKO = _values.at(1).value<int>();
			int res = app->PODKLYUCHIT_MPSH(KR, MKO);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_MPSH(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_MPSH();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::PODKLYUCHIT_MPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KR = _values.at(0).value<int>();
			int MKO = _values.at(1).value<int>();
			int FK = _values.at(2).value<int>();
			int res = app->PODKLYUCHIT_MPR(KR, MKO, FK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::OTKLYUCHIT_MPR(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_MPR();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VOJTI_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KA = _values.at(0).value<int>();
			int KP = _values.at(1).value<int>();
			int SI = _values.at(2).value<int>();
			int PK = _values.at(3).value<int>();
			int KD = _values.at(4).value<int>();
			int NS = _values.at(5).value<int>();
			int PKOI = _values.at(6).value<int>();
			int KKK = _values.at(7).value<int>();
			int res = app->VOJTI_SINXR(KA, KP, SI, PK, KD, NS, PKOI, KKK);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KPI_MCA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KANAL = _values.at(0).value<int>();
			int KD = _values.at(1).value<int>();
			int VI = _values.at(2).value<int>();
			int CHSKPI = _values.at(3).value<int>();
			int RKN = _values.at(4).value<int>();
			int PKPI2 = _values.at(5).value<int>();
			QVariantList KPI1 = _values.at(6).value<QVariantList>();
			int res = app->VYDAT_KPI_MCA(KANAL, KD, VI, CHSKPI, RKN, PKPI2, KPI1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::REZHIM_PRIEMA_MCA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int res = app->REZHIM_PRIEMA_MCA(REZHIM);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZAVERSHENIE_SEANSA_MPSH(QVariantList& _values)
	{
		try
		{
			int res = app->ZAVERSHENIE_SEANSA_MPSH();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ZADANIE_RAB_KA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KA = _values.at(0).value<int>();
			int SI = _values.at(1).value<int>();
			int res = app->ZADANIE_RAB_KA(KA, SI);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYBOR_UST_UPR_MPSH_MPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString UST = _values.at(0).value<QString>();
			int res = app->VYBOR_UST_UPR_MPSH_MPR(UST);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYBOR_UST_UPR_IBEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString UST = _values.at(0).value<QString>();
			int res = app->VYBOR_UST_UPR_IBEP(UST);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::UST_SIGNAL_MPSH_MPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString UST = _values.at(0).value<QString>();
			int KR = _values.at(1).value<int>();
			QString SIGNAL = _values.at(2).value<QString>();
			int res = app->UST_SIGNAL_MPSH_MPR(UST, KR, SIGNAL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SNYAT_SIGNAL_MPSH_MPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString UST = _values.at(0).value<QString>();
			int KR = _values.at(1).value<int>();
			QString SIGNAL = _values.at(2).value<QString>();
			int res = app->SNYAT_SIGNAL_MPSH_MPR(UST, KR, SIGNAL);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::SCHIT_SOST_LINIJ_MPSH_MPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString UST = _values.at(0).value<QString>();
			int KR = _values.at(1).value<int>();
			int res = app->SCHIT_SOST_LINIJ_MPSH_MPR(UST, KR);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::VYDAT_KMD_MPSH_MPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int ADR = _values.at(0).value<int>();
			int PODADR = _values.at(1).value<int>();
			QString NAPR = _values.at(2).value<QString>();
			int CHSD = _values.at(3).value<int>();
			QVariantList SD1 = _values.at(4).value<QVariantList>();
			int res = app->VYDAT_KMD_MPSH_MPR(ADR, PODADR, NAPR, CHSD, SD1);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::slotWaitMsg(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KS = _values.at(0).value<int>();
			int chan = _values.at(1).value<int>();
			QVariantList data = _values.at(2).value<QVariantList>();
			int os = _values.at(3).value<int>();
			app->slotWaitMsg(KS, chan, data, os);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::slotIBEPIncl(QVariantList& _values)
	{
		try
		{
			app->slotIBEPIncl();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::ExecuteASNCmd(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int cmd = _values.at(0).value<int>();
			QString str = _values.at(1).value<QString>();
			app->ExecuteASNCmd(cmd, str);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::Interupt(QVariantList& _values)
	{
		try
		{
			app->Interupt();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::getStatus(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)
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
	QVariant comapp1_Socket_RPC_SLOT_Object::connect_mbk07(QVariantList& _values)
	{
		try
		{
			bool res = app->connect_mbk07();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::connect_ukp(QVariantList& _values)
	{
		try
		{
			bool res = app->connect_ukp();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::disconnect_ukp(QVariantList& _values)
	{
		try
		{
			bool res = app->disconnect_ukp();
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
	QVariant comapp1_Socket_RPC_SLOT_Object::dataFromFrameSlot(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList frame_data = _values.at(0).value<QVariantList>();
			app->dataFromFrameSlot(frame_data);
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
	QVariant comapp1_Socket_RPC_SLOT_Object::Modules(QVariantList& _values)
	{
		return app->QueryTestList();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::NORMA_NPK(QVariantList& _values)
	{
		return app->getNPK();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::MKO_buf(QVariantList& _values)
	{
		return app->QueryMKOBuf();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::prop_OS(QVariantList& _values)
	{
		return app->get_OS();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::prop_EXCHANGE_FLAG(QVariantList& _values)
	{
		return app->get_exchange_flag();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::prop_TBV(QVariantList& _values)
	{
		return app->get_bv();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::prop_UTC(QVariantList& _values)
	{
		return app->get_utc();
	}
	QVariant comapp1_Socket_RPC_SLOT_Object::Ab_Imitators(QVariantList& _values)
	{
		return app->getAbImitatorsList();
	}

