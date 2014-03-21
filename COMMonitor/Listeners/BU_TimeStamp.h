#ifndef TIMELISTENER_HPP
#define TIMELISTENER_HPP

#include "BaseListener.h"
#include <QDateTime>

class BU_TimeStamp_Listener : public MonitorListenerInterface, public MonitorServicesConsumer
{
	static const int BU_TIMESTAMP_ADDR = 2;
	static const int BU_TIMESTAMP_SADDR = 30;
	static const int BU_TIMESTAMP_WORD = 0;

public:
	BU_TimeStamp_Listener(MonitorServicesInterface* _pService)
		: MonitorServicesConsumer(_pService) {};
	static QDateTime WordsToUTC(unsigned short lo/*HMS*/, unsigned short hi /*YMD+Hl*/);
	void Commit(const OMNI_msg& mko_msg) override;
};

#endif //TIMELISTENER_HPP
