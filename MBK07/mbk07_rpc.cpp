#include "mbk07_rpc.h"

void RPC_mbk07_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("mbk07 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("mbk07 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("mbk07 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_mbk07_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("mbk07 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("mbk07 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("mbk07 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_mbk07_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_mbk07_SLOT_Object>(new RPC_mbk07_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_mbk07_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_mbk07_SIGNAL_Object>(new RPC_mbk07_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_mbk07_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_mbk07_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_mbk07_SIGNAL_Object::toLog)) {
		SRPCSignalClass::Instance().toLog("toLog connected");
		emit connect_signal("toLog(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk07_SIGNAL_Object::toProtocol)) {
		SRPCSignalClass::Instance().toLog("toProtocol connected");
		emit connect_signal("toProtocol(QString)", true);
	}
}

void RPC_mbk07_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_mbk07_SIGNAL_Object::toLog)) {
		SRPCSignalClass::Instance().toLog("toLog disconnected");
		//emit connect_signal("toLog(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_mbk07_SIGNAL_Object::toProtocol)) {
		SRPCSignalClass::Instance().toLog("toProtocol disconnected");
		//emit connect_signal("toProtocol(QString)", false);
	}
}

void RPC_mbk07_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("mbk07 new signal " + op_name);

			if (op_name == "toLog(QString, int)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("mbk07 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				int code;
				tmp_stream >> code;
				SRPCSignalClass::Instance().toLog("mbk07 " + op_name +" call_number "+ QString::number(call_number) + " code = "+RPCSignalClass::QVariantToString(code));
				emit toLog(message, code);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk07 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocol(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("mbk07 " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocol(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("mbk07 signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

bool RPC_mbk07_SLOT_Object::connect_kpa()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call connect_kpa %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_kpa()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished connect_kpa %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::connect_gen()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call connect_gen %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("connect_gen()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished connect_gen %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::turn_on()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call turn_on %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("turn_on()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished turn_on %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::turn_off()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call turn_off %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("turn_off()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished turn_off %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::set_channel(QString chan_name)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(chan_name);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call set_channel %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_channel(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished set_channel %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::set_mode(QString mod_name, bool im, bool fm)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(mod_name);
	tmp_list << QVariant(im);
	tmp_list << QVariant(fm);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call set_mode %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_mode(QString, bool, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished set_mode %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::set_psp(int n)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(n);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call set_psp %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_psp(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished set_psp %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::set_brtk(bool _on)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(_on);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call set_brtk %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_brtk(bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished set_brtk %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::reset_decoder()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call reset_decoder %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("reset_decoder()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished reset_decoder %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::set_lit(double n)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(n);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call set_lit %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("set_lit(double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished set_lit %1").arg(tmp_ret_params));
	return res.toBool();
}
bool RPC_mbk07_SLOT_Object::send_command(QString device_name, QString command_name, bool _on)
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(device_name);
	tmp_list << QVariant(command_name);
	tmp_list << QVariant(_on);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call send_command %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("send_command(QString, QString, bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call finished send_command %1").arg(tmp_ret_params));
	return res.toBool();
}
void RPC_mbk07_SLOT_Object::error_Slot(QAbstractSocket::SocketError socketError)
{
	QVariantList tmp_list;
	tmp_list << QVariant(socketError);
	SRPCSignalClass::Instance().toLog(QString("mbk07 dynamic_call error_Slot %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("error_Slot(QAbstractSocket::SocketError)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk07 dynamic_call finished error_Slot");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

