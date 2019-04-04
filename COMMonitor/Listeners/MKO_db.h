#ifndef MKODBLISTENER_HPP
#define MKODBLISTENER_HPP

#include "BaseListener.h"
#include <QDateTime>
#include "MonitorDBController.hpp"

// Листенер, отвечающий за приём ПУПС, считываемого из 14Р732
class MKO_DB_Listener : public MonitorListenerInterface
{
public:
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }
	std::vector<MsgFromMonitorDB> get_mko_msg_list();
private:
	MsgFromMonitorDB convert_msg(const OMNI_msg& _msg);
	std::vector<MsgFromMonitorDB> mko_msg_list;
	QMutex mko_mutex;
};

#endif //MKODBLISTENER_HPP
