#include "UKP_rpc.h"

void RPC_UKP_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_UKP_SLOT_Object>(new RPC_UKP_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_UKP_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_UKP_SIGNAL_Object>(new RPC_UKP_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_UKP_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_UKP_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart connected");
		emit connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete connected");
		emit connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::AbImitatorsListUpdate)) {
		SRPCSignalClass::Instance().toLog("AbImitatorsListUpdate connected");
		emit connect_signal("AbImitatorsListUpdate(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::hasNewTdData)) {
		SRPCSignalClass::Instance().toLog("hasNewTdData connected");
		emit connect_signal("hasNewTdData(QVariantList)", true);
	}
}

void RPC_UKP_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart disconnected");
		//emit connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete disconnected");
		//emit connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::AbImitatorsListUpdate)) {
		SRPCSignalClass::Instance().toLog("AbImitatorsListUpdate disconnected");
		//emit connect_signal("AbImitatorsListUpdate(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_UKP_SIGNAL_Object::hasNewTdData)) {
		SRPCSignalClass::Instance().toLog("hasNewTdData disconnected");
		//emit connect_signal("hasNewTdData(QVariantList)", false);
	}
}

void RPC_UKP_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("UKP new signal " + op_name);

			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int msgType;
				tmp_stream >> msgType;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " msgType = "+RPCSignalClass::QVariantToString(msgType));
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "AbImitatorsListUpdate(QVariantList)")
			{
				QVariantList ab_list;
				tmp_stream >> ab_list;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " ab_list = "+RPCSignalClass::QVariantToString(ab_list));
				emit AbImitatorsListUpdate(ab_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "hasNewTdData(QVariantList)")
			{
				QVariantList data;
				tmp_stream >> data;
				SRPCSignalClass::Instance().toLog("UKP " + op_name +" call_number "+ QString::number(call_number) + " data = "+RPCSignalClass::QVariantToString(data));
				emit hasNewTdData(data);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("UKP signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_UKP_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished stopWorking");
}
bool RPC_UKP_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_UKP_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call keepClientAlive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	tmp_ret_params += " _code="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished keepClientAlive %1").arg(tmp_ret_params));
}
QString RPC_UKP_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_UKP_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished toProtocol");
}
void RPC_UKP_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished toLog");
}
void RPC_UKP_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished changeStatusFunc");
}
void RPC_UKP_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished TestModules");
}
void RPC_UKP_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished SetDepModules");
}
void RPC_UKP_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished ReconfigModules");
}
void RPC_UKP_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished TestAllModules");
}
void RPC_UKP_SLOT_Object::BV_OnboardTimeSlot(int bv, QDateTime UTC)
{
	QVariantList tmp_list;
	tmp_list << QVariant(bv);
	tmp_list << QVariant(UTC);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call BV_OnboardTimeSlot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BV_OnboardTimeSlot(int, QDateTime)", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished BV_OnboardTimeSlot");
}
void RPC_UKP_SLOT_Object::init_arr_names()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call init_arr_names %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("init_arr_names()", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished init_arr_names");
}
int RPC_UKP_SLOT_Object::IMITACIYA_UKP(int VKL, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VKL);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call IMITACIYA_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMITACIYA_UKP(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished IMITACIYA_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_UKP_SLOT_Object::ZADAT_DANNYE_IMIT_UKP(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MASSIV);
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call ZADAT_DANNYE_IMIT_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_UKP(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished ZADAT_DANNYE_IMIT_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_UKP_SLOT_Object::ZADAT_DANNYE_IMIT_UKP_FAJL(QString FAJL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FAJL);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call ZADAT_DANNYE_IMIT_UKP_FAJL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_UKP_FAJL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished ZADAT_DANNYE_IMIT_UKP_FAJL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_UKP_SLOT_Object::OPROS_IMIT_UKP(int& SOST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SOST);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call OPROS_IMIT_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OPROS_IMIT_UKP(int&)", tmp_list);
	SOST = tmp_list.at(0).toInt();
	tmp_ret_params += " SOST="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished OPROS_IMIT_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_UKP_SLOT_Object::IGNOR_VREMYA_UKP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call IGNOR_VREMYA_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IGNOR_VREMYA_UKP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished IGNOR_VREMYA_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_UKP_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call getStatus %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished getStatus");
}
bool RPC_UKP_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call connect_to_monitor %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_to_monitor()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("UKP dynamic_call finished connect_to_monitor %1").arg(tmp_ret_params));
	return res.toBool();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_UKP_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("UKP dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished Modules");
	return res.toList();
}
QVariantList RPC_UKP_SLOT_Object::Ab_Imitators()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("UKP dynamic_call Ab_Imitators");
	dynamic_call("Ab_Imitators()", tmp_list);
	SRPCSignalClass::Instance().toLog("UKP dynamic_call finished Ab_Imitators");
	return res.toList();
}
