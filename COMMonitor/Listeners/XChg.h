#ifndef XCHGLISTENER_HPP
#define XCHGLISTENER_HPP

#include "BaseListener.h"
#include <vector>
#include <tuple>

#include "MonXChgStates.h"

class XChgListener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT

public:
	static const int OS_ANY = 0xFFFF0000;
	typedef std::vector<OMNI_msg> MSG_VECTOR;

	explicit XChgListener(int xchgid, bool _singleShot = false);
	void setup(int _line, int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, bool _rxFlag, int _os = OS_ANY);

	int getId() const { return id; };
	XChgMon::XChgState getCurrentState() const { return currentState; };
	const MSG_VECTOR& getMatchedMessages() const { return matchedMessages; };

	void Commit(const OMNI_msg& mko_msg) override;

public slots:
	void reportResult();

signals:
	void Completed(XChgListener* pThis);
	void MessageMatched(const OMNI_msg* pMessage);
	void getTime(double* time);

private:
	typedef std::tuple<
		unsigned char /*номер СД*/, 
		unsigned short /*значение min*/,
		unsigned short /*значение max*/,
		unsigned short /*маска*/
	> WORD_MATCH_DATA;
	typedef std::list<WORD_MATCH_DATA> MESSAGE_MATCH_DATA;
	typedef std::list<MESSAGE_MATCH_DATA> FILTER_DATA;

	int id;

	int line;
	int addr, saddr;
	int os;
	double timeStart, timeEnd, waitTime;
	bool rxFlag;
	bool singleShot;
	FILTER_DATA messageFilters;
	
	bool obeyOnboardTimeBoundaries;
	double localStartTime;
	XChgMon::XChgState currentState;
	bool finished;

	MSG_VECTOR matchedMessages;

	//double localTimestamp();
	bool fastCheckMessageMismatch(const OMNI_msg& mko_msg);
	void saveMatchedMessage(const OMNI_msg& mko_msg);
	bool checkDataMatch(const QVariantList& src);
};

#endif //XCHGLISTENER_HPP
