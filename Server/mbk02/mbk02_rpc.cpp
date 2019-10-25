#include "mbk02_rpc.h"

void RPC_mbk02_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_mbk02_SLOT_Object>(new RPC_mbk02_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_mbk02_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_mbk02_SIGNAL_Object>(new RPC_mbk02_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_mbk02_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
{
	QByteArray tmp_arr2;
	QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
	if (_connect) tmp_stream2 << QString("connect"); else tmp_stream2 << QString("disconnect");
	tmp_stream2 << signal_name;
	QByteArray tmp_arr3;
	QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
	tmp_stream3 << tmp_arr2.size();
	_sock->write(tmp_arr3 + tmp_arr2);
	_sock->waitForBytesWritten(3000);
}

void RPC_mbk02_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::dataReady)) {
		SRPCSignalClass::Instance().toLog("dataReady connected");
		emit connect_signal("dataReady()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart connected");
		emit connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete connected");
		emit connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::client_list_updated)) {
		SRPCSignalClass::Instance().toLog("client_list_updated connected");
		emit connect_signal("client_list_updated(QStringList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError connected");
		emit connect_signal("NPKError(int, QString)", true);
	}
}

void RPC_mbk02_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::dataReady)) {
		SRPCSignalClass::Instance().toLog("dataReady disconnected");
		//emit connect_signal("dataReady()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart disconnected");
		//emit connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete disconnected");
		//emit connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::client_list_updated)) {
		SRPCSignalClass::Instance().toLog("client_list_updated disconnected");
		//emit connect_signal("client_list_updated(QStringList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk02_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError disconnected");
		//emit connect_signal("NPKError(int, QString)", false);
	}
}

