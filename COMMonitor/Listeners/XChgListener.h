#ifndef XCHGLISTENER_HPP
#define XCHGLISTENER_HPP

#include "MonitorListener.h"

class Mko_Monitor;

class XChgListener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT

public:
	enum XChgState
	{
		XS_Invalid,
		XS_None,
		//XS_Started,
		XS_Completed,
		//XS_CompletedPartially,
		XS_NotSeen,
		//XS_Fail,
		XS_MAX
	};

	XChgListener(Mko_Monitor* pParent, int xchgid);
	void setup(int _mkoLine, int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, bool _rxFlag);

	int getId() const { return id; };
	XChgState getCurrentState() const { return currentState; };

	void Commit(const OMNI_msg& mko_msg) override;

signals:
	void Completed(XChgListener* pThis, XChgState outcome);

private:
	int mkoLine, addr, saddr;
	double timeStart, timeEnd, waitTime;
	bool rxFlag;
	QVariantList dataWords;
	
	bool obeyOnboardTimeLimit;
	double localStartTime;
	XChgState currentState;

	int id;
	Mko_Monitor* parent;

	double localTimestamp();
	void reportResult(XChgState result);
};

#endif //XCHGLISTENER_HPP
