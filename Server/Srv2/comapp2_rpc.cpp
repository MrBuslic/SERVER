#include "comapp2_rpc.h"

void RPC_comapp2_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("comapp2 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("comapp2 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("comapp2 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_comapp2_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("comapp2 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("comapp2 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("comapp2 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_comapp2_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_comapp2_SLOT_Object>(new RPC_comapp2_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_comapp2_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_comapp2_SIGNAL_Object>(new RPC_comapp2_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_comapp2_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_comapp2_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::u_utechki_fail)) {
		SRPCSignalClass::Instance().toLog("u_utechki_fail connected");
		emit connect_signal("u_utechki_fail(double)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::u_utechki_current)) {
		SRPCSignalClass::Instance().toLog("u_utechki_current connected");
		emit connect_signal("u_utechki_current(double)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::resistMeasureErr)) {
		SRPCSignalClass::Instance().toLog("resistMeasureErr connected");
		emit connect_signal("resistMeasureErr()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::resistChanged)) {
		SRPCSignalClass::Instance().toLog("resistChanged connected");
		emit connect_signal("resistChanged(double, double, double, double)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::imitInfUpdated)) {
		SRPCSignalClass::Instance().toLog("imitInfUpdated connected");
		emit connect_signal("imitInfUpdated(QVariantList, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::dataReady)) {
		SRPCSignalClass::Instance().toLog("dataReady connected");
		emit connect_signal("dataReady()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart connected");
		emit connect_signal("SelfTestStart(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete connected");
		emit connect_signal("SelfTestComplete(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::client_list_updated)) {
		SRPCSignalClass::Instance().toLog("client_list_updated connected");
		emit connect_signal("client_list_updated(QStringList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError connected");
		emit connect_signal("NPKError(int, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::kp100_u)) {
		SRPCSignalClass::Instance().toLog("kp100_u connected");
		emit connect_signal("kp100_u(double)", true);
	}
}

void RPC_comapp2_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::u_utechki_fail)) {
		SRPCSignalClass::Instance().toLog("u_utechki_fail disconnected");
		//emit connect_signal("u_utechki_fail(double)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::u_utechki_current)) {
		SRPCSignalClass::Instance().toLog("u_utechki_current disconnected");
		//emit connect_signal("u_utechki_current(double)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::resistMeasureErr)) {
		SRPCSignalClass::Instance().toLog("resistMeasureErr disconnected");
		//emit connect_signal("resistMeasureErr()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::resistChanged)) {
		SRPCSignalClass::Instance().toLog("resistChanged disconnected");
		//emit connect_signal("resistChanged(double, double, double, double)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::imitInfUpdated)) {
		SRPCSignalClass::Instance().toLog("imitInfUpdated disconnected");
		//emit connect_signal("imitInfUpdated(QVariantList, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::dataReady)) {
		SRPCSignalClass::Instance().toLog("dataReady disconnected");
		//emit connect_signal("dataReady()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::SelfTestStart)) {
		SRPCSignalClass::Instance().toLog("SelfTestStart disconnected");
		//emit connect_signal("SelfTestStart(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::SelfTestComplete)) {
		SRPCSignalClass::Instance().toLog("SelfTestComplete disconnected");
		//emit connect_signal("SelfTestComplete(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::client_list_updated)) {
		SRPCSignalClass::Instance().toLog("client_list_updated disconnected");
		//emit connect_signal("client_list_updated(QStringList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError disconnected");
		//emit connect_signal("NPKError(int, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_comapp2_SIGNAL_Object::kp100_u)) {
		SRPCSignalClass::Instance().toLog("kp100_u disconnected");
		//emit connect_signal("kp100_u(double)", false);
	}
}

void RPC_comapp2_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("comapp2 new signal " + op_name);

			if (op_name == "u_utechki_fail(double)")
			{
				double v;
				tmp_stream >> v;
				emit u_utechki_fail(v);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "u_utechki_current(double)")
			{
				double v;
				tmp_stream >> v;
				emit u_utechki_current(v);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "resistMeasureErr()")
			{
				emit resistMeasureErr();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "resistChanged(double, double, double, double)")
			{
				double Rp;
				tmp_stream >> Rp;
				double Rm;
				tmp_stream >> Rm;
				double et_p;
				tmp_stream >> et_p;
				double et_m;
				tmp_stream >> et_m;
				emit resistChanged(Rp, Rm, et_p, et_m);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "imitInfUpdated(QVariantList, int)")
			{
				QVariantList new_cbk_inf;
				tmp_stream >> new_cbk_inf;
				int inf_type;
				tmp_stream >> inf_type;
				emit imitInfUpdated(new_cbk_inf, inf_type);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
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
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "SelfTestStart(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				emit SelfTestStart(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "SelfTestComplete(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				emit SelfTestComplete(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				int accepted;
				tmp_stream >> accepted;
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
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				int message_type;
				tmp_stream >> message_type;
				emit toLogs(message, message_type);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				QString status;
				tmp_stream >> status;
				QString time;
				tmp_stream >> time;
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				int return_code;
				tmp_stream >> return_code;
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
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "client_list_updated(QStringList)")
			{
				QStringList addr_list;
				tmp_stream >> addr_list;
				emit client_list_updated(addr_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				QVariantList args;
				tmp_stream >> args;
				int res;
				tmp_stream >> res;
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
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "NPKError(int, QString)")
			{
				int code;
				tmp_stream >> code;
				QString msg;
				tmp_stream >> msg;
				emit NPKError(code, msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
			if (op_name == "kp100_u(double)")
			{
				double u;
				tmp_stream >> u;
				emit kp100_u(u);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("comapp2 signal finished " + op_name);
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_comapp2_SLOT_Object::set_i_ctrl(bool _ctrl)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_ctrl);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call set_i_ctrl");
	dynamic_call("set_i_ctrl(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished set_i_ctrl");
}
void RPC_comapp2_SLOT_Object::SetNPKError(int code, QString err)
{
	QVariantList tmp_list;
	tmp_list << QVariant(code);
	tmp_list << QVariant(err);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SetNPKError");
	dynamic_call("SetNPKError(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SetNPKError");
}
void RPC_comapp2_SLOT_Object::WaitTPOError(QString msg)
{
	QVariantList tmp_list;
	tmp_list << QVariant(msg);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call WaitTPOError");
	dynamic_call("WaitTPOError(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished WaitTPOError");
}
void RPC_comapp2_SLOT_Object::SetAIError()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SetAIError");
	dynamic_call("SetAIError()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SetAIError");
}
void RPC_comapp2_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call stopWorking");
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished stopWorking");
}
bool RPC_comapp2_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call is_alive");
	dynamic_call("is_alive()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished is_alive");
	return res.toBool();
}
void RPC_comapp2_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call keepClientAlive");
	dynamic_call("keepClientAlive(int&)", tmp_list);
	_code = tmp_list.at(0).toInt();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished keepClientAlive");
}
QString RPC_comapp2_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call time_stamp");
	dynamic_call("time_stamp()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished time_stamp");
	return res.toString();
}
void RPC_comapp2_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call changeStatusFunc");
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished changeStatusFunc");
}
void RPC_comapp2_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call TestModules");
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished TestModules");
}
void RPC_comapp2_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SetDepModules");
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SetDepModules");
}
void RPC_comapp2_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ReconfigModules");
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ReconfigModules");
}
void RPC_comapp2_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call TestAllModules");
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished TestAllModules");
}
int RPC_comapp2_SLOT_Object::VREMYA_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VREMYA_TEST1003");
	dynamic_call("VREMYA_TEST1003()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VREMYA_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SAMOKONTROL_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SAMOKONTROL_TEST1003");
	dynamic_call("SAMOKONTROL_TEST1003()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SAMOKONTROL_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SBROS_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SBROS_TEST1003");
	dynamic_call("SBROS_TEST1003()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SBROS_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PROGRAMMA_TEST1003(int N, QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(N);
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PROGRAMMA_TEST1003");
	dynamic_call("PROGRAMMA_TEST1003(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PROGRAMMA_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PUSK_TEST1003(int NOMER, int CIKL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(CIKL);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PUSK_TEST1003");
	dynamic_call("PUSK_TEST1003(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PUSK_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::STOP_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call STOP_TEST1003");
	dynamic_call("STOP_TEST1003()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished STOP_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZAPROS_TEST1003()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZAPROS_TEST1003");
	dynamic_call("ZAPROS_TEST1003()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZAPROS_TEST1003");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::USTANOVIT_NPK_AI(QVariantList UN1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(UN1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call USTANOVIT_NPK_AI");
	dynamic_call("USTANOVIT_NPK_AI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished USTANOVIT_NPK_AI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SNYAT_NPK_AI(QVariantList UN1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(UN1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SNYAT_NPK_AI");
	dynamic_call("SNYAT_NPK_AI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SNYAT_NPK_AI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::NACHAT_KONTROL_AI(int DLIT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(DLIT);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call NACHAT_KONTROL_AI");
	dynamic_call("NACHAT_KONTROL_AI(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished NACHAT_KONTROL_AI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_AI(QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_AI");
	dynamic_call("KONTROL_AI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_AI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::NACHAT_KONTROL_AI_ADS(int DLIT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(DLIT);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call NACHAT_KONTROL_AI_ADS");
	dynamic_call("NACHAT_KONTROL_AI_ADS(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished NACHAT_KONTROL_AI_ADS");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_AI_ADS(QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_AI_ADS");
	dynamic_call("KONTROL_AI_ADS(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_AI_ADS");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_AI_LINIYA(QString LINIYA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(LINIYA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_AI_LINIYA");
	dynamic_call("KONTROL_AI_LINIYA(QString, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_AI_LINIYA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::kontrol_ai_local(QVariantList NOMER1, int line)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOMER1);
	tmp_list << QVariant(line);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call kontrol_ai_local");
	dynamic_call("kontrol_ai_local(QVariantList, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished kontrol_ai_local");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PRIZNAK_KOM_BKUPI(int NOMER_KOMANDY)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOMER_KOMANDY);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PRIZNAK_KOM_BKUPI");
	dynamic_call("PRIZNAK_KOM_BKUPI(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PRIZNAK_KOM_BKUPI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_STYKOVKI_MCA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_STYKOVKI_MCA");
	dynamic_call("KONTROL_STYKOVKI_MCA()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_STYKOVKI_MCA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_STYKOVKI_BKUPI(int ETALON1, int ETALON2)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ETALON1);
	tmp_list << QVariant(ETALON2);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_STYKOVKI_BKUPI");
	dynamic_call("KONTROL_STYKOVKI_BKUPI(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_STYKOVKI_BKUPI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_STYKOVKI_PUOP(QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_STYKOVKI_PUOP");
	dynamic_call("KONTROL_STYKOVKI_PUOP(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_STYKOVKI_PUOP");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_BS_RX120()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_BS_RX120");
	dynamic_call("KONTROL_BS_RX120()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_BS_RX120");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::NACHAT_KONTROL_PODRYVA(double NAPR_NIZH, double NAPR_VERX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAPR_NIZH);
	tmp_list << QVariant(NAPR_VERX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call NACHAT_KONTROL_PODRYVA");
	dynamic_call("NACHAT_KONTROL_PODRYVA(double, double)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished NACHAT_KONTROL_PODRYVA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_PODRYVA(QString IMYA_GRUPPY, QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_GRUPPY);
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_PODRYVA");
	dynamic_call("KONTROL_PODRYVA(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_PODRYVA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_PIROPATRONOV(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(PP1);
	tmp_list << QVariant(SPP_NIZH);
	tmp_list << QVariant(SPP_VERX);
	tmp_list << QVariant(SIZ);
	tmp_list << QVariant(SPPRAZ);
	tmp_list << QVariant(SPP_VYX);
	tmp_list << QVariant(SIZ_VYX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_PIROPATRONOV");
	dynamic_call("KONTROL_PIROPATRONOV(QVariantList, double, double, int, int, QVariantList&, QVariantList&)", tmp_list);
	SPP_VYX = tmp_list.at(5).toList();
	SIZ_VYX = tmp_list.at(6).toList();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_PIROPATRONOV");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_PIROPATRONOV_4P(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(PP1);
	tmp_list << QVariant(SPP_NIZH);
	tmp_list << QVariant(SPP_VERX);
	tmp_list << QVariant(SIZ);
	tmp_list << QVariant(SPPRAZ);
	tmp_list << QVariant(SPP_VYX);
	tmp_list << QVariant(SIZ_VYX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_PIROPATRONOV_4P");
	dynamic_call("KONTROL_PIROPATRONOV_4P(QVariantList, double, double, int, int, QVariantList&, QVariantList&)", tmp_list);
	SPP_VYX = tmp_list.at(5).toList();
	SIZ_VYX = tmp_list.at(6).toList();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_PIROPATRONOV_4P");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_DOZ_BSDK(double NAPR_VERX, QVariantList& NAPR_VYX, QVariantList& SOPR_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAPR_VERX);
	tmp_list << QVariant(NAPR_VYX);
	tmp_list << QVariant(SOPR_VYX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_DOZ_BSDK");
	dynamic_call("KONTROL_DOZ_BSDK(double, QVariantList&, QVariantList&)", tmp_list);
	NAPR_VYX = tmp_list.at(1).toList();
	SOPR_VYX = tmp_list.at(2).toList();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_DOZ_BSDK");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_TM_AFS(QVariantList IMYA1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_TM_AFS");
	dynamic_call("KONTROL_TM_AFS(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_TM_AFS");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_TM_BAU(QVariantList IMYA1_ZNACHENIE1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1_ZNACHENIE1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_TM_BAU");
	dynamic_call("KONTROL_TM_BAU(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_TM_BAU");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SAMOKONTROL_MKPA_PIRO(double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SPP_NIZH);
	tmp_list << QVariant(SPP_VERX);
	tmp_list << QVariant(SIZ);
	tmp_list << QVariant(SPPRAZ);
	tmp_list << QVariant(SPP_VYX);
	tmp_list << QVariant(SIZ_VYX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SAMOKONTROL_MKPA_PIRO");
	dynamic_call("SAMOKONTROL_MKPA_PIRO(double, double, int, int, QVariantList&, QVariantList&)", tmp_list);
	SPP_VYX = tmp_list.at(4).toList();
	SIZ_VYX = tmp_list.at(5).toList();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SAMOKONTROL_MKPA_PIRO");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_CHASTOTY(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(N);
	tmp_list << QVariant(T);
	tmp_list << QVariant(DOP1);
	tmp_list << QVariant(DOP2);
	tmp_list << QVariant(IMYA1);
	tmp_list << QVariant(IMYA2);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_CHASTOTY");
	dynamic_call("KONTROL_CHASTOTY(int, int, int, int, double&, double&)", tmp_list);
	IMYA1 = tmp_list.at(4).toDouble();
	IMYA2 = tmp_list.at(5).toDouble();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_CHASTOTY");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VKLYUCHIT_IBP(double NAPRYAZHENIE, int PRIZNAK_VYKLYUCHENIYA_KP100_30)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAPRYAZHENIE);
	tmp_list << QVariant(PRIZNAK_VYKLYUCHENIYA_KP100_30);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VKLYUCHIT_IBP");
	dynamic_call("VKLYUCHIT_IBP(double, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VKLYUCHIT_IBP");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::IZMERENIE_NAPRYAZHENIYA_IBP(double& NAPRYAZHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAPRYAZHENIE);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call IZMERENIE_NAPRYAZHENIYA_IBP");
	dynamic_call("IZMERENIE_NAPRYAZHENIYA_IBP(double&)", tmp_list);
	NAPRYAZHENIE = tmp_list.at(0).toDouble();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished IZMERENIE_NAPRYAZHENIYA_IBP");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OTKL_IBP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OTKL_IBP");
	dynamic_call("OTKL_IBP()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OTKL_IBP");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PODAT_BS_BKUPI(QVariantList SH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SH1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PODAT_BS_BKUPI");
	dynamic_call("PODAT_BS_BKUPI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PODAT_BS_BKUPI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SNYAT_BS_BKUPI(QVariantList SH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SH1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SNYAT_BS_BKUPI");
	dynamic_call("SNYAT_BS_BKUPI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SNYAT_BS_BKUPI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_MOSHHNOSTI_BKUPI(int MOSHH1, int MOSHH2)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(MOSHH1);
	tmp_list << QVariant(MOSHH2);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_MOSHHNOSTI_BKUPI");
	dynamic_call("KONTROL_MOSHHNOSTI_BKUPI(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_MOSHHNOSTI_BKUPI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_IZOLYACII_BKUPI(int MSI, double& IMYA_PEREM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(MSI);
	tmp_list << QVariant(IMYA_PEREM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_IZOLYACII_BKUPI");
	dynamic_call("KONTROL_IZOLYACII_BKUPI(int, double&)", tmp_list);
	IMYA_PEREM = tmp_list.at(1).toDouble();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_IZOLYACII_BKUPI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_ZAMYKANIYA_BS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_ZAMYKANIYA_BS");
	dynamic_call("KONTROL_ZAMYKANIYA_BS()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_ZAMYKANIYA_BS");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList& IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call CHTENIE_SOSTOYANIYA_PITANIYA");
	dynamic_call("CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList&)", tmp_list);
	IMYA = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished CHTENIE_SOSTOYANIYA_PITANIYA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VKL_OPROS_KP100()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VKL_OPROS_KP100");
	dynamic_call("VKL_OPROS_KP100()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VKL_OPROS_KP100");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VYKL_OPROS_KP100()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VYKL_OPROS_KP100");
	dynamic_call("VYKL_OPROS_KP100()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VYKL_OPROS_KP100");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PODKLYUCHIT_NAGRUZKI_KU(QString TIP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(TIP);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PODKLYUCHIT_NAGRUZKI_KU");
	dynamic_call("PODKLYUCHIT_NAGRUZKI_KU(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PODKLYUCHIT_NAGRUZKI_KU");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OTKLYUCHIT_NAG_KU()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OTKLYUCHIT_NAG_KU");
	dynamic_call("OTKLYUCHIT_NAG_KU()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OTKLYUCHIT_NAG_KU");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::USTANOVIT_POROG_AI(double L0P, double L1P, double L0M, double L1M)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(L0P);
	tmp_list << QVariant(L1P);
	tmp_list << QVariant(L0M);
	tmp_list << QVariant(L1M);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call USTANOVIT_POROG_AI");
	dynamic_call("USTANOVIT_POROG_AI(double, double, double, double)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished USTANOVIT_POROG_AI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PODAT_BS_UKP_LKA05(int KOD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KOD);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PODAT_BS_UKP_LKA05");
	dynamic_call("PODAT_BS_UKP_LKA05(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PODAT_BS_UKP_LKA05");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SNYAT_BS_UKP_LKA05()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SNYAT_BS_UKP_LKA05");
	dynamic_call("SNYAT_BS_UKP_LKA05()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SNYAT_BS_UKP_LKA05");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::IZMERIT_SOPR_UT_KSOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call IZMERIT_SOPR_UT_KSOI");
	dynamic_call("IZMERIT_SOPR_UT_KSOI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished IZMERIT_SOPR_UT_KSOI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VYDAT_KU_S_MCA_SH(int PSHM, int MSHM, QString VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(PSHM);
	tmp_list << QVariant(MSHM);
	tmp_list << QVariant(VYX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VYDAT_KU_S_MCA_SH");
	dynamic_call("VYDAT_KU_S_MCA_SH(int, int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VYDAT_KU_S_MCA_SH");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VYDAT_RKU_S_MCA_SH(int RSH, QString VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(RSH);
	tmp_list << QVariant(VYX);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VYDAT_RKU_S_MCA_SH");
	dynamic_call("VYDAT_RKU_S_MCA_SH(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VYDAT_RKU_S_MCA_SH");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_SBROS_NASTROEK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_SBROS_NASTROEK");
	dynamic_call("N9010A_SBROS_NASTROEK()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_SBROS_NASTROEK");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_UST_DIAPAZON_CHASTOT(double NACH_CHASTOTA, QString ED_IZM1, double KONECH_CHASTOTA, QString ED_IZM2)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NACH_CHASTOTA);
	tmp_list << QVariant(ED_IZM1);
	tmp_list << QVariant(KONECH_CHASTOTA);
	tmp_list << QVariant(ED_IZM2);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_UST_DIAPAZON_CHASTOT");
	dynamic_call("N9010A_UST_DIAPAZON_CHASTOT(double, QString, double, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_UST_DIAPAZON_CHASTOT");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_UST_POLOSY_CHASTOT(double ZNACHENIE, QString ED_IZM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ZNACHENIE);
	tmp_list << QVariant(ED_IZM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_UST_POLOSY_CHASTOT");
	dynamic_call("N9010A_UST_POLOSY_CHASTOT(double, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_UST_POLOSY_CHASTOT");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA");
	dynamic_call("N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_SNIMOK_EKRANA(QString IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_SNIMOK_EKRANA");
	dynamic_call("N9010A_SNIMOK_EKRANA(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_SNIMOK_EKRANA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_UST_ED_IZMER_VERT_SHKALY(QString ED_IZM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ED_IZM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_UST_ED_IZMER_VERT_SHKALY");
	dynamic_call("N9010A_UST_ED_IZMER_VERT_SHKALY(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_UST_ED_IZMER_VERT_SHKALY");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::N9010A_IZMERIT_UROVEN_SIGNALA(double& UR_SIG)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(UR_SIG);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call N9010A_IZMERIT_UROVEN_SIGNALA");
	dynamic_call("N9010A_IZMERIT_UROVEN_SIGNALA(double&)", tmp_list);
	UR_SIG = tmp_list.at(0).toDouble();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished N9010A_IZMERIT_UROVEN_SIGNALA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VKL_KONTROL_SOPR_UTECHKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VKL_KONTROL_SOPR_UTECHKI");
	dynamic_call("VKL_KONTROL_SOPR_UTECHKI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VKL_KONTROL_SOPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OTKL_KONTROL_SOPR_UTECHKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OTKL_KONTROL_SOPR_UTECHKI");
	dynamic_call("OTKL_KONTROL_SOPR_UTECHKI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OTKL_KONTROL_SOPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::RAZRESH_KONTROL_SOPR_UTECHKI(bool RAZRESH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(RAZRESH);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call RAZRESH_KONTROL_SOPR_UTECHKI");
	dynamic_call("RAZRESH_KONTROL_SOPR_UTECHKI(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished RAZRESH_KONTROL_SOPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VKL_KONTROL_NAPR_UTECHKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VKL_KONTROL_NAPR_UTECHKI");
	dynamic_call("VKL_KONTROL_NAPR_UTECHKI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VKL_KONTROL_NAPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OTKL_KONTROL_NAPR_UTECHKI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OTKL_KONTROL_NAPR_UTECHKI");
	dynamic_call("OTKL_KONTROL_NAPR_UTECHKI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OTKL_KONTROL_NAPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::RAZRESH_KONTROL_NAPR_UTECHKI(bool RAZRESH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(RAZRESH);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call RAZRESH_KONTROL_NAPR_UTECHKI");
	dynamic_call("RAZRESH_KONTROL_NAPR_UTECHKI(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished RAZRESH_KONTROL_NAPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SOXR_SOPR_UTECHKI_PUOP(int SOPR_MINUS, int SOPR_PLYUS)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SOPR_MINUS);
	tmp_list << QVariant(SOPR_PLYUS);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SOXR_SOPR_UTECHKI_PUOP");
	dynamic_call("SOXR_SOPR_UTECHKI_PUOP(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SOXR_SOPR_UTECHKI_PUOP");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PARAMETRY_SOPR_UTECHKI(int ETALON, int VREMYA, double SOPR_IZM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ETALON);
	tmp_list << QVariant(VREMYA);
	tmp_list << QVariant(SOPR_IZM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PARAMETRY_SOPR_UTECHKI");
	dynamic_call("PARAMETRY_SOPR_UTECHKI(int, int, double)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PARAMETRY_SOPR_UTECHKI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_AVTOUSTANOVKA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_AVTOUSTANOVKA");
	dynamic_call("OSCIL_AVTOUSTANOVKA()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_AVTOUSTANOVKA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_MASHTAB_GORIZONTALNO(int ZNACHENIE, QString ED_IZM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ZNACHENIE);
	tmp_list << QVariant(ED_IZM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_MASHTAB_GORIZONTALNO");
	dynamic_call("OSCIL_MASHTAB_GORIZONTALNO(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_MASHTAB_GORIZONTALNO");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_MASHTAB_VERTIKALNO(int KANAL, int ZNACHENIE, QString ED_IZM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KANAL);
	tmp_list << QVariant(ZNACHENIE);
	tmp_list << QVariant(ED_IZM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_MASHTAB_VERTIKALNO");
	dynamic_call("OSCIL_MASHTAB_VERTIKALNO(int, int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_MASHTAB_VERTIKALNO");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_UROVEN(int KANAL, int ZNACHENIE, QString ED_IZM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KANAL);
	tmp_list << QVariant(ZNACHENIE);
	tmp_list << QVariant(ED_IZM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_UROVEN");
	dynamic_call("OSCIL_UROVEN(int, int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_UROVEN");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_ODINOCHNYJ_ZAPUSK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_ODINOCHNYJ_ZAPUSK");
	dynamic_call("OSCIL_ODINOCHNYJ_ZAPUSK()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_ODINOCHNYJ_ZAPUSK");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_SOXRANIT_SIGNAL(QString IMYA, int ISTOCHNIK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(ISTOCHNIK);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_SOXRANIT_SIGNAL");
	dynamic_call("OSCIL_SOXRANIT_SIGNAL(QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_SOXRANIT_SIGNAL");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_ZAXVAT_SXS(int TRIGER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(TRIGER);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_ZAXVAT_SXS");
	dynamic_call("OSCIL_ZAXVAT_SXS(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_ZAXVAT_SXS");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_SNIMOK_EKRANA(QString IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_SNIMOK_EKRANA");
	dynamic_call("OSCIL_SNIMOK_EKRANA(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_SNIMOK_EKRANA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_VYBOR_KANALA(QString SOSTOYANIE, int KANAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SOSTOYANIE);
	tmp_list << QVariant(KANAL);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_VYBOR_KANALA");
	dynamic_call("OSCIL_VYBOR_KANALA(QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_VYBOR_KANALA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_STOP_PUSK(QString SOSTOYANIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SOSTOYANIE);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_STOP_PUSK");
	dynamic_call("OSCIL_STOP_PUSK(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_STOP_PUSK");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_NASTR_PO_UMOLCH()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_NASTR_PO_UMOLCH");
	dynamic_call("OSCIL_NASTR_PO_UMOLCH()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_NASTR_PO_UMOLCH");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(int ZNACHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ZNACHENIE);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA");
	dynamic_call("OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VKLYUCHIT_STANDART()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VKLYUCHIT_STANDART");
	dynamic_call("VKLYUCHIT_STANDART()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VKLYUCHIT_STANDART");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VYKLYUCHIT_STANDART()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VYKLYUCHIT_STANDART");
	dynamic_call("VYKLYUCHIT_STANDART()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VYKLYUCHIT_STANDART");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_Rvx_RM_MBK07(double& IMYA_PEREM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_PEREM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_Rvx_RM_MBK07");
	dynamic_call("KONTROL_Rvx_RM_MBK07(double&)", tmp_list);
	IMYA_PEREM = tmp_list.at(0).toDouble();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_Rvx_RM_MBK07");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::KONTROL_Rvyx_KPRD(double& IMYA_PEREM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_PEREM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call KONTROL_Rvyx_KPRD");
	dynamic_call("KONTROL_Rvyx_KPRD(double&)", tmp_list);
	IMYA_PEREM = tmp_list.at(0).toDouble();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished KONTROL_Rvyx_KPRD");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZADAT_IMIT_SP(QVariantList ETALON1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(ETALON1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZADAT_IMIT_SP");
	dynamic_call("ZADAT_IMIT_SP(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZADAT_IMIT_SP");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZADAT_IMIT_SCHBK(int SCHBK)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SCHBK);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZADAT_IMIT_SCHBK");
	dynamic_call("ZADAT_IMIT_SCHBK(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZADAT_IMIT_SCHBK");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZADAT_IMIT_SCHBI(QVariantList SCHBI1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SCHBI1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZADAT_IMIT_SCHBI");
	dynamic_call("ZADAT_IMIT_SCHBI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZADAT_IMIT_SCHBI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZADAT_IMIT_KVIT(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZADAT_IMIT_KVIT");
	dynamic_call("ZADAT_IMIT_KVIT(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZADAT_IMIT_KVIT");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZADAT_IMIT_INF_CBK(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZADAT_IMIT_INF_CBK");
	dynamic_call("ZADAT_IMIT_INF_CBK(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZADAT_IMIT_INF_CBK");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::VKLYUCHIT_IMIT_KADR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call VKLYUCHIT_IMIT_KADR");
	dynamic_call("VKLYUCHIT_IMIT_KADR()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished VKLYUCHIT_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SOSTOYANIE_IMIT_KADR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SOSTOYANIE_IMIT_KADR");
	dynamic_call("SOSTOYANIE_IMIT_KADR()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SOSTOYANIE_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OTKLYUCHIT_IMIT_KADR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OTKLYUCHIT_IMIT_KADR");
	dynamic_call("OTKLYUCHIT_IMIT_KADR()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OTKLYUCHIT_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OCHISTIT_IMIT_KADR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OCHISTIT_IMIT_KADR");
	dynamic_call("OCHISTIT_IMIT_KADR()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OCHISTIT_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::REZHIM_IMIT_KADR(QString REZH)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(REZH);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call REZHIM_IMIT_KADR");
	dynamic_call("REZHIM_IMIT_KADR(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished REZHIM_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::PSP_IMIT_KADR(int PSP)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(PSP);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call PSP_IMIT_KADR");
	dynamic_call("PSP_IMIT_KADR(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished PSP_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::FAJL_IMIT_KADR(QString IMYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call FAJL_IMIT_KADR");
	dynamic_call("FAJL_IMIT_KADR(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished FAJL_IMIT_KADR");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZAGRUZKA_IMIT_BKOI(QString IMYA, QString REZHIM)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(REZHIM);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZAGRUZKA_IMIT_BKOI");
	dynamic_call("ZAGRUZKA_IMIT_BKOI(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZAGRUZKA_IMIT_BKOI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::ZAPUSK_IMIT_BKOI(double VYX_NAPR, int CIKL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(VYX_NAPR);
	tmp_list << QVariant(CIKL);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call ZAPUSK_IMIT_BKOI");
	dynamic_call("ZAPUSK_IMIT_BKOI(double, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished ZAPUSK_IMIT_BKOI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::SBROS_IMIT_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call SBROS_IMIT_BKOI");
	dynamic_call("SBROS_IMIT_BKOI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished SBROS_IMIT_BKOI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::OPROS_IMIT_BKOI(int& SOST)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(SOST);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call OPROS_IMIT_BKOI");
	dynamic_call("OPROS_IMIT_BKOI(int&)", tmp_list);
	SOST = tmp_list.at(0).toInt();
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished OPROS_IMIT_BKOI");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::STOP_IMIT_BKOI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call STOP_IMIT_BKOI");
	dynamic_call("STOP_IMIT_BKOI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished STOP_IMIT_BKOI");
	return res.toInt();
}
void RPC_comapp2_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call getStatus");
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished getStatus");
}
bool RPC_comapp2_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call connect_to_monitor");
	dynamic_call("connect_to_monitor()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished connect_to_monitor");
	return res.toBool();
}
bool RPC_comapp2_SLOT_Object::connect_kpa_mch()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call connect_kpa_mch");
	dynamic_call("connect_kpa_mch()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished connect_kpa_mch");
	return res.toBool();
}
void RPC_comapp2_SLOT_Object::newPI8datas(QVariant new_data)
{
	QVariantList tmp_list;
	tmp_list << QVariant(new_data);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call newPI8datas");
	dynamic_call("newPI8datas(QVariant)", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished newPI8datas");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_comapp2_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished Modules");
	return res.toList();
}
double RPC_comapp2_SLOT_Object::AI_U_MINUS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call AI_U_MINUS");
	dynamic_call("AI_U_MINUS()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished AI_U_MINUS");
	return res.toDouble();
}
double RPC_comapp2_SLOT_Object::AI_U_PLUS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call AI_U_PLUS");
	dynamic_call("AI_U_PLUS()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished AI_U_PLUS");
	return res.toDouble();
}
double RPC_comapp2_SLOT_Object::AI_t()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call AI_t");
	dynamic_call("AI_t()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished AI_t");
	return res.toDouble();
}
int RPC_comapp2_SLOT_Object::NORMA_NPK_MOSCH()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call NORMA_NPK_MOSCH");
	dynamic_call("NORMA_NPK_MOSCH()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished NORMA_NPK_MOSCH");
	return res.toInt();
}
int RPC_comapp2_SLOT_Object::NORMA_NPK_AI()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call NORMA_NPK_AI");
	dynamic_call("NORMA_NPK_AI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished NORMA_NPK_AI");
	return res.toInt();
}
QVariantList RPC_comapp2_SLOT_Object::TOKI()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call TOKI");
	dynamic_call("TOKI()", tmp_list);
	SRPCSignalClass::Instance().toLog("comapp2 dynamic_call finished TOKI");
	return res.toList();
}
