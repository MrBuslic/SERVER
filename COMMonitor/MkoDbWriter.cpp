#include "MkoDbWriter.h"

void MKO_Db_Writer::run()
{
	monitor_ctrl = std::make_unique<MongoMonitorDBController_v3>();
	mko_connected = monitor_ctrl->tryConnect("", "127.0.0.1:27018", false);

	bv_ctrl = std::make_unique<MongoBVDBController_v3>();
	bv_connected = bv_ctrl->tryConnect("", "127.0.0.1:27018", false);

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