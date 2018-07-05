#include "pk_sep_rpc.h"

void RPC_pk_sep_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("pk_sep slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("pk_sep slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("pk_sep slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_pk_sep_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("pk_sep signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("pk_sep signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("pk_sep signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_pk_sep_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_pk_sep_SLOT_Object>(new RPC_pk_sep_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_pk_sep_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_pk_sep_SIGNAL_Object>(new RPC_pk_sep_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_pk_sep_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_pk_sep_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp connected");
		emit connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption connected");
		emit connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols connected");
		emit connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs connected");
		emit connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList connected");
		emit connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus connected");
		emit connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect connected");
		emit connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall connected");
		emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive connected");
		emit connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeSPStatus)) {
		SRPCSignalClass::Instance().toLog("changeSPStatus connected");
		emit connect_signal("changeSPStatus(QString)", true);
	}
}

void RPC_pk_sep_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::timeStamp)) {
		SRPCSignalClass::Instance().toLog("timeStamp disconnected");
		//emit connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::QueryOption)) {
		SRPCSignalClass::Instance().toLog("QueryOption disconnected");
		//emit connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toProtocols)) {
		SRPCSignalClass::Instance().toLog("toProtocols disconnected");
		//emit connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogs)) {
		SRPCSignalClass::Instance().toLog("toLogs disconnected");
		//emit connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogsList)) {
		SRPCSignalClass::Instance().toLog("toLogsList disconnected");
		//emit connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeStatus)) {
		SRPCSignalClass::Instance().toLog("changeStatus disconnected");
		//emit connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitAskReconnect)) {
		SRPCSignalClass::Instance().toLog("emitAskReconnect disconnected");
		//emit connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitRemoteCall)) {
		SRPCSignalClass::Instance().toLog("emitRemoteCall disconnected");
		//emit connect_signal("emitRemoteCall(QString, QVariantList, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::keepAlive)) {
		SRPCSignalClass::Instance().toLog("keepAlive disconnected");
		//emit connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeSPStatus)) {
		SRPCSignalClass::Instance().toLog("changeSPStatus disconnected");
		//emit connect_signal("changeSPStatus(QString)", false);
	}
}

void RPC_pk_sep_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("pk_sep new signal " + op_name);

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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				int msgType;
				tmp_stream >> msgType;
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name);
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_pk_sep_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call stopWorking");
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished stopWorking");
}
bool RPC_pk_sep_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call is_alive");
	dynamic_call("is_alive()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished is_alive");
	return res.toBool();
}
QString RPC_pk_sep_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call time_stamp");
	dynamic_call("time_stamp()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished time_stamp");
	return res.toString();
}
void RPC_pk_sep_SLOT_Object::toProtocol(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call toProtocol");
	dynamic_call("toProtocol(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished toProtocol");
}
void RPC_pk_sep_SLOT_Object::toLog(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call toLog");
	dynamic_call("toLog(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished toLog");
}
void RPC_pk_sep_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call changeStatusFunc");
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished changeStatusFunc");
}
bool RPC_pk_sep_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call connect_to_monitor");
	dynamic_call("connect_to_monitor()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished connect_to_monitor");
	return res.toBool();
}
int RPC_pk_sep_SLOT_Object::PODKLYUCHIT_PK_SEP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call PODKLYUCHIT_PK_SEP");
	dynamic_call("PODKLYUCHIT_PK_SEP()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished PODKLYUCHIT_PK_SEP");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::OTKLYUCHIT_PK_SEP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call OTKLYUCHIT_PK_SEP");
	dynamic_call("OTKLYUCHIT_PK_SEP()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished OTKLYUCHIT_PK_SEP");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::PODAT_PIT_SHA1140()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call PODAT_PIT_SHA1140");
	dynamic_call("PODAT_PIT_SHA1140()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished PODAT_PIT_SHA1140");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::SNYAT_PIT_SHA1140()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call SNYAT_PIT_SHA1140");
	dynamic_call("SNYAT_PIT_SHA1140()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished SNYAT_PIT_SHA1140");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(NAPRYAZHENIE);
	tmp_list << QVariant(TOK);
	tmp_list << QVariant(ZASHHITA_PO_TOKU);
	tmp_list << QVariant(PERENAPRYAZHENIE);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call IZMENIT_PARAMETRY_IP");
	dynamic_call("IZMENIT_PARAMETRY_IP(double, int, QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished IZMENIT_PARAMETRY_IP");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call CHTENIE_PARAMETROV_PK_SEP");
	dynamic_call("CHTENIE_PARAMETROV_PK_SEP(QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished CHTENIE_PARAMETROV_PK_SEP");
	return res.toInt();
}
void RPC_pk_sep_SLOT_Object::newSEPdata(QString sep_string)
{
	QVariantList tmp_list;
	tmp_list << QVariant(sep_string);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call newSEPdata");
	dynamic_call("newSEPdata(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished newSEPdata");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

int RPC_pk_sep_SLOT_Object::SEP_P()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call SEP_P");
	dynamic_call("SEP_P()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished SEP_P");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::SEP_I()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call SEP_I");
	dynamic_call("SEP_I()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished SEP_I");
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::SEP_U()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call SEP_U");
	dynamic_call("SEP_U()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished SEP_U");
	return res.toInt();
}
