#include "kpa_mch2_rpc.h"

void RPC_kpa_mch2_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("kpa_mch2 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("kpa_mch2 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_kpa_mch2_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("kpa_mch2 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("kpa_mch2 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_kpa_mch2_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_kpa_mch2_SLOT_Object>(new RPC_kpa_mch2_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_kpa_mch2_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_kpa_mch2_SIGNAL_Object>(new RPC_kpa_mch2_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_kpa_mch2_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_kpa_mch2_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::newPI8datas)) {
		SRPCSignalClass::Instance().toLog("newPI8datas connected");
		emit connect_signal("newPI8datas(QVariant)", true);
	}
}

void RPC_kpa_mch2_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList&, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch2_SIGNAL_Object::newPI8datas)) {
		SRPCSignalClass::Instance().toLog("newPI8datas disconnected");
		//emit connect_signal("newPI8datas(QVariant)", false);
	}
}

void RPC_kpa_mch2_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("kpa_mch2 new signal " + op_name);

			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toLogs(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList&, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "newPI8datas(QVariant)")
			{
				QVariant new_data;
				tmp_stream >> new_data;
				SRPCSignalClass::Instance().toLog("kpa_mch2 " + op_name +" call_number "+ QString::number(call_number) + " new_data = "+RPCSignalClass::QVariantToString(new_data));
				emit newPI8datas(new_data);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch2 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_kpa_mch2_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch2 dynamic_call finished stopWorking");
}
bool RPC_kpa_mch2_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
QString RPC_kpa_mch2_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_kpa_mch2_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch2 dynamic_call finished toProtocol");
}
void RPC_kpa_mch2_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch2 dynamic_call finished toLog");
}
void RPC_kpa_mch2_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch2 dynamic_call finished changeStatusFunc");
}
bool RPC_kpa_mch2_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call connect_to_monitor %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_to_monitor()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished connect_to_monitor %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_kpa_mch2_SLOT_Object::proceedPI8data(QByteArray data)
{
	QVariantList tmp_list;
	tmp_list << QVariant(data);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call proceedPI8data %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("proceedPI8data(QByteArray)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch2 dynamic_call finished proceedPI8data");
}
int RPC_kpa_mch2_SLOT_Object::PODKLYUCHIT_PK_MT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PODKLYUCHIT_PK_MT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_PK_MT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PODKLYUCHIT_PK_MT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OTKLYUCHIT_PK_MT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OTKLYUCHIT_PK_MT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_PK_MT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OTKLYUCHIT_PK_MT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_REZHIMY_IMSS_PR(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_REZHIMY_IMSS_PR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_REZHIMY_IMSS_PR(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_REZHIMY_IMSS_PR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_REZHIMY_IMSS_OSB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_REZHIMY_IMSS_OSB(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_REZHIMY_IMSS_OSB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList NOMER_IMSS1_NOMER_LIN1_KLYUCH1_POLOSA_PPRCH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_NOMER_LIN1_KLYUCH1_POLOSA_PPRCH1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_REZHIMY_IMSS_SIMPLEKS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_REZHIMY_IMSS_SIMPLEKS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OTKLYUCHIT_IMSS(QVariantList NOMER_IMSS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OTKLYUCHIT_IMSS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IMSS(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OTKLYUCHIT_IMSS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OTKLYUCHIT_PEVM_PK_MT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OTKLYUCHIT_PEVM_PK_MT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_PEVM_PK_MT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OTKLYUCHIT_PEVM_PK_MT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList NOMER_IMSS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_REZHIM_KONTROLYA_IMSS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_REZHIM_KONTROLYA_IMSS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call ZAGRUZIT_DANNYE_KANALOV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAGRUZIT_DANNYE_KANALOV(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished ZAGRUZIT_DANNYE_KANALOV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call ZAPUSTIT_KOMPLEKSNUYU_PROVERKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished ZAPUSTIT_KOMPLEKSNUYU_PROVERKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OSTANOVIT_KOMPLEKSNUYU_PROVERKU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OSTANOVIT_KOMPLEKSNUYU_PROVERKU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::POLUCHIT_SOST_PK_MT(QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call POLUCHIT_SOST_PK_MT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_SOST_PK_MT(QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished POLUCHIT_SOST_PK_MT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_DLINU_TESTA(QVariantList NOMER_IMSS1_DLINA_TESTA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_DLINA_TESTA1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_DLINU_TESTA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_DLINU_TESTA(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_DLINU_TESTA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_TIP_IDCK(QVariantList NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_TIP_IDCK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_TIP_IDCK(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_TIP_IDCK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_ZATUXANIE_VYX_IMSS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_ZATUXANIE_VYX_IMSS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_ZATUXANIE_VYX_BPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_ZATUXANIE_VYX_BPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call VKLYUCHIT_OPORNYJ_SIGNAL_BPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished VKLYUCHIT_OPORNYJ_SIGNAL_BPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::POLUCHIT_DANNYE_PI8(QString IMYA_FAJLA, QString REZHIM_ZAPISI, int PERIODICHNOST_OPROSA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_FAJLA);
	tmp_list << QVariant(REZHIM_ZAPISI);
	tmp_list << QVariant(PERIODICHNOST_OPROSA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call POLUCHIT_DANNYE_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_DANNYE_PI8(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished POLUCHIT_DANNYE_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OSTANOVIT_PRIYOM_DANNYX_PI8()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OSTANOVIT_PRIYOM_DANNYX_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OSTANOVIT_PRIYOM_DANNYX_PI8()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OSTANOVIT_PRIYOM_DANNYX_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::SBROSIT_BUFER_DANNYX_PI8()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call SBROSIT_BUFER_DANNYX_PI8 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SBROSIT_BUFER_DANNYX_PI8()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished SBROSIT_BUFER_DANNYX_PI8 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_CHASTOTU_BPR(int CHASTOTA_BPR)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(CHASTOTA_BPR);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_CHASTOTU_BPR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_CHASTOTU_BPR(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_CHASTOTU_BPR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::PODKLYUCHIT_IKNS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PODKLYUCHIT_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_IKNS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PODKLYUCHIT_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OTKLYUCHIT_IKNS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OTKLYUCHIT_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_IKNS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OTKLYUCHIT_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::NACHAT_RABOTU_IKNS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call NACHAT_RABOTU_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NACHAT_RABOTU_IKNS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished NACHAT_RABOTU_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::ZAVERSHIT_RABOTU_IKNS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call ZAVERSHIT_RABOTU_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAVERSHIT_RABOTU_IKNS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished ZAVERSHIT_RABOTU_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::ZAGRUZIT_SCENARIJ_IKNS(int NOMER_SCENARIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_SCENARIYA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call ZAGRUZIT_SCENARIJ_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAGRUZIT_SCENARIJ_IKNS(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished ZAGRUZIT_SCENARIJ_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::NACHAT_SEANS_IKNS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call NACHAT_SEANS_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("NACHAT_SEANS_IKNS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished NACHAT_SEANS_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::ZAVERSHIT_SEANS_IKNS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call ZAVERSHIT_SEANS_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAVERSHIT_SEANS_IKNS()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished ZAVERSHIT_SEANS_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::KONTROL_VYP_SCENARIYA_IKNS(int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call KONTROL_VYP_SCENARIYA_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_VYP_SCENARIYA_IKNS(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished KONTROL_VYP_SCENARIYA_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::VYPOLNIT_SCENARIJ_IKNS(int NOMER_SCENARIYA, int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER_SCENARIYA);
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call VYPOLNIT_SCENARIJ_IKNS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYPOLNIT_SCENARIJ_IKNS(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished VYPOLNIT_SCENARIJ_IKNS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::PEREDAT_MASSIV_MDI(QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PEREDAT_MASSIV_MDI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_MASSIV_MDI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PEREDAT_MASSIV_MDI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::PEREDAT_MASSIV_MKI(QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PEREDAT_MASSIV_MKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_MASSIV_MKI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PEREDAT_MASSIV_MKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::PEREDAT_IOK_BALOI(QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PEREDAT_IOK_BALOI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_IOK_BALOI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PEREDAT_IOK_BALOI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::KONTROL_BALOI_ZAVERSHEN(QString REZULTAT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(REZULTAT);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call KONTROL_BALOI_ZAVERSHEN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTROL_BALOI_ZAVERSHEN(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished KONTROL_BALOI_ZAVERSHEN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::PEREDAT_MASSIV_KPI(QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PEREDAT_MASSIV_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PEREDAT_MASSIV_KPI(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PEREDAT_MASSIV_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::PODKLYUCHIT_PRIBOR(QString IMYA_PRIBORA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call PODKLYUCHIT_PRIBOR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_PRIBOR(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished PODKLYUCHIT_PRIBOR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::OTKLYUCHIT_PRIBOR(QString IMYA_PRIBORA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call OTKLYUCHIT_PRIBOR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_PRIBOR(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished OTKLYUCHIT_PRIBOR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::DOBAVIT_PRIBOR(QString IMYA_PRIBORA, QString SETEVOJ_ADRES, int PORT)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	tmp_list << QVariant(SETEVOJ_ADRES);
	tmp_list << QVariant(PORT);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call DOBAVIT_PRIBOR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("DOBAVIT_PRIBOR(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished DOBAVIT_PRIBOR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::UDALIT_PRIBOR(QString IMYA_PRIBORA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call UDALIT_PRIBOR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UDALIT_PRIBOR(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished UDALIT_PRIBOR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::ZAGRUZIT_KOMANDU(QString IMYA_PRIBORA, QString KOMANDA, int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	tmp_list << QVariant(KOMANDA);
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call ZAGRUZIT_KOMANDU %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZAGRUZIT_KOMANDU(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished ZAGRUZIT_KOMANDU %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::POLUCHIT_SOOBSHHENIE(QString IMYA_PRIBORA, QVariantList& IMYA_STROKI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	tmp_list << QVariant(IMYA_STROKI);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call POLUCHIT_SOOBSHHENIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("POLUCHIT_SOOBSHHENIE(QString, QVariantList&)", tmp_list);
	IMYA_STROKI = tmp_list.at(1).toList();
	tmp_ret_params += " IMYA_STROKI="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished POLUCHIT_SOOBSHHENIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kpa_mch2_SLOT_Object::USTANOVIT_MARKER(QString IMYA_PRIBORA, int NOMER_MARKERA, double SMESHHENIE_CHASTOTY, int CENTRALNAYA_CHASTOTA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_PRIBORA);
	tmp_list << QVariant(NOMER_MARKERA);
	tmp_list << QVariant(SMESHHENIE_CHASTOTY);
	tmp_list << QVariant(CENTRALNAYA_CHASTOTA);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call USTANOVIT_MARKER %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("USTANOVIT_MARKER(QString, int, double, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kpa_mch2 dynamic_call finished USTANOVIT_MARKER %1").arg(tmp_ret_params));
	return res.toInt();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

