#include "comapp1_rpc.h"

void RPC_comapp1_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("comapp1 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("comapp1 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("comapp1 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_comapp1_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("comapp1 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("comapp1 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("comapp1 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_comapp1_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_comapp1_SLOT_Object>(new RPC_comapp1_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_comapp1_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_comapp1_SIGNAL_Object>(new RPC_comapp1_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_comapp1_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_comapp1_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::imitInfUpdated)) {
		SRPCSignalClass::Instance().toLog("imitInfUpdated connected");
		emit connect_signal("imitInfUpdated(QVariantList, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::stopSendFrameInf)) {
		SRPCSignalClass::Instance().toLog("stopSendFrameInf connected");
		emit connect_signal("stopSendFrameInf()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::changeIbepStatus)) {
		SRPCSignalClass::Instance().toLog("changeIbepStatus connected");
		emit connect_signal("changeIbepStatus(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::kpiSend)) {
		SRPCSignalClass::Instance().toLog("kpiSend connected");
		emit connect_signal("kpiSend()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::dataReady)) {
		SRPCSignalClass::Instance().toLog("dataReady connected");
		emit connect_signal("dataReady()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart connected");
		emit connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete connected");
		emit connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError connected");
		emit connect_signal("NPKError(int, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::AbImitatorsListUpdate)) {
		SRPCSignalClass::Instance().toLog("AbImitatorsListUpdate connected");
		emit connect_signal("AbImitatorsListUpdate(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::hasNewTdData)) {
		SRPCSignalClass::Instance().toLog("hasNewTdData connected");
		emit connect_signal("hasNewTdData(QVariantList)", true);
	}
}

void RPC_comapp1_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::imitInfUpdated)) {
		SRPCSignalClass::Instance().toLog("imitInfUpdated disconnected");
		//emit connect_signal("imitInfUpdated(QVariantList, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::stopSendFrameInf)) {
		SRPCSignalClass::Instance().toLog("stopSendFrameInf disconnected");
		//emit connect_signal("stopSendFrameInf()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::changeIbepStatus)) {
		SRPCSignalClass::Instance().toLog("changeIbepStatus disconnected");
		//emit connect_signal("changeIbepStatus(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::kpiSend)) {
		SRPCSignalClass::Instance().toLog("kpiSend disconnected");
		//emit connect_signal("kpiSend()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::dataReady)) {
		SRPCSignalClass::Instance().toLog("dataReady disconnected");
		//emit connect_signal("dataReady()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart disconnected");
		//emit connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete disconnected");
		//emit connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError disconnected");
		//emit connect_signal("NPKError(int, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::AbImitatorsListUpdate)) {
		SRPCSignalClass::Instance().toLog("AbImitatorsListUpdate disconnected");
		//emit connect_signal("AbImitatorsListUpdate(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp1_SIGNAL_Object::hasNewTdData)) {
		SRPCSignalClass::Instance().toLog("hasNewTdData disconnected");
		//emit connect_signal("hasNewTdData(QVariantList)", false);
	}
}

void RPC_comapp1_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("comapp1 new signal " + op_name);

			if (op_name == "imitInfUpdated(QVariantList, int)")
			{
				QVariantList new_cbk_inf;
				tmp_stream >> new_cbk_inf;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " new_cbk_inf = "+RPCSignalClass::QVariantToString(new_cbk_inf));
				int inf_type;
				tmp_stream >> inf_type;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " inf_type = "+RPCSignalClass::QVariantToString(inf_type));
				emit imitInfUpdated(new_cbk_inf, inf_type);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "stopSendFrameInf()")
			{
				emit stopSendFrameInf();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeIbepStatus(QString)")
			{
				QString state_str;
				tmp_stream >> state_str;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " state_str = "+RPCSignalClass::QVariantToString(state_str));
				emit changeIbepStatus(state_str);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "kpiSend()")
			{
				emit kpiSend();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int msgType;
				tmp_stream >> msgType;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " msgType = "+RPCSignalClass::QVariantToString(msgType));
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "NPKError(int, QString)")
			{
				int code;
				tmp_stream >> code;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " code = "+RPCSignalClass::QVariantToString(code));
				QString msg;
				tmp_stream >> msg;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " msg = "+RPCSignalClass::QVariantToString(msg));
				emit NPKError(code, msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "AbImitatorsListUpdate(QVariantList)")
			{
				QVariantList ab_list;
				tmp_stream >> ab_list;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " ab_list = "+RPCSignalClass::QVariantToString(ab_list));
				emit AbImitatorsListUpdate(ab_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "hasNewTdData(QVariantList)")
			{
				QVariantList data;
				tmp_stream >> data;
				SRPCSignalClass::Instance().toLog("comapp1 " + op_name +" call_number "+ QString::number(call_number) + " data = "+RPCSignalClass::QVariantToString(data));
				emit hasNewTdData(data);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp1 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_comapp1_SLOT_Object::set_imit_inf_schbk(QVariantList _schbk)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_schbk);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call set_imit_inf_schbk %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_imit_inf_schbk(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished set_imit_inf_schbk");
}
void RPC_comapp1_SLOT_Object::set_imit_inf_cbk(QVariantList _inf)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_inf);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call set_imit_inf_cbk %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_imit_inf_cbk(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished set_imit_inf_cbk");
}
void RPC_comapp1_SLOT_Object::get_imit_kvit_word(QVariantList _kvit)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_kvit);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call get_imit_kvit_word %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("get_imit_kvit_word(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished get_imit_kvit_word");
}
void RPC_comapp1_SLOT_Object::SetNPKError(int code, QString err)
{
	QVariantList tmp_list;
	tmp_list << QVariant(code);
	tmp_list << QVariant(err);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SetNPKError %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetNPKError(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished SetNPKError");
}
void RPC_comapp1_SLOT_Object::WaitTPOError(QString msg)
{
	QVariantList tmp_list;
	tmp_list << QVariant(msg);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call WaitTPOError %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("WaitTPOError(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished WaitTPOError");
}
void RPC_comapp1_SLOT_Object::SetAIError()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SetAIError %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetAIError()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished SetAIError");
}
void RPC_comapp1_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished stopWorking");
}
bool RPC_comapp1_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_comapp1_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call keepClientAlive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	tmp_ret_params += " _code="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished keepClientAlive %1").arg(tmp_ret_params));
}
QString RPC_comapp1_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_comapp1_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished toProtocol");
}
void RPC_comapp1_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished toLog");
}
void RPC_comapp1_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished changeStatusFunc");
}
void RPC_comapp1_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call TestModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished TestModules");
}
void RPC_comapp1_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SetDepModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished SetDepModules");
}
void RPC_comapp1_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ReconfigModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished ReconfigModules");
}
void RPC_comapp1_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call TestAllModules %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished TestAllModules");
}
void RPC_comapp1_SLOT_Object::BV_OnboardTimeSlot(int bv, QDateTime UTC)
{
	QVariantList tmp_list;
	tmp_list << QVariant(bv);
	tmp_list << QVariant(UTC);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call BV_OnboardTimeSlot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BV_OnboardTimeSlot(int, QDateTime)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished BV_OnboardTimeSlot");
}
int RPC_comapp1_SLOT_Object::VYDAT_KOMANDU_V_MBK07(QString BLOK, QString KOMANDA, QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BLOK);
	tmp_list << QVariant(KOMANDA);
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KOMANDU_V_MBK07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KOMANDU_V_MBK07(QString, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KOMANDU_V_MBK07 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_PI8(int FM, int PSP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FM);
	tmp_list << QVariant(PSP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_PI8(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_VTF()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_VTF %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_VTF()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_VTF %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_IM()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_IM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_IM()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_IM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_VXOD(QString ANTENNA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ANTENNA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_VXOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_VXOD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_VXOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_LIT(int NOMER, int REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_LIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_LIT(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_LIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_PI8BRTK(int PRIZNAK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PRIZNAK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_PI8BRTK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_PI8BRTK(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_PI8BRTK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_KPRM_LIT(int NOMER, int REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_KPRM_LIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_KPRM_LIT(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_KPRM_LIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SBROS_KOD_DEKOD_RM_MBK07()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SBROS_KOD_DEKOD_RM_MBK07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SBROS_KOD_DEKOD_RM_MBK07()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SBROS_KOD_DEKOD_RM_MBK07 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MOSHHNOST_KPRD(int MOSHH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MOSHH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MOSHHNOST_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MOSHHNOST_KPRD(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MOSHHNOST_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_USTROJSTVO_KPI(QString USTR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(USTR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_USTROJSTVO_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_USTROJSTVO_KPI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_USTROJSTVO_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_KPRD_VXOD(QString ANT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ANT);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_KPRD_VXOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_KPRD_VXOD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_KPRD_VXOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IMYA_DISKA_KPRD(QString IMYA_DISKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_DISKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IMYA_DISKA_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMYA_DISKA_KPRD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IMYA_DISKA_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SFORMIROVAT_LITERY_KPRD(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOD_0);
	tmp_list << QVariant(SHAG);
	tmp_list << QVariant(SDVIG_0);
	tmp_list << QVariant(SDVIG_1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SFORMIROVAT_LITERY_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SFORMIROVAT_LITERY_KPRD(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SFORMIROVAT_LITERY_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_LITERY);
	tmp_list << QVariant(RASSTROJKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_KPRD_CHASTOTA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_KPRD_CHASTOTA(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_KPRD_CHASTOTA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_RM_MBK07_PI15()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_RM_MBK07_PI15 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_RM_MBK07_PI15()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_RM_MBK07_PI15 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MKPA_KSH(int NOM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MKPA_KSH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKPA_KSH(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MKPA_KSH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MKPA_OU(int NOM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MKPA_OU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKPA_OU(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MKPA_OU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MKPA_AB(int ADR, int NOM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(NOM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MKPA_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKPA_AB(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MKPA_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MKPA_UDAL_AB(int ADR, int NOM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(NOM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MKPA_UDAL_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKPA_UDAL_AB(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MKPA_UDAL_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SAMOKONTROL_MKPA_RK1()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SAMOKONTROL_MKPA_RK1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SAMOKONTROL_MKPA_RK1()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SAMOKONTROL_MKPA_RK1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SAMOKONTROL_MKPA_RK2()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SAMOKONTROL_MKPA_RK2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SAMOKONTROL_MKPA_RK2()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SAMOKONTROL_MKPA_RK2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKL_ATTEN_VXOD(QString NAPR, QString RAZ)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(RAZ);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKL_ATTEN_VXOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKL_ATTEN_VXOD(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKL_ATTEN_VXOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_ATTEN_OSL(QString NAPR, double OSL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(OSL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_ATTEN_OSL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_ATTEN_OSL(QString, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_ATTEN_OSL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_PRED_MOSHH(QString NAPR, double NIZH, double VERX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(NIZH);
	tmp_list << QVariant(VERX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_PRED_MOSHH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_PRED_MOSHH(QString, double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_PRED_MOSHH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IZMER_MOSHH_MVI(QString NAPR, double& MOSHH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(MOSHH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IZMER_MOSHH_MVI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IZMER_MOSHH_MVI(QString, double&)", tmp_list);
	MOSHH = tmp_list.at(1).toDouble();
	tmp_ret_params += " MOSHH="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IZMER_MOSHH_MVI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_BECH(int KONF)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_BECH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_BECH(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_BECH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_DIR(QVariantList SK1, QVariantList SD1, int VREMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SK1);
	tmp_list << QVariant(SD1);
	tmp_list << QVariant(VREMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_DIR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_DIR(QVariantList, QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_DIR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE(int A, int P_A, QVariantList SDN_)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SDN_);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_OS(int A, int P_A, QVariantList SDN_, int OS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SDN_);
	tmp_list << QVariant(OS);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_OS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_OS(int, int, QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_OS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_OBMEN_MKO(int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_OBMEN_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_OBMEN_MKO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_OBMEN_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(LINIYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_LINIYA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_LINIYA_MKO(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_LINIYA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH, int CHISLO, int POZ, int BIT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(ZNACH);
	tmp_list << QVariant(CHISLO);
	tmp_list << QVariant(POZ);
	tmp_list << QVariant(BIT);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_ISKAZHENIYA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_ISKAZHENIYA_MKO(QString, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_ISKAZHENIYA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_ISKAZHENIYA_MKO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_ISKAZHENIYA_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_ISKAZHENIYA_MKO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_ISKAZHENIYA_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_VREMYA_OTVETA(int A, int MKO, int T)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(T);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_VREMYA_OTVETA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_VREMYA_OTVETA(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_VREMYA_OTVETA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPIS_AB_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPIS_AB_NEP(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPIS_AB_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_AB_NEP(int A, int P_A, int CHSD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(CHSD);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_AB_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_AB_NEP(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_AB_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_OU_NEP(QString IMYA, int A)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(A);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_OU_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_OU_NEP(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_OU_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_NEP_SP(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(SD1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_NEP_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_NEP_SP(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_NEP_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_NEP_KOM(int KS, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KS);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_NEP_KOM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_NEP_KOM(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_NEP_KOM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPIS_AB_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPIS_AB_TPO(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPIS_AB_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_AB_TPO(int A, int P_A, int CHSD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(CHSD);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_AB_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_AB_TPO(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_AB_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_OU_TPO(QString IMYA, int A)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(A);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_OU_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_OU_TPO(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_OU_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_TPO_SP(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(SD1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_TPO_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_TPO_SP(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_TPO_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_TPO_KOM(int KS, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KS);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_TPO_KOM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_TPO_KOM(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_TPO_KOM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::NOMER_KU(QVariantList IMYA1, QVariantList& NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call NOMER_KU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NOMER_KU(QVariantList, QVariantList&)", tmp_list);
	NOMER = tmp_list.at(1).toList();
	tmp_ret_params += " NOMER="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished NOMER_KU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IMYA_KU(QVariantList NOMER1, QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER1);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IMYA_KU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMYA_KU(QVariantList, QVariantList&)", tmp_list);
	IMYA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IMYA_KU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_NAPRYAZHENIE(int voltage, int chan)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(voltage);
	tmp_list << QVariant(chan);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_NAPRYAZHENIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_NAPRYAZHENIE(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_NAPRYAZHENIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PEREZAGRUZIT_MONITOR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PEREZAGRUZIT_MONITOR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREZAGRUZIT_MONITOR()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PEREZAGRUZIT_MONITOR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKL_KPA_ASN()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKL_KPA_ASN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKL_KPA_ASN()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKL_KPA_ASN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYPOLNIT_KPA_ASN(QString kom)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(kom);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYPOLNIT_KPA_ASN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYPOLNIT_KPA_ASN(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYPOLNIT_KPA_ASN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_KPA_ASN(QString TEKST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TEKST);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_KPA_ASN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_KPA_ASN(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_KPA_ASN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_MBK02(int KONF)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_MBK02(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_MBK02()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_MBK02()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_14R732(int KONF, int Tmu, int Tvchm)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	tmp_list << QVariant(Tmu);
	tmp_list << QVariant(Tvchm);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_14R732 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_14R732(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_14R732 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_FM_14R732()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_FM_14R732 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_FM_14R732()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_FM_14R732 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK02_LITERA(int NOMER_LITERY)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_LITERY);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK02_LITERA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK02_LITERA(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK02_LITERA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_ASN(int KONF)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_ASN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_ASN(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_ASN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_ASN()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_ASN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_ASN()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_ASN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_MBK04(int KONF)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_MBK04 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_MBK04(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_MBK04 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_MBK04()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_MBK04 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_MBK04()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_MBK04 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_LKA05(int KONF, int Tmu)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	tmp_list << QVariant(Tmu);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_LKA05 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_LKA05(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_LKA05 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_FM_LKA05()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_FM_LKA05 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_FM_LKA05()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_FM_LKA05 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_14R733(int KONF1, int KONF2, int Tmu, int Tvchm)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF1);
	tmp_list << QVariant(KONF2);
	tmp_list << QVariant(Tmu);
	tmp_list << QVariant(Tvchm);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_14R733(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_14R733(int VREMYA_OZH_MU)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_OZH_MU);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_14R733(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_MBK07(int KONF)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_MBK07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_MBK07(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_MBK07 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_MBK07()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_MBK07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_MBK07()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_MBK07 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_BUP_AFS(int KONF)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KONF);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_BUP_AFS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_BUP_AFS(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_BUP_AFS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_BUP_AFS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_BUP_AFS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_BUP_AFS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_BUP_AFS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK07_LIT(int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK07_LIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK07_LIT(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK07_LIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK04_PI15()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK04_PI15 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK04_PI15()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK04_PI15 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK04_PI8()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK04_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK04_PI8()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK04_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK04_VTF()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK04_VTF %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK04_VTF()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK04_VTF %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_14R733_PI15(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(V1);
	tmp_list << QVariant(V2);
	tmp_list << QVariant(V3);
	tmp_list << QVariant(V4);
	tmp_list << QVariant(PKV);
	tmp_list << QVariant(NSCHBI);
	tmp_list << QVariant(NK);
	tmp_list << QVariant(PI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_14R733_PI15 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_14R733_PI15(int, int, int, int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_14R733_PI15 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_14R733_PI8(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(V1);
	tmp_list << QVariant(V2);
	tmp_list << QVariant(V3);
	tmp_list << QVariant(V4);
	tmp_list << QVariant(PKV);
	tmp_list << QVariant(NSCHBI);
	tmp_list << QVariant(NK);
	tmp_list << QVariant(PI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_14R733_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_14R733_PI8(int, int, int, int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_14R733_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_14R733_VTF(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(V1);
	tmp_list << QVariant(V2);
	tmp_list << QVariant(V3);
	tmp_list << QVariant(V4);
	tmp_list << QVariant(PKV);
	tmp_list << QVariant(NSCHBI);
	tmp_list << QVariant(NK);
	tmp_list << QVariant(PI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_14R733_VTF %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_14R733_VTF(int, int, int, int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_14R733_VTF %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK07_PI15()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK07_PI15 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK07_PI15()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK07_PI15 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK07_PI8(int FM, int PSP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FM);
	tmp_list << QVariant(PSP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK07_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK07_PI8(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK07_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK07_VTF()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK07_VTF %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK07_VTF()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK07_VTF %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK07_IM()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK07_IM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK07_IM()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK07_IM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_MBK07_VYXOD(QString ANTENNA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ANTENNA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_MBK07_VYXOD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MBK07_VYXOD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_MBK07_VYXOD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::NOMER_OK(QVariantList IMYA1, QVariantList& NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call NOMER_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NOMER_OK(QVariantList, QVariantList&)", tmp_list);
	NOMER = tmp_list.at(1).toList();
	tmp_ret_params += " NOMER="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished NOMER_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IMYA_OK(QVariantList NOMER1, QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER1);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IMYA_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMYA_OK(QVariantList, QVariantList&)", tmp_list);
	IMYA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IMYA_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OK(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_OK(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_OK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OK_MKO(QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OK_MKO(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_OK_MKO(QString BV, QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_OK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OK_MKO(QString, QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_OK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_OK_MON(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_OK_MON %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_OK_MON(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_OK_MON %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_OK_MON(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_OK_MON %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_OK_MON(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_OK_MON %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_KOMAND(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_KOMAND %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_KOMAND(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_KOMAND %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_KOMAND(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_KOMAND %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_KOMAND(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_KOMAND %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_SBROS_BV()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_SBROS_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_SBROS_BV()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_SBROS_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OZHIDANIE_BV(QString BV, int TAJMAUT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(TAJMAUT);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OZHIDANIE_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OZHIDANIE_BV(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OZHIDANIE_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_KONTROL(QString IMYA, QString SHAG1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(SHAG1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_KONTROL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_KONTROL(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_KONTROL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_OPROS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_OPROS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_SOOBSHHENIYA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_SOOBSHHENIYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_SOOBSHHENIYA()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_SOOBSHHENIYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_SHAGI_OPROS(QString SHAGI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SHAGI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_SHAGI_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_SHAGI_OPROS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_SHAGI_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CIKLOGRAMMA_BLOK_OPROS(QVariantList BLOK1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BLOK1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CIKLOGRAMMA_BLOK_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CIKLOGRAMMA_BLOK_OPROS(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CIKLOGRAMMA_BLOK_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OKK(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OKK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OKK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OKK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OK_CO(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OK_CO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OK_CO(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OK_CO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_OK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OK(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OKK_CO(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OKK_CO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OKK_CO(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OKK_CO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_OKK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_OKK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OKK(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_OKK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_OK_CO(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_OK_CO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OK_CO(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_OK_CO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_OKK_CO(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_OKK_CO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OKK_CO(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_OKK_CO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_ARU_MBK02(int NOM, QString LIN, int& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM);
	tmp_list << QVariant(LIN);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_ARU_MBK02 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_ARU_MBK02(int, QString, int&)", tmp_list);
	IMYA = tmp_list.at(2).toInt();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_ARU_MBK02 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_OKA_MBK07(QVariantList& OKA_MBK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(OKA_MBK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_OKA_MBK07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_OKA_MBK07(QVariantList&)", tmp_list);
	OKA_MBK = tmp_list.at(0).toList();
	tmp_ret_params += " OKA_MBK="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_OKA_MBK07 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OKA_MBK07(QString PAR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PAR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OKA_MBK07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OKA_MBK07(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OKA_MBK07 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OKA_BECH_E()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OKA_BECH_E %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OKA_BECH_E()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OKA_BECH_E %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_KIAK(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_KIAK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KIAK(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_KIAK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_KIAK_NEP(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_KIAK_NEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KIAK_NEP(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_KIAK_NEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_ZAPROS(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_ZAPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_ZAPROS(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_ZAPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_ZAPROS0(int T, int VREM_OZH, int DOPUSK, int KONTROL_VREMENI_MKO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(T);
	tmp_list << QVariant(VREM_OZH);
	tmp_list << QVariant(DOPUSK);
	tmp_list << QVariant(KONTROL_VREMENI_MKO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_ZAPROS0 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_ZAPROS0(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_ZAPROS0 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_ZAPROS5(int T, int DOPUSK, QString PRIZNAK_FSHV, QString PRIZNAK_FINIK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(T);
	tmp_list << QVariant(DOPUSK);
	tmp_list << QVariant(PRIZNAK_FSHV);
	tmp_list << QVariant(PRIZNAK_FINIK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_ZAPROS5 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_ZAPROS5(int, int, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_ZAPROS5 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_SM(QString IMYA_SM, QString L, double MIN, int T, int DOP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_SM);
	tmp_list << QVariant(L);
	tmp_list << QVariant(MIN);
	tmp_list << QVariant(T);
	tmp_list << QVariant(DOP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_SM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SM(QString, QString, double, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_SM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_FSHV(int T, int DOP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(T);
	tmp_list << QVariant(DOP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_FSHV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_FSHV(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_FSHV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_FINIK(int T, QString SM, int DOP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(T);
	tmp_list << QVariant(SM);
	tmp_list << QVariant(DOP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_FINIK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_FINIK(int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_FINIK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_OS(int ZNACHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ZNACHENIE);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_OS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_OS(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_OS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_SD(int NOMER, int ZNACHENIE, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(ZNACHENIE);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_SD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_SD(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_SD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_NET_OS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_NET_OS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NET_OS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_NET_OS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::RAZRESHIT_PRERYV(QVariantList N1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call RAZRESHIT_PRERYV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RAZRESHIT_PRERYV(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished RAZRESHIT_PRERYV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_PRERYV(int n)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(n);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_PRERYV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_PRERYV(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_PRERYV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_VYX_BRTK(int VYX, QString SREDSTVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VYX);
	tmp_list << QVariant(SREDSTVO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_VYX_BRTK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_VYX_BRTK(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_VYX_BRTK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_VYX_BRTK(QVariantList& IMYA_MASSIVA_ZAPISI, QVariantList MASSIV_MIN1, QVariantList MASSIV_MAKS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA_ZAPISI);
	tmp_list << QVariant(MASSIV_MIN1);
	tmp_list << QVariant(MASSIV_MAKS1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_VYX_BRTK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_VYX_BRTK(QVariantList&, QVariantList, QVariantList)", tmp_list);
	IMYA_MASSIVA_ZAPISI = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA_ZAPISI="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_VYX_BRTK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTR_SINXR_BKOI(int VX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTR_SINXR_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTR_SINXR_BKOI(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTR_SINXR_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TM_CBK(QVariantList IMYA1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TM_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TM_CBK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TM_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TM_14R732(QVariantList IMYA1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TM_14R732 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TM_14R732(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TM_14R732 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TM_14R733(QVariantList IMYA1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TM_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TM_14R733(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TM_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TM_ONA(QVariantList IMYA1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TM_ONA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TM_ONA(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TM_ONA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_GSCH_14R733(int NK, QVariantList K1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NK);
	tmp_list << QVariant(K1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_GSCH_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_GSCH_14R733(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_GSCH_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_NALICHIYA_GSCH(int NALICHIE, int NK, QVariantList K1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NALICHIE);
	tmp_list << QVariant(NK);
	tmp_list << QVariant(K1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_NALICHIYA_GSCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NALICHIYA_GSCH(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_NALICHIYA_GSCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::REZHIM_ZAPROS6(int N)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call REZHIM_ZAPROS6 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REZHIM_ZAPROS6(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished REZHIM_ZAPROS6 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TERMODATCHIKOV(int STD_NIZH, int STD_VERX, QVariantList& STD_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(STD_NIZH);
	tmp_list << QVariant(STD_VERX);
	tmp_list << QVariant(STD_VYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TERMODATCHIKOV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TERMODATCHIKOV(int, int, QVariantList&)", tmp_list);
	STD_VYX = tmp_list.at(2).toList();
	tmp_ret_params += " STD_VYX="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TERMODATCHIKOV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TD_BSDK(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(STD_NIZH);
	tmp_list << QVariant(STD_VERX);
	tmp_list << QVariant(STD_VYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TD_BSDK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TD_BSDK(double, double, QVariantList&)", tmp_list);
	STD_VYX = tmp_list.at(2).toList();
	tmp_ret_params += " STD_VYX="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TD_BSDK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TD_UKP(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(STD_NIZH);
	tmp_list << QVariant(STD_VERX);
	tmp_list << QVariant(STD_VYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TD_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TD_UKP(double, double, QVariantList&)", tmp_list);
	STD_VYX = tmp_list.at(2).toList();
	tmp_ret_params += " STD_VYX="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TD_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_NAGREVATELEJ(int SNAG_NIZH, int SNAG_VERX, QVariantList& SNAG_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SNAG_NIZH);
	tmp_list << QVariant(SNAG_VERX);
	tmp_list << QVariant(SNAG_VYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_NAGREVATELEJ %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NAGREVATELEJ(int, int, QVariantList&)", tmp_list);
	SNAG_VYX = tmp_list.at(2).toList();
	tmp_ret_params += " SNAG_VYX="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_NAGREVATELEJ %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_TD_BAO(int FLAG)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FLAG);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_TD_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_TD_BAO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_TD_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_TIP_BAO(QString TIP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TIP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_TIP_BAO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_TIP_BAO(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_TIP_BAO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_ANALOGOVYX_TD(int FLAG)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FLAG);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_ANALOGOVYX_TD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_ANALOGOVYX_TD(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_ANALOGOVYX_TD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_REG_SP13(QString chanel)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(chanel);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_REG_SP13 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_REG_SP13(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_REG_SP13 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_REG_SP13()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_REG_SP13 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_REG_SP13()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_REG_SP13 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_REZHIM_KPI(QString REZH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_REZHIM_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_REZHIM_KPI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_REZHIM_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_SKOROST_KPI(QString SK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_SKOROST_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_SKOROST_KPI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_SKOROST_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_DLINA_KPI(QString D)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(D);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_DLINA_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_DLINA_KPI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_DLINA_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_ISKAZHENIE_KPI(int NR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_ISKAZHENIE_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_ISKAZHENIE_KPI(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_ISKAZHENIE_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NORMA_KPI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NORMA_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NORMA_KPI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NORMA_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NKL_SINXR(int NKL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NKL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NKL_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NKL_SINXR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NKL_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NKP_SINXR(int NKP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NKP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NKP_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NKP_SINXR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NKP_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NVS_SINXR(int NVS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NVS);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NVS_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NVS_SINXR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NVS_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_SCHZK_SINXR(int S1, int S2, int S3, int S4, int S5)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(S1);
	tmp_list << QVariant(S2);
	tmp_list << QVariant(S3);
	tmp_list << QVariant(S4);
	tmp_list << QVariant(S5);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_SCHZK_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_SCHZK_SINXR(int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_SCHZK_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NK_KPI(int NK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NK_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NK_KPI(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NK_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::AVTO_SINXR(QString PK, int K)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PK);
	tmp_list << QVariant(K);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call AVTO_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("AVTO_SINXR(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished AVTO_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_PK1()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_PK1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_PK1()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_PK1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_PK2(int K)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(K);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_PK2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_PK2(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_PK2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PEREDAT_PK1()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PEREDAT_PK1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_PK1()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PEREDAT_PK1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PEREDAT_PK2()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PEREDAT_PK2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_PK2()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PEREDAT_PK2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_KPI1(QString VID, int KPI, int KOD_DONESENIA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VID);
	tmp_list << QVariant(KPI);
	tmp_list << QVariant(KOD_DONESENIA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_KPI1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KPI1(QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_KPI1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_KPI2(QString VS, int SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VS);
	tmp_list << QVariant(SLOVO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_KPI2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KPI2(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_KPI2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_NET_SCHZK(QString PR, QString SOB)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PR);
	tmp_list << QVariant(SOB);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_NET_SCHZK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NET_SCHZK(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_NET_SCHZK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_NET_KPI(QString KPI, QString SOB)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KPI);
	tmp_list << QVariant(SOB);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_NET_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_NET_KPI(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_NET_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_KPI2_DINAMIKA(QString NAPR, QString VS, int SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(VS);
	tmp_list << QVariant(SLOVO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_KPI2_DINAMIKA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_KPI2_DINAMIKA(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_KPI2_DINAMIKA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_RKN(QString IMYA, QString PR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(PR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_RKN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_RKN(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_RKN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_VX1_RKN(QString IMYA, int NK, QString PR_VNUTR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(NK);
	tmp_list << QVariant(PR_VNUTR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_VX1_RKN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_VX1_RKN(QString, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_VX1_RKN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KPRD(QString ZNACH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ZNACH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPRD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KPI_NEPRER(int S1, int Tv)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(S1);
	tmp_list << QVariant(Tv);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KPI_NEPRER %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI_NEPRER(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KPI_NEPRER %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KPI(int p1, int p2, int p3, int p4)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(p1);
	tmp_list << QVariant(p2);
	tmp_list << QVariant(p3);
	tmp_list << QVariant(p4);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KPI_TEXN(int CHISLO, int Tz, QString SIMV, int Tv)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(CHISLO);
	tmp_list << QVariant(Tz);
	tmp_list << QVariant(SIMV);
	tmp_list << QVariant(Tv);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KPI_TEXN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI_TEXN(int, int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KPI_TEXN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONFIG_PAUZA_KPRD(int CHISLO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(CHISLO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONFIG_PAUZA_KPRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONFIG_PAUZA_KPRD(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONFIG_PAUZA_KPRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_PARAMETROV_KPI(QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_PARAMETROV_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_PARAMETROV_KPI(QVariantList&)", tmp_list);
	IMYA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_PARAMETROV_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_PARAMETROV_SINXR(QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_PARAMETROV_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_PARAMETROV_SINXR(QVariantList&)", tmp_list);
	IMYA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_PARAMETROV_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_NK(int& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_NK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_NK(int&)", tmp_list);
	IMYA = tmp_list.at(0).toInt();
	tmp_ret_params += " IMYA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_NK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KONTROL_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KONTROL_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KONTROL_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_CBK(QString VM, int PROGR, int ADRES, int DLINA, QVariantList& DANNYE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM);
	tmp_list << QVariant(PROGR);
	tmp_list << QVariant(ADRES);
	tmp_list << QVariant(DLINA);
	tmp_list << QVariant(DANNYE);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_CBK(QString, int, int, int, QVariantList&)", tmp_list);
	DANNYE = tmp_list.at(4).toList();
	tmp_ret_params += " DANNYE="+RPCSignalClass::QVariantToString(tmp_list.at(4));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VVOD_CBK(QString TIP, QString IMYA, QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TIP);
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VVOD_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VVOD_CBK(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VVOD_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VVOD_CBK_MKO_VM(QString TIP, QString IMYA, QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TIP);
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VVOD_CBK_MKO_VM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VVOD_CBK_MKO_VM(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VVOD_CBK_MKO_VM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VVOD_CBK_MKO_VM_MMO(QString IMYA, QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VVOD_CBK_MKO_VM_MMO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VVOD_CBK_MKO_VM_MMO(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VVOD_CBK_MKO_VM_MMO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SRAVNIT_CBK(QString TIP, QString IMYA, QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TIP);
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SRAVNIT_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SRAVNIT_CBK(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SRAVNIT_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::STERET_CBK(QString VM, int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM);
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call STERET_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STERET_CBK(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished STERET_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_VM_CBK(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_VM_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_VM_CBK(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_VM_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_VM_CBK(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_VM_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_VM_CBK(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_VM_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAMENA_VM_MKO(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAMENA_VM_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAMENA_VM_MKO(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAMENA_VM_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZHDAT_SOOBSHHENIE_CBK(int KOD, QString INFO, int PADR, int SKOLKO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOD);
	tmp_list << QVariant(INFO);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(SKOLKO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZHDAT_SOOBSHHENIE_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZHDAT_SOOBSHHENIE_CBK(int, QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZHDAT_SOOBSHHENIE_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::POLUCHIT_KONFIG_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call POLUCHIT_KONFIG_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_KONFIG_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished POLUCHIT_KONFIG_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::REKONFIG_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call REKONFIG_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REKONFIG_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished REKONFIG_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IZMENIT_ZAGRUZCHIK_CBK(QString IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IZMENIT_ZAGRUZCHIK_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IZMENIT_ZAGRUZCHIK_CBK(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IZMENIT_ZAGRUZCHIK_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SCHITAT_ZAGRUZCHIK_CBK(QString& IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SCHITAT_ZAGRUZCHIK_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SCHITAT_ZAGRUZCHIK_CBK(QString&)", tmp_list);
	IMYA_FAJLA = tmp_list.at(0).toString();
	tmp_ret_params += " IMYA_FAJLA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SCHITAT_ZAGRUZCHIK_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PUSK_NARABOTKI(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PUSK_NARABOTKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PUSK_NARABOTKI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PUSK_NARABOTKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PUSK(QString IMYA, QString EI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(EI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PUSK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PUSK(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PUSK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PUSK_TAJMER(QString IMYA, int T, QString EI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(T);
	tmp_list << QVariant(EI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PUSK_TAJMER %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PUSK_TAJMER(QString, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PUSK_TAJMER %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OSTANOV(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OSTANOV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OSTANOV(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OSTANOV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OSTANOV_NARABOTKI(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OSTANOV_NARABOTKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OSTANOV_NARABOTKI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OSTANOV_NARABOTKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OZHIDANIE(double T, QString ED)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(T);
	tmp_list << QVariant(ED);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OZHIDANIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OZHIDANIE(double, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OZHIDANIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OBNULENIE_SCHETCHIKA(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OBNULENIE_SCHETCHIKA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OBNULENIE_SCHETCHIKA(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OBNULENIE_SCHETCHIKA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHTENIE_SCHETCHIKA(QString IMYA_SCH, int& IMYA_PER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_SCH);
	tmp_list << QVariant(IMYA_PER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHTENIE_SCHETCHIKA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_SCHETCHIKA(QString, int&)", tmp_list);
	IMYA_PER = tmp_list.at(1).toInt();
	tmp_ret_params += " IMYA_PER="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHTENIE_SCHETCHIKA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_MKO(int& ID, int LINIYA, int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, int DLIT, QVariantList MASS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	tmp_list << QVariant(LINIYA);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(BV_NACHALO);
	tmp_list << QVariant(BV_KONEC);
	tmp_list << QVariant(DLIT);
	tmp_list << QVariant(MASS1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_MKO(int&, int, int, int, int, QString, QString, int, QVariantList)", tmp_list);
	ID = tmp_list.at(0).toInt();
	tmp_ret_params += " ID="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_MKO_OS(int& ID, int LINIYA, int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, int DLIT, QVariantList MASS1, int OS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	tmp_list << QVariant(LINIYA);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(BV_NACHALO);
	tmp_list << QVariant(BV_KONEC);
	tmp_list << QVariant(DLIT);
	tmp_list << QVariant(MASS1);
	tmp_list << QVariant(OS);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_MKO_OS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_MKO_OS(int&, int, int, int, int, QString, QString, int, QVariantList, int)", tmp_list);
	ID = tmp_list.at(0).toInt();
	tmp_ret_params += " ID="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_MKO_OS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_MKO(int ID)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_MKO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::DA_NPK_MKO(int ID)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call DA_NPK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("DA_NPK_MKO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished DA_NPK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::NET_NPK_MKO(int ID)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call NET_NPK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NET_NPK_MKO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished NET_NPK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::POLUCHIT_SD_NPK_MKO(int ID, QVariant& DANNYE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	tmp_list << QVariant(DANNYE);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call POLUCHIT_SD_NPK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_SD_NPK_MKO(int, QVariant&)", tmp_list);
	DANNYE = tmp_list.at(1);
	tmp_ret_params += " DANNYE="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished POLUCHIT_SD_NPK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::POLUCHIT_VSE_SD_NPK_MKO(int ID, QVariantList& DANNYE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ID);
	tmp_list << QVariant(DANNYE);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call POLUCHIT_VSE_SD_NPK_MKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_VSE_SD_NPK_MKO(int, QVariantList&)", tmp_list);
	DANNYE = tmp_list.at(1).toList();
	tmp_ret_params += " DANNYE="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished POLUCHIT_VSE_SD_NPK_MKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_NI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_NI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_NI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_NI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_NI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_NI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_NI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_NI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_NI_BKOI(double NAPR, int REG)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(REG);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_NI_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_NI_BKOI(double, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_NI_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_NI_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_NI_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_NI_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_NI_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_NI(QString USTR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(USTR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_NI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_NI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_NI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_NI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_NI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_NI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_NI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_S_14R732(QString K)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(K);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_S_14R732 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_S_14R732(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_S_14R732 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_S_LKA_14R733(QString K)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(K);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_S_LKA_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_S_LKA_14R733(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_S_LKA_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_S_14R732()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_S_14R732 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_S_14R732()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_S_14R732 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_S_LKA_14R733()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_S_LKA_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_S_LKA_14R733()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_S_LKA_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_RBSH_14R733()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_RBSH_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_RBSH_14R733()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_RBSH_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_RBSH_14R733()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_RBSH_14R733 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_RBSH_14R733()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_RBSH_14R733 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_S_CBK(QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_S_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_S_CBK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_S_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_S_CBK(QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_S_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_S_CBK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_S_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAZHAT_CBK(int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAZHAT_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAZHAT_CBK(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAZHAT_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAZHAT_CBK_VM(QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAZHAT_CBK_VM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAZHAT_CBK_VM(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAZHAT_CBK_VM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KU_S_MCA(QString IMYA, QString VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KU_S_MCA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KU_S_MCA(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KU_S_MCA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KU_S(QString IMYA, QString VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KU_S %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KU_S(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KU_S %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_IMIT_SP(QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_IMIT_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_IMIT_SP(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_IMIT_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PARAMETRY_IMIT_SP(int VX, QVariantList VYX1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VX);
	tmp_list << QVariant(VYX1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PARAMETRY_IMIT_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PARAMETRY_IMIT_SP(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PARAMETRY_IMIT_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_IMIT_SP(int PRIZNAK_CIKLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PRIZNAK_CIKLA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_IMIT_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_IMIT_SP(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_IMIT_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_SP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_SP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_SP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_SP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_SCHBK(int SCHBK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SCHBK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_SCHBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_SCHBK(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_SCHBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_SCHBI(QVariantList SCHBI1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SCHBI1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_SCHBI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_SCHBI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_SCHBI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_IMIT_SCHBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_IMIT_SCHBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_IMIT_SCHBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_IMIT_SCHBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_SCHBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_SCHBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_SCHBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_SCHBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_IMIT_KVIT(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_IMIT_KVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_IMIT_KVIT(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_IMIT_KVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_IMIT_KVIT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_IMIT_KVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_IMIT_KVIT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_IMIT_KVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_KVIT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_KVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_KVIT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_KVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_IMIT_INF_CBK(QVariantList IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_IMIT_INF_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_IMIT_INF_CBK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_IMIT_INF_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_IMIT_INF_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_IMIT_INF_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_IMIT_INF_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_IMIT_INF_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_INF_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_INF_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_INF_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_INF_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_IMIT_KADR_TAKTY(double CHASTOTA, int PERIODY, int DLINA, int FRONT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(CHASTOTA);
	tmp_list << QVariant(PERIODY);
	tmp_list << QVariant(DLINA);
	tmp_list << QVariant(FRONT);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_IMIT_KADR_TAKTY %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_IMIT_KADR_TAKTY(double, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_IMIT_KADR_TAKTY %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PEREDAT_MASSIVY_BKOI(QString IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PEREDAT_MASSIVY_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_MASSIVY_BKOI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PEREDAT_MASSIVY_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OCHISTIT_MASSIVY_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OCHISTIT_MASSIVY_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OCHISTIT_MASSIVY_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OCHISTIT_MASSIVY_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SOSTOYANIE_IMIT_BKOI(QVariant& SOST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SOST);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SOSTOYANIE_IMIT_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SOSTOYANIE_IMIT_BKOI(QVariant&)", tmp_list);
	SOST = tmp_list.at(0);
	tmp_ret_params += " SOST="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SOSTOYANIE_IMIT_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_IMIT_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_IMIT_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_IMIT_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_IMIT_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_IMIT_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_IMIT_BKOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_IMIT_BKOI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_IMIT_BKOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKLYUCHIT_CIKLICHESKIJ_OPROS(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKLYUCHIT_CIKLICHESKIJ_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_CIKLICHESKIJ_OPROS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKLYUCHIT_CIKLICHESKIJ_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYKLYUCHIT_CIKLICHESKIJ_OPROS(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYKLYUCHIT_CIKLICHESKIJ_OPROS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYKLYUCHIT_CIKLICHESKIJ_OPROS(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYKLYUCHIT_CIKLICHESKIJ_OPROS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_PR(QVariantList N1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_PR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_PR(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_PR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_PR(QVariantList N1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_PR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_PR(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_PR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_ZAMYK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_ZAMYK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_ZAMYK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_ZAMYK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_ZAMYK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_ZAMYK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_ZAMYK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_ZAMYK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_MKO1(QVariantList ADR1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_MKO1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_MKO1(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_MKO1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_MKO1(QVariantList ADR1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_MKO1 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_MKO1(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_MKO1 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_OK(QVariantList N1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_OK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_OK(QVariantList N1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(N1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_OK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_OK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_OK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_CBK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_CBK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_IMIT_TPO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_IMIT_TPO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_TPO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_TPO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPUSTIT_IMIT_TPO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPUSTIT_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSTIT_IMIT_TPO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPUSTIT_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_TPO(int PODADR, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_TPO(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_PAUZA_IMIT_TPO(int PAUZA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PAUZA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_PAUZA_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_PAUZA_IMIT_TPO(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_PAUZA_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_PRERYV_IMIT_TPO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_PRERYV_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_PRERYV_IMIT_TPO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_PRERYV_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OCHISTIT_IMIT_TPO()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OCHISTIT_IMIT_TPO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OCHISTIT_IMIT_TPO()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OCHISTIT_IMIT_TPO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_IMIT_SPO_BU()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_IMIT_SPO_BU()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_SPO_BU()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_SPO_BU()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPUSTIT_IMIT_SPO_BU()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPUSTIT_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSTIT_IMIT_SPO_BU()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPUSTIT_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_CHTENIE_IMIT_SPO_BU(int ADR, int PODADR, int CHISLO_SD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(CHISLO_SD);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_CHTENIE_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_CHTENIE_IMIT_SPO_BU(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_CHTENIE_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_SPO_BU(int ADR, int PODADR, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_SPO_BU(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_PAUZA_IMIT_SPO_BU(int PAUZA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(PAUZA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_PAUZA_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_PAUZA_IMIT_SPO_BU(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_PAUZA_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_PRERYV_IMIT_SPO_BU()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_PRERYV_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_PRERYV_IMIT_SPO_BU()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_PRERYV_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OCHISTIT_IMIT_SPO_BU()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OCHISTIT_IMIT_SPO_BU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OCHISTIT_IMIT_SPO_BU()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OCHISTIT_IMIT_SPO_BU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_IMIT_AB(int MKO, int ADR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_IMIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_IMIT_AB(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_IMIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_IMIT_AB(int MKO, int ADR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_IMIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMIT_AB(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_IMIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPUSTIT_IMIT_AB(int MKO, int ADR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPUSTIT_IMIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSTIT_IMIT_AB(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPUSTIT_IMIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_AB(int MKO, int ADR, int PODADR, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_AB(int, int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_AB_BV(int MKO, int ADR, int PODADR, QVariantList SD1, QString VREMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(SD1);
	tmp_list << QVariant(VREMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_AB_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_AB_BV(int, int, int, QVariantList, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_AB_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_PAUZA_IMIT_AB(int MKO, int ADR, int PAUZA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PAUZA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_PAUZA_IMIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_PAUZA_IMIT_AB(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_PAUZA_IMIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OCHISTIT_IMIT_AB(int MKO, int ADR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OCHISTIT_IMIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OCHISTIT_IMIT_AB(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OCHISTIT_IMIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OBNARUZHIT_AB(int MKO, int ADR, int& REZ)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(REZ);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OBNARUZHIT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OBNARUZHIT_AB(int, int, int&)", tmp_list);
	REZ = tmp_list.at(2).toInt();
	tmp_ret_params += " REZ="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OBNARUZHIT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IMITACIYA_UKP(int VKL, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VKL);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IMITACIYA_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMITACIYA_UKP(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IMITACIYA_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_UKP(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MASSIV);
	tmp_list << QVariant(BV);
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_UKP(QString, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_UKP_FAJL(QString FAJL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FAJL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_UKP_FAJL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_UKP_FAJL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_UKP_FAJL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OPROS_IMIT_UKP(int& SOST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SOST);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OPROS_IMIT_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OPROS_IMIT_UKP(int&)", tmp_list);
	SOST = tmp_list.at(0).toInt();
	tmp_ret_params += " SOST="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OPROS_IMIT_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::IGNOR_VREMYA_UKP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call IGNOR_VREMYA_UKP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IGNOR_VREMYA_UKP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished IGNOR_VREMYA_UKP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_AB_OS(int MKO, int ADR, int PODADR, QVariantList SD1, int OS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(SD1);
	tmp_list << QVariant(OS);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_AB_OS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_AB_OS(int, int, int, QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_AB_OS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADAT_DANNYE_IMIT_AB_OS_BV(int MKO, int ADR, int PODADR, QVariantList SD1, int OS, QString VREMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(SD1);
	tmp_list << QVariant(OS);
	tmp_list << QVariant(VREMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADAT_DANNYE_IMIT_AB_OS_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADAT_DANNYE_IMIT_AB_OS_BV(int, int, int, QVariantList, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADAT_DANNYE_IMIT_AB_OS_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_SK(QVariantList SLOVO1, QString KANAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SLOVO1);
	tmp_list << QVariant(KANAL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_SK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_SK(QVariantList, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_SK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KU(QString KOMANDA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOMANDA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KU(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KU_VCH(QString KOMANDA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOMANDA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KU_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_MASSIV_KU_VCH(QVariantList KOMANDA1_BV1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KOMANDA1_BV1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_MASSIV_KU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_MASSIV_KU_VCH(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_MASSIV_KU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::REZHIM_KOMAND_VCH(QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call REZHIM_KOMAND_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REZHIM_KOMAND_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished REZHIM_KOMAND_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_FORMAT_KOMAND(QString FORMAT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(FORMAT);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_FORMAT_KOMAND %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_FORMAT_KOMAND(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_FORMAT_KOMAND %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_BV(QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_BV(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_BV_VCH(QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_BV_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_BV_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_BV_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::STOP_BV()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call STOP_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("STOP_BV()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished STOP_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PUSK_BV()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PUSK_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PUSK_BV()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PUSK_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_M(QString M, int NOMER, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_M %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_M(QString, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_M %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UE_M(QString M, int NOMER, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UE_M %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UE_M(QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UE_M %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UN_M(QString M, int NOMER, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UN_M %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UN_M(QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UN_M %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_PZU(int ADR, QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_PZU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_PZU(int, QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_PZU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_OZU(int ADR, QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_OZU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_OZU(int, QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_OZU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_M(QString M, int NOMER, QVariantList& SOOBSHHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SOOBSHHENIE);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_M %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_M(QString, int, QVariantList&)", tmp_list);
	SOOBSHHENIE = tmp_list.at(2).toList();
	tmp_ret_params += " SOOBSHHENIE="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_M %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KU_F4(int ADR, QString KOMANDA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(KOMANDA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KU_F4 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KU_F4(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KU_F4 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VS_MCA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VS_MCA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VS_MCA()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VS_MCA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::REAL_MIP(int MIP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MIP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call REAL_MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REAL_MIP(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished REAL_MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHKU(int NOMER_CHKU, int UPR_SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKU);
	tmp_list << QVariant(UPR_SLOVO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHKU(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UE_CHKU(int NOMER_CHKU, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKU);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UE_CHKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UE_CHKU(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UE_CHKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UN_CHKU(int NOMER_CHKU, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKU);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UN_CHKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UN_CHKU(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UN_CHKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_ABN(int ADR, int PADR, int BAJT_DANNYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(BAJT_DANNYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_ABN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_ABN(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_ABN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHIS(int NOMER_CHIS, int INFORMACIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHIS);
	tmp_list << QVariant(INFORMACIYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHIS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHIS(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHIS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHKO(int NOMER_CHKO, double SLOVO_CHKO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKO);
	tmp_list << QVariant(SLOVO_CHKO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHKO(int, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHKD(int NOMER_CHKD, double CHISLO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKD);
	tmp_list << QVariant(CHISLO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHKD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHKD(int, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHKD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MIP(QString IZDELIE, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IZDELIE);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MIP(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHMP(int NOMER_CHMP, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHMP);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHMP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHMP(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHMP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_0_BV(QString VREMYA_UTC)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_UTC);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_0_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_0_BV(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_0_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_UTC(QString VREMYA_UTC)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_UTC);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_UTC %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_UTC(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_UTC %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ISX_VV_VS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ISX_VV_VS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ISX_VV_VS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ISX_VV_VS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_AB(int ADR, int PADR, int CHISLO_SLOV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(CHISLO_SLOV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_AB(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_AB(int ADR, int PADR, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_AB(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MCHT_AB(int ADR, int PADR, int CHISLO_SLOV, int CIKL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(CHISLO_SLOV);
	tmp_list << QVariant(CIKL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MCHT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MCHT_AB(int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MCHT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MZAP_AB(int ADR, int PADR, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MZAP_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MZAP_AB(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MZAP_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHMBO(int NOMER, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHMBO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHMBO(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHMBO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHMBR(int NOMER, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHMBR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHMBR(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHMBR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_ZAP(QString NOM_KOM, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_ZAP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_ZAP(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_ZAP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKO_ZAP(QString NOM_KOM, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKO_ZAP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKO_ZAP(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKO_ZAP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR(QString NOM_KOM, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_ADR(int ADR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_ADR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_ADR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_ADR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_KMD(QString NOM_KOM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_KMD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_KMD(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_KMD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_VSE()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_VSE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_VSE()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_VSE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_CHT_PZU(int ADR, QVariantList& IMYA_MASSIVA, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _CHT_PZU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_CHT_PZU(int, QVariantList&, bool)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _CHT_PZU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_CHT_OZU(int ADR, QVariantList& IMYA_MASSIVA, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _CHT_OZU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_CHT_OZU(int, QVariantList&, bool)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _CHT_OZU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_CHT_M(QString M, int _NOMER, QVariantList& SOOBSHHENIE, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(M);
	tmp_list << QVariant(_NOMER);
	tmp_list << QVariant(SOOBSHHENIE);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _CHT_M %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_CHT_M(QString, int, QVariantList&, bool)", tmp_list);
	SOOBSHHENIE = tmp_list.at(2).toList();
	tmp_ret_params += " SOOBSHHENIE="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _CHT_M %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_KU_F4(int _ADR, QString KOMANDA, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_ADR);
	tmp_list << QVariant(KOMANDA);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _KU_F4 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_KU_F4(int, QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _KU_F4 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VS_MCA(bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VS_MCA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VS_MCA(bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VS_MCA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_REAL_MIP(int MIP, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MIP);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _REAL_MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_REAL_MIP(int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _REAL_MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHKU(int _NOMER_CHKU, int _UPR_SLOVO, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHKU);
	tmp_list << QVariant(_UPR_SLOVO);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHKU(int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_UE_CHKU(int _NOMER_CHKU, int _MASKA, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHKU);
	tmp_list << QVariant(_MASKA);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _UE_CHKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_UE_CHKU(int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _UE_CHKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_UN_CHKU(int _NOMER_CHKU, int _MASKA, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHKU);
	tmp_list << QVariant(_MASKA);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _UN_CHKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_UN_CHKU(int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _UN_CHKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_ABN(int _ADR, int _PADR, int _BAJT_DANNYX, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_ADR);
	tmp_list << QVariant(_PADR);
	tmp_list << QVariant(_BAJT_DANNYX);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_ABN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_ABN(int, int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_ABN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHIS(int _NOMER_CHIS, int _INFORMACIYA, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHIS);
	tmp_list << QVariant(_INFORMACIYA);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHIS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHIS(int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHIS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHKO(int _NOMER_CHKO, double SLOVO_CHKO, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHKO);
	tmp_list << QVariant(SLOVO_CHKO);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHKO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHKO(int, double, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHKO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHKD(int _NOMER_CHKD, double CHISLO, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHKD);
	tmp_list << QVariant(CHISLO);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHKD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHKD(int, double, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHKD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_MIP(QString IZDELIE, QVariantList SLOVO1, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IZDELIE);
	tmp_list << QVariant(SLOVO1);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_MIP(QString, QVariantList, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHMP(int _NOMER_CHMP, QVariantList SLOVO1, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER_CHMP);
	tmp_list << QVariant(SLOVO1);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHMP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHMP(int, QVariantList, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHMP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_UST_0_BV(QString VREMYA_UTC, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_UTC);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _UST_0_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_UST_0_BV(QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _UST_0_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_UST_UTC(QString VREMYA_UTC, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_UTC);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _UST_UTC %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_UST_UTC(QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _UST_UTC %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_CHT_AB(int _ADR, int _PADR, int _CHISLO_SLOV, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_ADR);
	tmp_list << QVariant(_PADR);
	tmp_list << QVariant(_CHISLO_SLOV);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _CHT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_CHT_AB(int, int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _CHT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_AB(int _ADR, int _PADR, QVariantList SLOVO1, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_ADR);
	tmp_list << QVariant(_PADR);
	tmp_list << QVariant(SLOVO1);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_AB(int, int, QVariantList, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHMBO(int _NOMER, QVariantList SLOVO1, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER);
	tmp_list << QVariant(SLOVO1);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHMBO %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHMBO(int, QVariantList, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHMBO %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAP_CHMBR(int _NOMER, QVariantList SLOVO1, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_NOMER);
	tmp_list << QVariant(SLOVO1);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAP_CHMBR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAP_CHMBR(int, QVariantList, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAP_CHMBR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_RAZRESH_MIP(int ADR_PPZU, int NOMER, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR_PPZU);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _RAZRESH_MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_RAZRESH_MIP(int, int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _RAZRESH_MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_ZAPRET_MIP(int NOMER, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _ZAPRET_MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_ZAPRET_MIP(int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _ZAPRET_MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_OTKL_VM_CBK(QVariantList VM1, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM1);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _OTKL_VM_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_OTKL_VM_CBK(QVariantList, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _OTKL_VM_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VK_ZAP(QString NOM_KOM, QString BV, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VK_ZAP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VK_ZAP(QString, QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VK_ZAP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VKO_ZAP(QString NOM_KOM, QString BV, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VKO_ZAP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VKO_ZAP(QString, QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VKO_ZAP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VK_STIR(QString NOM_KOM, QString BV, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VK_STIR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VK_STIR(QString, QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VK_STIR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VK_STIR_ADR(int _ADR, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_ADR);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VK_STIR_ADR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VK_STIR_ADR(int, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VK_STIR_ADR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VK_STIR_KMD(QString NOM_KOM, bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VK_STIR_KMD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VK_STIR_KMD(QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VK_STIR_KMD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_VK_STIR_VSE(bool _VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _VK_STIR_VSE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_VK_STIR_VSE(bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _VK_STIR_VSE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::_UST_BV(QString BV, bool VCH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	tmp_list << QVariant(VCH);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call _UST_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("_UST_BV(QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished _UST_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_PZU_VCH(int ADR, QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_PZU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_PZU_VCH(int, QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_PZU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_OZU_VCH(int ADR, QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_OZU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_OZU_VCH(int, QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_OZU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_M_VCH(QString M, int NOMER, QVariantList& SOOBSHHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(M);
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SOOBSHHENIE);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_M_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_M_VCH(QString, int, QVariantList&)", tmp_list);
	SOOBSHHENIE = tmp_list.at(2).toList();
	tmp_ret_params += " SOOBSHHENIE="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_M_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::KU_F4_VCH(int ADR, QString KOMANDA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(KOMANDA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call KU_F4_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KU_F4_VCH(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished KU_F4_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VS_MCA_VCH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VS_MCA_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VS_MCA_VCH()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VS_MCA_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::REAL_MIP_VCH(int MIP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MIP);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call REAL_MIP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REAL_MIP_VCH(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished REAL_MIP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHKU_VCH(int NOMER_CHKU, int UPR_SLOVO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKU);
	tmp_list << QVariant(UPR_SLOVO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHKU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHKU_VCH(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHKU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UE_CHKU_VCH(int NOMER_CHKU, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKU);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UE_CHKU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UE_CHKU_VCH(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UE_CHKU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UN_CHKU_VCH(int NOMER_CHKU, int MASKA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKU);
	tmp_list << QVariant(MASKA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UN_CHKU_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UN_CHKU_VCH(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UN_CHKU_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_ABN_VCH(int ADR, int PADR, int BAJT_DANNYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(BAJT_DANNYX);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_ABN_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_ABN_VCH(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_ABN_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHIS_VCH(int NOMER_CHIS, int INFORMACIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHIS);
	tmp_list << QVariant(INFORMACIYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHIS_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHIS_VCH(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHIS_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHKO_VCH(int NOMER_CHKO, double SLOVO_CHKO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKO);
	tmp_list << QVariant(SLOVO_CHKO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHKO_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHKO_VCH(int, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHKO_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHKD_VCH(int NOMER_CHKD, double CHISLO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHKD);
	tmp_list << QVariant(CHISLO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHKD_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHKD_VCH(int, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHKD_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::MIP_VCH(QString IZDELIE, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IZDELIE);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call MIP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MIP_VCH(QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished MIP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHMP_VCH(int NOMER_CHMP, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_CHMP);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHMP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHMP_VCH(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHMP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_0_BV_VCH(QString VREMYA_UTC)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_UTC);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_0_BV_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_0_BV_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_0_BV_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_UTC_VCH(QString VREMYA_UTC)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_UTC);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_UTC_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_UTC_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_UTC_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::CHT_AB_VCH(int ADR, int PADR, int CHISLO_SLOV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(CHISLO_SLOV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call CHT_AB_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHT_AB_VCH(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished CHT_AB_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_AB_VCH(int ADR, int PADR, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PADR);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_AB_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_AB_VCH(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_AB_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHMBO_VCH(int NOMER, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHMBO_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHMBO_VCH(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHMBO_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAP_CHMBR_VCH(int NOMER, QVariantList SLOVO1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(SLOVO1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAP_CHMBR_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAP_CHMBR_VCH(int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAP_CHMBR_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::RAZRESH_MIP(int ADR_PPZU, int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR_PPZU);
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call RAZRESH_MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RAZRESH_MIP(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished RAZRESH_MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::RAZRESH_MIP_VCH(int ADR_PPZU, int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR_PPZU);
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call RAZRESH_MIP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RAZRESH_MIP_VCH(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished RAZRESH_MIP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPRET_MIP(int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPRET_MIP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPRET_MIP(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPRET_MIP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAPRET_MIP_VCH(int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAPRET_MIP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPRET_MIP_VCH(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAPRET_MIP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKL_VM_CBK(QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKL_VM_CBK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKL_VM_CBK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKL_VM_CBK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKL_VM_CBK_VCH(QVariantList VM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VM1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKL_VM_CBK_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKL_VM_CBK_VCH(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKL_VM_CBK_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_ZAP_VCH(QString NOM_KOM, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_ZAP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_ZAP_VCH(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_ZAP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKO_ZAP_VCH(QString NOM_KOM, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKO_ZAP_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKO_ZAP_VCH(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKO_ZAP_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_VCH(QString NOM_KOM, QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_VCH(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_ADR_VCH(int ADR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_ADR_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_ADR_VCH(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_ADR_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_KMD_VCH(QString NOM_KOM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOM_KOM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_KMD_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_KMD_VCH(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_KMD_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VK_STIR_VSE_VCH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VK_STIR_VSE_VCH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VK_STIR_VSE_VCH()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VK_STIR_VSE_VCH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PERIOD_TOKA_UTECHKI(int VREMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PERIOD_TOKA_UTECHKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PERIOD_TOKA_UTECHKI(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PERIOD_TOKA_UTECHKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VKL_KONTROL_TOKA_UTECHKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VKL_KONTROL_TOKA_UTECHKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKL_KONTROL_TOKA_UTECHKI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VKL_KONTROL_TOKA_UTECHKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKL_KONTROL_TOKA_UTECHKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKL_KONTROL_TOKA_UTECHKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKL_KONTROL_TOKA_UTECHKI()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKL_KONTROL_TOKA_UTECHKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKL_K_CVK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKL_K_CVK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKL_K_CVK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKL_K_CVK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKL_CVK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKL_CVK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKL_CVK()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKL_CVK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_MOSHH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_MOSHH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_MOSHH()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_MOSHH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::USTANOVIT_NPK_IZOLYACII(int R, QString PR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(R);
	tmp_list << QVariant(PR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call USTANOVIT_NPK_IZOLYACII %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_NPK_IZOLYACII(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished USTANOVIT_NPK_IZOLYACII %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_NPK_IZOLYACII()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_NPK_IZOLYACII %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_NPK_IZOLYACII()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_NPK_IZOLYACII %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_MPSH(int KR, int MKO)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KR);
	tmp_list << QVariant(MKO);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_MPSH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_MPSH(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_MPSH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_MPSH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_MPSH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_MPSH()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_MPSH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::PODKLYUCHIT_MPR(int KR, int MKO, int FK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KR);
	tmp_list << QVariant(MKO);
	tmp_list << QVariant(FK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call PODKLYUCHIT_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_MPR(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished PODKLYUCHIT_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::OTKLYUCHIT_MPR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call OTKLYUCHIT_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_MPR()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished OTKLYUCHIT_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VOJTI_SINXR(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KA);
	tmp_list << QVariant(KP);
	tmp_list << QVariant(SI);
	tmp_list << QVariant(PK);
	tmp_list << QVariant(KD);
	tmp_list << QVariant(NS);
	tmp_list << QVariant(PKOI);
	tmp_list << QVariant(KKK);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VOJTI_SINXR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VOJTI_SINXR(int, int, int, int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VOJTI_SINXR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KPI_MCA(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KANAL);
	tmp_list << QVariant(KD);
	tmp_list << QVariant(VI);
	tmp_list << QVariant(CHSKPI);
	tmp_list << QVariant(RKN);
	tmp_list << QVariant(PKPI2);
	tmp_list << QVariant(KPI1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KPI_MCA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KPI_MCA(int, int, int, int, int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KPI_MCA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::REZHIM_PRIEMA_MCA(QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call REZHIM_PRIEMA_MCA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("REZHIM_PRIEMA_MCA(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished REZHIM_PRIEMA_MCA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZAVERSHENIE_SEANSA_MPSH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZAVERSHENIE_SEANSA_MPSH %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAVERSHENIE_SEANSA_MPSH()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZAVERSHENIE_SEANSA_MPSH %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::ZADANIE_RAB_KA(int KA, int SI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(KA);
	tmp_list << QVariant(SI);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ZADANIE_RAB_KA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZADANIE_RAB_KA(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished ZADANIE_RAB_KA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYBOR_UST_UPR_MPSH_MPR(QString UST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(UST);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYBOR_UST_UPR_MPSH_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYBOR_UST_UPR_MPSH_MPR(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYBOR_UST_UPR_MPSH_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYBOR_UST_UPR_IBEP(QString UST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(UST);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYBOR_UST_UPR_IBEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYBOR_UST_UPR_IBEP(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYBOR_UST_UPR_IBEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::UST_SIGNAL_MPSH_MPR(QString UST, int KR, QString SIGNAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(UST);
	tmp_list << QVariant(KR);
	tmp_list << QVariant(SIGNAL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call UST_SIGNAL_MPSH_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UST_SIGNAL_MPSH_MPR(QString, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished UST_SIGNAL_MPSH_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SNYAT_SIGNAL_MPSH_MPR(QString UST, int KR, QString SIGNAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(UST);
	tmp_list << QVariant(KR);
	tmp_list << QVariant(SIGNAL);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SNYAT_SIGNAL_MPSH_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_SIGNAL_MPSH_MPR(QString, int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SNYAT_SIGNAL_MPSH_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::SCHIT_SOST_LINIJ_MPSH_MPR(QString UST, int KR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(UST);
	tmp_list << QVariant(KR);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call SCHIT_SOST_LINIJ_MPSH_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SCHIT_SOST_LINIJ_MPSH_MPR(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished SCHIT_SOST_LINIJ_MPSH_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_comapp1_SLOT_Object::VYDAT_KMD_MPSH_MPR(int ADR, int PODADR, QString NAPR, int CHSD, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ADR);
	tmp_list << QVariant(PODADR);
	tmp_list << QVariant(NAPR);
	tmp_list << QVariant(CHSD);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call VYDAT_KMD_MPSH_MPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYDAT_KMD_MPSH_MPR(int, int, QString, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished VYDAT_KMD_MPSH_MPR %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_comapp1_SLOT_Object::slotWaitMsg(int KS, int chan, QVariantList data, int os)
{
	QVariantList tmp_list;
	tmp_list << QVariant(KS);
	tmp_list << QVariant(chan);
	tmp_list << QVariant(data);
	tmp_list << QVariant(os);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call slotWaitMsg %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("slotWaitMsg(int, int, QVariantList, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished slotWaitMsg");
}
void RPC_comapp1_SLOT_Object::slotIBEPIncl()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call slotIBEPIncl %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("slotIBEPIncl()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished slotIBEPIncl");
}
void RPC_comapp1_SLOT_Object::ExecuteASNCmd(int cmd, QString str)
{
	QVariantList tmp_list;
	tmp_list << QVariant(cmd);
	tmp_list << QVariant(str);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call ExecuteASNCmd %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ExecuteASNCmd(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished ExecuteASNCmd");
}
void RPC_comapp1_SLOT_Object::Interupt()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call Interupt %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("Interupt()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished Interupt");
}
void RPC_comapp1_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call getStatus %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished getStatus");
}
bool RPC_comapp1_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call connect_to_monitor %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_to_monitor()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished connect_to_monitor %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_comapp1_SLOT_Object::connect_mbk07()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call connect_mbk07 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_mbk07()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call finished connect_mbk07 %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_comapp1_SLOT_Object::dataFromFrameSlot(QVariantList frame_data)
{
	QVariantList tmp_list;
	tmp_list << QVariant(frame_data);
	SRPCSignalClass::Instance().toLog(QString("comapp1 dynamic_call dataFromFrameSlot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("dataFromFrameSlot(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished dataFromFrameSlot");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_comapp1_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished Modules");
	return res.toList();
}
int RPC_comapp1_SLOT_Object::NORMA_NPK()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call NORMA_NPK");
	dynamic_call("NORMA_NPK()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished NORMA_NPK");
	return res.toInt();
}
QVariantList RPC_comapp1_SLOT_Object::MKO_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call MKO_buf");
	dynamic_call("MKO_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished MKO_buf");
	return res.toList();
}
int RPC_comapp1_SLOT_Object::prop_OS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call prop_OS");
	dynamic_call("prop_OS()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished prop_OS");
	return res.toInt();
}
bool RPC_comapp1_SLOT_Object::prop_EXCHANGE_FLAG()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call prop_EXCHANGE_FLAG");
	dynamic_call("prop_EXCHANGE_FLAG()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished prop_EXCHANGE_FLAG");
	return res.toBool();
}
QString RPC_comapp1_SLOT_Object::prop_TBV()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call prop_TBV");
	dynamic_call("prop_TBV()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished prop_TBV");
	return res.toString();
}
QString RPC_comapp1_SLOT_Object::prop_UTC()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call prop_UTC");
	dynamic_call("prop_UTC()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished prop_UTC");
	return res.toString();
}
QVariantList RPC_comapp1_SLOT_Object::Ab_Imitators()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call Ab_Imitators");
	dynamic_call("Ab_Imitators()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp1 dynamic_call finished Ab_Imitators");
	return res.toList();
}
