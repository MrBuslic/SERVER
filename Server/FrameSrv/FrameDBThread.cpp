#include "FrameDBThread.h"
#include "instruments.h"

FrameDBObject::FrameDBObject()
{
	MongoFrameDBController* tmp_ptr = new MongoFrameDBController();
	frame_db_ctrl = std::dynamic_pointer_cast<FrameDBController>(std::shared_ptr<MongoFrameDBController>(tmp_ptr));

	frame_connected = frame_db_ctrl->tryConnect("", "127.0.0.1:27018", false);
}

void FrameDBObject::newFrame(QVariant _msg)
{
	if (frame_connected && frame_db_ctrl->isConnected())
		frame_db_ctrl->insertFrameData(qvariant_cast<MsgFromFrameDB>(_msg));
}

void FrameDBThread::run()
{
	FrameDBObject* db_obj = new FrameDBObject;
	connect(this, &FrameDBThread::newFrameSignal, db_obj, &FrameDBObject::newFrame);
	exec();
}