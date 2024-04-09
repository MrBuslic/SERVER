#ifndef COMAPP1_SOCKET_RPC_H
#define COMAPP1_SOCKET_RPC_H

#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>
#include "application.h"

#include <QWidget>
#include <QTextEdit>
#include <QWaitCondition>

#include "rpc_loger.h"
#include "socket_rpc.h"
class comapp1_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SIGNAL_Object();
	~comapp1_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MApplication* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
	void imitInfUpdated(QVariantList new_cbk_inf, int inf_type);
	void stopSendFrameInf();
	void changeIbepStatus(QString state_str);
	void kpiSend();
	void timeStamp(QString& tim_str);
	void dataReady();
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message, int msgType);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();
	void NPKError(int code, QString msg);
	void AbImitatorsListUpdate(QVariantList ab_list);
	void hasNewTdData(QVariantList data);

	void send_signal_slot(QByteArray* _arr);
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	void send_signal_func(QByteArray* _arr);
	QTcpSocket* rpc_socket;
	QMutex signal_mutex;
	MApplication* app;
	static int obj_num;
	static int call_number;
	QMap<QString, std::shared_ptr<SignalData> > data_map;
};


class comapp1_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<comapp1_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class comapp1_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SIGNAL_Thread();
	void set_app(MApplication* _app)
	{
		app = _app;
	}
	void set_params(QString _conn_ip, int _conn_port)
	{
		conn_ip = _conn_ip;
		conn_port = _conn_port;
	}
	void run();
