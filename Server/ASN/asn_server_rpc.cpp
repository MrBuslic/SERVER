#include "asn_server_rpc.h"

void RPC_asn_server_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_asn_server_SLOT_Object>(new RPC_asn_server_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_asn_server_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_asn_server_SIGNAL_Object>(new RPC_asn_server_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_asn_server_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::string_msg)) {
		connect_signal("string_msg(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::int_msg)) {
		connect_signal("int_msg(int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::int_return_signal)) {
		connect_signal("int_return_signal(int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::toLog)) {
		connect_signal("toLog(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::toProtocol)) {
		connect_signal("toProtocol(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::clientconnect)) {
		connect_signal("clientconnect()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::reinit_start)) {
		connect_signal("reinit_start()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::initfinish)) {
		connect_signal("initfinish()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::uk_ant_ust)) {
		connect_signal("uk_ant_ust(int, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::uk_init)) {
		connect_signal("uk_init()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::antfinish)) {
		connect_signal("antfinish()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::stop_bv)) {
		connect_signal("stop_bv()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::start_bv)) {
		connect_signal("start_bv()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::set_param_init)) {
		connect_signal("set_param_init()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::start_init)) {
		connect_signal("start_init()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::start_self)) {
		connect_signal("start_self()", true);
	}
}

void RPC_asn_server_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::string_msg)) {
		connect_signal("string_msg(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::int_msg)) {
		connect_signal("int_msg(int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::int_return_signal)) {
		connect_signal("int_return_signal(int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::toLog)) {
		connect_signal("toLog(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::toProtocol)) {
		connect_signal("toProtocol(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::clientconnect)) {
		connect_signal("clientconnect()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::reinit_start)) {
		connect_signal("reinit_start()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::initfinish)) {
		connect_signal("initfinish()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::uk_ant_ust)) {
		connect_signal("uk_ant_ust(int, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::uk_init)) {
		connect_signal("uk_init()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::antfinish)) {
		connect_signal("antfinish()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::stop_bv)) {
		connect_signal("stop_bv()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::start_bv)) {
		connect_signal("start_bv()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::set_param_init)) {
		connect_signal("set_param_init()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::start_init)) {
		connect_signal("start_init()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_asn_server_SIGNAL_Object::start_self)) {
		connect_signal("start_self()", false);
	}
}

void RPC_asn_server_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("asn_server new signal " + op_name);

			if (op_name == "string_msg(QString)")
			{
				QString _msg;
				tmp_stream >> _msg;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " _msg = "+RPCSignalClass::QVariantToString(_msg));
				emit string_msg(_msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "int_msg(int)")
			{
				int _msg;
				tmp_stream >> _msg;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " _msg = "+RPCSignalClass::QVariantToString(_msg));
				emit int_msg(_msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "int_return_signal(int&)")
			{
				int ret_int;
				tmp_stream >> ret_int;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " ret_int = "+RPCSignalClass::QVariantToString(ret_int));
				emit int_return_signal(ret_int);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(ret_int);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toLog(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toLog(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocol(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocol(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "clientconnect()")
			{
				emit clientconnect();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "reinit_start()")
			{
				emit reinit_start();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "initfinish()")
			{
				emit initfinish();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "uk_ant_ust(int, QString)")
			{
				int num_ant;
				tmp_stream >> num_ant;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " num_ant = "+RPCSignalClass::QVariantToString(num_ant));
				QString chan;
				tmp_stream >> chan;
				SRPCSignalClass::Instance().toLog("asn_server " + op_name +" call_number "+ QString::number(call_number) + " chan = "+RPCSignalClass::QVariantToString(chan));
				emit uk_ant_ust(num_ant, chan);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "uk_init()")
			{
				emit uk_init();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "antfinish()")
			{
				emit antfinish();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "stop_bv()")
			{
				emit stop_bv();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "start_bv()")
			{
				emit start_bv();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "set_param_init()")
			{
				emit set_param_init();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "start_init()")
			{
				emit start_init();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "start_self()")
			{
				emit start_self();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("asn_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_asn_server_SLOT_Object::int_no_return(int _a)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_a);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call int_no_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_no_return(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished int_no_return");
}
void RPC_asn_server_SLOT_Object::string_no_return(QString _str)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_str);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call string_no_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("string_no_return(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished string_no_return");
}
int RPC_asn_server_SLOT_Object::int_return()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call int_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_return()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished int_return %1").arg(tmp_ret_params));
	return res.toInt();
}
void RPC_asn_server_SLOT_Object::double_sum_return(double _a, double _b, double& _c)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_a);
	tmp_list << QVariant(_b);
	tmp_list << QVariant(_c);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call double_sum_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("double_sum_return(double, double, double&)", tmp_list);
	_c = tmp_list.at(2).toDouble();
	tmp_ret_params += " _c="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished double_sum_return %1").arg(tmp_ret_params));
}
QString RPC_asn_server_SLOT_Object::string_return()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call string_return %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("string_return()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished string_return %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_asn_server_SLOT_Object::int_return_reference(int& _a)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_a);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call int_return_reference %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_return_reference(int&)", tmp_list);
	_a = tmp_list.at(0).toInt();
	tmp_ret_params += " _a="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished int_return_reference %1").arg(tmp_ret_params));
}
void RPC_asn_server_SLOT_Object::string_return_refernce(QString& _str)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_str);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call string_return_refernce %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("string_return_refernce(QString&)", tmp_list);
	_str = tmp_list.at(0).toString();
	tmp_ret_params += " _str="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished string_return_refernce %1").arg(tmp_ret_params));
}
void RPC_asn_server_SLOT_Object::int_sum(int _a, int _b)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_a);
	tmp_list << QVariant(_b);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call int_sum %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("int_sum(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished int_sum");
}
void RPC_asn_server_SLOT_Object::imit_cbk_timer_start()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call imit_cbk_timer_start %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("imit_cbk_timer_start()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished imit_cbk_timer_start");
}
void RPC_asn_server_SLOT_Object::imit_cbk_timer_stop()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call imit_cbk_timer_stop %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("imit_cbk_timer_stop()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished imit_cbk_timer_stop");
}
int RPC_asn_server_SLOT_Object::MKO_ZAP_AB(int A, int P_A, QVariantList SD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SD);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_ZAP_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_ZAP_AB(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_ZAP_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_CHT_AB(int A, int P_A, int CHSD, QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(CHSD);
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_CHT_AB %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_CHT_AB(int, int, int, QVariantList&)", tmp_list);
	result = tmp_list.at(3).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(3));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_CHT_AB %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KOMANDA_F4(int A, int cmd, QVariantList WD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(cmd);
	tmp_list << QVariant(WD);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KOMANDA_F4 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KOMANDA_F4(int, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KOMANDA_F4 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_KU_F4(int A, QString cmd, QVariantList WD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(cmd);
	tmp_list << QVariant(WD);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_KU_F4 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_KU_F4(int, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_KU_F4 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_LINIYA_USTANOVIT(QString line)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(line);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_LINIYA_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_LINIYA_USTANOVIT(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_LINIYA_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_ZAP_AB_TSIKL(int A, int P_A, QVariantList SD, int mcsecs_timeout, int count)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(SD);
	tmp_list << QVariant(mcsecs_timeout);
	tmp_list << QVariant(count);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_ZAP_AB_TSIKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_ZAP_AB_TSIKL(int, int, QVariantList, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_ZAP_AB_TSIKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_CHT_AB_TSIKL(int A, int P_A, int CHSD, int mcsecs_timeout, int count)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(CHSD);
	tmp_list << QVariant(mcsecs_timeout);
	tmp_list << QVariant(count);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_CHT_AB_TSIKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_CHT_AB_TSIKL(int, int, int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_CHT_AB_TSIKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_PAKET_DOBAVIT(int A, int P_A, QString type, QVariantList SD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(type);
	tmp_list << QVariant(SD);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_PAKET_DOBAVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_PAKET_DOBAVIT(int, int, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_PAKET_DOBAVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_PAKET_OCHISTIT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_PAKET_OCHISTIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_PAKET_OCHISTIT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_PAKET_OCHISTIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_PAKET_VYDAT(int time, QVariantList& errors_data)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(time);
	tmp_list << QVariant(errors_data);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_PAKET_VYDAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_PAKET_VYDAT(int, QVariantList&)", tmp_list);
	errors_data = tmp_list.at(1).toList();
	tmp_ret_params += " errors_data="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_PAKET_VYDAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_MAGISTRAL_USTANOVIT(int MAGISTRAL)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(MAGISTRAL);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_MAGISTRAL_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_MAGISTRAL_USTANOVIT(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_MAGISTRAL_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_PAKET_VYVESTI(QVariantList& packet)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(packet);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_PAKET_VYVESTI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_PAKET_VYVESTI(QVariantList&)", tmp_list);
	packet = tmp_list.at(0).toList();
	tmp_ret_params += " packet="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_PAKET_VYVESTI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_PAKET_ZAMENIT(int NOMER, int A, int P_A, QString type, QVariantList SD)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	tmp_list << QVariant(A);
	tmp_list << QVariant(P_A);
	tmp_list << QVariant(type);
	tmp_list << QVariant(SD);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_PAKET_ZAMENIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_PAKET_ZAMENIT(int, int, int, QString, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_PAKET_ZAMENIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MKO_PAKET_UDALIT(int NOMER)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(NOMER);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MKO_PAKET_UDALIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MKO_PAKET_UDALIT(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MKO_PAKET_UDALIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::ODINOCHNOE_ZAMYKANIE_RELE(int number, int card)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(number);
	tmp_list << QVariant(card);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call ODINOCHNOE_ZAMYKANIE_RELE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ODINOCHNOE_ZAMYKANIE_RELE(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished ODINOCHNOE_ZAMYKANIE_RELE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::GRUPPOVOE_ZAMYKANIE_RELE(QVariantList relay, int card)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(relay);
	tmp_list << QVariant(card);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call GRUPPOVOE_ZAMYKANIE_RELE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("GRUPPOVOE_ZAMYKANIE_RELE(QVariantList, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished GRUPPOVOE_ZAMYKANIE_RELE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::SBROS_RELE(int card)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(card);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call SBROS_RELE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SBROS_RELE(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished SBROS_RELE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MK_PARAM_USTANOVIT(int card_id1, int card_id2)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(card_id1);
	tmp_list << QVariant(card_id2);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MK_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MK_PARAM_USTANOVIT(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MK_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MK_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MK_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MK_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MK_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MK_VYDAT(int command, int duration)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(command);
	tmp_list << QVariant(duration);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MK_VYDAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MK_VYDAT(int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MK_VYDAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BPN_PRIEM_NACHAT(QString name)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(name);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BPN_PRIEM_NACHAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BPN_PRIEM_NACHAT(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BPN_PRIEM_NACHAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BPN_PRIEM_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BPN_PRIEM_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BPN_PRIEM_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BPN_PRIEM_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BPN_PARAM_USTANOVIT(QString ip, int port_BPN, int port_UBMI)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ip);
	tmp_list << QVariant(port_BPN);
	tmp_list << QVariant(port_UBMI);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BPN_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BPN_PARAM_USTANOVIT(QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BPN_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BPN_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BPN_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BPN_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BPN_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BPN_DANNYE_POLUCHIT(QVariant& status, QVariant& ka_gps, QVariant& ka_glonass, QVariantList& coordinates, QVariantList& speed, QVariantList& accuracy)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(status);
	tmp_list << QVariant(ka_gps);
	tmp_list << QVariant(ka_glonass);
	tmp_list << QVariant(coordinates);
	tmp_list << QVariant(speed);
	tmp_list << QVariant(accuracy);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BPN_DANNYE_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BPN_DANNYE_POLUCHIT(QVariant&, QVariant&, QVariant&, QVariantList&, QVariantList&, QVariantList&)", tmp_list);
	status = tmp_list.at(0);
	tmp_ret_params += " status="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	ka_gps = tmp_list.at(1);
	tmp_ret_params += " ka_gps="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	ka_glonass = tmp_list.at(2);
	tmp_ret_params += " ka_glonass="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	coordinates = tmp_list.at(3).toList();
	tmp_ret_params += " coordinates="+RPCSignalClass::QVariantToString(tmp_list.at(3));
	speed = tmp_list.at(4).toList();
	tmp_ret_params += " speed="+RPCSignalClass::QVariantToString(tmp_list.at(4));
	accuracy = tmp_list.at(5).toList();
	tmp_ret_params += " accuracy="+RPCSignalClass::QVariantToString(tmp_list.at(5));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BPN_DANNYE_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_STSENARIJ_NACHAT(QString scriptName, bool autoRun, QString delay)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(scriptName);
	tmp_list << QVariant(autoRun);
	tmp_list << QVariant(delay);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_STSENARIJ_NACHAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_STSENARIJ_NACHAT(QString, bool, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_STSENARIJ_NACHAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_STSENARIJ_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_STSENARIJ_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_STSENARIJ_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_STSENARIJ_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_STSENARIJ_POLUCHIT_SPISOK(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_STSENARIJ_POLUCHIT_SPISOK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_STSENARIJ_POLUCHIT_SPISOK(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_STSENARIJ_POLUCHIT_SPISOK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_STSENARIJ_UDALIT(QString scriptName)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(scriptName);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_STSENARIJ_UDALIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_STSENARIJ_UDALIT(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_STSENARIJ_UDALIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_KANAL_VKL(QString channelRange)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(channelRange);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_KANAL_VKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_KANAL_VKL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_KANAL_VKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_KANAL_VYKL(QString channelRange)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(channelRange);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_KANAL_VYKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_KANAL_VYKL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_KANAL_VYKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_SIGNAL_VKL(QString signalType)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(signalType);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_SIGNAL_VKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_SIGNAL_VKL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_SIGNAL_VKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_SIGNAL_VYKL(QString signalType)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(signalType);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_SIGNAL_VYKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_SIGNAL_VYKL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_SIGNAL_VYKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_UROVEN_USTANOVIT(double freqValue, int attValue)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(freqValue);
	tmp_list << QVariant(attValue);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_UROVEN_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_UROVEN_USTANOVIT(double, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_UROVEN_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_UROVEN_POLUCHIT(QVariant& levelValue, QVariant& attenuationValue)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(levelValue);
	tmp_list << QVariant(attenuationValue);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_UROVEN_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_UROVEN_POLUCHIT(QVariant&, QVariant&)", tmp_list);
	levelValue = tmp_list.at(0);
	tmp_ret_params += " levelValue="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	attenuationValue = tmp_list.at(1);
	tmp_ret_params += " attenuationValue="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_UROVEN_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_OSHIBKA_DALNOSTI_USTANOVIT(double rangeError, QString channelRange)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(rangeError);
	tmp_list << QVariant(channelRange);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_OSHIBKA_DALNOSTI_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_OSHIBKA_DALNOSTI_USTANOVIT(double, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_OSHIBKA_DALNOSTI_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_KONVEJER_DOBAVIT(QString scriptName)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(scriptName);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_KONVEJER_DOBAVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_KONVEJER_DOBAVIT(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_KONVEJER_DOBAVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_KONVEJER_NACHAT(QString delay, QString interval, bool autoRun)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(delay);
	tmp_list << QVariant(interval);
	tmp_list << QVariant(autoRun);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_KONVEJER_NACHAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_KONVEJER_NACHAT(QString, QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_KONVEJER_NACHAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_KONVEJER_OCHISTIT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_KONVEJER_OCHISTIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_KONVEJER_OCHISTIT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_KONVEJER_OCHISTIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_VREMYA_SINKHR()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_VREMYA_SINKHR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_VREMYA_SINKHR()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_VREMYA_SINKHR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_CHASTOTA_SINKHR(QString turnOnOff)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(turnOnOff);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_CHASTOTA_SINKHR %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_CHASTOTA_SINKHR(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_CHASTOTA_SINKHR %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_PARAM_USTANOVIT(QString IP_address, int port)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IP_address);
	tmp_list << QVariant(port);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_PARAM_USTANOVIT(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BIM_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BIM_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BIM_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BIM_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::VP_PODKL(QString namePribor, QString ip, int port)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(namePribor);
	tmp_list << QVariant(ip);
	tmp_list << QVariant(port);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call VP_PODKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VP_PODKL(QString, QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished VP_PODKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::VP_OTKL(QString namePribor)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(namePribor);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call VP_OTKL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VP_OTKL(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished VP_OTKL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::VP_KU_VYDAT(QString namePribor, QString komanda, int timeout, double& answer)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(namePribor);
	tmp_list << QVariant(komanda);
	tmp_list << QVariant(timeout);
	tmp_list << QVariant(answer);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call VP_KU_VYDAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VP_KU_VYDAT(QString, QString, int, double&)", tmp_list);
	answer = tmp_list.at(3).toDouble();
	tmp_ret_params += " answer="+RPCSignalClass::QVariantToString(tmp_list.at(3));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished VP_KU_VYDAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::PKT_VCH_UPRAVLENIE(QString razyom)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(razyom);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call PKT_VCH_UPRAVLENIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PKT_VCH_UPRAVLENIE(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished PKT_VCH_UPRAVLENIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::OSTS_PARAM_USTANOVIT(QString ip, int port)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ip);
	tmp_list << QVariant(port);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call OSTS_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OSTS_PARAM_USTANOVIT(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished OSTS_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::OSTS_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call OSTS_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OSTS_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished OSTS_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::SM_NACHAT(int kanal_sm, double dop_ampl, double dop_dlit)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(kanal_sm);
	tmp_list << QVariant(dop_ampl);
	tmp_list << QVariant(dop_dlit);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call SM_NACHAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SM_NACHAT(int, double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished SM_NACHAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::SM_DOPUSK_IZMENIT(double dop_ampl, double dop_dlit)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(dop_ampl);
	tmp_list << QVariant(dop_dlit);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call SM_DOPUSK_IZMENIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SM_DOPUSK_IZMENIT(double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished SM_DOPUSK_IZMENIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::SM_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call SM_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SM_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished SM_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::SM_DANNYE_POLUCHIT(double& ampl, double& dlit, QVariant& errors)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ampl);
	tmp_list << QVariant(dlit);
	tmp_list << QVariant(errors);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call SM_DANNYE_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SM_DANNYE_POLUCHIT(double&, double&, QVariant&)", tmp_list);
	ampl = tmp_list.at(0).toDouble();
	tmp_ret_params += " ampl="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	dlit = tmp_list.at(1).toDouble();
	tmp_ret_params += " dlit="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	errors = tmp_list.at(2);
	tmp_ret_params += " errors="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished SM_DANNYE_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::SM_SMESSHENIE_KONTROL(int osnov, int etalon, double& delay)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(osnov);
	tmp_list << QVariant(etalon);
	tmp_list << QVariant(delay);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call SM_SMESSHENIE_KONTROL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("SM_SMESSHENIE_KONTROL(int, int, double&)", tmp_list);
	delay = tmp_list.at(2).toDouble();
	tmp_ret_params += " delay="+RPCSignalClass::QVariantToString(tmp_list.at(2));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished SM_SMESSHENIE_KONTROL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_NAPR_TOK_USTANOVIT(double voltage, double current)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(voltage);
	tmp_list << QVariant(current);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_NAPR_TOK_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_NAPR_TOK_USTANOVIT(double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_NAPR_TOK_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_PITANIE_PODAT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_PITANIE_PODAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_PITANIE_PODAT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_PITANIE_PODAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_PITANIE_SNYAT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_PITANIE_SNYAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_PITANIE_SNYAT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_PITANIE_SNYAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_SOSTOYANIE_SCHITAT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_SOSTOYANIE_SCHITAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_SOSTOYANIE_SCHITAT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_SOSTOYANIE_SCHITAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_PARAM_USTANOVIT(QString ip)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ip);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_PARAM_USTANOVIT(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IP_ZASSHITA(QString command)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(command);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IP_ZASSHITA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IP_ZASSHITA(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IP_ZASSHITA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::TEKHN_IP_PARAM_USTANOVIT(QString ip)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ip);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call TEKHN_IP_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEKHN_IP_PARAM_USTANOVIT(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished TEKHN_IP_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::TEKHN_IP_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call TEKHN_IP_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEKHN_IP_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished TEKHN_IP_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::TEKHN_IP_SOSTOYANIE_SCHITAT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call TEKHN_IP_SOSTOYANIE_SCHITAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEKHN_IP_SOSTOYANIE_SCHITAT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished TEKHN_IP_SOSTOYANIE_SCHITAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::TEKHN_IP_PITANIE_SNYAT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call TEKHN_IP_PITANIE_SNYAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEKHN_IP_PITANIE_SNYAT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished TEKHN_IP_PITANIE_SNYAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::TEKHN_IP_PITANIE_PODAT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call TEKHN_IP_PITANIE_PODAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEKHN_IP_PITANIE_PODAT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished TEKHN_IP_PITANIE_PODAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::TEKHN_IP_ZASSHITA(QString command)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(command);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call TEKHN_IP_ZASSHITA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("TEKHN_IP_ZASSHITA(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished TEKHN_IP_ZASSHITA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::BS_SM_PEREKLYUCHIT(QString signal, QString line)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(signal);
	tmp_list << QVariant(line);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call BS_SM_PEREKLYUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("BS_SM_PEREKLYUCHIT(QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished BS_SM_PEREKLYUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::UK_ANTENNA_USTANOVIT(int num_ant, QString chan)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(num_ant);
	tmp_list << QVariant(chan);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call UK_ANTENNA_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UK_ANTENNA_USTANOVIT(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished UK_ANTENNA_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::VYVESTI_2(QVariantList data)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(data);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call VYVESTI_2 %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("VYVESTI_2(QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished VYVESTI_2 %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::ZHDAT(int time, QString type)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(time);
	tmp_list << QVariant(type);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call ZHDAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ZHDAT(int, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished ZHDAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MN8I_PARAM_USTANOVIT(QString ip, int slot)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ip);
	tmp_list << QVariant(slot);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MN8I_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MN8I_PARAM_USTANOVIT(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MN8I_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MN8I_PARAM_POLUCHIT(QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MN8I_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MN8I_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	result = tmp_list.at(0).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MN8I_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KONTR_SIMM(QString action, double voltage, int channel, int period)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(action);
	tmp_list << QVariant(voltage);
	tmp_list << QVariant(channel);
	tmp_list << QVariant(period);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KONTR_SIMM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTR_SIMM(QString, double, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KONTR_SIMM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KONTR_STYKOVKI(QString line)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(line);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KONTR_STYKOVKI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KONTR_STYKOVKI(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KONTR_STYKOVKI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_INITSIALIZATSIYA()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_INITSIALIZATSIYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_INITSIALIZATSIYA()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_INITSIALIZATSIYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_SAMOTESTIROVANIE()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_SAMOTESTIROVANIE %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_SAMOTESTIROVANIE()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_SAMOTESTIROVANIE %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_START()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_START %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_START()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_START %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_REZHIM(QString rezhim)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(rezhim);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_REZHIM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_REZHIM(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_REZHIM %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_NASTROJKA(int channel, double period, double vLevel)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(channel);
	tmp_list << QVariant(period);
	tmp_list << QVariant(vLevel);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_NASTROJKA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_NASTROJKA(int, double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_NASTROJKA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_SBROS_BV()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_SBROS_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_SBROS_BV()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_SBROS_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_SBROS_UTC()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_SBROS_UTC %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_SBROS_UTC()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_SBROS_UTC %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_UST_BV(QString BV)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(BV);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_UST_BV %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_UST_BV(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_UST_BV %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::IMIT_TSBK_UST_UTC(QString UTC)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(UTC);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call IMIT_TSBK_UST_UTC %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("IMIT_TSBK_UST_UTC(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished IMIT_TSBK_UST_UTC %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::RASPISANIE_START(QString fileName)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(fileName);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call RASPISANIE_START %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RASPISANIE_START(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished RASPISANIE_START %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::RASPISANIE_STATUS(QVariant& status)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call RASPISANIE_STATUS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RASPISANIE_STATUS(QVariant&)", tmp_list);
	status = tmp_list.at(0);
	tmp_ret_params += " status="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished RASPISANIE_STATUS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::RASPISANIE_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call RASPISANIE_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("RASPISANIE_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished RASPISANIE_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::PDTSM_KONTROL_START(QString fileName)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(fileName);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call PDTSM_KONTROL_START %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PDTSM_KONTROL_START(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished PDTSM_KONTROL_START %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::PDTSM_KONTROL_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call PDTSM_KONTROL_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("PDTSM_KONTROL_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished PDTSM_KONTROL_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::MTEST(int p1, int p2, int p3, QString p4, int p5, QVariantList p6)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(p1);
	tmp_list << QVariant(p2);
	tmp_list << QVariant(p3);
	tmp_list << QVariant(p4);
	tmp_list << QVariant(p5);
	tmp_list << QVariant(p6);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call MTEST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("MTEST(int, int, int, QString, int, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished MTEST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_NACHAT_IMIT(QString name, QVariantList antenna, int power, QString bv, QString delay)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(name);
	tmp_list << QVariant(antenna);
	tmp_list << QVariant(power);
	tmp_list << QVariant(bv);
	tmp_list << QVariant(delay);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_NACHAT_IMIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_NACHAT_IMIT(QString, QVariantList, int, QString, QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_NACHAT_IMIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_STOP_IMIT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_STOP_IMIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_STOP_IMIT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_STOP_IMIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_IZMENIT_MOSSHN(int power)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(power);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_IZMENIT_MOSSHN %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_IZMENIT_MOSSHN(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_IZMENIT_MOSSHN %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_POLUCHIT_SPISOK(QString& nameList)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(nameList);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_POLUCHIT_SPISOK %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_POLUCHIT_SPISOK(QString&)", tmp_list);
	nameList = tmp_list.at(0).toString();
	tmp_ret_params += " nameList="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_POLUCHIT_SPISOK %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::KPA_ASN_ZAGRUZIT_STSENARIJ(QString dir)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(dir);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call KPA_ASN_ZAGRUZIT_STSENARIJ %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPA_ASN_ZAGRUZIT_STSENARIJ(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished KPA_ASN_ZAGRUZIT_STSENARIJ %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::ATS_KSV_KONTROL(int start_fr, int stop_fr, int porog)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(start_fr);
	tmp_list << QVariant(stop_fr);
	tmp_list << QVariant(porog);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call ATS_KSV_KONTROL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ATS_KSV_KONTROL(int, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished ATS_KSV_KONTROL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::ATS_PARAM_POLUCHIT(QVariantList& param)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(param);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call ATS_PARAM_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ATS_PARAM_POLUCHIT(QVariantList&)", tmp_list);
	param = tmp_list.at(0).toList();
	tmp_ret_params += " param="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished ATS_PARAM_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::ATS_PARAM_USTANOVIT(QString IP_address, int port)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(IP_address);
	tmp_list << QVariant(port);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call ATS_PARAM_USTANOVIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("ATS_PARAM_USTANOVIT(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished ATS_PARAM_USTANOVIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::OPROS_STATUS(QVariant& status)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call OPROS_STATUS %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OPROS_STATUS(QVariant&)", tmp_list);
	status = tmp_list.at(0);
	tmp_ret_params += " status="+RPCSignalClass::QVariantToString(tmp_list.at(0));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished OPROS_STATUS %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::OK_POLUCHIT(QVariantList number_ok, QVariantList& result)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(number_ok);
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call OK_POLUCHIT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OK_POLUCHIT(QVariantList, QVariantList&)", tmp_list);
	result = tmp_list.at(1).toList();
	tmp_ret_params += " result="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished OK_POLUCHIT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::OK_KONTROL(QVariantList number_ok, QVariantList value_ok)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(number_ok);
	tmp_list << QVariant(value_ok);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call OK_KONTROL %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("OK_KONTROL(QVariantList, QVariantList)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished OK_KONTROL %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_asn_server_SLOT_Object::get_tm_data(int tm_code, QVariant& tm_data)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(tm_code);
	tmp_list << QVariant(tm_data);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call get_tm_data %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("get_tm_data(int, QVariant&)", tmp_list);
	tm_data = tmp_list.at(1);
	tmp_ret_params += " tm_data="+RPCSignalClass::QVariantToString(tmp_list.at(1));
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished get_tm_data %1").arg(tmp_ret_params));
	return res.toInt();
}
QString RPC_asn_server_SLOT_Object::getXML()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call getXML %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getXML()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call finished getXML %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_asn_server_SLOT_Object::setParamInit()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call setParamInit %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("setParamInit()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished setParamInit");
}
void RPC_asn_server_SLOT_Object::getMessageToProt(QString messageToProt)
{
	QVariantList tmp_list;
	tmp_list << QVariant(messageToProt);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call getMessageToProt %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getMessageToProt(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished getMessageToProt");
}
void RPC_asn_server_SLOT_Object::getMessageToConsole(QString messageToProt)
{
	QVariantList tmp_list;
	tmp_list << QVariant(messageToProt);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call getMessageToConsole %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getMessageToConsole(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished getMessageToConsole");
}
void RPC_asn_server_SLOT_Object::workEnd()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call workEnd %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("workEnd()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished workEnd");
}
void RPC_asn_server_SLOT_Object::interruptSM(int number)
{
	QVariantList tmp_list;
	tmp_list << QVariant(number);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call interruptSM %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("interruptSM(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished interruptSM");
}
void RPC_asn_server_SLOT_Object::dispResSelfTest()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call dispResSelfTest %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("dispResSelfTest()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished dispResSelfTest");
}
void RPC_asn_server_SLOT_Object::reinit()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call reinit %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("reinit()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished reinit");
}
void RPC_asn_server_SLOT_Object::Power_Ant(int num_ant, QString chan)
{
	QVariantList tmp_list;
	tmp_list << QVariant(num_ant);
	tmp_list << QVariant(chan);
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call Power_Ant %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("Power_Ant(int, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished Power_Ant");
}
void RPC_asn_server_SLOT_Object::UK_init()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call UK_init %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("UK_init()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished UK_init");
}
void RPC_asn_server_SLOT_Object::initSlot()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call initSlot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("initSlot()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished initSlot");
}
void RPC_asn_server_SLOT_Object::selfSlot()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("asn_server dynamic_call selfSlot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("selfSlot()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished selfSlot");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_asn_server_SLOT_Object::MKO_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call MKO_buf");
	dynamic_call("MKO_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished MKO_buf");
	return res.toList();
}
int RPC_asn_server_SLOT_Object::prop_OS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call prop_OS");
	dynamic_call("prop_OS()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished prop_OS");
	return res.toInt();
}
QVariantList RPC_asn_server_SLOT_Object::ASN_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call ASN_buf");
	dynamic_call("ASN_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished ASN_buf");
	return res.toList();
}
int RPC_asn_server_SLOT_Object::ASN_os()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call ASN_os");
	dynamic_call("ASN_os()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished ASN_os");
	return res.toInt();
}
QVariantMap RPC_asn_server_SLOT_Object::test_js_property()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call test_js_property");
	dynamic_call("test_js_property()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished test_js_property");
	return res.toMap();
}
QVariantMap RPC_asn_server_SLOT_Object::pdcm_control_status()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call pdcm_control_status");
	dynamic_call("pdcm_control_status()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished pdcm_control_status");
	return res.toMap();
}
QVariantMap RPC_asn_server_SLOT_Object::raspisanie_status()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call raspisanie_status");
	dynamic_call("raspisanie_status()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished raspisanie_status");
	return res.toMap();
}
QVariantMap RPC_asn_server_SLOT_Object::imit_tsbk_status()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call imit_tsbk_status");
	dynamic_call("imit_tsbk_status()", tmp_list);
	SRPCSignalClass::Instance().toLog("asn_server dynamic_call finished imit_tsbk_status");
	return res.toMap();
}
