#include "kpa_mch1_rpc.h"

void RPC_kpa_mch1_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("kpa_mch1 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("kpa_mch1 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("kpa_mch1 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_kpa_mch1_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("kpa_mch1 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("kpa_mch1 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("kpa_mch1 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_kpa_mch1_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_kpa_mch1_SLOT_Object>(new RPC_kpa_mch1_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_kpa_mch1_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_kpa_mch1_SIGNAL_Object>(new RPC_kpa_mch1_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_kpa_mch1_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_kpa_mch1_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::changeSPStatus)) {
		SRPCSignalClass::Instance().toLog("changeSPStatus connected");
		emit connect_signal("changeSPStatus(QString)", true);
	}
}

void RPC_kpa_mch1_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kpa_mch1_SIGNAL_Object::changeSPStatus)) {
		SRPCSignalClass::Instance().toLog("changeSPStatus disconnected");
		//emit connect_signal("changeSPStatus(QString)", false);
	}
}

void RPC_kpa_mch1_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("kpa_mch1 new signal " + op_name);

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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
			}
			if (op_name == "toLogs(QString)")
			{
				QString message;
				tmp_stream >> message;
				emit toLogs(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
			}
			if (op_name == "emitRemoteCall(QString, QVariantList, int&)")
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
			}
			if (op_name == "changeSPStatus(QString)")
			{
				QString state;
				tmp_stream >> state;
				emit changeSPStatus(state);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kpa_mch1 signal finished " + op_name);
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_kpa_mch1_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call stopWorking");
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished stopWorking");
}
bool RPC_kpa_mch1_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call is_alive");
	dynamic_call("is_alive()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished is_alive");
	return res.toBool();
}
QString RPC_kpa_mch1_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call time_stamp");
	dynamic_call("time_stamp()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished time_stamp");
	return res.toString();
}
void RPC_kpa_mch1_SLOT_Object::toProtocol(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call toProtocol");
	dynamic_call("toProtocol(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished toProtocol");
}
void RPC_kpa_mch1_SLOT_Object::toLog(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call toLog");
	dynamic_call("toLog(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished toLog");
}
void RPC_kpa_mch1_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call changeStatusFunc");
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished changeStatusFunc");
}
bool RPC_kpa_mch1_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call connect_to_monitor");
	dynamic_call("connect_to_monitor()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished connect_to_monitor");
	return res.toBool();
}
int RPC_kpa_mch1_SLOT_Object::PODKLYUCHIT_PK_SEP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PODKLYUCHIT_PK_SEP");
	dynamic_call("PODKLYUCHIT_PK_SEP()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PODKLYUCHIT_PK_SEP");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OTKLYUCHIT_PK_SEP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OTKLYUCHIT_PK_SEP");
	dynamic_call("OTKLYUCHIT_PK_SEP()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OTKLYUCHIT_PK_SEP");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PODAT_PIT_SHA1140()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PODAT_PIT_SHA1140");
	dynamic_call("PODAT_PIT_SHA1140()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PODAT_PIT_SHA1140");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::SNYAT_PIT_SHA1140()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call SNYAT_PIT_SHA1140");
	dynamic_call("SNYAT_PIT_SHA1140()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished SNYAT_PIT_SHA1140");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAPRYAZHENIE);
	tmp_list << QVariant(TOK);
	tmp_list << QVariant(ZASHHITA_PO_TOKU);
	tmp_list << QVariant(PERENAPRYAZHENIE);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call IZMENIT_PARAMETRY_IP");
	dynamic_call("IZMENIT_PARAMETRY_IP(double, int, QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished IZMENIT_PARAMETRY_IP");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call CHTENIE_PARAMETROV_PK_SEP");
	dynamic_call("CHTENIE_PARAMETROV_PK_SEP(QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished CHTENIE_PARAMETROV_PK_SEP");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PODKLYUCHIT_IBKUPI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PODKLYUCHIT_IBKUPI");
	dynamic_call("PODKLYUCHIT_IBKUPI()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PODKLYUCHIT_IBKUPI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OTKLYUCHIT_IBKUPI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OTKLYUCHIT_IBKUPI");
	dynamic_call("OTKLYUCHIT_IBKUPI()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OTKLYUCHIT_IBKUPI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PRIVESTI_IBKUPI_V_ISX()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PRIVESTI_IBKUPI_V_ISX");
	dynamic_call("PRIVESTI_IBKUPI_V_ISX()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PRIVESTI_IBKUPI_V_ISX");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PODKLYUCHIT_MKO_IBKUPI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PODKLYUCHIT_MKO_IBKUPI");
	dynamic_call("PODKLYUCHIT_MKO_IBKUPI()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PODKLYUCHIT_MKO_IBKUPI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OTKLYUCHIT_MKO_IBKUPI()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OTKLYUCHIT_MKO_IBKUPI");
	dynamic_call("OTKLYUCHIT_MKO_IBKUPI()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OTKLYUCHIT_MKO_IBKUPI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(LINIYA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call USTANOVIT_LINIYA_MKO");
	dynamic_call("USTANOVIT_LINIYA_MKO(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished USTANOVIT_LINIYA_MKO");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call ZAPIS_AB_TPO");
	dynamic_call("ZAPIS_AB_TPO(int, int, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished ZAPIS_AB_TPO");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::CHTENIE_AB_TPO(int A, int P_A, int CHSD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(CHSD);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call CHTENIE_AB_TPO");
	dynamic_call("CHTENIE_AB_TPO(int, int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished CHTENIE_AB_TPO");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::VYDAT_OU_TPO(QString IMYA, int A)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(A);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call VYDAT_OU_TPO");
	dynamic_call("VYDAT_OU_TPO(QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished VYDAT_OU_TPO");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::VYDAT_KU_S(QString IMYA, QString VYX)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(VYX);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call VYDAT_KU_S");
	dynamic_call("VYDAT_KU_S(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished VYDAT_KU_S");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::NACHAT_VYDACHU_SEK_METOK(QString KANAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KANAL);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call NACHAT_VYDACHU_SEK_METOK");
	dynamic_call("NACHAT_VYDACHU_SEK_METOK(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished NACHAT_VYDACHU_SEK_METOK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OSTANOVIT_VYDACHU_SEK_METOK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OSTANOVIT_VYDACHU_SEK_METOK");
	dynamic_call("OSTANOVIT_VYDACHU_SEK_METOK()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OSTANOVIT_VYDACHU_SEK_METOK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::NACHAT_PRIEM_ZAPROS_13(QString KANAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KANAL);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call NACHAT_PRIEM_ZAPROS_13");
	dynamic_call("NACHAT_PRIEM_ZAPROS_13(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished NACHAT_PRIEM_ZAPROS_13");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OSTANOVIT_PRIEM_ZAPROS_13()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OSTANOVIT_PRIEM_ZAPROS_13");
	dynamic_call("OSTANOVIT_PRIEM_ZAPROS_13()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OSTANOVIT_PRIEM_ZAPROS_13");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PEREDAT_SOOBSHH_BALOI(int KOD_SOOBSHHENIYA, QVariantList SD1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KOD_SOOBSHHENIYA);
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PEREDAT_SOOBSHH_BALOI");
	dynamic_call("PEREDAT_SOOBSHH_BALOI(int, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PEREDAT_SOOBSHH_BALOI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PRINYAT_SOOBSHH_BALOI(int KOD_SOOBSHHENIYA, int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KOD_SOOBSHHENIYA);
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PRINYAT_SOOBSHH_BALOI");
	dynamic_call("PRINYAT_SOOBSHH_BALOI(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PRINYAT_SOOBSHH_BALOI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::VKLYUCHIT_CIKL_OPROS()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call VKLYUCHIT_CIKL_OPROS");
	dynamic_call("VKLYUCHIT_CIKL_OPROS()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished VKLYUCHIT_CIKL_OPROS");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::VYDAT_DIR(QVariantList KS1, QVariantList SD1, int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KS1);
	tmp_list << QVariant(SD1);
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call VYDAT_DIR");
	dynamic_call("VYDAT_DIR(QVariantList, QVariantList, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished VYDAT_DIR");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::ZHDAT_SOOBSHH_CBK(int KOD_SOOBSHHENIYA, QString INFO, int PODADRES, int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(KOD_SOOBSHHENIYA);
	tmp_list << QVariant(INFO);
	tmp_list << QVariant(PODADRES);
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call ZHDAT_SOOBSHH_CBK");
	dynamic_call("ZHDAT_SOOBSHH_CBK(int, QString, int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished ZHDAT_SOOBSHH_CBK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::ZAGRUZIT_DANNYE_PI8(QString NAZVANIE_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAZVANIE_FAJLA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call ZAGRUZIT_DANNYE_PI8");
	dynamic_call("ZAGRUZIT_DANNYE_PI8(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished ZAGRUZIT_DANNYE_PI8");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::NACHAT_PEREDACHU_PI8(QString REZHIM_VYDACHI, QVariantList NOMER_KANALA1_KODY_UPRAVLENIYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(REZHIM_VYDACHI);
	tmp_list << QVariant(NOMER_KANALA1_KODY_UPRAVLENIYA1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call NACHAT_PEREDACHU_PI8");
	dynamic_call("NACHAT_PEREDACHU_PI8(QString, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished NACHAT_PEREDACHU_PI8");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OSTANOVIT_PEREDACHU_PI8()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OSTANOVIT_PEREDACHU_PI8");
	dynamic_call("OSTANOVIT_PEREDACHU_PI8()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OSTANOVIT_PEREDACHU_PI8");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OZHIDANIE_OKONCHANIYA_PI8(int VREMYA_OZHIDANIYA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(VREMYA_OZHIDANIYA);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OZHIDANIE_OKONCHANIYA_PI8");
	dynamic_call("OZHIDANIE_OKONCHANIYA_PI8(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OZHIDANIE_OKONCHANIYA_PI8");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::KONTROL_OK(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call KONTROL_OK");
	dynamic_call("KONTROL_OK(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished KONTROL_OK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::KONTROL_OKK(QVariantList NOM1_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NOM1_ZNACH1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call KONTROL_OKK");
	dynamic_call("KONTROL_OKK(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished KONTROL_OKK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::CHTENIE_OK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call CHTENIE_OK");
	dynamic_call("CHTENIE_OK(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished CHTENIE_OK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::CHTENIE_OKK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(NOMER1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call CHTENIE_OKK");
	dynamic_call("CHTENIE_OKK(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished CHTENIE_OKK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::KONTROL_TEMP(QVariantList DATCHIK1_MIN1_MAKS1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(DATCHIK1_MIN1_MAKS1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call KONTROL_TEMP");
	dynamic_call("KONTROL_TEMP(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished KONTROL_TEMP");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::CHTENIE_TEMP(QVariantList& IMYA_MASSIVA, QVariantList DATCHIK1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_MASSIVA);
	tmp_list << QVariant(DATCHIK1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call CHTENIE_TEMP");
	dynamic_call("CHTENIE_TEMP(QVariantList&, QVariantList)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished CHTENIE_TEMP");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PUSK_NARABOTKI(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PUSK_NARABOTKI");
	dynamic_call("PUSK_NARABOTKI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PUSK_NARABOTKI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PUSK(QString IMYA, QString EI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(EI);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PUSK");
	dynamic_call("PUSK(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PUSK");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::PUSK_TAJMER(QString IMYA, int T, QString EI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA);
	tmp_list << QVariant(T);
	tmp_list << QVariant(EI);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call PUSK_TAJMER");
	dynamic_call("PUSK_TAJMER(QString, int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished PUSK_TAJMER");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OSTANOV(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OSTANOV");
	dynamic_call("OSTANOV(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OSTANOV");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OSTANOV_NARABOTKI(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OSTANOV_NARABOTKI");
	dynamic_call("OSTANOV_NARABOTKI(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OSTANOV_NARABOTKI");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OZHIDANIE(double T, QString ED)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(T);
	tmp_list << QVariant(ED);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OZHIDANIE");
	dynamic_call("OZHIDANIE(double, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OZHIDANIE");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::OBNULENIE_SCHETCHIKA(QVariantList IMYA1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA1);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call OBNULENIE_SCHETCHIKA");
	dynamic_call("OBNULENIE_SCHETCHIKA(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished OBNULENIE_SCHETCHIKA");
	return res.toInt();
}
int RPC_kpa_mch1_SLOT_Object::CHTENIE_SCHETCHIKA(QString IMYA_SCH, int& IMYA_PER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_SCH);
	tmp_list << QVariant(IMYA_PER);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call CHTENIE_SCHETCHIKA");
	dynamic_call("CHTENIE_SCHETCHIKA(QString, int&)", tmp_list);
	IMYA_PER = tmp_list.at(1).toInt();
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished CHTENIE_SCHETCHIKA");
	return res.toInt();
}
void RPC_kpa_mch1_SLOT_Object::newSEPdata(QString sep_string)
{
	QVariantList tmp_list;
	tmp_list << QVariant(sep_string);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call newSEPdata");
	dynamic_call("newSEPdata(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished newSEPdata");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_kpa_mch1_SLOT_Object::MKO_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call MKO_buf");
	dynamic_call("MKO_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished MKO_buf");
	return res.toList();
}
int RPC_kpa_mch1_SLOT_Object::prop_OS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call prop_OS");
	dynamic_call("prop_OS()", tmp_list);
	SRPCSignalClass::Instance().toLog("kpa_mch1 dynamic_call finished prop_OS");
	return res.toInt();
}
