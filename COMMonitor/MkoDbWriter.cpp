#include "MkoDbWriter.h"

void MKO_Db_Writer::run()
{
	monitor_ctrl = std::shared_ptr<MonitorDBController>(new MongoMonitorDBController());
	mko_connected = monitor_ctrl->tryConnect("", "", false);

	bv_ctrl = std::shared_ptr<BVDBController>(new MongoBVDBController());
	bv_connected = bv_ctrl->tryConnect("", "", false);

	exec();
}

void MKO_Db_Writer::add_message_db(std::vector<MsgFromMonitorDB> _msg)
{
	if (mko_connected && monitor_ctrl->isConnected())
		monitor_ctrl->insertMKOData(_msg);
}

void MKO_Db_Writer::add_message_bv(long long time_stamp, int bv, QDateTime utc)
{
	if (bv_connected && bv_ctrl->isConnected())
		bv_ctrl->insertBVData(time_stamp/1000, bv, utc.toMSecsSinceEpoch());
}