void RPC_mbk02_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("mbk02 new signal " + op_name);

			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toLogs(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "client_list_updated(QStringList)")
			{
				QStringList addr_list;
				tmp_stream >> addr_list;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " addr_list = "+RPCSignalClass::QVariantToString(addr_list));
				emit client_list_updated(addr_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "NPKError(int, QString)")
			{
				int code;
				tmp_stream >> code;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " code = "+RPCSignalClass::QVariantToString(code));
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("mbk02 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit NPKError(code, msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk02 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_mbk02_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished stopWorking");
}
bool RPC_mbk02_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
QString RPC_mbk02_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_mbk02_SLOT_Object::toProtocol(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished toProtocol");
}
void RPC_mbk02_SLOT_Object::toLog(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished toLog");
}
void RPC_mbk02_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished changeStatusFunc");
}
void RPC_mbk02_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished TestModules");
}
void RPC_mbk02_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished SetDepModules");
}
void RPC_mbk02_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished ReconfigModules");
}
void RPC_mbk02_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished TestAllModules");
}
int RPC_mbk02_SLOT_Object::USTANOVIT_MOSHHNOST_KPRD(int MOSHH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MOSHH);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_MOSHHNOST_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MOSHHNOST_KPRD(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_MOSHHNOST_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::PODKLYUCHIT_KPRD_VXOD(QString ANT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ANT);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call PODKLYUCHIT_KPRD_VXOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_KPRD_VXOD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished PODKLYUCHIT_KPRD_VXOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::IMYA_DISKA_KPRD(QString IMYA_DISKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DISKA);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call IMYA_DISKA_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMYA_DISKA_KPRD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished IMYA_DISKA_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::SFORMIROVAT_LITERY_KPRD(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOD_0);
	tmp_list << QVariant(SHAG);
	tmp_list << QVariant(SDVIG_0);
	tmp_list << QVariant(SDVIG_1);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call SFORMIROVAT_LITERY_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SFORMIROVAT_LITERY_KPRD(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished SFORMIROVAT_LITERY_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_LITERY);
	tmp_list << QVariant(RASSTROJKA);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_KPRD_CHASTOTA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_KPRD_CHASTOTA(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_KPRD_CHASTOTA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_SKOROST_KPI(QString SK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SK);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_SKOROST_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_SKOROST_KPI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_SKOROST_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_DLINA_KPI(QString D)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(D);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_DLINA_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_DLINA_KPI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_DLINA_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_ISKAZHENIE_KPI(int NR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NR);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_ISKAZHENIE_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_ISKAZHENIE_KPI(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_ISKAZHENIE_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_NORMA_KPI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_NORMA_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NORMA_KPI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_NORMA_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_NKL_SINXR(int NKL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NKL);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_NKL_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NKL_SINXR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_NKL_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_NKP_SINXR(int NKP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NKP);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_NKP_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NKP_SINXR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_NKP_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_NVS_SINXR(int NVS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NVS);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_NVS_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NVS_SINXR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_NVS_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_SCHZK_SINXR(int S1, int S2, int S3, int S4, int S5)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(S1);
	tmp_list << QVariant(S2);
	tmp_list << QVariant(S3);
	tmp_list << QVariant(S4);
	tmp_list << QVariant(S5);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_SCHZK_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_SCHZK_SINXR(int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_SCHZK_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_NK_KPI(int NK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NK);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_NK_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NK_KPI(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_NK_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::AVTO_SINXR(QString PK, int K)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PK);
	tmp_list << QVariant(K);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call AVTO_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("AVTO_SINXR(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished AVTO_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_PK1()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_PK1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_PK1()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_PK1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_PK2(int K)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(K);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_PK2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_PK2(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_PK2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::PEREDAT_PK1()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call PEREDAT_PK1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_PK1()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished PEREDAT_PK1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::PEREDAT_PK2()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call PEREDAT_PK2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_PK2()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished PEREDAT_PK2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONTROL_KPI1(int KPI, int SI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KPI);
	tmp_list << QVariant(SI);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONTROL_KPI1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KPI1(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONTROL_KPI1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONTROL_KPI2(QString VS, int SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VS);
	tmp_list << QVariant(SLOVO);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONTROL_KPI2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KPI2(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONTROL_KPI2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONTROL_NET_SCHZK(QString PR, QString SOB)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PR);
	tmp_list << QVariant(SOB);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONTROL_NET_SCHZK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NET_SCHZK(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONTROL_NET_SCHZK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONTROL_NET_KPI(QString KPI, QString SOB)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KPI);
	tmp_list << QVariant(SOB);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONTROL_NET_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NET_KPI(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONTROL_NET_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONTROL_KPI2_DINAMIKA(QString NAPR, QString VS, int SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(VS);
	tmp_list << QVariant(SLOVO);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONTROL_KPI2_DINAMIKA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KPI2_DINAMIKA(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONTROL_KPI2_DINAMIKA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONTROL_RKN(QString IMYA, QString PR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(PR);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONTROL_RKN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_RKN(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONTROL_RKN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYDAT_VX1_RKN(QString IMYA, int NK, QString PR_VNUTR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(NK);
	tmp_list << QVariant(PR_VNUTR);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYDAT_VX1_RKN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_VX1_RKN(QString, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYDAT_VX1_RKN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYDAT_KPRD(QString ZNACH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ZNACH);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYDAT_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPRD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYDAT_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYDAT_KPI_NEPRER(int S1, int Tv)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(S1);
	tmp_list << QVariant(Tv);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYDAT_KPI_NEPRER %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI_NEPRER(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYDAT_KPI_NEPRER %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYDAT_KPI(int p1, int p2, int p3, int p4)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(p1);
	tmp_list << QVariant(p2);
	tmp_list << QVariant(p3);
	tmp_list << QVariant(p4);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYDAT_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYDAT_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYDAT_KPI_TEXN(int CHISLO, int Tz, QString SIMV, int Tv)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(CHISLO);
	tmp_list << QVariant(Tz);
	tmp_list << QVariant(SIMV);
	tmp_list << QVariant(Tv);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYDAT_KPI_TEXN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI_TEXN(int, int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYDAT_KPI_TEXN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::KONFIG_KPI_PAUZA(int CHISLO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(CHISLO);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call KONFIG_KPI_PAUZA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONFIG_KPI_PAUZA(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished KONFIG_KPI_PAUZA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::MOSHHNOST_KPRD_DINAMIKA(QString NAPR, QString SIMVOL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(SIMVOL);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call MOSHHNOST_KPRD_DINAMIKA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MOSHHNOST_KPRD_DINAMIKA(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished MOSHHNOST_KPRD_DINAMIKA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_PARAMETROV_KPI(QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_PARAMETROV_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_PARAMETROV_KPI(QVariantList&)", tmp_list);
	IMYA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_PARAMETROV_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_PARAMETROV_SINXR(QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_PARAMETROV_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_PARAMETROV_SINXR(QVariantList&)", tmp_list);
	IMYA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_PARAMETROV_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_NK(int& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_NK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_NK(int&)", tmp_list);
	IMYA = tmp_list.at(0).toInt();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_NK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VKLYUCHIT_PIT_MBK02()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VKLYUCHIT_PIT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_PIT_MBK02()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VKLYUCHIT_PIT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYKLYUCHIT_PIT_MBK02()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYKLYUCHIT_PIT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_PIT_MBK02()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYKLYUCHIT_PIT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VKLYUCHIT_MBK02(int NOMER, QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VKLYUCHIT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_MBK02(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VKLYUCHIT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::VYKLYUCHIT_MBK02(QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call VYKLYUCHIT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_MBK02(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished VYKLYUCHIT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::IZMERIT_TOK(double& TOK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TOK);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call IZMERIT_TOK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IZMERIT_TOK(double&)", tmp_list);
	TOK = tmp_list.at(0).toDouble();
	tmp_ret_params += " TOK="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished IZMERIT_TOK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_LITERU_MBK02(int NOM, QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM);
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_LITERU_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_LITERU_MBK02(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_LITERU_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::USTANOVIT_LITERU_MBK02_KOD(int KOD, QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOD);
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call USTANOVIT_LITERU_MBK02_KOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_LITERU_MBK02_KOD(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished USTANOVIT_LITERU_MBK02_KOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::SMENIT_ANTENNU_MBK02()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call SMENIT_ANTENNU_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SMENIT_ANTENNU_MBK02()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished SMENIT_ANTENNU_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_LITERY_MBK02(int& NOM, QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM);
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_LITERY_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_LITERY_MBK02(int&, QString)", tmp_list);
	NOM = tmp_list.at(0).toInt();
	tmp_ret_params += " NOM="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_LITERY_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_LITERY_MBK02_KOD(int& KOD, QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOD);
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_LITERY_MBK02_KOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_LITERY_MBK02_KOD(int&, QString)", tmp_list);
	KOD = tmp_list.at(0).toInt();
	tmp_ret_params += " KOD="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_LITERY_MBK02_KOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_OK_MBK02(int& OK, QString LIN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(OK);
	tmp_list << QVariant(LIN);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_OK_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OK_MBK02(int&, QString)", tmp_list);
	OK = tmp_list.at(0).toInt();
	tmp_ret_params += " OK="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_OK_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::START_REG_MBK02()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call START_REG_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("START_REG_MBK02()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished START_REG_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::STOP_REG_MBK02()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call STOP_REG_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STOP_REG_MBK02()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished STOP_REG_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::STAT_MBK02(int& NULI, int& EDINICY)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NULI);
	tmp_list << QVariant(EDINICY);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call STAT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STAT_MBK02(int&, int&)", tmp_list);
	NULI = tmp_list.at(0).toInt();
	tmp_ret_params += " NULI="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	EDINICY = tmp_list.at(1).toInt();
	tmp_ret_params += " EDINICY="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished STAT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::SLOVO_MBK02(QString& SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SLOVO);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call SLOVO_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SLOVO_MBK02(QString&)", tmp_list);
	SLOVO = tmp_list.at(0).toString();
	tmp_ret_params += " SLOVO="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished SLOVO_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::OZHIDANIE(int VREMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call OZHIDANIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OZHIDANIE(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished OZHIDANIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_mbk02_SLOT_Object::CHTENIE_ARU_MBK02(QVariantList& ARU)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ARU);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call CHTENIE_ARU_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_ARU_MBK02(QVariantList&)", tmp_list);
	ARU = tmp_list.at(0).toList();
	tmp_ret_params += " ARU="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call finished CHTENIE_ARU_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_mbk02_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("mbk02 dynamic_call getStatus %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished getStatus");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_mbk02_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk02 dynamic_call finished Modules");
	return res.toList();
}
