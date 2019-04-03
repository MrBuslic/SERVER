#include "MKO_db.h"

void MKO_DB_Listener::Commit(const OMNI_msg::SPtr& mko_msg) 
{
	//static int sleep_cnt = 0;
	//sleep_cnt++;
	//if (sleep_cnt % 200 == 0)
	//	Sleep(8000);

	MsgFromMonitorDB tmp_msg = convert_msg(*mko_msg);
	QMutexLocker lock(&mko_mutex);
	mko_msg_list.push_back(tmp_msg);
}

MsgFromMonitorDB MKO_DB_Listener::convert_msg(const OMNI_msg& _msg)
{
	MsgFromMonitorDB tmp_msg(_msg.raw_time_stamp, _msg.addr, _msg.saddr, _msg.chan, _msg.nWords, _msg.cwd, _msg.receive, _msg.swd, _msg.reserveBus);
	tmp_msg.data.reserve(_msg.words.count());
	std::transform(_msg.words.cbegin(), _msg.words.cend(), std::back_inserter(tmp_msg.data), [](const QVariant& w){
		return w.toUInt();
	});
	return std::move(tmp_msg);
}

std::vector<MsgFromMonitorDB> MKO_DB_Listener::get_mko_msg_list()
{
	std::vector<MsgFromMonitorDB> tmp_msg_list;

	QMutexLocker lock(&mko_mutex);
	tmp_msg_list.swap(mko_msg_list);
	return std::move(tmp_msg_list);
}