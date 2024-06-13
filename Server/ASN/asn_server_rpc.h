#ifndef ASN_SERVER_RPC_H
#define ASN_SERVER_RPC_H
#include "socket_rpc.h"


class RPC_asn_server_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_asn_server_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("asn_server_slot_obj");}
	////////////////////////////////////
public slots:
	void int_no_return(int _a);
	void string_no_return(QString _str);
	int int_return();
	void double_sum_return(double _a, double _b, double& _c);
	QString string_return();
	void int_return_reference(int& _a);
	void string_return_refernce(QString& _str);
	void int_sum(int _a, int _b);
	void imit_cbk_timer_start();
	void imit_cbk_timer_stop();
	int MKO_ZAP_AB(int A, int P_A, QVariantList SD);
	int MKO_CHT_AB(int A, int P_A, int CHSD, QVariantList& result);
	int KOMANDA_F4(int A, int cmd, QVariantList WD);
	int MKO_KU_F4(int A, QString cmd, QVariantList WD);
	int MKO_LINIYA_USTANOVIT(QString line);
	int MKO_ZAP_AB_TSIKL(int A, int P_A, QVariantList SD, int mcsecs_timeout, int count);
	int MKO_CHT_AB_TSIKL(int A, int P_A, int CHSD, int mcsecs_timeout, int count);
	int MKO_PAKET_DOBAVIT(int A, int P_A, QString type, QVariantList SD);
	int MKO_PAKET_OCHISTIT();
	int MKO_PAKET_VYDAT(int time, QVariantList& errors_data);
	int MKO_MAGISTRAL_USTANOVIT(int MAGISTRAL);
	int MKO_PAKET_VYVESTI(QVariantList& packet);
	int MKO_PAKET_ZAMENIT(int NOMER, int A, int P_A, QString type, QVariantList SD);
	int MKO_PAKET_UDALIT(int NOMER);
	int ODINOCHNOE_ZAMYKANIE_RELE(int number, int card);
	int GRUPPOVOE_ZAMYKANIE_RELE(QVariantList relay, int card);
	int SBROS_RELE(int card);
	int MK_PARAM_USTANOVIT(int card_id1, int card_id2);
	int MK_PARAM_POLUCHIT(QVariantList& result);
	int MK_VYDAT(int command, int duration);
	int BPN_PRIEM_NACHAT(QString name);
	int BPN_PRIEM_STOP();
	int BPN_PARAM_USTANOVIT(QString ip, int port_BPN, int port_UBMI);
	int BPN_PARAM_POLUCHIT(QVariantList& result);
	int BPN_DANNYE_POLUCHIT(QVariant& status, QVariant& ka_gps, QVariant& ka_glonass, QVariantList& coordinates, QVariantList& speed, QVariantList& accuracy);
	int BIM_STSENARIJ_NACHAT(QString scriptName, bool autoRun, QString delay);
	int BIM_STSENARIJ_STOP();
	int BIM_STSENARIJ_POLUCHIT_SPISOK(QVariantList& result);
	int BIM_STSENARIJ_UDALIT(QString scriptName);
	int BIM_KANAL_VKL(QString channelRange);
	int BIM_KANAL_VYKL(QString channelRange);
	int BIM_SIGNAL_VKL(QString signalType);
	int BIM_SIGNAL_VYKL(QString signalType);
	int BIM_UROVEN_USTANOVIT(double freqValue, int attValue);
	int BIM_UROVEN_POLUCHIT(QVariant& levelValue, QVariant& attenuationValue);
	int BIM_OSHIBKA_DALNOSTI_USTANOVIT(double rangeError, QString channelRange);
	int BIM_KONVEJER_DOBAVIT(QString scriptName);
	int BIM_KONVEJER_NACHAT(QString delay, QString interval, bool autoRun);
	int BIM_KONVEJER_OCHISTIT();
	int BIM_VREMYA_SINKHR();
	int BIM_CHASTOTA_SINKHR(QString turnOnOff);
	int BIM_PARAM_USTANOVIT(QString IP_address, int port);
	int BIM_PARAM_POLUCHIT(QVariantList& result);
	int VP_PODKL(QString namePribor, QString ip, int port);
	int VP_OTKL(QString namePribor);
	int VP_KU_VYDAT(QString namePribor, QString komanda, int timeout, double& answer);
	int PKT_VCH_UPRAVLENIE(QString razyom);
	int OSTS_PARAM_USTANOVIT(QString ip, int port);
	int OSTS_PARAM_POLUCHIT(QVariantList& result);
	int SM_NACHAT(int kanal_sm, double dop_ampl, double dop_dlit);
	int SM_DOPUSK_IZMENIT(double dop_ampl, double dop_dlit);
	int SM_STOP();
	int SM_DANNYE_POLUCHIT(double& ampl, double& dlit, QVariant& errors);
	int SM_SMESSHENIE_KONTROL(int osnov, int etalon, double& delay);
	int IP_NAPR_TOK_USTANOVIT(double voltage, double current);
	int IP_PITANIE_PODAT();
	int IP_PITANIE_SNYAT();
	int IP_SOSTOYANIE_SCHITAT(QVariantList& result);
	int IP_PARAM_USTANOVIT(QString ip);
	int IP_PARAM_POLUCHIT(QVariantList& result);
	int IP_ZASSHITA(QString command);
	int TEKHN_IP_PARAM_USTANOVIT(QString ip);
	int TEKHN_IP_PARAM_POLUCHIT(QVariantList& result);
	int TEKHN_IP_SOSTOYANIE_SCHITAT(QVariantList& result);
	int TEKHN_IP_PITANIE_SNYAT();
	int TEKHN_IP_PITANIE_PODAT();
	int TEKHN_IP_ZASSHITA(QString command);
	int BS_SM_PEREKLYUCHIT(QString signal, QString line);
	int UK_ANTENNA_USTANOVIT(int num_ant, QString chan);
	int VYVESTI_2(QVariantList data);
	int ZHDAT(int time, QString type);
	int MN8I_PARAM_USTANOVIT(QString ip, int slot);
	int MN8I_PARAM_POLUCHIT(QVariantList& result);
	int KONTR_SIMM(QString action, double voltage, int channel, int period);
	int KONTR_STYKOVKI(QString line);
	int KPA_ASN_INITSIALIZATSIYA();
	int KPA_ASN_SAMOTESTIROVANIE();
	int IMIT_TSBK_START();
	int IMIT_TSBK_STOP();
	int IMIT_TSBK_REZHIM(QString rezhim);
	int IMIT_TSBK_NASTROJKA(int channel, double period, double vLevel);
	int IMIT_TSBK_SBROS_BV();
	int IMIT_TSBK_SBROS_UTC();
	int IMIT_TSBK_UST_BV(QString BV);
	int IMIT_TSBK_UST_UTC(QString UTC);
	int RASPISANIE_START(QString fileName);
	int RASPISANIE_STATUS(QVariant& status);
	int RASPISANIE_STOP();
	int PDTSM_KONTROL_START(QString fileName);
	int PDTSM_KONTROL_STOP();
	int MTEST(int p1, int p2, int p3, QString p4, int p5, QVariantList p6);
	int KPA_ASN_NACHAT_IMIT(QString name, QVariantList antenna, int power, QString bv, QString delay);
	int KPA_ASN_STOP_IMIT();
	int KPA_ASN_IZMENIT_MOSSHN(int power);
	int KPA_ASN_POLUCHIT_SPISOK(QString& nameList);
	int KPA_ASN_ZAGRUZIT_STSENARIJ(QString dir);
	int ATS_KSV_KONTROL(int start_fr, int stop_fr, int porog);
	int ATS_PARAM_POLUCHIT(QVariantList& param);
	int ATS_PARAM_USTANOVIT(QString IP_address, int port);
	int OPROS_STATUS(QVariant& status);
	int OK_POLUCHIT(QVariantList number_ok, QVariantList& result);
	int OK_KONTROL(QVariantList number_ok, QVariantList value_ok);
	int get_tm_data(int tm_code, QVariant& tm_data);
	QString getXML();
	void setParamInit();
	void getMessageToProt(QString messageToProt);
	void getMessageToConsole(QString messageToProt);
	void workEnd();
	void interruptSM(int number);
	void dispResSelfTest();
	void reinit();
	void Power_Ant(int num_ant, QString chan);
	void UK_init();
	void initSlot();
	void selfSlot();
	////////////////////////////////////
	QVariantList MKO_buf();
	int prop_OS();
	QVariantList ASN_buf();
	int ASN_os();
	QVariantMap test_js_property();
	QVariantMap pdcm_control_status();
	QVariantMap raspisanie_status();
	QVariantMap imit_tsbk_status();
};

class RPC_asn_server_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_asn_server_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("asn_server_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_asn_server_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_asn_server_SLOT_Object> get_asn_server_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_asn_server_SLOT_Object> rpc_obj;

};

class RPC_asn_server_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_asn_server_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("asn_server_signal_obj");
	}
public slots:
	void read_data();
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void string_msg(QString _msg);
	void int_msg(int _msg);
	void int_return_signal(int& ret_int);
	void toLog(QString message);
	void toProtocol(QString message);
	void clientconnect();
	void reinit_start();
	void initfinish();
	void uk_ant_ust(int num_ant, QString chan);
	void uk_init();
	void antfinish();
	void stop_bv();
	void start_bv();
	void set_param_init();
	void start_init();
	void start_self();
};

class RPC_asn_server_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_asn_server_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("asn_server_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_asn_server_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_asn_server_SIGNAL_Object> rpc_obj;
};

#endif
