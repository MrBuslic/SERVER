#include "kprdm_server_rpc.h"

void RPC_kprdm_server_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_kprdm_server_SLOT_Object>(new RPC_kprdm_server_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_kprdm_server_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_kprdm_server_SIGNAL_Object>(new RPC_kprdm_server_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_kprdm_server_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::toLog)) {
		connect_signal("toLog(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::toProtocol)) {
		connect_signal("toProtocol(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::signalRunBack)) {
		connect_signal("signalRunBack()", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", true);
	}
}

void RPC_kprdm_server_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::toLog)) {
		connect_signal("toLog(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::toProtocol)) {
		connect_signal("toProtocol(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::signalRunBack)) {
		connect_signal("signalRunBack()", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_kprdm_server_SIGNAL_Object::toProtocols)) {
		connect_signal("toProtocols(QString)", false);
	}
}

void RPC_kprdm_server_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("kprdm_server new signal " + op_name);

			if (op_name == "toLog(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("kprdm_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toLog(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kprdm_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocol(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("kprdm_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocol(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kprdm_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "signalRunBack()")
			{
				emit signalRunBack();
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kprdm_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
			if (op_name == "toProtocols(QString)")
			{
				QString message;
				tmp_stream >> message;
				SRPCSignalClass::Instance().toLog("kprdm_server " + op_name +" call_number "+ QString::number(call_number) + " message = "+RPCSignalClass::QVariantToString(message));
				emit toProtocols(message);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("kprdm_server signal finished " + op_name +" call_number "+ QString::number(call_number));
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QString RPC_kprdm_server_SLOT_Object::getXML()
{
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call getXML %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("getXML()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished getXML %1").arg(tmp_ret_params));
	return res.toString();
}
void RPC_kprdm_server_SLOT_Object::runServer()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call runServer %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("runServer()", tmp_list);
	SRPCSignalClass::Instance().toLog("kprdm_server dynamic_call finished runServer");
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRD_LITERA_UST(int numLit)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(numLit);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRD_LITERA_UST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRD_LITERA_UST(int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRD_LITERA_UST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRD_UROVEN_UST(double power)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(power);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRD_UROVEN_UST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRD_UROVEN_UST(double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRD_UROVEN_UST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRD_ANTENNA_UST(QString ant)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(ant);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRD_ANTENNA_UST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRD_ANTENNA_UST(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRD_ANTENNA_UST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRD_NPK_KPI(bool kontrol)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(kontrol);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRD_NPK_KPI %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRD_NPK_KPI(bool)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRD_NPK_KPI %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_REZHIM_UST(QString mode, int numLit, QString ant, int speedFMn, int psp)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(mode);
	tmp_list << QVariant(numLit);
	tmp_list << QVariant(ant);
	tmp_list << QVariant(speedFMn);
	tmp_list << QVariant(psp);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_REZHIM_UST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_REZHIM_UST(QString, int, QString, int, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_REZHIM_UST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_REZHIM_PI8BRTK_UST()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_REZHIM_PI8BRTK_UST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_REZHIM_PI8BRTK_UST()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_REZHIM_PI8BRTK_UST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_VYKHOD_UST(QString modeProcessing)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(modeProcessing);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_VYKHOD_UST %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_VYKHOD_UST(QString)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_VYKHOD_UST %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_TEKHN_PRIEM_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_TEKHN_PRIEM_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_TEKHN_PRIEM_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_TEKHN_PRIEM_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_KONTROL_UROVNYA(double min, double max)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(min);
	tmp_list << QVariant(max);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_KONTROL_UROVNYA %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_KONTROL_UROVNYA(double, double)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_KONTROL_UROVNYA %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_TEKHN_PRIEM_NACHAT(QString path, int count)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	tmp_list << QVariant(path);
	tmp_list << QVariant(count);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_TEKHN_PRIEM_NACHAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_TEKHN_PRIEM_NACHAT(QString, int)", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_TEKHN_PRIEM_NACHAT %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_PI8BRTK_STOP()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_PI8BRTK_STOP %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_PI8BRTK_STOP()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_PI8BRTK_STOP %1").arg(tmp_ret_params));
	return res.toInt();
}
int RPC_kprdm_server_SLOT_Object::KPRD_M_PRM_PRIEM_PI8BRTK_NACHAT()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	QString tmp_ret_params;
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call KPRD_M_PRM_PRIEM_PI8BRTK_NACHAT %1").arg(RPCSignalClass::QVariantToString(tmp_list)));
	dynamic_call("KPRD_M_PRM_PRIEM_PI8BRTK_NACHAT()", tmp_list);
	tmp_ret_params += " return="+RPCSignalClass::QVariantToString(res);
	SRPCSignalClass::Instance().toLog(QString("kprdm_server dynamic_call finished KPRD_M_PRM_PRIEM_PI8BRTK_NACHAT %1").arg(tmp_ret_params));
	return res.toInt();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_kprdm_server_SLOT_Object::BD_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("kprdm_server dynamic_call BD_buf");
	dynamic_call("BD_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("kprdm_server dynamic_call finished BD_buf");
	return res.toList();
}
