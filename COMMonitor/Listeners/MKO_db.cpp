#include "MKO_db.h"

void MKO_DB_Listener::Commit(const OMNI_msg& mko_msg) 
{
	MsgFromMonitorDB tmp_msg = convert_msg(mko_msg);
	mko_mutex.lock();
	mko_msg_list.push_back(tmp_msg);
	mko_mutex.unlock();
}

MsgFromMonitorDB MKO_DB_Listener::convert_msg(const OMNI_msg& _msg)
{
	MsgFromMonitorDB tmp_msg(_msg.raw_time_stamp, _msg.addr, _msg.saddr, _msg.chan, _msg.nWords, _msg.cwd, _msg.receive, _msg.swd, _msg.reserveBus);
	if (!_msg.words.isEmpty())
	{
		foreach(const QVariant w, _msg.words)
			tmp_msg.data.push_back(w.toUInt());
	}
	return tmp_msg;
}

std::vector<MsgFromMonitorDB> MKO_DB_Listener::get_mko_msg_list()
{
	std::vector<MsgFromMonitorDB> tmp_msg_list;
	mko_mutex.lock();
	tmp_msg_list = mko_msg_list;
	mko_msg_list.clear();
	mko_mutex.unlock();
	return tmp_msg_list;
}