private:
	comapp1_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class comapp1_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~comapp1_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (comapp1_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant set_imit_inf_schbk(QVariantList& _values);
	QVariant set_imit_inf_cbk(QVariantList& _values);
	QVariant get_imit_kvit_word(QVariantList& _values);
	QVariant SetNPKError(QVariantList& _values);
	QVariant WaitTPOError(QVariantList& _values);
	QVariant SetAIError(QVariantList& _values);
	QVariant stopWorking(QVariantList& _values);
	QVariant is_alive(QVariantList& _values);
	QVariant keepClientAlive(QVariantList& _values);
	QVariant time_stamp(QVariantList& _values);
	QVariant toProtocol(QVariantList& _values);
	QVariant toLog(QVariantList& _values);
	QVariant changeStatusFunc(QVariantList& _values);
	QVariant TestModules(QVariantList& _values);
	QVariant SetDepModules(QVariantList& _values);
	QVariant ReconfigModules(QVariantList& _values);
	QVariant TestAllModules(QVariantList& _values);
	QVariant BV_OnboardTimeSlot(QVariantList& _values);
	QVariant getXML(QVariantList& _values);
	QVariant VYDAT_KOMANDU_V_MBK07(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_PI8(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_VTF(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_IM(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_VXOD(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_LIT(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_PI8BRTK(QVariantList& _values);
	QVariant USTANOVIT_KPRM_LIT(QVariantList& _values);
	QVariant SBROS_KOD_DEKOD_RM_MBK07(QVariantList& _values);
	QVariant USTANOVIT_MOSHHNOST_KPRD(QVariantList& _values);
	QVariant USTANOVIT_USTROJSTVO_KPI(QVariantList& _values);
	QVariant USTANOVIT_USTROJSTVO_IK(QVariantList& _values);
	QVariant PODKLYUCHIT_KPRD_VXOD(QVariantList& _values);
	QVariant IMYA_DISKA_KPRD(QVariantList& _values);
	QVariant SFORMIROVAT_LITERY_KPRD(QVariantList& _values);
	QVariant USTANOVIT_KPRD_CHASTOTA(QVariantList& _values);
	QVariant USTANOVIT_RM_MBK07_PI15(QVariantList& _values);
	QVariant MKPA_KSH(QVariantList& _values);
	QVariant MKPA_OU(QVariantList& _values);
	QVariant MKPA_AB(QVariantList& _values);
	QVariant MKPA_UDAL_AB(QVariantList& _values);
	QVariant SAMOKONTROL_MKPA_RK1(QVariantList& _values);
	QVariant SAMOKONTROL_MKPA_RK2(QVariantList& _values);
	QVariant PODKL_ATTEN_VXOD(QVariantList& _values);
	QVariant UST_ATTEN_OSL(QVariantList& _values);
	QVariant UST_PRED_MOSHH(QVariantList& _values);
	QVariant IZMER_MOSHH_MVI(QVariantList& _values);
	QVariant VKLYUCHIT_BECH(QVariantList& _values);
	QVariant VYDAT_DIR(QVariantList& _values);
	QVariant ZADAT_DANNYE(QVariantList& _values);
	QVariant ZADAT_DANNYE_OS(QVariantList& _values);
	QVariant USTANOVIT_OBMEN_MKO(QVariantList& _values);
	QVariant USTANOVIT_LINIYA_MKO(QVariantList& _values);
	QVariant USTANOVIT_ISKAZHENIYA_MKO(QVariantList& _values);
	QVariant SNYAT_ISKAZHENIYA_MKO(QVariantList& _values);
	QVariant USTANOVIT_VREMYA_OTVETA(QVariantList& _values);
	QVariant ZAPIS_AB_NEP(QVariantList& _values);
	QVariant ZAPIS_AB_NEP_FAJL(QVariantList& _values);
	QVariant CHTENIE_AB_NEP(QVariantList& _values);
	QVariant VYDAT_OU_NEP(QVariantList& _values);
	QVariant VYDAT_NEP_SP(QVariantList& _values);
	QVariant VYDAT_NEP_KOM(QVariantList& _values);
	QVariant ZAPIS_AB_TPO(QVariantList& _values);
	QVariant CHTENIE_AB_TPO(QVariantList& _values);
	QVariant VYDAT_OU_TPO(QVariantList& _values);
	QVariant VYDAT_TPO_SP(QVariantList& _values);
	QVariant VYDAT_TPO_KOM(QVariantList& _values);
	QVariant NOMER_KU(QVariantList& _values);
	QVariant IMYA_KU(QVariantList& _values);
	QVariant ZADAT_NAPRYAZHENIE(QVariantList& _values);
	QVariant PEREZAGRUZIT_MONITOR(QVariantList& _values);
	QVariant PODKL_KPA_ASN(QVariantList& _values);
	QVariant VYPOLNIT_KPA_ASN(QVariantList& _values);
	QVariant OTKLYUCHIT_KPA_ASN(QVariantList& _values);
	QVariant VKLYUCHIT_MBK02(QVariantList& _values);
	QVariant VYKLYUCHIT_MBK02(QVariantList& _values);
	QVariant VKLYUCHIT_14R732(QVariantList& _values);
	QVariant VYKLYUCHIT_FM_14R732(QVariantList& _values);
	QVariant USTANOVIT_MBK02_LITERA(QVariantList& _values);
	QVariant VKLYUCHIT_ASN(QVariantList& _values);
	QVariant VYKLYUCHIT_ASN(QVariantList& _values);
	QVariant VKLYUCHIT_MBK04(QVariantList& _values);
	QVariant VYKLYUCHIT_MBK04(QVariantList& _values);
	QVariant VKLYUCHIT_LKA05(QVariantList& _values);
	QVariant VYKLYUCHIT_FM_LKA05(QVariantList& _values);
	QVariant VKLYUCHIT_14R733(QVariantList& _values);
	QVariant VYKLYUCHIT_14R733(QVariantList& _values);
	QVariant VKLYUCHIT_MBK07(QVariantList& _values);
	QVariant VYKLYUCHIT_MBK07(QVariantList& _values);
	QVariant VKLYUCHIT_BUP_AFS(QVariantList& _values);
	QVariant VYKLYUCHIT_BUP_AFS(QVariantList& _values);
	QVariant USTANOVIT_MBK07_LIT(QVariantList& _values);
	QVariant USTANOVIT_MBK04_PI15(QVariantList& _values);
	QVariant USTANOVIT_MBK04_PI8(QVariantList& _values);
	QVariant USTANOVIT_MBK04_VTF(QVariantList& _values);
	QVariant USTANOVIT_14R733_PI15(QVariantList& _values);
	QVariant USTANOVIT_14R733_PI8(QVariantList& _values);
	QVariant USTANOVIT_14R733_VTF(QVariantList& _values);
	QVariant USTANOVIT_MBK07_PI15(QVariantList& _values);
	QVariant USTANOVIT_MBK07_PI8(QVariantList& _values);
	QVariant USTANOVIT_MBK07_VTF(QVariantList& _values);
	QVariant USTANOVIT_MBK07_IM(QVariantList& _values);
	QVariant USTANOVIT_MBK07_VYXOD(QVariantList& _values);
	QVariant NOMER_OK(QVariantList& _values);
	QVariant IMYA_OK(QVariantList& _values);
	QVariant KONTROL_OK(QVariantList& _values);
	QVariant USTANOVIT_OK(QVariantList& _values);
	QVariant KONTROL_OK_MKO(QVariantList& _values);
	QVariant CHTENIE_OK_MKO(QVariantList& _values);
	QVariant USTANOVIT_NPK_OK_MON(QVariantList& _values);
	QVariant SNYAT_NPK_OK_MON(QVariantList& _values);
	QVariant USTANOVIT_NPK_KOMAND(QVariantList& _values);
	QVariant SNYAT_NPK_KOMAND(QVariantList& _values);
	QVariant CIKLOGRAMMA_SBROS_BV(QVariantList& _values);
	QVariant OZHIDANIE_BV(QVariantList& _values);
	QVariant CIKLOGRAMMA_KONTROL(QVariantList& _values);
	QVariant CIKLOGRAMMA_STOP(QVariantList& _values);
	QVariant CIKLOGRAMMA_OPROS(QVariantList& _values);
	QVariant CIKLOGRAMMA_SOOBSHHENIYA(QVariantList& _values);
	QVariant CIKLOGRAMMA_SHAGI_OPROS(QVariantList& _values);
	QVariant CIKLOGRAMMA_BLOK_OPROS(QVariantList& _values);
	QVariant KONTROL_OKK(QVariantList& _values);
	QVariant KONTROL_OK_CO(QVariantList& _values);
	QVariant CHTENIE_OK(QVariantList& _values);
	QVariant KONTROL_OKK_CO(QVariantList& _values);
	QVariant CHTENIE_OKK(QVariantList& _values);
	QVariant CHTENIE_OK_CO(QVariantList& _values);
	QVariant CHTENIE_OKK_CO(QVariantList& _values);
	QVariant CHTENIE_ARU_MBK02(QVariantList& _values);
	QVariant CHTENIE_OKA_MBK07(QVariantList& _values);
	QVariant KONTROL_OKA_MBK07(QVariantList& _values);
	QVariant KONTROL_OKA_BECH_E(QVariantList& _values);
	QVariant KONTROL_KIAK(QVariantList& _values);
	QVariant KONTROL_KIAK_NEP(QVariantList& _values);
	QVariant KONTROL_ZAPROS(QVariantList& _values);
	QVariant KONTROL_ZAPROS0(QVariantList& _values);
	QVariant KONTROL_ZAPROS5(QVariantList& _values);
	QVariant KONTROL_SM(QVariantList& _values);
	QVariant KONTROL_FSHV(QVariantList& _values);
	QVariant KONTROL_FINIK(QVariantList& _values);
	QVariant KONTROL_OS(QVariantList& _values);
	QVariant KONTROL_SD(QVariantList& _values);
	QVariant KONTROL_NET_OS(QVariantList& _values);
	QVariant RAZRESHIT_PRERYV(QVariantList& _values);
	QVariant VYDAT_PRERYV(QVariantList& _values);
	QVariant PODKLYUCHIT_VYX_BRTK(QVariantList& _values);
	QVariant KONTROL_VYX_BRTK(QVariantList& _values);
	QVariant KONTR_SINXR_BKOI(QVariantList& _values);
	QVariant KONTROL_TM_CBK(QVariantList& _values);
	QVariant KONTROL_TM_14R732(QVariantList& _values);
	QVariant KONTROL_TM_14R733(QVariantList& _values);
	QVariant KONTROL_TM_ONA(QVariantList& _values);
	QVariant KONTROL_GSCH_14R733(QVariantList& _values);
	QVariant KONTROL_NALICHIYA_GSCH(QVariantList& _values);
	QVariant REZHIM_ZAPROS6(QVariantList& _values);
	QVariant KONTROL_TERMODATCHIKOV(QVariantList& _values);
	QVariant KONTROL_TD_BSDK(QVariantList& _values);
	QVariant KONTROL_TD_UKP(QVariantList& _values);
	QVariant KONTROL_NAGREVATELEJ(QVariantList& _values);
	QVariant KONTROL_TD_BAO(QVariantList& _values);
	QVariant ZADAT_TIP_BAO(QVariantList& _values);
	QVariant KONTROL_ANALOGOVYX_TD(QVariantList& _values);
	QVariant VKLYUCHIT_REG_SP13(QVariantList& _values);
	QVariant OTKLYUCHIT_REG_SP13(QVariantList& _values);
	QVariant USTANOVIT_REZHIM_KPI(QVariantList& _values);
	QVariant USTANOVIT_SKOROST_KPI(QVariantList& _values);
	QVariant USTANOVIT_DLINA_KPI(QVariantList& _values);
	QVariant USTANOVIT_ISKAZHENIE_KPI(QVariantList& _values);
	QVariant USTANOVIT_NORMA_KPI(QVariantList& _values);
	QVariant USTANOVIT_NKL_SINXR(QVariantList& _values);
	QVariant USTANOVIT_NKP_SINXR(QVariantList& _values);
	QVariant USTANOVIT_NVS_SINXR(QVariantList& _values);
	QVariant USTANOVIT_SCHZK_SINXR(QVariantList& _values);
	QVariant USTANOVIT_NK_KPI(QVariantList& _values);
	QVariant AVTO_SINXR(QVariantList& _values);
	QVariant USTANOVIT_PK1(QVariantList& _values);
	QVariant USTANOVIT_PK2(QVariantList& _values);
	QVariant PEREDAT_PK1(QVariantList& _values);
	QVariant PEREDAT_PK2(QVariantList& _values);
	QVariant KONTROL_KPI1(QVariantList& _values);
	QVariant KONTROL_KPI2(QVariantList& _values);
	QVariant KONTROL_NET_SCHZK(QVariantList& _values);
	QVariant KONTROL_NET_KPI(QVariantList& _values);
	QVariant KONTROL_KPI2_DINAMIKA(QVariantList& _values);
	QVariant KONTROL_RKN(QVariantList& _values);
	QVariant VYDAT_VX1_RKN(QVariantList& _values);
	QVariant VYDAT_KPRD(QVariantList& _values);
	QVariant VYDAT_KPI_NEPRER(QVariantList& _values);
	QVariant VYDAT_KPI(QVariantList& _values);
	QVariant VYDAT_KPI_TEXN(QVariantList& _values);
	QVariant KONFIG_PAUZA_KPRD(QVariantList& _values);
	QVariant CHTENIE_PARAMETROV_KPI(QVariantList& _values);
	QVariant CHTENIE_PARAMETROV_SINXR(QVariantList& _values);
	QVariant CHTENIE_NK(QVariantList& _values);
	QVariant KONTROL_CBK(QVariantList& _values);
	QVariant CHT_CBK(QVariantList& _values);
	QVariant VVOD_CBK(QVariantList& _values);
	QVariant VVOD_CBK_MKO_VM(QVariantList& _values);
	QVariant VVOD_CBK_MKO_VM_MMO(QVariantList& _values);
	QVariant SRAVNIT_CBK(QVariantList& _values);
	QVariant STERET_CBK(QVariantList& _values);
	QVariant VKLYUCHIT_VM_CBK(QVariantList& _values);
	QVariant VYKLYUCHIT_VM_CBK(QVariantList& _values);
	QVariant ZAMENA_VM_MKO(QVariantList& _values);
	QVariant ZHDAT_SOOBSHHENIE_CBK(QVariantList& _values);
	QVariant POLUCHIT_KONFIG_CBK(QVariantList& _values);
	QVariant REKONFIG_CBK(QVariantList& _values);
	QVariant IZMENIT_ZAGRUZCHIK_CBK(QVariantList& _values);
	QVariant SCHITAT_ZAGRUZCHIK_CBK(QVariantList& _values);
	QVariant PUSK_NARABOTKI(QVariantList& _values);
	QVariant PUSK(QVariantList& _values);
	QVariant PUSK_TAJMER(QVariantList& _values);
	QVariant OSTANOV(QVariantList& _values);
	QVariant OSTANOV_NARABOTKI(QVariantList& _values);
	QVariant OZHIDANIE(QVariantList& _values);
	QVariant OBNULENIE_SCHETCHIKA(QVariantList& _values);
	QVariant CHTENIE_SCHETCHIKA(QVariantList& _values);
	QVariant USTANOVIT_NPK_MKO(QVariantList& _values);
	QVariant USTANOVIT_NPK_MKO_OS(QVariantList& _values);
	QVariant SNYAT_NPK_MKO(QVariantList& _values);
	QVariant DA_NPK_MKO(QVariantList& _values);
	QVariant NET_NPK_MKO(QVariantList& _values);
	QVariant POLUCHIT_SD_NPK_MKO(QVariantList& _values);
	QVariant POLUCHIT_VSE_SD_NPK_MKO(QVariantList& _values);
	QVariant VKLYUCHIT_NI(QVariantList& _values);
	QVariant VYKLYUCHIT_NI(QVariantList& _values);
	QVariant VKLYUCHIT_NI_BKOI(QVariantList& _values);
	QVariant VYKLYUCHIT_NI_BKOI(QVariantList& _values);
	QVariant PODKLYUCHIT_NI(QVariantList& _values);
	QVariant OTKLYUCHIT_NI(QVariantList& _values);
	QVariant VKLYUCHIT_S_14R732(QVariantList& _values);
	QVariant VKLYUCHIT_S_LKA_14R733(QVariantList& _values);
	QVariant OTKLYUCHIT_S_14R732(QVariantList& _values);
	QVariant OTKLYUCHIT_S_LKA_14R733(QVariantList& _values);
	QVariant VKLYUCHIT_RBSH_14R733(QVariantList& _values);
	QVariant OTKLYUCHIT_RBSH_14R733(QVariantList& _values);
	QVariant VKLYUCHIT_S_CBK(QVariantList& _values);
	QVariant OTKLYUCHIT_S_CBK(QVariantList& _values);
	QVariant ZAZHAT_CBK(QVariantList& _values);
	QVariant ZAZHAT_CBK_VM(QVariantList& _values);
	QVariant VYDAT_KU_S_MCA(QVariantList& _values);
	QVariant VYDAT_KU_S(QVariantList& _values);
	QVariant USTANOVIT_IMIT_SP(QVariantList& _values);
	QVariant PARAMETRY_IMIT_SP(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_SP(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_SP(QVariantList& _values);
	QVariant USTANOVIT_SCHBK(QVariantList& _values);
	QVariant USTANOVIT_SCHBI(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_SCHBK(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_SCHBK(QVariantList& _values);
	QVariant USTANOVIT_IMIT_KVIT(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_KVIT(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_KVIT(QVariantList& _values);
	QVariant USTANOVIT_IMIT_INF_CBK(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_INF_CBK(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_INF_CBK(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_KADR_TAKTY(QVariantList& _values);
	QVariant PEREDAT_MASSIVY_BKOI(QVariantList& _values);
	QVariant OCHISTIT_MASSIVY_BKOI(QVariantList& _values);
	QVariant SOSTOYANIE_IMIT_BKOI(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_BKOI(QVariantList& _values);
	QVariant VYKLYUCHIT_IMIT_BKOI(QVariantList& _values);
	QVariant VKLYUCHIT_CIKLICHESKIJ_OPROS(QVariantList& _values);
	QVariant VYKLYUCHIT_CIKLICHESKIJ_OPROS(QVariantList& _values);
	QVariant USTANOVIT_NPK_PR(QVariantList& _values);
	QVariant SNYAT_NPK_PR(QVariantList& _values);
	QVariant USTANOVIT_NPK_ZAMYK(QVariantList& _values);
	QVariant SNYAT_NPK_ZAMYK(QVariantList& _values);
	QVariant USTANOVIT_NPK_MKO1(QVariantList& _values);
	QVariant SNYAT_NPK_MKO1(QVariantList& _values);
	QVariant USTANOVIT_NPK_OK(QVariantList& _values);
	QVariant SNYAT_NPK_OK(QVariantList& _values);
	QVariant USTANOVIT_NPK_CBK(QVariantList& _values);
	QVariant SNYAT_NPK_CBK(QVariantList& _values);
	QVariant PODKLYUCHIT_IMIT_TPO(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_TPO(QVariantList& _values);
	QVariant ZAPUSTIT_IMIT_TPO(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_TPO(QVariantList& _values);
	QVariant ZADAT_PAUZA_IMIT_TPO(QVariantList& _values);
	QVariant ZADAT_PRERYV_IMIT_TPO(QVariantList& _values);
	QVariant OCHISTIT_IMIT_TPO(QVariantList& _values);
	QVariant PODKLYUCHIT_IMIT_SPO_BU(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_SPO_BU(QVariantList& _values);
	QVariant ZAPUSTIT_IMIT_SPO_BU(QVariantList& _values);
	QVariant ZADAT_CHTENIE_IMIT_SPO_BU(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_SPO_BU(QVariantList& _values);
	QVariant ZADAT_PAUZA_IMIT_SPO_BU(QVariantList& _values);
	QVariant ZADAT_PRERYV_IMIT_SPO_BU(QVariantList& _values);
	QVariant OCHISTIT_IMIT_SPO_BU(QVariantList& _values);
	QVariant PODKLYUCHIT_IMIT_AB(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_AB(QVariantList& _values);
	QVariant ZAPUSTIT_IMIT_AB(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_AB(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_AB_BV(QVariantList& _values);
	QVariant ZADAT_PAUZA_IMIT_AB(QVariantList& _values);
	QVariant OCHISTIT_IMIT_AB(QVariantList& _values);
	QVariant OBNARUZHIT_AB(QVariantList& _values);
	QVariant IMITACIYA_UKP(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_UKP(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_UKP_FAJL(QVariantList& _values);
	QVariant OPROS_IMIT_UKP(QVariantList& _values);
	QVariant IGNOR_VREMYA_UKP(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_AB_OS(QVariantList& _values);
	QVariant ZADAT_DANNYE_IMIT_AB_OS_BV(QVariantList& _values);
	QVariant STARAYA_IMITACIYA_UKP(QVariantList& _values);
	QVariant VYDAT_SK(QVariantList& _values);
	QVariant VYDAT_KU(QVariantList& _values);
	QVariant VYDAT_KU_VCH(QVariantList& _values);
	QVariant VYDAT_MASSIV_KU_VCH(QVariantList& _values);
	QVariant REZHIM_KOMAND_VCH(QVariantList& _values);
	QVariant USTANOVIT_FORMAT_KOMAND(QVariantList& _values);
	QVariant UST_BV(QVariantList& _values);
	QVariant UST_BV_VCH(QVariantList& _values);
	QVariant STOP_BV(QVariantList& _values);
	QVariant PUSK_BV(QVariantList& _values);
	QVariant ZAP_M(QVariantList& _values);
	QVariant UE_M(QVariantList& _values);
	QVariant UN_M(QVariantList& _values);
	QVariant CHT_PZU(QVariantList& _values);
	QVariant CHT_OZU(QVariantList& _values);
	QVariant CHT_M(QVariantList& _values);
	QVariant KU_F4(QVariantList& _values);
	QVariant VS_MCA(QVariantList& _values);
	QVariant REAL_MIP(QVariantList& _values);
	QVariant ZAP_CHKU(QVariantList& _values);
	QVariant UE_CHKU(QVariantList& _values);
	QVariant UN_CHKU(QVariantList& _values);
	QVariant ZAP_ABN(QVariantList& _values);
	QVariant ZAP_CHIS(QVariantList& _values);
	QVariant ZAP_CHKO(QVariantList& _values);
	QVariant ZAP_CHKD(QVariantList& _values);
	QVariant MIP(QVariantList& _values);
	QVariant ZAP_CHMP(QVariantList& _values);
	QVariant UST_0_BV(QVariantList& _values);
	QVariant UST_UTC(QVariantList& _values);
	QVariant ISX_VV_VS(QVariantList& _values);
	QVariant CHT_AB(QVariantList& _values);
	QVariant ZAP_AB(QVariantList& _values);
	QVariant MCHT_AB(QVariantList& _values);
	QVariant MZAP_AB(QVariantList& _values);
	QVariant ZAP_CHMBO(QVariantList& _values);
	QVariant ZAP_CHMBR(QVariantList& _values);
	QVariant VK_ZAP(QVariantList& _values);
	QVariant VKO_ZAP(QVariantList& _values);
	QVariant VK_STIR(QVariantList& _values);
	QVariant VK_STIR_ADR(QVariantList& _values);
	QVariant VK_STIR_KMD(QVariantList& _values);
	QVariant VK_STIR_VSE(QVariantList& _values);
	QVariant _CHT_PZU(QVariantList& _values);
	QVariant _CHT_OZU(QVariantList& _values);
	QVariant _CHT_M(QVariantList& _values);
	QVariant _KU_F4(QVariantList& _values);
	QVariant _VS_MCA(QVariantList& _values);
	QVariant _REAL_MIP(QVariantList& _values);
	QVariant _ZAP_CHKU(QVariantList& _values);
	QVariant _UE_CHKU(QVariantList& _values);
	QVariant _UN_CHKU(QVariantList& _values);
	QVariant _ZAP_ABN(QVariantList& _values);
	QVariant _ZAP_CHIS(QVariantList& _values);
	QVariant _ZAP_CHKO(QVariantList& _values);
	QVariant _ZAP_CHKD(QVariantList& _values);
	QVariant _MIP(QVariantList& _values);
	QVariant _ZAP_CHMP(QVariantList& _values);
	QVariant _UST_0_BV(QVariantList& _values);
	QVariant _UST_UTC(QVariantList& _values);
	QVariant _CHT_AB(QVariantList& _values);
	QVariant _ZAP_AB(QVariantList& _values);
	QVariant _ZAP_CHMBO(QVariantList& _values);
	QVariant _ZAP_CHMBR(QVariantList& _values);
	QVariant _RAZRESH_MIP(QVariantList& _values);
	QVariant _ZAPRET_MIP(QVariantList& _values);
	QVariant _OTKL_VM_CBK(QVariantList& _values);
	QVariant _VK_ZAP(QVariantList& _values);
	QVariant _VKO_ZAP(QVariantList& _values);
	QVariant _VK_STIR(QVariantList& _values);
	QVariant _VK_STIR_ADR(QVariantList& _values);
	QVariant _VK_STIR_KMD(QVariantList& _values);
	QVariant _VK_STIR_VSE(QVariantList& _values);
	QVariant _UST_BV(QVariantList& _values);
	QVariant CHT_PZU_VCH(QVariantList& _values);
	QVariant CHT_OZU_VCH(QVariantList& _values);
	QVariant CHT_M_VCH(QVariantList& _values);
	QVariant KU_F4_VCH(QVariantList& _values);
	QVariant VS_MCA_VCH(QVariantList& _values);
	QVariant REAL_MIP_VCH(QVariantList& _values);
	QVariant ZAP_CHKU_VCH(QVariantList& _values);
	QVariant UE_CHKU_VCH(QVariantList& _values);
	QVariant UN_CHKU_VCH(QVariantList& _values);
	QVariant ZAP_ABN_VCH(QVariantList& _values);
	QVariant ZAP_CHIS_VCH(QVariantList& _values);
	QVariant ZAP_CHKO_VCH(QVariantList& _values);
	QVariant ZAP_CHKD_VCH(QVariantList& _values);
	QVariant MIP_VCH(QVariantList& _values);
	QVariant ZAP_CHMP_VCH(QVariantList& _values);
	QVariant UST_0_BV_VCH(QVariantList& _values);
	QVariant UST_UTC_VCH(QVariantList& _values);
	QVariant CHT_AB_VCH(QVariantList& _values);
	QVariant ZAP_AB_VCH(QVariantList& _values);
	QVariant ZAP_CHMBO_VCH(QVariantList& _values);
	QVariant ZAP_CHMBR_VCH(QVariantList& _values);
	QVariant RAZRESH_MIP(QVariantList& _values);
	QVariant RAZRESH_MIP_VCH(QVariantList& _values);
	QVariant ZAPRET_MIP(QVariantList& _values);
	QVariant ZAPRET_MIP_VCH(QVariantList& _values);
	QVariant OTKL_VM_CBK(QVariantList& _values);
	QVariant OTKL_VM_CBK_VCH(QVariantList& _values);
	QVariant VK_ZAP_VCH(QVariantList& _values);
	QVariant VKO_ZAP_VCH(QVariantList& _values);
	QVariant VK_STIR_VCH(QVariantList& _values);
	QVariant VK_STIR_ADR_VCH(QVariantList& _values);
	QVariant VK_STIR_KMD_VCH(QVariantList& _values);
	QVariant VK_STIR_VSE_VCH(QVariantList& _values);
	QVariant PERIOD_TOKA_UTECHKI(QVariantList& _values);
	QVariant VKL_KONTROL_TOKA_UTECHKI(QVariantList& _values);
	QVariant OTKL_KONTROL_TOKA_UTECHKI(QVariantList& _values);
	QVariant PODKL_K_CVK(QVariantList& _values);
	QVariant OTKL_CVK(QVariantList& _values);
	QVariant SNYAT_NPK_MOSHH(QVariantList& _values);
	QVariant USTANOVIT_NPK_IZOLYACII(QVariantList& _values);
	QVariant SNYAT_NPK_IZOLYACII(QVariantList& _values);
	QVariant PODKLYUCHIT_MPSH(QVariantList& _values);
	QVariant OTKLYUCHIT_MPSH(QVariantList& _values);
	QVariant PODKLYUCHIT_MPR(QVariantList& _values);
	QVariant OTKLYUCHIT_MPR(QVariantList& _values);
	QVariant VOJTI_SINXR(QVariantList& _values);
	QVariant VYDAT_KPI_MCA(QVariantList& _values);
	QVariant REZHIM_PRIEMA_MCA(QVariantList& _values);
	QVariant ZAVERSHENIE_SEANSA_MPSH(QVariantList& _values);
	QVariant ZADANIE_RAB_KA(QVariantList& _values);
	QVariant VYBOR_UST_UPR_MPSH_MPR(QVariantList& _values);
	QVariant VYBOR_UST_UPR_IBEP(QVariantList& _values);
	QVariant UST_SIGNAL_MPSH_MPR(QVariantList& _values);
	QVariant SNYAT_SIGNAL_MPSH_MPR(QVariantList& _values);
	QVariant SCHIT_SOST_LINIJ_MPSH_MPR(QVariantList& _values);
	QVariant VYDAT_KMD_MPSH_MPR(QVariantList& _values);
	QVariant slotWaitMsg(QVariantList& _values);
	QVariant slotIBEPIncl(QVariantList& _values);
	QVariant ExecuteASNCmd(QVariantList& _values);
	QVariant Interupt(QVariantList& _values);
	QVariant getStatus(QVariantList& _values);
	QVariant connect_to_monitor(QVariantList& _values);
	QVariant connect_mbk07(QVariantList& _values);
	QVariant connect_ukp(QVariantList& _values);
	QVariant disconnect_ukp(QVariantList& _values);
	QVariant dataFromFrameSlot(QVariantList& _values);
	QVariant Modules(QVariantList& _values);
	QVariant NORMA_NPK(QVariantList& _values);
	QVariant MKO_buf(QVariantList& _values);
	QVariant prop_OS(QVariantList& _values);
	QVariant prop_EXCHANGE_FLAG(QVariantList& _values);
	QVariant prop_TBV(QVariantList& _values);
	QVariant prop_UTC(QVariantList& _values);
	QVariant Ab_Imitators(QVariantList& _values);
public slots:
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	OPERATORS_MAP operators_map;
	QTcpSocket* rpc_socket;
	MApplication* app;
	bool with_return;
	static int obj_num;
};

class comapp1_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<comapp1_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<comapp1_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class comapp1_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<comapp1_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class comapp1_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	comapp1_Socket_RPC_SLOT_Server_Thread();
	void set_app(MApplication* _app)
	{
		app = _app;
	}
	void set_params(QString _conn_ip, int _conn_port)
	{
		conn_ip = _conn_ip;
		conn_port = _conn_port;
	}
	void run();
private:
	comapp1_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
