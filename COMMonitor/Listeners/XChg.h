#ifndef BaseXChgListener_HPP
#define BaseXChgListener_HPP

#include "BaseListener.h"
#include <vector>
#include <tuple>

#include "MonXChgStates.h"

class BaseXChgListener : public QObject, public MonitorListenerInterface, 
	public MonitorServicesConsumer
{
	Q_OBJECT
public:
	enum
	{
		SWD_ANY		= 0xFFFF0000,
		SWD_NOERROR	= 0x0FFF0000,
		SWD_NOREPLY	= 0x00FF0000
	};

	typedef std::vector<OMNI_msg> MSG_VECTOR;

	BaseXChgListener(int xchgid, bool _singleShot);

	void setupTimeBoundaries(const double _timeStart, const double _timeEnd, 
		const double _waitTime);
	void setupAwaitedSWD(const int _swd);
	int getId() const { return id; };
	XChgMon::XChgState getCurrentState() const { return currentState; };
	const MSG_VECTOR& getMatchedMessages() const { return matchedMessages; };

	void SetMonitorService(MonitorServicesInterface* _pService) { pService = _pService; };

	void Commit(const OMNI_msg& mko_msg) override;

public slots:
	void reportResult();

signals:
	void Completed(BaseXChgListener* pThis);
	void MessageMatched(const OMNI_msg* pMessage);
	void getTime(double* time);

protected:
	int id;
	int swd;
	int line, addr;

	double timeStart, timeEnd, waitTime;

	bool singleShot;
	bool obeyOnboardTimeBoundaries;
	bool finished;
	XChgMon::XChgState currentState;

	MSG_VECTOR matchedMessages;

	void saveMatchedMessage(const OMNI_msg& mko_msg);

	bool checkSwdMatch(const OMNI_msg& mko_msg);
	virtual bool checkMessageMatch(const OMNI_msg& mko_msg) = 0;
};

class DataXChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	DataXChgListener(int xchgid, bool _singleShot);
	void setup(int _line, int _addr, int _saddr, 
		const QVariantList& _dataWords, bool _rxFlag);

protected:
	typedef std::tuple<
		unsigned char /*номер СД*/, 
		unsigned short /*значение min*/,
		unsigned short /*значение max*/,
		unsigned short /*маска*/
	> WORD_MATCH_DATA;
	typedef std::list<WORD_MATCH_DATA> MESSAGE_MATCH_DATA;
	typedef std::list<MESSAGE_MATCH_DATA> FILTER_DATA;

	bool checkMessageMatch(const OMNI_msg& mko_msg) override;

	FILTER_DATA messageFilters;

	int saddr;
	bool rxFlag;
};

class F4XChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	F4XChgListener(int xchgid, bool _singleShot);
	void setup(int _line, int _addr, int _f4cmd);

protected:
	bool checkMessageMatch(const OMNI_msg& mko_msg) override;

	int f4cmd;
};

class DummyXChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	DummyXChgListener();

protected:
	bool checkMessageMatch(const OMNI_msg& mko_msg) override;
};


#endif //BaseXChgListener_HPP
