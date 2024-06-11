#include "bkoi1_rpc.h"

void RPC_bkoi1_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_bkoi1_SLOT_Object>(new RPC_bkoi1_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_bkoi1_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_bkoi1_SIGNAL_Object>(new RPC_bkoi1_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_bkoi1_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::timeStamp)) {
		connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::dataReady)) {
		connect_signal("dataReady()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::SelfTestStart)) {
		connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::SelfTestComplete)) {
		connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::QueryOption)) {
		connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::toLogs)) {
		connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::toLogsList)) {
		connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::changeStatus)) {
		connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::emitAskReconnect)) {
		connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::emitRemoteCall)) {
		connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::keepAlive)) {
		connect_signal("keepAlive()", true);
	}
}

void RPC_bkoi1_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::timeStamp)) {
		connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::dataReady)) {
		connect_signal("dataReady()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::SelfTestStart)) {
		connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::SelfTestComplete)) {
		connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::QueryOption)) {
		connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::toLogs)) {
		connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::toLogsList)) {
		connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::changeStatus)) {
		connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::emitAskReconnect)) {
		connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::emitRemoteCall)) {
		connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi1_SIGNAL_Object::keepAlive)) {
		connect_signal("keepAlive()", false);
	}
}

