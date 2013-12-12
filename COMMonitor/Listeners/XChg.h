#ifndef BaseXChgListener_HPP
#define BaseXChgListener_HPP

#include "BaseListener.h"
#include <vector>
#include <tuple>

#include "MonXChgStates.h"

class BaseXChgListener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
public:
	typedef std::vector<OMNI_msg> MSG_VECTOR;

	explicit BaseXChgListener(int xchgid, bool _singleShot);

	void setupTimeBoundaries(double _timeStart, double _timeEnd, double _waitTime);
	int getId() const { return id; };
	XChgMon::XChgState getCurrentState() const { return currentState; };
	const MSG_VECTOR& getMatchedMessages() const { return matchedMessages; };

	void Commit(const OMNI_msg& mko_msg) override;

public slots:
	void reportResult();

signals:
	void Completed(BaseXChgListener* pThis);
	void MessageMatched(const OMNI_msg* pMessage);
	void getTime(double* time);

protected:
	int id;
	double timeStart, timeEnd, waitTime;
	bool singleShot;
	bool obeyOnboardTimeBoundaries;
	double localStartTime;
	XChgMon::XChgState currentState;
	bool finished;

	MSG_VECTOR matchedMessages;

	// FIXME: hedger: оставить одну проверку?
	virtual bool fastCheckMessageMismatch(const OMNI_msg& mko_msg) = 0;
	virtual bool checkExactMessageMatch(const OMNI_msg& mko_msg) = 0;

	void saveMatchedMessage(const OMNI_msg& mko_msg);

};

class DataXChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	static const int OS_ANY = 0xFFFF0000;

	DataXChgListener(int xchgid, bool _singleShot);

	void setup(int _line, int _addr, int _saddr, 
		const QVariantList& _dataWords, bool _rxFlag, int _os = OS_ANY);

protected:
	typedef std::tuple<
		unsigned char /*номер СД*/, 
		unsigned short /*значение min*/,
		unsigned short /*значение max*/,
		unsigned short /*маска*/
	> WORD_MATCH_DATA;
	typedef std::list<WORD_MATCH_DATA> MESSAGE_MATCH_DATA;
	typedef std::list<MESSAGE_MATCH_DATA> FILTER_DATA;

	bool fastCheckMessageMismatch(const OMNI_msg& mko_msg) override;
	bool checkExactMessageMatch(const OMNI_msg& mko_msg) override;

	FILTER_DATA messageFilters;

	int line;
	int addr, saddr;
	int os;
	bool rxFlag;
};

class F4XChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	F4XChgListener(int xchgid, bool _singleShot);
	void setup(int _line, int _addr, int _f4cmd);

protected:
	bool fastCheckMessageMismatch(const OMNI_msg& mko_msg) override;
	bool checkExactMessageMatch(const OMNI_msg& mko_msg) override;

	int f4cmd;
	int line, addr;
};


#endif //BaseXChgListener_HPP
