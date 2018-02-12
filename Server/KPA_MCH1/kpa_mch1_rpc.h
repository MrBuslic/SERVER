#ifndef KPA_MCH1_RPC_H
#define KPA_MCH1_RPC_H
#include "socket_rpc.h"


class RPC_kpa_mch1_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_kpa_mch1_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("kpa_mch1_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
	void stopWorking();
	bool is_alive();
	QString time_stamp();
	void toProtocol(QString message);
	void toLog(QString message);
	void changeStatusFunc(QString key, QString status);
	bool connect_to_monitor();
	int PODKLYUCHIT_PK_SEP();
	int OTKLYUCHIT_PK_SEP();
	int PODAT_PIT_SHA1140();
	int SNYAT_PIT_SHA1140();
	int IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE);
	int CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA);
	int PODKLYUCHIT_IBKUPI();
	int OTKLYUCHIT_IBKUPI();
	int PRIVESTI_IBKUPI_V_ISX();
	int PODKLYUCHIT_MKO_IBKUPI();
	int OTKLYUCHIT_MKO_IBKUPI();
	int USTANOVIT_LINIYA_MKO(QString LINIYA);
	int ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1);
	int CHTENIE_AB_TPO(int A, int P_A, int CHSD);
	int VYDAT_OU_TPO(QString IMYA, int A);
	int VYDAT_KU_S(QString IMYA, QString VYX);
	int NACHAT_VYDACHU_SEK_METOK(QString KANAL);
	int OSTANOVIT_VYDACHU_SEK_METOK();
	int NACHAT_PRIEM_ZAPROS_13(QString KANAL);
	int OSTANOVIT_PRIEM_ZAPROS_13();
	int PEREDAT_SOOBSHH_BALOI(int KOD_SOOBSHHENIYA, QVariantList SD1);
	int PRINYAT_SOOBSHH_BALOI(int KOD_SOOBSHHENIYA, int VREMYA_OZHIDANIYA);
	int VKLYUCHIT_CIKL_OPROS();
	int VYDAT_DIR(QVariantList KS1, QVariantList SD1, int VREMYA_OZHIDANIYA);
	int ZHDAT_SOOBSHH_CBK(int KOD_SOOBSHHENIYA, QString INFO, int PODADRES, int VREMYA_OZHIDANIYA);
	int ZAGRUZIT_DANNYE_PI8(QString NAZVANIE_FAJLA);
	int NACHAT_PEREDACHU_PI8(QString REZHIM_VYDACHI, QVariantList NOMER_KANALA1_KODY_UPRAVLENIYA1);
	int OSTANOVIT_PEREDACHU_PI8();
	int OZHIDANIE_OKONCHANIYA_PI8(int VREMYA_OZHIDANIYA);
	int KONTROL_OK(QVariantList NOM1_ZNACH1);
	int KONTROL_OKK(QVariantList NOM1_ZNACH1);
	int CHTENIE_OK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int CHTENIE_OKK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int KONTROL_TEMP(QVariantList DATCHIK1_MIN1_MAKS1);
	int CHTENIE_TEMP(QVariantList& IMYA_MASSIVA, QVariantList DATCHIK1);
	int PUSK_NARABOTKI(QVariantList IMYA1);
	int PUSK(QString IMYA, QString EI);
	int PUSK_TAJMER(QString IMYA, int T, QString EI);
	int OSTANOV(QVariantList IMYA1);
	int OSTANOV_NARABOTKI(QVariantList IMYA1);
	int OZHIDANIE(double T, QString ED);
	int OBNULENIE_SCHETCHIKA(QVariantList IMYA1);
	int CHTENIE_SCHETCHIKA(QString IMYA_SCH, int& IMYA_PER);
	void newSEPdata(QString sep_string);
	////////////////////////////////////
	QVariantList MKO_buf();
	int prop_OS();
};

class RPC_kpa_mch1_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_kpa_mch1_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("kpa_mch1_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_kpa_mch1_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_kpa_mch1_SLOT_Object> get_kpa_mch1_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_kpa_mch1_SLOT_Object> rpc_obj;

};

class RPC_kpa_mch1_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_kpa_mch1_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("kpa_mch1_signal_obj");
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
	void emitRemoteCall(QString name, QVariantList args, int& res);
	void keepAlive();
	void changeSPStatus(QString state);
};

class RPC_kpa_mch1_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_kpa_mch1_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("kpa_mch1_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_kpa_mch1_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_kpa_mch1_SIGNAL_Object> rpc_obj;
};

#endif
