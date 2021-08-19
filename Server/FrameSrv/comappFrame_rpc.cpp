#include "comappFrame_rpc.h"

void RPC_comappFrame_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_comappFrame_SLOT_Object>(new RPC_comappFrame_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_comappFrame_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_comappFrame_SIGNAL_Object>(new RPC_comappFrame_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_comappFrame_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::toFrameLog)) {
		connect_signal("toFrameLog(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::timeStamp)) {
		connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::dataFromFrame)) {
		connect_signal("dataFromFrame(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::SelfTestStart)) {
		connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::SelfTestComplete)) {
		connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::toLogs)) {
		connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::emitAskReconnect)) {
		connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::emitRemoteCall)) {
		connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::keepAlive)) {
		connect_signal("keepAlive()", true);
	}
}

void RPC_comappFrame_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::toFrameLog)) {
		connect_signal("toFrameLog(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::timeStamp)) {
		connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::dataFromFrame)) {
		connect_signal("dataFromFrame(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::SelfTestStart)) {
		connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::SelfTestComplete)) {
		connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::toLogs)) {
		connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::emitAskReconnect)) {
		connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::emitRemoteCall)) {
		connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comappFrame_SIGNAL_Object::keepAlive)) {
		connect_signal("keepAlive()", false);
	}
}

