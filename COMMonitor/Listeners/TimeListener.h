#ifndef TIMELISTENER_HPP
#define TIMELISTENER_HPP

#include "MonitorListener.h"

class TimeListener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT

	static const int BU_TIMESTAMP_ADDR = 2;
	static const int BU_TIMESTAMP_SADDR = 30;
	static const int BU_TIMESTAMP_WORD = 0;

signals:
	void timeTick(unsigned short newTime);

public:
	void Commit(const OMNI_msg& mko_msg) override;
};

#endif //TIMELISTENER_HPP
