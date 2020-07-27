#include "pk_sep_rpc.h"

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

void RPC_pk_sep_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::timeStamp)) {
		connect_signal("timeStamp(QString&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::QueryOption)) {
		connect_signal("QueryOption(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogs)) {
		connect_signal("toLogs(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogsList)) {
		connect_signal("toLogsList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeStatus)) {
		connect_signal("changeStatus(QString, QString, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitAskReconnect)) {
		connect_signal("emitAskReconnect(QString, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitRemoteCall)) {
		connect_signal("emitRemoteCall(QString, QVariantList, int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::keepAlive)) {
		connect_signal("keepAlive()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeSPStatus)) {
		connect_signal("changeSPStatus(QString)", true);
	}
}

void RPC_pk_sep_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::timeStamp)) {
		connect_signal("timeStamp(QString&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::QueryOption)) {
		connect_signal("QueryOption(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogs)) {
		connect_signal("toLogs(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::toLogsList)) {
		connect_signal("toLogsList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeStatus)) {
		connect_signal("changeStatus(QString, QString, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitAskReconnect)) {
		connect_signal("emitAskReconnect(QString, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::emitRemoteCall)) {
		connect_signal("emitRemoteCall(QString, QVariantList, int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::keepAlive)) {
		connect_signal("keepAlive()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_pk_sep_SIGNAL_Object::changeSPStatus)) {
		connect_signal("changeSPStatus(QString)", false);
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
			int call_number;
			tmp_stream >> call_number;

			SRPCSignalClass::Instance().toLog("pk_sep new signal " + op_name);

			if (op_name == "timeStamp(QString&)")
			{
				QString tim_str;
				tmp_stream >> tim_str;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " tim_str = "+RPCSignalClass::QVariantToString(tim_str));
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "QueryOption(QString, int&)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int accepted;
				tmp_stream >> accepted;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " accepted = "+RPCSignalClass::QVariantToString(accepted));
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogs(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int msgType;
				tmp_stream >> msgType;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " msgType = "+RPCSignalClass::QVariantToString(msgType));
				emit toLogs(message, msgType);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLogsList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " message_list = "+RPCSignalClass::QVariantToString(message_list));
				emit toLogsList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeStatus(QString, QString, QString)")
			{
				QString key;
				tmp_stream >> key;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " key = "+RPCSignalClass::QVariantToString(key));
				QString status;
				tmp_stream >> status;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " status = "+RPCSignalClass::QVariantToString(status));
				QString time;
				tmp_stream >> time;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " time = "+RPCSignalClass::QVariantToString(time));
				emit changeStatus(key, status, time);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitAskReconnect(QString, int&)")
			{
				QString service_name;
				tmp_stream >> service_name;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " service_name = "+RPCSignalClass::QVariantToString(service_name));
				int return_code;
				tmp_stream >> return_code;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " return_code = "+RPCSignalClass::QVariantToString(return_code));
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "emitRemoteCall(QString, QVariantList, int&)")
			{
				QString name;
				tmp_stream >> name;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " name = "+RPCSignalClass::QVariantToString(name));
				QVariantList args;
				tmp_stream >> args;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " args = "+RPCSignalClass::QVariantToString(args));
				int res;
				tmp_stream >> res;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " res = "+RPCSignalClass::QVariantToString(res));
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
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
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "changeSPStatus(QString)")
			{
				QString state;
				tmp_stream >> state;
				SRPCSignalClass::Instance().toLog("pk_sep " + op_name +" call_number "+ QString::number(call_number) + " state = "+RPCSignalClass::QVariantToString(state));
				emit changeSPStatus(state);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("pk_sep signal finished " + op_name +" call_number "+ QString::number(call_number));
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
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call stopWorking %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished stopWorking");
}
bool RPC_pk_sep_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call is_alive %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("is_alive()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished is_alive %1").arg(tmp_ret_params));
	return res.toBool();
}
QString RPC_pk_sep_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call time_stamp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("time_stamp()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished time_stamp %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_pk_sep_SLOT_Object::toProtocol(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call toProtocol %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toProtocol(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished toProtocol");
}
void RPC_pk_sep_SLOT_Object::toLog(QString message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call toLog %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("toLog(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished toLog");
}
void RPC_pk_sep_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call changeStatusFunc %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("pk_sep dynamic_call finished changeStatusFunc");
}
bool RPC_pk_sep_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call connect_to_monitor %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_to_monitor()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished connect_to_monitor %1").arg(tmp_ret_params));
	return res.toBool();
}
int RPC_pk_sep_SLOT_Object::PODKLYUCHIT_PK_SEP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call PODKLYUCHIT_PK_SEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODKLYUCHIT_PK_SEP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished PODKLYUCHIT_PK_SEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::OTKLYUCHIT_PK_SEP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call OTKLYUCHIT_PK_SEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OTKLYUCHIT_PK_SEP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished OTKLYUCHIT_PK_SEP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::PODAT_PIT_SHA1140()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call PODAT_PIT_SHA1140 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PODAT_PIT_SHA1140()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished PODAT_PIT_SHA1140 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::SNYAT_PIT_SHA1140()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call SNYAT_PIT_SHA1140 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SNYAT_PIT_SHA1140()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished SNYAT_PIT_SHA1140 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NAPRYAZHENIE);
	tmp_list << QVariant(TOK);
	tmp_list << QVariant(ZASHHITA_PO_TOKU);
	tmp_list << QVariant(PERENAPRYAZHENIE);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call IZMENIT_PARAMETRY_IP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IZMENIT_PARAMETRY_IP(double, int, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished IZMENIT_PARAMETRY_IP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_pk_sep_SLOT_Object::CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IMYA_MASSIVA);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call CHTENIE_PARAMETROV_PK_SEP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("CHTENIE_PARAMETROV_PK_SEP(QVariantList&)", tmp_list);
	IMYA_MASSIVA = tmp_list.at(0).toList();
	tmp_ret_params += " IMYA_MASSIVA="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call finished CHTENIE_PARAMETROV_PK_SEP %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_pk_sep_SLOT_Object::newSEPdata(QString sep_string)
{
	QVariantList tmp_list;
	tmp_list << QVariant(sep_string);
	SRPCSignalClass::Instance().toLog(QString("pk_sep dynamic_call newSEPdata %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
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
