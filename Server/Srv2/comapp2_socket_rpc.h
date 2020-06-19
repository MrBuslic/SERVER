#ifndef COMAPP2_SOCKET_RPC_H
#define COMAPP2_SOCKET_RPC_H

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
class comapp2_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SIGNAL_Object();
	~comapp2_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MApplication* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
	void u_utechki_fail(double v);
	void u_utechki_current(double v, double u_et);
	void resistMeasureErr();
	void resistChanged(double Rp, double Rm, double et_p, double et_m);
	void imitInfUpdated(QVariantList new_cbk_inf, int inf_type);
	void timeStamp(QString& tim_str);
	void dataReady();
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message, int message_type);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void client_list_updated(QStringList addr_list);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();
	void NPKError(int code, QString msg);
	void kp100_u(double u);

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


class comapp2_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<comapp2_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class comapp2_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SIGNAL_Thread();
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
	comapp2_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class comapp2_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~comapp2_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (comapp2_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant set_i_ctrl(QVariantList& _values);
	QVariant SetNPKError(QVariantList& _values);
	QVariant WaitTPOError(QVariantList& _values);
	QVariant SetAIError(QVariantList& _values);
	QVariant stopWorking(QVariantList& _values);
	QVariant is_alive(QVariantList& _values);
	QVariant keepClientAlive(QVariantList& _values);
	QVariant time_stamp(QVariantList& _values);
	QVariant changeStatusFunc(QVariantList& _values);
	QVariant TestModules(QVariantList& _values);
	QVariant SetDepModules(QVariantList& _values);
	QVariant ReconfigModules(QVariantList& _values);
	QVariant TestAllModules(QVariantList& _values);
	QVariant getXML(QVariantList& _values);
	QVariant VREMYA_TEST1003(QVariantList& _values);
	QVariant SAMOKONTROL_TEST1003(QVariantList& _values);
	QVariant SBROS_TEST1003(QVariantList& _values);
	QVariant PROGRAMMA_TEST1003(QVariantList& _values);
	QVariant PUSK_TEST1003(QVariantList& _values);
	QVariant STOP_TEST1003(QVariantList& _values);
	QVariant ZAPROS_TEST1003(QVariantList& _values);
	QVariant USTANOVIT_NPK_AI(QVariantList& _values);
	QVariant SNYAT_NPK_AI(QVariantList& _values);
	QVariant NACHAT_KONTROL_AI(QVariantList& _values);
	QVariant KONTROL_AI(QVariantList& _values);
	QVariant NACHAT_KONTROL_AI_ADS(QVariantList& _values);
	QVariant KONTROL_AI_ADS(QVariantList& _values);
	QVariant KONTROL_AI_LINIYA(QVariantList& _values);
	QVariant kontrol_ai_local(QVariantList& _values);
	QVariant PRIZNAK_KOM_BKUPI(QVariantList& _values);
	QVariant KONTROL_STYKOVKI_MCA(QVariantList& _values);
	QVariant KONTROL_STYKOVKI_BKUPI(QVariantList& _values);
	QVariant KONTROL_STYKOVKI_PUOP(QVariantList& _values);
	QVariant KONTROL_BS_RX120(QVariantList& _values);
	QVariant NACHAT_KONTROL_PODRYVA(QVariantList& _values);
	QVariant KONTROL_PODRYVA(QVariantList& _values);
	QVariant KONTROL_PIROPATRONOV(QVariantList& _values);
	QVariant KONTROL_PIROPATRONOV_4P(QVariantList& _values);
	QVariant KONTROL_DOZ_BSDK(QVariantList& _values);
	QVariant KONTROL_TM_AFS(QVariantList& _values);
	QVariant KONTROL_TM_BAU(QVariantList& _values);
	QVariant SAMOKONTROL_MKPA_PIRO(QVariantList& _values);
	QVariant KONTROL_CHASTOTY(QVariantList& _values);
	QVariant VKLYUCHIT_IBP(QVariantList& _values);
	QVariant IZMERENIE_NAPRYAZHENIYA_IBP(QVariantList& _values);
	QVariant OTKL_IBP(QVariantList& _values);
	QVariant PODAT_BS_BKUPI(QVariantList& _values);
	QVariant SNYAT_BS_BKUPI(QVariantList& _values);
	QVariant KONTROL_MOSHHNOSTI_BKUPI(QVariantList& _values);
	QVariant KONTROL_IZOLYACII_BKUPI(QVariantList& _values);
	QVariant KONTROL_ZAMYKANIYA_BS(QVariantList& _values);
	QVariant CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList& _values);
	QVariant VKL_OPROS_KP100(QVariantList& _values);
	QVariant VYKL_OPROS_KP100(QVariantList& _values);
	QVariant PODKLYUCHIT_NAGRUZKI_KU(QVariantList& _values);
	QVariant OTKLYUCHIT_NAG_KU(QVariantList& _values);
	QVariant USTANOVIT_POROG_AI(QVariantList& _values);
	QVariant PODAT_BS_UKP_LKA05(QVariantList& _values);
	QVariant SNYAT_BS_UKP_LKA05(QVariantList& _values);
	QVariant IZMERIT_SOPR_UT_KSOI(QVariantList& _values);
	QVariant VYDAT_KU_S_MCA_SH(QVariantList& _values);
	QVariant VYDAT_RKU_S_MCA_SH(QVariantList& _values);
	QVariant N9010A_SBROS_NASTROEK(QVariantList& _values);
	QVariant N9010A_UST_DIAPAZON_CHASTOT(QVariantList& _values);
	QVariant N9010A_UST_POLOSY_CHASTOT(QVariantList& _values);
	QVariant N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA(QVariantList& _values);
	QVariant N9010A_SNIMOK_EKRANA(QVariantList& _values);
	QVariant N9010A_UST_ED_IZMER_VERT_SHKALY(QVariantList& _values);
	QVariant N9010A_IZMERIT_UROVEN_SIGNALA(QVariantList& _values);
	QVariant VKL_KONTROL_SOPR_UTECHKI(QVariantList& _values);
	QVariant OTKL_KONTROL_SOPR_UTECHKI(QVariantList& _values);
	QVariant RAZRESH_KONTROL_SOPR_UTECHKI(QVariantList& _values);
	QVariant VKL_KONTROL_NAPR_UTECHKI(QVariantList& _values);
	QVariant UST_KONTROL_NAPR_UTECHKI(QVariantList& _values);
	QVariant OTKL_KONTROL_NAPR_UTECHKI(QVariantList& _values);
	QVariant RAZRESH_KONTROL_NAPR_UTECHKI(QVariantList& _values);
	QVariant SOXR_SOPR_UTECHKI_PUOP(QVariantList& _values);
	QVariant PARAMETRY_SOPR_UTECHKI(QVariantList& _values);
	QVariant OSCIL_AVTOUSTANOVKA(QVariantList& _values);
	QVariant OSCIL_MASHTAB_GORIZONTALNO(QVariantList& _values);
	QVariant OSCIL_MASHTAB_VERTIKALNO(QVariantList& _values);
	QVariant OSCIL_UROVEN(QVariantList& _values);
	QVariant OSCIL_ODINOCHNYJ_ZAPUSK(QVariantList& _values);
	QVariant OSCIL_SOXRANIT_SIGNAL(QVariantList& _values);
	QVariant OSCIL_ZAXVAT_SXS(QVariantList& _values);
	QVariant OSCIL_SNIMOK_EKRANA(QVariantList& _values);
	QVariant OSCIL_VYBOR_KANALA(QVariantList& _values);
	QVariant OSCIL_STOP_PUSK(QVariantList& _values);
	QVariant OSCIL_NASTR_PO_UMOLCH(QVariantList& _values);
	QVariant OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(QVariantList& _values);
	QVariant SCHITAT_MIN_ZNACH_SOPR_UTECHKI(QVariantList& _values);
	QVariant SCHITAT_MAKS_ZNACH_NAPR_UTECHKI(QVariantList& _values);
	QVariant VKLYUCHIT_STANDART(QVariantList& _values);
	QVariant VYKLYUCHIT_STANDART(QVariantList& _values);
	QVariant KONTROL_Rvx_RM_MBK07(QVariantList& _values);
	QVariant KONTROL_Rvyx_KPRD(QVariantList& _values);
	QVariant ZADAT_IMIT_SP(QVariantList& _values);
	QVariant ZADAT_IMIT_SCHBK(QVariantList& _values);
	QVariant ZADAT_IMIT_SCHBI(QVariantList& _values);
	QVariant ZADAT_IMIT_KVIT(QVariantList& _values);
	QVariant ZADAT_IMIT_INF_CBK(QVariantList& _values);
	QVariant VKLYUCHIT_IMIT_KADR(QVariantList& _values);
	QVariant SOSTOYANIE_IMIT_KADR(QVariantList& _values);
	QVariant OTKLYUCHIT_IMIT_KADR(QVariantList& _values);
	QVariant OCHISTIT_IMIT_KADR(QVariantList& _values);
	QVariant REZHIM_IMIT_KADR(QVariantList& _values);
	QVariant PSP_IMIT_KADR(QVariantList& _values);
	QVariant FAJL_IMIT_KADR(QVariantList& _values);
	QVariant ZAGRUZKA_IMIT_BKOI(QVariantList& _values);
	QVariant ZAPUSK_IMIT_BKOI(QVariantList& _values);
	QVariant SBROS_IMIT_BKOI(QVariantList& _values);
	QVariant OPROS_IMIT_BKOI(QVariantList& _values);
	QVariant STOP_IMIT_BKOI(QVariantList& _values);
	QVariant getStatus(QVariantList& _values);
	QVariant connect_to_monitor(QVariantList& _values);
	QVariant connect_kpa_mch(QVariantList& _values);
	QVariant newPI8datas(QVariantList& _values);
	QVariant Modules(QVariantList& _values);
	QVariant AI_U_MINUS(QVariantList& _values);
	QVariant AI_U_PLUS(QVariantList& _values);
	QVariant AI_t(QVariantList& _values);
	QVariant NORMA_NPK_MOSCH(QVariantList& _values);
	QVariant NORMA_NPK_AI(QVariantList& _values);
	QVariant TOKI(QVariantList& _values);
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

class comapp2_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<comapp2_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<comapp2_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class comapp2_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<comapp2_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class comapp2_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	comapp2_Socket_RPC_SLOT_Server_Thread();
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
	comapp2_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