void RPC_bkoi1_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("bkoi1 new signal " + op_name);

			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "dataReady()")
			{
				emit dataReady();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
				emit QueryOption(message, accepted);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(message);
				return_list << QVariant(accepted);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int msgType;
				tmp_stream >> msgType;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " msgType = "+RPCSignalClass::QVariantToString(msgType));
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("bkoi1 " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_bkoi1_SLOT_Object::setDefaultPath(const QString& path)
{
	QVariantList tmp_list;
	tmp_list << QVariant(path);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call setDefaultPath %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("setDefaultPath(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished setDefaultPath");
}
void RPC_bkoi1_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished stopWorking");
}
bool RPC_bkoi1_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_bkoi1_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call keepClientAlive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	tmp_ret_params += " _code="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished keepClientAlive %1").arg(tmp_ret_params));
}
QString RPC_bkoi1_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_bkoi1_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished toProtocol");
}
void RPC_bkoi1_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished toLog");
}
void RPC_bkoi1_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished changeStatusFunc");
}
void RPC_bkoi1_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished TestModules");
}
void RPC_bkoi1_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished SetDepModules");
}
void RPC_bkoi1_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished ReconfigModules");
}
void RPC_bkoi1_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished TestAllModules");
}
int RPC_bkoi1_SLOT_Object::USTANOVIT_OBMEN_MKO(int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call USTANOVIT_OBMEN_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_OBMEN_MKO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished USTANOVIT_OBMEN_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(LINIYA);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call USTANOVIT_LINIYA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_LINIYA_MKO(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished USTANOVIT_LINIYA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH, int CHISLO, int POZ, int BIT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(ZNACH);
	tmp_list << QVariant(CHISLO);
	tmp_list << QVariant(POZ);
	tmp_list << QVariant(BIT);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call USTANOVIT_ISKAZHENIYA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_ISKAZHENIYA_MKO(QString, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished USTANOVIT_ISKAZHENIYA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::SNYAT_ISKAZHENIYA_MKO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call SNYAT_ISKAZHENIYA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_ISKAZHENIYA_MKO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished SNYAT_ISKAZHENIYA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ZAPIS_AB_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPIS_AB_NEP(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished ZAPIS_AB_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::CHTENIE_AB_NEP(int A, int P_A, int CHSD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(CHSD);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call CHTENIE_AB_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_AB_NEP(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished CHTENIE_AB_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VYDAT_OU_NEP(QString IMYA, int A)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(A);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call VYDAT_OU_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_OU_NEP(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished VYDAT_OU_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZADAT_NAPRYAZHENIE(int NAPR, int KANAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(KANAL);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ZADAT_NAPRYAZHENIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_NAPRYAZHENIE(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished ZADAT_NAPRYAZHENIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZAPIS_AB_NEP_FAJL(int A, int P_A, QString IMYA_FAILA, int ZAD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(IMYA_FAILA);
	tmp_list << QVariant(ZAD);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ZAPIS_AB_NEP_FAJL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPIS_AB_NEP_FAJL(int, int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished ZAPIS_AB_NEP_FAJL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::PEREZAGRUZIT_MONITOR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call PEREZAGRUZIT_MONITOR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREZAGRUZIT_MONITOR()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished PEREZAGRUZIT_MONITOR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::UST_VYX_MFSK24E(QVariantList MASKA, QVariantList NOV_ZNACH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MASKA);
	tmp_list << QVariant(NOV_ZNACH);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call UST_VYX_MFSK24E %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_VYX_MFSK24E(QVariantList, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished UST_VYX_MFSK24E %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::IMP_KOM_MFSK24E(QVariantList MASKA, double T)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MASKA);
	tmp_list << QVariant(T);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call IMP_KOM_MFSK24E %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMP_KOM_MFSK24E(QVariantList, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished IMP_KOM_MFSK24E %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS)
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
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call KONTROL_SI_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SI_BAO(QString, QString, QString, double, double, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished KONTROL_SI_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS)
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
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call KONTROL_BAO_DEFEKT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_BAO_DEFEKT(QString, QVariantList, QVariantList, int, int, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished KONTROL_BAO_DEFEKT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::PREOBRAZ_KADR_V_KU10_BKOI(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_VX_DIR);
	tmp_list << QVariant(IMYA_VYX_DIR);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call PREOBRAZ_KADR_V_KU10_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PREOBRAZ_KADR_V_KU10_BKOI(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished PREOBRAZ_KADR_V_KU10_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::POBIT_SRAVN_KADR_BKOI(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_KADRA);
	tmp_list << QVariant(ETALON_SHPK);
	tmp_list << QVariant(ETALON_UPK);
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call POBIT_SRAVN_KADR_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POBIT_SRAVN_KADR_BKOI(QString, QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished POBIT_SRAVN_KADR_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call KONTROL_SI_SPO_BO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SI_SPO_BO(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished KONTROL_SI_SPO_BO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FAJL_ETALON);
	tmp_list << QVariant(PUT_K_KADRAM);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call SRAVN_SI_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVN_SI_BKOI(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished SRAVN_SI_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::POBIT_SRAVN_FAJLY_BKOI(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_FAJLA1);
	tmp_list << QVariant(IMYA_FAJLA2);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(CHBN);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call POBIT_SRAVN_FAJLY_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POBIT_SRAVN_FAJLY_BKOI(QString, QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished POBIT_SRAVN_FAJLY_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::KONTROL_SP_TEST_BKOI(QString IMYA_DIR, QString REZHIM, int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(STR_NACH);
	tmp_list << QVariant(STR_KON);
	tmp_list << QVariant(CHBN);
	tmp_list << QVariant(ETALON1);
	tmp_list << QVariant(TAKT);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call KONTROL_SP_TEST_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SP_TEST_BKOI(QString, QString, int, int, int, QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished KONTROL_SP_TEST_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::KONTROL_SP_TEST_BKOI_FAJL(QString IMYA_DIR, QString REZHIM, int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(STR_NACH);
	tmp_list << QVariant(STR_KON);
	tmp_list << QVariant(CHBN);
	tmp_list << QVariant(IMYA_FAJLA);
	tmp_list << QVariant(TAKT);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call KONTROL_SP_TEST_BKOI_FAJL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SP_TEST_BKOI_FAJL(QString, QString, int, int, int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished KONTROL_SP_TEST_BKOI_FAJL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DIR);
	tmp_list << QVariant(ETALON);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call KONTROL_STR_GAS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_STR_GAS(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished KONTROL_STR_GAS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::REZHIM_PRIYOM_BKOI(QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call REZHIM_PRIYOM_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REZHIM_PRIYOM_BKOI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished REZHIM_PRIYOM_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZAPUSK_PRIYOM_BKOI(QString REZHIM, int KADROV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(KADROV);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ZAPUSK_PRIYOM_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSK_PRIYOM_BKOI(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished ZAPUSK_PRIYOM_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VYGRUZKA_PRIYOM_BKOI(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call VYGRUZKA_PRIYOM_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYGRUZKA_PRIYOM_BKOI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished VYGRUZKA_PRIYOM_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PUT);
	tmp_list << QVariant(CHIS_CVS);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call RCVS_NACHAT_PRIYOM_CVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RCVS_NACHAT_PRIYOM_CVS(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished RCVS_NACHAT_PRIYOM_CVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::RCVS_STOP_PRIYOM_CVS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call RCVS_STOP_PRIYOM_CVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RCVS_STOP_PRIYOM_CVS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished RCVS_STOP_PRIYOM_CVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::RCVS_OPROS(int& REZ)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZ);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call RCVS_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RCVS_OPROS(int&)", tmp_list);
	REZ = tmp_list.at(0).toInt();
	tmp_ret_params += " REZ="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished RCVS_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VKLYUCHIT_NI_RTRCVS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call VKLYUCHIT_NI_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_NI_RTRCVS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished VKLYUCHIT_NI_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VYKLYUCHIT_NI_RTRCVS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call VYKLYUCHIT_NI_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_NI_RTRCVS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished VYKLYUCHIT_NI_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ISPOLZOVAT_BI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FZU1);
	tmp_list << QVariant(FZU2);
	tmp_list << QVariant(FZU3);
	tmp_list << QVariant(FZU4);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ISPOLZOVAT_BI_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ISPOLZOVAT_BI_RTRCVS(QString, QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished ISPOLZOVAT_BI_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SHPK_OSN);
	tmp_list << QVariant(SHPK_REZ);
	tmp_list << QVariant(UPK_OSN);
	tmp_list << QVariant(UPK_REZ);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call VKLYUCHIT_REG_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_REG_RTRCVS(QString, QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished VKLYUCHIT_REG_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REAL_IMIT);
	tmp_list << QVariant(RPR_RFS_IMIT);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call ISTOCHNIK_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ISTOCHNIK_RTRCVS(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished ISTOCHNIK_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::DOSTAVKA_RTRCVS(QString DOSTAVKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(DOSTAVKA);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call DOSTAVKA_RTRCVS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("DOSTAVKA_RTRCVS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished DOSTAVKA_RTRCVS %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_bkoi1_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call getStatus %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished getStatus");
}
bool RPC_bkoi1_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call connect_to_monitor %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_to_monitor()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi1 dynamic_call finished connect_to_monitor %1").arg(tmp_ret_params));
	return res.toBool();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_bkoi1_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished Modules");
	return res.toList();
}
QVariantList RPC_bkoi1_SLOT_Object::MKO_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call MKO_buf");
	dynamic_call("MKO_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished MKO_buf");
	return res.toList();
}
int RPC_bkoi1_SLOT_Object::prop_OS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call prop_OS");
	dynamic_call("prop_OS()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished prop_OS");
	return res.toInt();
}
bool RPC_bkoi1_SLOT_Object::prop_EXCHANGE_FLAG()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call prop_EXCHANGE_FLAG");
	dynamic_call("prop_EXCHANGE_FLAG()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished prop_EXCHANGE_FLAG");
	return res.toBool();
}
