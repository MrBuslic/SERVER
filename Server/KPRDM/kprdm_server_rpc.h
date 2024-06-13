#ifndef KPRDM_SERVER_RPC_H
#define KPRDM_SERVER_RPC_H
#include "socket_rpc.h"


class RPC_kprdm_server_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_kprdm_server_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("kprdm_server_slot_obj");}
	////////////////////////////////////
public slots:
	QString getXML();
	void runServer();
	int KPRD_M_PRD_LITERA_UST(int numLit);
	int KPRD_M_PRD_UROVEN_UST(double power);
	int KPRD_M_PRD_ANTENNA_UST(QString ant);
	int KPRD_M_PRD_NPK_KPI(bool kontrol);
	int KPRD_M_PRM_REZHIM_UST(QString mode, int numLit, QString ant, int speedFMn, int psp);
	int KPRD_M_PRM_REZHIM_PI8BRTK_UST();
	int KPRD_M_PRM_VYKHOD_UST(QString modeProcessing);
	int KPRD_M_PRM_TEKHN_PRIEM_STOP();
	int KPRD_M_PRM_KONTROL_UROVNYA(double min, double max);
	int KPRD_M_PRM_TEKHN_PRIEM_NACHAT(QString path, int count);
	int KPRD_M_PRM_PI8BRTK_STOP();
	int KPRD_M_PRM_PRIEM_PI8BRTK_NACHAT();
	////////////////////////////////////
	QVariantList BD_buf();
};

class RPC_kprdm_server_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_kprdm_server_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("kprdm_server_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_kprdm_server_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_kprdm_server_SLOT_Object> get_kprdm_server_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_kprdm_server_SLOT_Object> rpc_obj;

};

class RPC_kprdm_server_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_kprdm_server_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("kprdm_server_signal_obj");
	}
public slots:
	void read_data();
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void toLog(QString message);
	void toProtocol(QString message);
	void signalRunBack();
	void toProtocols(QString message);
};

class RPC_kprdm_server_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_kprdm_server_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("kprdm_server_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_kprdm_server_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_kprdm_server_SIGNAL_Object> rpc_obj;
};

#endif
