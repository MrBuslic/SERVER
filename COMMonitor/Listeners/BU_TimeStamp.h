#ifndef TIMELISTENER_HPP
#define TIMELISTENER_HPP

#include "BaseListener.h"
#include <QDateTime>

// Листенер, отвечающий за приём метки времени СПО БУ, отправляемой в 2/30
class BU_TimeStamp_Listener : public MonitorListenerInterface, public MonitorServicesConsumer
{
	static const int BU_TIMESTAMP_ADDR = 2;
	static const int BU_TIMESTAMP_SADDR = 30;
	static const int BU_TIMESTAMP_WORD_COUNT = 32;

public:
	BU_TimeStamp_Listener(MonitorServicesInterface* _pService)
		: MonitorServicesConsumer(_pService) {};
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }
};

#endif //TIMELISTENER_HPP
