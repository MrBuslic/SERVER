#ifndef MCANPKLISTENER_HPP
#define MCANPKLISTENER_HPP

#include "BaseListener.h"
//#include <multimap>

class MCANPKListener : public MonitorListenerInterface
{
public:
	void Commit(const OMNI_msg& mko_msg) override;
	void UpdateConfiguration(const QVariantList& add, const QVariantList& remove);
protected:
	//typedef QList<unsigned short> CMD_DATA;
	typedef QVariantList CMD_DATA;
	std::multimap<unsigned short, CMD_DATA> m_current_cfg;
};

#endif