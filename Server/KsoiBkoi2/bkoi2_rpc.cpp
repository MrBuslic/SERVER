#include "bkoi2_rpc.h"

void RPC_bkoi2_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("bkoi2 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("bkoi2 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("bkoi2 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_bkoi2_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("bkoi2 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("bkoi2 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("bkoi2 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_bkoi2_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_bkoi2_SLOT_Object>(new RPC_bkoi2_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_bkoi2_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_bkoi2_SIGNAL_Object>(new RPC_bkoi2_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_bkoi2_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_bkoi2_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart connected");
		emit connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete connected");
		emit connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::changeSPStatus)) {
		SRPCSignalClass::Instance().toLog("changeSPStatus connected");
		emit connect_signal("changeSPStatus(QString)", true);
	}
}

void RPC_bkoi2_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart disconnected");
		//emit connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete disconnected");
		//emit connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_bkoi2_SIGNAL_Object::changeSPStatus)) {
		SRPCSignalClass::Instance().toLog("changeSPStatus disconnected");
		//emit connect_signal("changeSPStatus(QString)", false);
	}
}

void RPC_bkoi2_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("bkoi2 new signal " + op_name);

			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int msgType;
				tmp_stream >> msgType;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " msgType = "+RPCSignalClass::QVariantToString(msgType));
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeSPStatus(QString)")
			{
				QString state;
				tmp_stream >> state;
				SRPCSignalClass::Instance().toLog("bkoi2 " + op_name +" call_number "+ QString::number(call_number) + " state = "+RPCSignalClass::QVariantToString(state));
				emit changeSPStatus(state);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("bkoi2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_bkoi2_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished stopWorking");
}
bool RPC_bkoi2_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_bkoi2_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call keepClientAlive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	tmp_ret_params += " _code="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished keepClientAlive %1").arg(tmp_ret_params));
}
QString RPC_bkoi2_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_bkoi2_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished toProtocol");
}
void RPC_bkoi2_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished toLog");
}
void RPC_bkoi2_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished changeStatusFunc");
}
void RPC_bkoi2_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished TestModules");
}
void RPC_bkoi2_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished SetDepModules");
}
void RPC_bkoi2_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished ReconfigModules");
}
void RPC_bkoi2_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished TestAllModules");
}
int RPC_bkoi2_SLOT_Object::ZAGRUZKA_VYDACHA_BKOI(QString IMYA, QString REZHIM, QString VYX_NAPR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(REZHIM);
	tmp_list << QVariant(VYX_NAPR);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call ZAGRUZKA_VYDACHA_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAGRUZKA_VYDACHA_BKOI(QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished ZAGRUZKA_VYDACHA_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::ZAGRUZKA_VYDACHA_BKOI_PARAL(QString IMYA_SHPK, QString IMYA_UPK, QString VYX_NAPR_SHPK, QString VYX_NAPR_UPK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_SHPK);
	tmp_list << QVariant(IMYA_UPK);
	tmp_list << QVariant(VYX_NAPR_SHPK);
	tmp_list << QVariant(VYX_NAPR_UPK);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call ZAGRUZKA_VYDACHA_BKOI_PARAL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAGRUZKA_VYDACHA_BKOI_PARAL(QString, QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished ZAGRUZKA_VYDACHA_BKOI_PARAL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::ZAPUSK_VYDACHA_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call ZAPUSK_VYDACHA_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSK_VYDACHA_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished ZAPUSK_VYDACHA_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::SBROS_VYDACHA_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call SBROS_VYDACHA_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SBROS_VYDACHA_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished SBROS_VYDACHA_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::VKL_PIT_BKOI(QString NAPR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call VKL_PIT_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKL_PIT_BKOI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished VKL_PIT_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::VKL_PIT_POMEXA_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call VKL_PIT_POMEXA_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKL_PIT_POMEXA_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished VKL_PIT_POMEXA_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::VYKL_PIT_POMEXA_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call VYKL_PIT_POMEXA_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKL_PIT_POMEXA_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished VYKL_PIT_POMEXA_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::VYKL_PIT_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call VYKL_PIT_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKL_PIT_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished VYKL_PIT_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::VKL_PIT_SERVIS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call VKL_PIT_SERVIS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKL_PIT_SERVIS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished VKL_PIT_SERVIS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::VYKL_PIT_SERVIS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call VYKL_PIT_SERVIS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKL_PIT_SERVIS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished VYKL_PIT_SERVIS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::TOK_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call TOK_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TOK_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished TOK_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::TOK_SERVIS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call TOK_SERVIS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TOK_SERVIS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished TOK_SERVIS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::ZAPIS_KADR_USU(QString RAZR, QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(RAZR);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call ZAPIS_KADR_USU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPIS_KADR_USU(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished ZAPIS_KADR_USU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::ZAPUSK_PRIYOM_USU(int KOD, QString RAZR, int GLUB, QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOD);
	tmp_list << QVariant(RAZR);
	tmp_list << QVariant(GLUB);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call ZAPUSK_PRIYOM_USU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSK_PRIYOM_USU(int, QString, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished ZAPUSK_PRIYOM_USU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::PREOBRAZ_KADR_V_KU10_USU(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_VX_DIR);
	tmp_list << QVariant(IMYA_VYX_DIR);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call PREOBRAZ_KADR_V_KU10_USU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PREOBRAZ_KADR_V_KU10_USU(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished PREOBRAZ_KADR_V_KU10_USU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::POBIT_SRAVN_KADR_USU(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_KADRA);
	tmp_list << QVariant(ETALON_SHPK);
	tmp_list << QVariant(ETALON_UPK);
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call POBIT_SRAVN_KADR_USU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POBIT_SRAVN_KADR_USU(QString, QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished POBIT_SRAVN_KADR_USU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_bkoi2_SLOT_Object::POBIT_SRAVN_FAJLY_USU(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_FAJLA1);
	tmp_list << QVariant(IMYA_FAJLA2);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(CHBN);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call POBIT_SRAVN_FAJLY_USU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POBIT_SRAVN_FAJLY_USU(QString, QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call finished POBIT_SRAVN_FAJLY_USU %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_bkoi2_SLOT_Object::setDefaultPath(const QString& path)
{
	QVariantList tmp_list;
	tmp_list << QVariant(path);
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call setDefaultPath %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("setDefaultPath(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished setDefaultPath");
}
void RPC_bkoi2_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("bkoi2 dynamic_call getStatus %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished getStatus");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_bkoi2_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished Modules");
	return res.toList();
}
double RPC_bkoi2_SLOT_Object::BKOI_U()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call BKOI_U");
	dynamic_call("BKOI_U()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished BKOI_U");
	return res.toDouble();
}
double RPC_bkoi2_SLOT_Object::BKOI_I()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call BKOI_I");
	dynamic_call("BKOI_I()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished BKOI_I");
	return res.toDouble();
}
double RPC_bkoi2_SLOT_Object::SERVICE_U()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call SERVICE_U");
	dynamic_call("SERVICE_U()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished SERVICE_U");
	return res.toDouble();
}
double RPC_bkoi2_SLOT_Object::SERVICE_I()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call SERVICE_I");
	dynamic_call("SERVICE_I()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi2 dynamic_call finished SERVICE_I");
	return res.toDouble();
}
