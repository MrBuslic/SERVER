#ifndef PUPSLISTENER_HPP
#define PUPSLISTENER_HPP

#include "BaseListener.h"
#include <QDateTime>

// Листенер, отвечающий за приём ПУПС, считываемого из 14Р732
class PUPS_732_Listener : public MonitorListenerInterface, public MonitorServicesConsumer
{
	static const int PUPS_732_ADDR = 2;
	static const int PUPS_732_SADDR = 17;
	static const int PUPS_732_WORD_COUNT = 11;

public:
	PUPS_732_Listener(MonitorServicesInterface* _pService)
		: MonitorServicesConsumer(_pService) {};
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }
};

#endif //PUPSLISTENER_HPP
