#ifndef XCHGLISTENER_HPP
#define XCHGLISTENER_HPP

#include "MonitorListener.h"
#include <vector>

class Mko_Monitor;

class XChgListener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT

public:
	enum XChgState
	{
		XS_Invalid,	// неинициализированне состояние
		XS_None, // листенер был создан, но не видел ни одного обмена
		XS_NotSeen, // листенер не зафиксировал ни одного подходящего обмена
		XS_Seen, // листенер зафиксировал наличие подходящего обмена
		XS_Completed, // листенер завершил работу и ждёт смерти
		XS_MAX
	};
	typedef std::vector<OMNI_msg> MSG_VECTOR;

	XChgListener(Mko_Monitor* pParent, int xchgid);
	void setup(int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, bool _rxFlag);

	int getId() const { return id; };
	XChgState getCurrentState() const { return currentState; };
	const MSG_VECTOR& getMatchedMessages() const { return matchedMessages; };

	void Commit(const OMNI_msg& mko_msg) override;

signals:
	void Completed(XChgListener* pThis, XChgState outcome);

private:
	typedef std::pair<unsigned char /*номер СД*/, unsigned short /*значение*/> WORD_MATCH_DATA;
	typedef std::list<WORD_MATCH_DATA> MESSAGE_MATCH_DATA;
	typedef std::list<MESSAGE_MATCH_DATA> FILTER_DATA;

	int id;
	Mko_Monitor* parent;

	int addr, saddr;
	double timeStart, timeEnd, waitTime;
	bool rxFlag;
	FILTER_DATA filters;
	
	bool obeyOnboardTimeLimit;
	double localStartTime;
	XChgState currentState;

	MSG_VECTOR matchedMessages;

	double localTimestamp();
	void reportResult(XChgState result);
	bool checkDataMatch(const QVariantList& src);
};

#endif //XCHGLISTENER_HPP
