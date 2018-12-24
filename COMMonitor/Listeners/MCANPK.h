#ifndef MCANPKLISTENER_HPP
#define MCANPKLISTENER_HPP

#include "BaseListener.h"

class MCANPKListener : public MonitorListenerInterface
{
public:
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }
	void UpdateConfiguration(const QVariantList& add, const QVariantList& remove);

protected:
	typedef QVariantList CMD_DATA;

	typedef std::pair<unsigned short /*КС*/, CMD_DATA /*СД*/> CONTROL_DATA;
	typedef std::list<CONTROL_DATA> CFG;
	CFG m_current_cfg;
};

#endif