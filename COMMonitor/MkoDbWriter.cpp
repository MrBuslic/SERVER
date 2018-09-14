#include "MkoDbWriter.h"

void MKO_Db_Writer::run()
{
	monitor_ctrl = std::shared_ptr<MonitorDBController>(new MongoMonitorDBController());
	if (!monitor_ctrl->tryConnect("", "", false))
		return;

	bv_ctrl = std::shared_ptr<BVDBController>(new MongoBVDBController());
	if (!bv_ctrl->tryConnect("", "", false))
		return;


	exec();
}

void MKO_Db_Writer::add_message_db(std::vector<MsgFromMonitorDB> _msg)
{
	monitor_ctrl->insertMKOData(_msg);
}

void MKO_Db_Writer::add_message_bv(long long time_stamp, int bv, QDateTime utc)
{
	bv_ctrl->insertBVData(time_stamp, bv, utc.toMSecsSinceEpoch());
}