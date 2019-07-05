#ifndef MONITOR_RPC_H
#define MONITOR_RPC_H
#include "socket_rpc.h"


class RPC_monitor_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_monitor_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("monitor_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
	void getPanelNames(QStringList& panel_list);
	void getLastError(QString& errstr);
	void checkAlive();
	void setupOKsWatcher(bool activeFlag);
	void setupTPOWatcher(bool activeFlag);
	void getMArray_MBK04(QVariantList& outValues, const int arrayID, const double timeAt);
	void getMArray_MBK04_Full(QVariantList& outValues, const int arrayID, const double timeAt);
	void getMArray_MKO(QVariantList& outValues, const int arrayID, const double timeAt);
	void getOKs_MKO(QVariantList& outValues, const QVariantList& okIDs, const double timeAt);
	void getOKRawWord(int& outValue, const int& okId);
	void reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove);
	void reconfigMCAOkNPK(const QVariantList& oksToAdd, const QVariantList& oksToRemove, bool& result);
	void configMCANPK(const QVariantList& cmdToAdd, const QVariantList& cmdToRemove, bool& result);
	void setupMkoXChgWatch(int _line, int _addr, int _saddr, double _timeStart, double _timeEnd, double _waitTime, const QVariantList& _dataWords, bool _rxFlag, int _swd, int& xchgId);
	void getMkoXChgMatchedMessages(int xchgId, bool& success, QVariantList& result);
	void terminateMkoXChgWatch(int xchgId, bool& success, int& outState);
	void getXChgState(int id, int& state);
	void timeStamp(QString& tim_str);
	double getTBV();
	QDateTime getUTC();
	QVariantList getCBKConfig();
	void set_awaited_ks(int KS);
	void clear_awaited_ks(int KS);
	void set_spobu_timer_active(bool flag);
	void resetOnboardTimeTracker();
	bool startCyclogram(const QString& fname, const QVariantList& stepsToRun);
	bool stopCyclogram();
	bool isRunningCyclogram();
	bool getCyclogramResult(QVariantList& messages);
	bool getCyclogramStepsState(const QVariantList& steps);
	bool getCyclogramDeviceState(const QString& device);
	void reset_monitor();
	void setBAOFlags(bool flag, bool warm);
	void setBAOType(bool bao_type);
	////////////////////////////////////
	double TBV();
	QDateTime UTC();
	QVariantList CBK_CONF();
};

class RPC_monitor_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_monitor_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("monitor_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_monitor_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_monitor_SLOT_Object> get_monitor_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_monitor_SLOT_Object> rpc_obj;

};

class RPC_monitor_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_monitor_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("monitor_signal_obj");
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
	void toLogList(QVariantList message_list);
	void toProtocolList(QVariantList message_list);
	void NPKError(int code, QString msg);
	void TpoDataError(QString msg);
	void keepClientAlive(int& code);
	void KSFound(int KS, int chan, QVariantList data, int os);
	void OnboardTimeTick(int tickId, QDateTime utcStamp);
	void newPUPS(int pups);
	void newBAOData(QString name, int com_code);
	void BvStateChanged(int state);
	void tmChanged(QVariantList tm_list);
};

class RPC_monitor_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_monitor_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("monitor_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_monitor_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_monitor_SIGNAL_Object> rpc_obj;
};

#endif
