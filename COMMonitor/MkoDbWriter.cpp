#include "MkoDbWriter.h"

void MKO_Db_Writer::run()
{
	monitor_ctrl = std::shared_ptr<MonitorDBController>(new MongoMonitorDBController());
	monitor_ctrl->tryConnect("", "", false);
	exec();
}

void MKO_Db_Writer::add_message_db(std::vector<MsgFromMonitorDB> _msg)
{
	monitor_ctrl->insertMKOData(_msg);
}