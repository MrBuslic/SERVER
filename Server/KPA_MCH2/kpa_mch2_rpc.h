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
	void proceedPI8data(QByteArray data);
	int PODKLYUCHIT_PK_MT();
	int OTKLYUCHIT_PK_MT();
	int USTANOVIT_REZHIMY_IMSS_PR(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1);
	int USTANOVIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1);
	int USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList NOMER_IMSS1_NOMER_LIN1_KLYUCH1_POLOSA_PPRCH1);
	int OTKLYUCHIT_IMSS(QVariantList NOMER_IMSS1);
	int OTKLYUCHIT_PEVM_PK_MT();
	int USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList NOMER_IMSS1);
	int ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1);
	int ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1);
	int OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1);
	int POLUCHIT_SOST_PK_MT(QVariantList& IMYA_MASSIVA);
	int USTANOVIT_DLINU_TESTA(QVariantList NOMER_IMSS1_DLINA_TESTA1);
	int USTANOVIT_TIP_IDCK(QVariantList NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1);
	int USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
	int USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
	int VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
	int VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
	int POLUCHIT_DANNYE_PI8(QString IMYA_FAJLA, QString REZHIM_ZAPISI, int PERIODICHNOST_OPROSA);
	int OSTANOVIT_PRIYOM_DANNYX_PI8();
	int SBROSIT_BUFER_DANNYX_PI8();
	int USTANOVIT_CHASTOTU_BPR(int CHASTOTA_BPR);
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
	int PODKLYUCHIT_PRIBOR(QString IMYA_PRIBORA);
	int OTKLYUCHIT_PRIBOR(QString IMYA_PRIBORA);
	int DOBAVIT_PRIBOR(QString IMYA_PRIBORA, QString SETEVOJ_ADRES, int PORT);
	int UDALIT_PRIBOR(QString IMYA_PRIBORA);
	int ZAGRUZIT_KOMANDU(QString IMYA_PRIBORA, QString KOMANDA, int VREMYA_OZHIDANIYA);
	int POLUCHIT_SOOBSHHENIE(QString IMYA_PRIBORA, QVariantList& IMYA_STROKI);
	int USTANOVIT_MARKER(QString IMYA_PRIBORA, int NOMER_MARKERA, double SMESHHENIE_CHASTOTY, int CENTRALNAYA_CHASTOTA);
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
		void newPI8datas(QVariant new_data);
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
