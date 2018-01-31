#ifndef KPA_MCH2_RPC_H
#define KPA_MCH2_RPC_H
#include "socket_rpc.h"


class RPC_kpa_mch2_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_kpa_mch2_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("kpa_mch2_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
	void stopWorking();
	bool is_alive();
	QString time_stamp();
	void toProtocol(const QString& message);
	void toLog(const QString& message);
	void changeStatusFunc(QString key, QString status);
	bool connect_to_monitor();
	int PODKLYUCHIT_PK_MT();
	int OTKLYUCHIT_PK_MT();
	int NACHAT_RABOTU_PK_MT();
	int ZAVERSHIT_RABOTU_PK_MT();
	int ZAGRUZIT_REZHIMY_IMSS_PR(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1_DEKODER1);
	int USTANOVIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1);
	int PROVERIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1, int VREMYA_OZHIDANIYA);
	int ZAGRUZIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1);
	int ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_SKOROST1_ADRES_X1_ADRES_Y1_ADRES_Z1_TIP_SIGNALA1);
	int OTKLYUCHIT_IMSS(QVariantList NOMER_IMSS1);
	int NACHAT_SEANS_PK_MT();
	int ZAVERSHIT_SEANS_PK_MT(int& KOL_VO_OSHIBOK);
	int NACHAT_SEANS_SXOS(int NOMER_SXOS);
	int ZAPUSTIT_PROVERKU_CHAST_LIN(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z);
	int POLUCHIT_REZULTATY_CHAST_LIN(QVariantList& IMYA_MASSIVA, int VREMYA_OZHIDANIYA);
	int PROVERKA_CHAST_LIN(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z, QVariantList& IMYA_MASSIVA);
	int NACHAT_PRIEM_IK8();
	int ZAVERSHIT_PRIEM_IK8();
	int PODKLYUCHIT_IKNS();
	int OTKLYUCHIT_IKNS();
	int NACHAT_RABOTU_IKNS();
	int ZAVERSHIT_RABOTU_IKNS();
	int ZAGRUZIT_SCENARIJ_IKNS(int NOMER_SCENARIYA);
	int NACHAT_SEANS_IKNS();
	int ZAVERSHIT_SEANS_IKNS();
	int KONTROL_VYP_SCENARIYA_IKNS(int VREMYA_OZHIDANIYA);
	int VYPOLNIT_SCENARIJ_IKNS(int NOMER_SCENARIYA, int VREMYA_OZHIDANIYA);
	int PEREDAT_MASSIV_MDI(QVariantList SD1);
	int PEREDAT_MASSIV_MKI(QVariantList SD1);
	int PEREDAT_IOK_BALOI(QVariantList SD1);
	int KONTROL_BALOI_ZAVERSHEN(QString REZULTAT);
	int PEREDAT_MASSIV_KPI(QVariantList SD1);
	int IZMERIT_MOSHHNOST(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int POLOSA, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM);
	int IZMERIT_UROVEN(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM);
	////////////////////////////////////
};

class RPC_kpa_mch2_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_kpa_mch2_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("kpa_mch2_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_kpa_mch2_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_kpa_mch2_SLOT_Object> get_kpa_mch2_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_kpa_mch2_SLOT_Object> rpc_obj;

};

class RPC_kpa_mch2_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_kpa_mch2_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("kpa_mch2_signal_obj");
		connect(this, SIGNAL(connect_signal(QString, bool)), this, SLOT(send_connect(QString, bool)), Qt::BlockingQueuedConnection); 
	}
	virtual void connect_to_server();
public slots:
	void read_data();
	void send_connect(QString signal_name, bool _connect);
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void connect_signal(QString signal_name, bool _connect);
	void timeStamp(QString& tim_str);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();
};

class RPC_kpa_mch2_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_kpa_mch2_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("kpa_mch2_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_kpa_mch2_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_kpa_mch2_SIGNAL_Object> rpc_obj;
};

#endif
