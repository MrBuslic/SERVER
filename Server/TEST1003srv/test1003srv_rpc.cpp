#include "test1003srv_rpc.h"

void RPC_test1003srv_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("test1003srv slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("test1003srv slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("test1003srv slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_test1003srv_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("test1003srv signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("test1003srv signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("test1003srv signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_test1003srv_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_test1003srv_SLOT_Object>(new RPC_test1003srv_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_test1003srv_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_test1003srv_SIGNAL_Object>(new RPC_test1003srv_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_test1003srv_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_test1003srv_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart connected");
		emit connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete connected");
		emit connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::client_list_updated)) {
		SRPCSignalClass::Instance().toLog("client_list_updated connected");
		emit connect_signal("client_list_updated(QStringList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
}

void RPC_test1003srv_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart disconnected");
		//emit connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete disconnected");
		//emit connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::client_list_updated)) {
		SRPCSignalClass::Instance().toLog("client_list_updated disconnected");
		//emit connect_signal("client_list_updated(QStringList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_test1003srv_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
}

void RPC_test1003srv_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("test1003srv new signal " + op_name);

			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toLogs(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "client_list_updated(QStringList)")
			{
				QStringList addr_list;
				tmp_stream >> addr_list;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " addr_list = "+RPCSignalClass::QVariantToString(addr_list));
				emit client_list_updated(addr_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("test1003srv " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("test1003srv signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_test1003srv_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished stopWorking");
}
bool RPC_test1003srv_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_test1003srv_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call keepClientAlive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	tmp_ret_params += " _code="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished keepClientAlive %1").arg(tmp_ret_params));
}
QString RPC_test1003srv_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_test1003srv_SLOT_Object::toProtocol(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished toProtocol");
}
void RPC_test1003srv_SLOT_Object::toLog(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished toLog");
}
void RPC_test1003srv_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished changeStatusFunc");
}
void RPC_test1003srv_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished TestModules");
}
void RPC_test1003srv_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished SetDepModules");
}
void RPC_test1003srv_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished ReconfigModules");
}
void RPC_test1003srv_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished TestAllModules");
}
int RPC_test1003srv_SLOT_Object::VREMYA_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call VREMYA_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VREMYA_TEST1003()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished VREMYA_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test1003srv_SLOT_Object::SAMOKONTROL_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call SAMOKONTROL_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SAMOKONTROL_TEST1003()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished SAMOKONTROL_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test1003srv_SLOT_Object::SBROS_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call SBROS_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SBROS_TEST1003()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished SBROS_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test1003srv_SLOT_Object::PROGRAMMA_TEST1003(int N, QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call PROGRAMMA_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PROGRAMMA_TEST1003(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished PROGRAMMA_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test1003srv_SLOT_Object::PUSK_TEST1003(int NOMER, int CIKL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(CIKL);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call PUSK_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PUSK_TEST1003(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished PUSK_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test1003srv_SLOT_Object::STOP_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call STOP_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STOP_TEST1003()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished STOP_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_test1003srv_SLOT_Object::ZAPROS_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call ZAPROS_TEST1003 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPROS_TEST1003()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call finished ZAPROS_TEST1003 %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_test1003srv_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("test1003srv dynamic_call getStatus %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished getStatus");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_test1003srv_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("test1003srv dynamic_call finished Modules");
	return res.toList();
}