void RPC_comappFrame_SIGNAL_Object::read_data()
{
	int tmp_size;
	while (_sock->bytesAvailable())
	{
		int tmp_bytes = _sock->bytesAvailable();
		while (tmp_bytes < 4)
		{
			_sock->waitForReadyRead(100);
			tmp_bytes = _sock->bytesAvailable();
		}
		QByteArray tmp_size_arr = _sock->read(4);
		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
		tmp_size_stream >> tmp_size;
		while (1)
		{
			tmp_bytes = _sock->bytesAvailable();
			if (tmp_bytes >= tmp_size)
				break;
			_sock->waitForReadyRead(500);
		}
		SRPCSignalClass::Instance().toLog(QString("%1 signal new data %2 bytes").arg(objectName()).arg(tmp_size));
		QByteArray tmp_arr = _sock->read(tmp_size);
		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
		while(!tmp_stream.atEnd())
		{
			QString op_name;
			tmp_stream >> op_name;
			int call_number;
			tmp_stream >> call_number;

			SRPCSignalClass::Instance().toLog("comappFrame new signal " + op_name);

			if (op_name == "toFrameLog(QString)")
			{
				QString str;
				tmp_stream >> str;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " str = "+RPCSignalClass::QVariantToString(str));
				emit toFrameLog(str);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
				emit timeStamp(tim_str);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(tim_str);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "dataFromFrame(QVariantList)")
			{
				QVariantList frame_data;
				tmp_stream >> frame_data;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " frame_data = "+RPCSignalClass::QVariantToString(frame_data));
				emit dataFromFrame(frame_data);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int msgType;
				tmp_stream >> msgType;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " msgType = "+RPCSignalClass::QVariantToString(msgType));
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
				emit emitAskReconnect(service_name, return_code);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(service_name);
				return_list << QVariant(return_code);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("comappFrame " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
				emit emitRemoteCall(name, args, res);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(name);
				return_list << QVariant(args);
				return_list << QVariant(res);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "keepAlive()")
			{
				emit keepAlive();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comappFrame signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

bool RPC_comappFrame_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_comappFrame_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call keepClientAlive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	tmp_ret_params += " _code="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished keepClientAlive %1").arg(tmp_ret_params));
}
void RPC_comappFrame_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished toProtocol");
}
void RPC_comappFrame_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished TestModules");
}
void RPC_comappFrame_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished SetDepModules");
}
void RPC_comappFrame_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished ReconfigModules");
}
void RPC_comappFrame_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished TestAllModules");
}
void RPC_comappFrame_SLOT_Object::BV_OnboardTimeSlot(int bv, QDateTime UTC)
{
	QVariantList tmp_list;
	tmp_list << QVariant(bv);
	tmp_list << QVariant(UTC);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call BV_OnboardTimeSlot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BV_OnboardTimeSlot(int, QDateTime)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished BV_OnboardTimeSlot");
}
QString RPC_comappFrame_SLOT_Object::getXML()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call getXML %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getXML()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished getXML %1").arg(tmp_ret_params));
	return res.toString();
}
int RPC_comappFrame_SLOT_Object::RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PUT);
	tmp_list << QVariant(CHIS_CVS);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call RCVS_NACHAT_PRIYOM_CVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RCVS_NACHAT_PRIYOM_CVS(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished RCVS_NACHAT_PRIYOM_CVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::RCVS_STOP_PRIYOM_CVS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call RCVS_STOP_PRIYOM_CVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RCVS_STOP_PRIYOM_CVS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished RCVS_STOP_PRIYOM_CVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::RCVS_OPROS(int& REZ)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZ);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call RCVS_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RCVS_OPROS(int&)", tmp_list);
	REZ = tmp_list.at(0).toInt();
	tmp_ret_params += " REZ="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished RCVS_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::VKLYUCHIT_NI_RTRCVS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call VKLYUCHIT_NI_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_NI_RTRCVS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished VKLYUCHIT_NI_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::VYKLYUCHIT_NI_RTRCVS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call VYKLYUCHIT_NI_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_NI_RTRCVS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished VYKLYUCHIT_NI_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::ISPOLZOVAT_NI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FZU1);
	tmp_list << QVariant(FZU2);
	tmp_list << QVariant(FZU3);
	tmp_list << QVariant(FZU4);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call ISPOLZOVAT_NI_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ISPOLZOVAT_NI_RTRCVS(QString, QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished ISPOLZOVAT_NI_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SHPK_OSN);
	tmp_list << QVariant(SHPK_REZ);
	tmp_list << QVariant(UPK_OSN);
	tmp_list << QVariant(UPK_REZ);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call VKLYUCHIT_REG_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_REG_RTRCVS(QString, QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished VKLYUCHIT_REG_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REAL_IMIT);
	tmp_list << QVariant(RPR_RFS_IMIT);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call ISTOCHNIK_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ISTOCHNIK_RTRCVS(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished ISTOCHNIK_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::DOSTAVKA_RTRCVS(QString DOSTAVKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(DOSTAVKA);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call DOSTAVKA_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("DOSTAVKA_RTRCVS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished DOSTAVKA_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_MASSIVA_MKO(QString BV, QString M, QVariantList& vals)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(vals);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_MASSIVA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_MASSIVA_MKO(QString, QString, QVariantList&)", tmp_list);
	vals = tmp_list.at(2).toList();
	tmp_ret_params += " vals="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_MASSIVA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_MASSIVA_MKO_SD(QString BV, QString M, QVariantList& vals)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(vals);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_MASSIVA_MKO_SD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_MASSIVA_MKO_SD(QString, QString, QVariantList&)", tmp_list);
	vals = tmp_list.at(2).toList();
	tmp_ret_params += " vals="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_MASSIVA_MKO_SD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_MASSIVA_VCH_SD(QString BV, QString M, QVariantList& vals)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(vals);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_MASSIVA_VCH_SD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_MASSIVA_VCH_SD(QString, QString, QVariantList&)", tmp_list);
	vals = tmp_list.at(2).toList();
	tmp_ret_params += " vals="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_MASSIVA_VCH_SD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_MASSIVA_UFK(QString BV, QString M, QVariantList& vals)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(vals);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_MASSIVA_UFK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_MASSIVA_UFK(QString, QString, QVariantList&)", tmp_list);
	vals = tmp_list.at(2).toList();
	tmp_ret_params += " vals="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_MASSIVA_UFK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_MASSIVA_UFK_SD(QString BV, QString M, QVariantList& vals)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(vals);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_MASSIVA_UFK_SD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_MASSIVA_UFK_SD(QString, QString, QVariantList&)", tmp_list);
	vals = tmp_list.at(2).toList();
	tmp_ret_params += " vals="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_MASSIVA_UFK_SD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_MASSIVA_MKO(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_MASSIVA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_MASSIVA_MKO(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_MASSIVA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_MASSIVA_MKO_ZNACH(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_MASSIVA_MKO_ZNACH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_MASSIVA_MKO_ZNACH(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_MASSIVA_MKO_ZNACH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_MASSIVA_UFK(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_MASSIVA_UFK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_MASSIVA_UFK(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_MASSIVA_UFK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SRAVNIT_MASSIV_MKO_UFK(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SRAVNIT_MASSIV_MKO_UFK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVNIT_MASSIV_MKO_UFK(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SRAVNIT_MASSIV_MKO_UFK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_VREMYA(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_VREMYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_VREMYA(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_VREMYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_UPR_INF(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_UPR_INF %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_UPR_INF(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_UPR_INF %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_NAVIGACIYA(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_NAVIGACIYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_NAVIGACIYA(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_NAVIGACIYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_ORIENTACIYA(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_ORIENTACIYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_ORIENTACIYA(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_ORIENTACIYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_KORREKCII(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_KORREKCII %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_KORREKCII(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_KORREKCII %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_ASN_NAVIGACIYA(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_ASN_NAVIGACIYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_ASN_NAVIGACIYA(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_ASN_NAVIGACIYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_TM(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_TM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_TM(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_TM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_SM(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_SM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_SM(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_SM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_IM(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_IM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_IM(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_IM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_MIRPK(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_MIRPK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_MIRPK(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_MIRPK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_UKP_TMCI(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_UKP_TMCI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_UKP_TMCI(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_UKP_TMCI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::PRINYAT_KADR_BRTK(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call PRINYAT_KADR_BRTK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PRINYAT_KADR_BRTK(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished PRINYAT_KADR_BRTK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::REZHIM_KONTR_KADRA(QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call REZHIM_KONTR_KADRA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REZHIM_KONTR_KADRA(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished REZHIM_KONTR_KADRA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::PRINYAT_VCH(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call PRINYAT_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PRINYAT_VCH(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished PRINYAT_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SP(int N, int CHBN, QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(CHBN);
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SP(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SCHBI(int N, QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SCHBI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SCHBI(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SCHBI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_SCHBI(QVariantList& SCHBI, int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SCHBI);
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_SCHBI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_SCHBI(QVariantList&, int)", tmp_list);
	SCHBI = tmp_list.at(0).toList();
	tmp_ret_params += " SCHBI="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_SCHBI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SCHBK(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SCHBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SCHBK(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SCHBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHT_SCHBK(QVariantList& SCHBK, int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SCHBK);
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHT_SCHBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_SCHBK(QVariantList&, int)", tmp_list);
	SCHBK = tmp_list.at(0).toList();
	tmp_ret_params += " SCHBK="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHT_SCHBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_KADR_KVIT(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_KADR_KVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KADR_KVIT(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_KADR_KVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_INF_CBK(int N, int M, int CHBN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(M);
	tmp_list << QVariant(CHBN);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_INF_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_INF_CBK(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_INF_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_DTK(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_DTK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_DTK(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_DTK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_KFK(int N, int M)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(M);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_KFK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KFK(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_KFK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SHI(int N, int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SHI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SHI(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SHI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_INFORMACII_BRTK(int TAKT1, int TAKT2, int TAKT3, int DANNYE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TAKT1);
	tmp_list << QVariant(TAKT2);
	tmp_list << QVariant(TAKT3);
	tmp_list << QVariant(DANNYE);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_INFORMACII_BRTK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_INFORMACII_BRTK(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_INFORMACII_BRTK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::POKAZAT_KADR(int N, int ST, int B)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(ST);
	tmp_list << QVariant(B);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call POKAZAT_KADR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POKAZAT_KADR(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished POKAZAT_KADR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::NACHAT_PRIEM_VCH(int N, QString IMYA_PAPKI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(IMYA_PAPKI);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call NACHAT_PRIEM_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NACHAT_PRIEM_VCH(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished NACHAT_PRIEM_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::STOP_PRIEM_VCH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call STOP_PRIEM_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STOP_PRIEM_VCH()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished STOP_PRIEM_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::POLUCHIT_STROKI_KADRA(int NOMER_KADRA, int I, int J, QVariantList& DANNYE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_KADRA);
	tmp_list << QVariant(I);
	tmp_list << QVariant(J);
	tmp_list << QVariant(DANNYE);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call POLUCHIT_STROKI_KADRA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_STROKI_KADRA(int, int, int, QVariantList&)", tmp_list);
	DANNYE = tmp_list.at(3).toList();
	tmp_ret_params += " DANNYE="+RPCSignalClass::QVariantToString(tmp_list.at(3));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished POLUCHIT_STROKI_KADRA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::VYDAT_PARAM_MKPRM(QString REZHIM, int NOMER, QVariant& IMYA_PARAM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(IMYA_PARAM);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call VYDAT_PARAM_MKPRM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_PARAM_MKPRM(QString, int, QVariant&)", tmp_list);
	IMYA_PARAM = tmp_list.at(2);
	tmp_ret_params += " IMYA_PARAM="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished VYDAT_PARAM_MKPRM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHTENIE_FAJLOV_KADRA(QString REZHIM, QString PUT, int IMIT_PRIEMA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(PUT);
	tmp_list << QVariant(IMIT_PRIEMA);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CHTENIE_FAJLOV_KADRA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_FAJLOV_KADRA(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CHTENIE_FAJLOV_KADRA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::STOP_CHTENIE_FAJLOV_KADRA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call STOP_CHTENIE_FAJLOV_KADRA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STOP_CHTENIE_FAJLOV_KADRA()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished STOP_CHTENIE_FAJLOV_KADRA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SP_TEST(int KADR_NACH, int KADR_KON, int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KADR_NACH);
	tmp_list << QVariant(KADR_KON);
	tmp_list << QVariant(STR_NACH);
	tmp_list << QVariant(STR_KON);
	tmp_list << QVariant(CHBN);
	tmp_list << QVariant(ETALON1);
	tmp_list << QVariant(TAKT);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SP_TEST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SP_TEST(int, int, int, int, int, QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SP_TEST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SP_TEST_FAJL(int KADR_NACH, int KADR_KON, int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KADR_NACH);
	tmp_list << QVariant(KADR_KON);
	tmp_list << QVariant(STR_NACH);
	tmp_list << QVariant(STR_KON);
	tmp_list << QVariant(CHBN);
	tmp_list << QVariant(IMYA_FAJLA);
	tmp_list << QVariant(TAKT);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SP_TEST_FAJL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SP_TEST_FAJL(int, int, int, int, int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SP_TEST_FAJL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::STOP_PRIEM_MKPRM()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call STOP_PRIEM_MKPRM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STOP_PRIEM_MKPRM()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished STOP_PRIEM_MKPRM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::MASSIV_PRINYATYX_BV(QVariantList& ZNACHENIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ZNACHENIYA);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call MASSIV_PRINYATYX_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MASSIV_PRINYATYX_BV(QVariantList&)", tmp_list);
	ZNACHENIYA = tmp_list.at(0).toList();
	tmp_ret_params += " ZNACHENIYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished MASSIV_PRINYATYX_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::TEK_REZHIM_PRIEMA_INF(QString& REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call TEK_REZHIM_PRIEMA_INF %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEK_REZHIM_PRIEMA_INF(QString&)", tmp_list);
	REZHIM = tmp_list.at(0).toString();
	tmp_ret_params += " REZHIM="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished TEK_REZHIM_PRIEMA_INF %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(ETALON);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_STR_GAS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_STR_GAS(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_STR_GAS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(ET_SHPK);
	tmp_list << QVariant(ET_UPK);
	tmp_list << QVariant(MO_POGRESH);
	tmp_list << QVariant(SKO_POGRESH);
	tmp_list << QVariant(IMYA_FAJLA_GAS);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SI_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SI_BAO(QString, QString, QString, double, double, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SI_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_SI_SPO_BO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SI_SPO_BO(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_SI_SPO_BO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_R1(QString IMYA_DIR, QString REZHIM, int POROG_KANALA, int START_KADR, int KOLICHESTVO_KADROV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(POROG_KANALA);
	tmp_list << QVariant(START_KADR);
	tmp_list << QVariant(KOLICHESTVO_KADROV);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_R1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_R1(QString, QString, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_R1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(D_SHPK1);
	tmp_list << QVariant(D_UPK1);
	tmp_list << QVariant(STOLB);
	tmp_list << QVariant(STR);
	tmp_list << QVariant(AMP);
	tmp_list << QVariant(IMYA_FAJLA_GAS);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_BAO_DEFEKT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_BAO_DEFEKT(QString, QVariantList, QVariantList, int, int, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_BAO_DEFEKT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::PREOBRAZ_KADR_V_KU10(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_VX_DIR);
	tmp_list << QVariant(IMYA_VYX_DIR);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call PREOBRAZ_KADR_V_KU10 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PREOBRAZ_KADR_V_KU10(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished PREOBRAZ_KADR_V_KU10 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::POBIT_SRAVN_KADR(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N, int PK, int PK_ET)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_KADRA);
	tmp_list << QVariant(ETALON_SHPK);
	tmp_list << QVariant(ETALON_UPK);
	tmp_list << QVariant(N);
	tmp_list << QVariant(PK);
	tmp_list << QVariant(PK_ET);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call POBIT_SRAVN_KADR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POBIT_SRAVN_KADR(QString, QString, QString, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished POBIT_SRAVN_KADR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::RASCHET_MASKA_DEFEKTY_BAO(QString IMYA_DIR, QString REZIM, QString GAS, double N_SIGMA, int KONTUR_STOLBEC, int KONTUR_STROKA, int PERCENTILE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(REZIM);
	tmp_list << QVariant(GAS);
	tmp_list << QVariant(N_SIGMA);
	tmp_list << QVariant(KONTUR_STOLBEC);
	tmp_list << QVariant(KONTUR_STROKA);
	tmp_list << QVariant(PERCENTILE);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call RASCHET_MASKA_DEFEKTY_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RASCHET_MASKA_DEFEKTY_BAO(QString, QString, QString, double, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished RASCHET_MASKA_DEFEKTY_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::OBRABOTKA_SI_BAO(QString IMYA_DIR, QString GAS, QString REZIM, int AMIN, int AMAX, int PERCENTILE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(GAS);
	tmp_list << QVariant(REZIM);
	tmp_list << QVariant(AMIN);
	tmp_list << QVariant(AMAX);
	tmp_list << QVariant(PERCENTILE);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call OBRABOTKA_SI_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OBRABOTKA_SI_BAO(QString, QString, QString, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished OBRABOTKA_SI_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SRAVNIT_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MO, double SKO, int NESRAV_MERTV, int NESRAV_MO, int NESRAV_SKO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR1);
	tmp_list << QVariant(IMYA_DIR2);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(MO);
	tmp_list << QVariant(SKO);
	tmp_list << QVariant(NESRAV_MERTV);
	tmp_list << QVariant(NESRAV_MO);
	tmp_list << QVariant(NESRAV_SKO);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SRAVNIT_SI_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVNIT_SI_BAO(QString, QString, QString, double, double, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SRAVNIT_SI_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::VYVESTI_VCH(QString SOOBSHHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SOOBSHHENIE);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call VYVESTI_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYVESTI_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished VYVESTI_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_INF_KADRA(int KADR_NACH, int KADR_KON, QVariantList TIP_INF1, QVariantList ETALON1, int CHBN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KADR_NACH);
	tmp_list << QVariant(KADR_KON);
	tmp_list << QVariant(TIP_INF1);
	tmp_list << QVariant(ETALON1);
	tmp_list << QVariant(CHBN);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_INF_KADRA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_INF_KADRA(int, int, QVariantList, QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_INF_KADRA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FAJL_ETALON);
	tmp_list << QVariant(PUT_K_KADRAM);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SRAVN_SI_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVN_SI_BKOI(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SRAVN_SI_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::PREOBRAZ_KIA_BAO_V_KU10(QString IMYA_VX_FAIL, QString REZHIM, QString IMYA_VYX_DIR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_VX_FAIL);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(IMYA_VYX_DIR);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call PREOBRAZ_KIA_BAO_V_KU10 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PREOBRAZ_KIA_BAO_V_KU10(QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished PREOBRAZ_KIA_BAO_V_KU10 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::POSTR_SPEKTR_SI_BAO(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(IMYA_FAJLA_GAS);
	tmp_list << QVariant(N_STR);
	tmp_list << QVariant(N_OTS);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call POSTR_SPEKTR_SI_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POSTR_SPEKTR_SI_BAO(QString, QString, QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished POSTR_SPEKTR_SI_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SRAVN_SPEKTR_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MIN_CHAST, double MAX_CHAST, double OTL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR1);
	tmp_list << QVariant(IMYA_DIR2);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(MIN_CHAST);
	tmp_list << QVariant(MAX_CHAST);
	tmp_list << QVariant(OTL);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SRAVN_SPEKTR_SI_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVN_SPEKTR_SI_BAO(QString, QString, QString, double, double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SRAVN_SPEKTR_SI_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::POSTR_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS, int N_KADR_SERIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(IMYA_FAJLA_GAS);
	tmp_list << QVariant(N_STR);
	tmp_list << QVariant(N_OTS);
	tmp_list << QVariant(N_KADR_SERIYA);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call POSTR_SPEKTR_SI_BAO_ETALON %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POSTR_SPEKTR_SI_BAO_ETALON(QString, QString, QString, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished POSTR_SPEKTR_SI_BAO_ETALON %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SRAVN_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR_ETALON);
	tmp_list << QVariant(IMYA_DIR_EKSPERIMENT);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(MIN_CHAST);
	tmp_list << QVariant(MAKS_CHAST);
	tmp_list << QVariant(N_SIGMA);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SRAVN_SPEKTR_SI_BAO_ETALON %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVN_SPEKTR_SI_BAO_ETALON(QString, QString, QString, double, double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SRAVN_SPEKTR_SI_BAO_ETALON %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SRAVN_SPEKTR_SI_BAO_ETALON2(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR_ETALON);
	tmp_list << QVariant(IMYA_DIR_EKSPERIMENT);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(MIN_CHAST);
	tmp_list << QVariant(MAKS_CHAST);
	tmp_list << QVariant(N_SIGMA);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SRAVN_SPEKTR_SI_BAO_ETALON2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVN_SPEKTR_SI_BAO_ETALON2(QString, QString, QString, double, double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SRAVN_SPEKTR_SI_BAO_ETALON2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_MCHI(QString BV, QString REZHIM, QVariantList NOM_PAR1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(NOM_PAR1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_MCHI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_MCHI(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_MCHI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_MASSIVA_VCH(QString BV_NACH, QString BV_KON, QString IMYA_MASSIVA, QVariantList NOM1_ZNACH1, int& TIP_OSHIBKI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV_NACH);
	tmp_list << QVariant(BV_KON);
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOM1_ZNACH1);
	tmp_list << QVariant(TIP_OSHIBKI);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_MASSIVA_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_MASSIVA_VCH(QString, QString, QString, QVariantList, int&)", tmp_list);
	TIP_OSHIBKI = tmp_list.at(4).toInt();
	tmp_ret_params += " TIP_OSHIBKI="+RPCSignalClass::QVariantToString(tmp_list.at(4));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_MASSIVA_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::KONTROL_MASSIVA_UFK_VCH(QString IMYA_MASSIVA, QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call KONTROL_MASSIVA_UFK_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_MASSIVA_UFK_VCH(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished KONTROL_MASSIVA_UFK_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::PODKLYUCHIT_MKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call PODKLYUCHIT_MKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_MKI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished PODKLYUCHIT_MKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::OTKLYUCHIT_MKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call OTKLYUCHIT_MKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_MKI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished OTKLYUCHIT_MKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::UST_REZH_KADR_MKI(QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call UST_REZH_KADR_MKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_REZH_KADR_MKI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished UST_REZH_KADR_MKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SNYAT_REZH_KADR_MKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SNYAT_REZH_KADR_MKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_REZH_KADR_MKI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SNYAT_REZH_KADR_MKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::NACHAT_PRIEM_MKPRM(int N, QString IMYA_PAPKI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(IMYA_PAPKI);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call NACHAT_PRIEM_MKPRM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NACHAT_PRIEM_MKPRM(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished NACHAT_PRIEM_MKPRM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::SOBYTIYA_KB_VCH(QString BV, QString VID)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(VID);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call SOBYTIYA_KB_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SOBYTIYA_KB_VCH(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished SOBYTIYA_KB_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::ZAPROS_PRINYATYX_MD_CBK(QString TBV_NACH, QString TBV_KON)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TBV_NACH);
	tmp_list << QVariant(TBV_KON);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call ZAPROS_PRINYATYX_MD_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPROS_PRINYATYX_MD_CBK(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished ZAPROS_PRINYATYX_MD_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CIKLOGRAMMA_VCH_KONTROL(QString IMYA, QString SHAGI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(SHAGI);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CIKLOGRAMMA_VCH_KONTROL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_VCH_KONTROL(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CIKLOGRAMMA_VCH_KONTROL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CIKLOGRAMMA_VCH_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CIKLOGRAMMA_VCH_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_VCH_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CIKLOGRAMMA_VCH_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CIKLOGRAMMA_VCH_OPROS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CIKLOGRAMMA_VCH_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_VCH_OPROS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CIKLOGRAMMA_VCH_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CIKLOGRAMMA_VCH_SHAGI_OPROS(QString SHAGI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SHAGI);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CIKLOGRAMMA_VCH_SHAGI_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_VCH_SHAGI_OPROS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CIKLOGRAMMA_VCH_SHAGI_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CIKLOGRAMMA_VCH_BLOK_OPROS(QString BLOK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BLOK);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call CIKLOGRAMMA_VCH_BLOK_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_VCH_BLOK_OPROS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished CIKLOGRAMMA_VCH_BLOK_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_comappFrame_SLOT_Object::setDefaultPath(const QString& path)
{
	QVariantList tmp_list;
	tmp_list << QVariant(path);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call setDefaultPath %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("setDefaultPath(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished setDefaultPath");
}
void RPC_comappFrame_SLOT_Object::stopSendFrameInf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call stopSendFrameInf %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopSendFrameInf()", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished stopSendFrameInf");
}
void RPC_comappFrame_SLOT_Object::kpiSended()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call kpiSended %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("kpiSended()", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished kpiSended");
}
bool RPC_comappFrame_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call connect_to_monitor %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_to_monitor()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished connect_to_monitor %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_comappFrame_SLOT_Object::infToFile(QString str, bool with_time_mark)
{
	QVariantList tmp_list;
	tmp_list << QVariant(str);
	tmp_list << QVariant(with_time_mark);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call infToFile %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("infToFile(QString, bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished infToFile");
}
QString RPC_comappFrame_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_comappFrame_SLOT_Object::imitInfUpdate(QVariantList new_inf, int type)
{
	QVariantList tmp_list;
	tmp_list << QVariant(new_inf);
	tmp_list << QVariant(type);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call imitInfUpdate %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("imitInfUpdate(QVariantList, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished imitInfUpdate");
}
int RPC_comappFrame_SLOT_Object::get_CHBN()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call get_CHBN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("get_CHBN()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comappFrame dynamic_call finished get_CHBN %1").arg(tmp_ret_params));
	return res.toInt();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_comappFrame_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished Modules");
	return res.toList();
}
int RPC_comappFrame_SLOT_Object::prop_RECEIVE_MKI_FRAMES_COUNT()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call prop_RECEIVE_MKI_FRAMES_COUNT");
	dynamic_call("prop_RECEIVE_MKI_FRAMES_COUNT()", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished prop_RECEIVE_MKI_FRAMES_COUNT");
	return res.toInt();
}
int RPC_comappFrame_SLOT_Object::CHBN()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call CHBN");
	dynamic_call("CHBN()", tmp_list);
	SRPCSignalClass::Instance().toLog("comappFrame dynamic_call finished CHBN");
	return res.toInt();
}
