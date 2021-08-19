#ifndef COMAPPFRAME_SOCKET_RPC_H
#define COMAPPFRAME_SOCKET_RPC_H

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
class comappFrame_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SIGNAL_Object();
	~comappFrame_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MApplication* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
	void toFrameLog(QString str);
	void timeStamp(QString& tim_str);
	void dataFromFrame(QVariantList frame_data);
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void toProtocols(QString message);
	void toLogs(QString message, int msgType);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();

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


class comappFrame_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<comappFrame_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class comappFrame_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SIGNAL_Thread();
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
	comappFrame_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class comappFrame_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~comappFrame_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (comappFrame_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant is_alive(QVariantList& _values);
	QVariant keepClientAlive(QVariantList& _values);
	QVariant toProtocol(QVariantList& _values);
	QVariant TestModules(QVariantList& _values);
	QVariant SetDepModules(QVariantList& _values);
	QVariant ReconfigModules(QVariantList& _values);
	QVariant TestAllModules(QVariantList& _values);
	QVariant BV_OnboardTimeSlot(QVariantList& _values);
	QVariant getXML(QVariantList& _values);
	QVariant RCVS_NACHAT_PRIYOM_CVS(QVariantList& _values);
	QVariant RCVS_STOP_PRIYOM_CVS(QVariantList& _values);
	QVariant RCVS_OPROS(QVariantList& _values);
	QVariant VKLYUCHIT_NI_RTRCVS(QVariantList& _values);
	QVariant VYKLYUCHIT_NI_RTRCVS(QVariantList& _values);
	QVariant ISPOLZOVAT_NI_RTRCVS(QVariantList& _values);
	QVariant VKLYUCHIT_REG_RTRCVS(QVariantList& _values);
	QVariant ISTOCHNIK_RTRCVS(QVariantList& _values);
	QVariant DOSTAVKA_RTRCVS(QVariantList& _values);
	QVariant CHTENIE_MASSIVA_MKO(QVariantList& _values);
	QVariant CHTENIE_MASSIVA_MKO_SD(QVariantList& _values);
	QVariant CHTENIE_MASSIVA_VCH_SD(QVariantList& _values);
	QVariant CHTENIE_MASSIVA_UFK(QVariantList& _values);
	QVariant CHTENIE_MASSIVA_UFK_SD(QVariantList& _values);
	QVariant KONTROL_MASSIVA_MKO(QVariantList& _values);
	QVariant KONTROL_MASSIVA_MKO_ZNACH(QVariantList& _values);
	QVariant KONTROL_MASSIVA_UFK(QVariantList& _values);
	QVariant SRAVNIT_MASSIV_MKO_UFK(QVariantList& _values);
	QVariant KONTROL_UKP_VREMYA(QVariantList& _values);
	QVariant KONTROL_UKP_UPR_INF(QVariantList& _values);
	QVariant KONTROL_UKP_NAVIGACIYA(QVariantList& _values);
	QVariant KONTROL_UKP_ORIENTACIYA(QVariantList& _values);
	QVariant KONTROL_UKP_KORREKCII(QVariantList& _values);
	QVariant KONTROL_ASN_NAVIGACIYA(QVariantList& _values);
	QVariant KONTROL_UKP_TM(QVariantList& _values);
	QVariant KONTROL_UKP_SM(QVariantList& _values);
	QVariant KONTROL_UKP_IM(QVariantList& _values);
	QVariant KONTROL_UKP_MIRPK(QVariantList& _values);
	QVariant KONTROL_UKP_TMCI(QVariantList& _values);
	QVariant PRINYAT_KADR_BRTK(QVariantList& _values);
	QVariant REZHIM_KONTR_KADRA(QVariantList& _values);
	QVariant PRINYAT_VCH(QVariantList& _values);
	QVariant KONTROL_SP(QVariantList& _values);
	QVariant KONTROL_SCHBI(QVariantList& _values);
	QVariant CHTENIE_SCHBI(QVariantList& _values);
	QVariant KONTROL_SCHBK(QVariantList& _values);
	QVariant CHT_SCHBK(QVariantList& _values);
	QVariant KONTROL_KADR_KVIT(QVariantList& _values);
	QVariant KONTROL_INF_CBK(QVariantList& _values);
	QVariant KONTROL_DTK(QVariantList& _values);
	QVariant KONTROL_KFK(QVariantList& _values);
	QVariant KONTROL_SHI(QVariantList& _values);
	QVariant KONTROL_INFORMACII_BRTK(QVariantList& _values);
	QVariant POKAZAT_KADR(QVariantList& _values);
	QVariant NACHAT_PRIEM_VCH(QVariantList& _values);
	QVariant STOP_PRIEM_VCH(QVariantList& _values);
	QVariant POLUCHIT_STROKI_KADRA(QVariantList& _values);
	QVariant VYDAT_PARAM_MKPRM(QVariantList& _values);
	QVariant CHTENIE_FAJLOV_KADRA(QVariantList& _values);
	QVariant STOP_CHTENIE_FAJLOV_KADRA(QVariantList& _values);
	QVariant KONTROL_SP_TEST(QVariantList& _values);
	QVariant KONTROL_SP_TEST_FAJL(QVariantList& _values);
	QVariant STOP_PRIEM_MKPRM(QVariantList& _values);
	QVariant MASSIV_PRINYATYX_BV(QVariantList& _values);
	QVariant TEK_REZHIM_PRIEMA_INF(QVariantList& _values);
	QVariant KONTROL_STR_GAS(QVariantList& _values);
	QVariant KONTROL_SI_BAO(QVariantList& _values);
	QVariant KONTROL_SI_SPO_BO(QVariantList& _values);
	QVariant KONTROL_R1(QVariantList& _values);
	QVariant KONTROL_BAO_DEFEKT(QVariantList& _values);
	QVariant PREOBRAZ_KADR_V_KU10(QVariantList& _values);
	QVariant POBIT_SRAVN_KADR(QVariantList& _values);
	QVariant RASCHET_MASKA_DEFEKTY_BAO(QVariantList& _values);
	QVariant OBRABOTKA_SI_BAO(QVariantList& _values);
	QVariant SRAVNIT_SI_BAO(QVariantList& _values);
	QVariant VYVESTI_VCH(QVariantList& _values);
	QVariant KONTROL_INF_KADRA(QVariantList& _values);
	QVariant SRAVN_SI_BKOI(QVariantList& _values);
	QVariant PREOBRAZ_KIA_BAO_V_KU10(QVariantList& _values);
	QVariant POSTR_SPEKTR_SI_BAO(QVariantList& _values);
	QVariant SRAVN_SPEKTR_SI_BAO(QVariantList& _values);
	QVariant POSTR_SPEKTR_SI_BAO_ETALON(QVariantList& _values);
	QVariant SRAVN_SPEKTR_SI_BAO_ETALON(QVariantList& _values);
	QVariant SRAVN_SPEKTR_SI_BAO_ETALON2(QVariantList& _values);
	QVariant KONTROL_MCHI(QVariantList& _values);
	QVariant KONTROL_MASSIVA_VCH(QVariantList& _values);
	QVariant KONTROL_MASSIVA_UFK_VCH(QVariantList& _values);
	QVariant PODKLYUCHIT_MKI(QVariantList& _values);
	QVariant OTKLYUCHIT_MKI(QVariantList& _values);
	QVariant UST_REZH_KADR_MKI(QVariantList& _values);
	QVariant SNYAT_REZH_KADR_MKI(QVariantList& _values);
	QVariant NACHAT_PRIEM_MKPRM(QVariantList& _values);
	QVariant SOBYTIYA_KB_VCH(QVariantList& _values);
	QVariant ZAPROS_PRINYATYX_MD_CBK(QVariantList& _values);
	QVariant CIKLOGRAMMA_VCH_KONTROL(QVariantList& _values);
	QVariant CIKLOGRAMMA_VCH_STOP(QVariantList& _values);
	QVariant CIKLOGRAMMA_VCH_OPROS(QVariantList& _values);
	QVariant CIKLOGRAMMA_VCH_SHAGI_OPROS(QVariantList& _values);
	QVariant CIKLOGRAMMA_VCH_BLOK_OPROS(QVariantList& _values);
	QVariant setDefaultPath(QVariantList& _values);
	QVariant stopSendFrameInf(QVariantList& _values);
	QVariant kpiSended(QVariantList& _values);
	QVariant connect_to_monitor(QVariantList& _values);
	QVariant infToFile(QVariantList& _values);
	QVariant time_stamp(QVariantList& _values);
	QVariant imitInfUpdate(QVariantList& _values);
	QVariant get_CHBN(QVariantList& _values);
	QVariant Modules(QVariantList& _values);
	QVariant prop_RECEIVE_MKI_FRAMES_COUNT(QVariantList& _values);
	QVariant CHBN(QVariantList& _values);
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

class comappFrame_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<comappFrame_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<comappFrame_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class comappFrame_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<comappFrame_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class comappFrame_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	comappFrame_Socket_RPC_SLOT_Server_Thread();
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
	comappFrame_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
