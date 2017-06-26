#include "mbk04_rpc.h"

void RPC_mbk04_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("mbk04 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("mbk04 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("mbk04 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_mbk04_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("mbk04 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("mbk04 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("mbk04 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_mbk04_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_mbk04_SLOT_Object>(new RPC_mbk04_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_mbk04_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_mbk04_SIGNAL_Object>(new RPC_mbk04_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_mbk04_SIGNAL_Object::read_data()
{
	int tmp_size;
	int tmp_bytes = _sock->bytesAvailable();
	if (tmp_bytes < 4)
		return;
	QByteArray tmp_size_arr = _sock->read(4);
	QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
	tmp_size_stream >> tmp_size;
	while (1)
	{
		tmp_bytes = _sock->bytesAvailable();
		if (tmp_bytes == tmp_size)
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

		SRPCSignalClass::Instance().toLog("mbk04 new signal " + op_name);

		if (op_name == "SelfTestStart(QString)")
		{
			QString msg;
			tmp_stream >> msg;
			emit SelfTestStart(msg);
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
		}
		if (op_name == "SelfTestComplete(QString)")
		{
			QString msg;
			tmp_stream >> msg;
			emit SelfTestComplete(msg);
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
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
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
		}
		if (op_name == "toProtocols(QString)")
		{
			QString message;
			tmp_stream >> message;
			emit toProtocols(message);
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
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
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
		}
		if (op_name == "toLogsList(QVariantList)")
		{
			QVariantList message_list;
			tmp_stream >> message_list;
			emit toLogsList(message_list);
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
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
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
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
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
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
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("mbk04 signal finished " + op_name);
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_mbk04_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call stopWorking");
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call stopWorking");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished stopWorking");
}
bool RPC_mbk04_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call is_alive");
	dynamic_call("is_alive()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call is_alive");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished is_alive");
	return res.toBool();
}
void RPC_mbk04_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_code);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call keepClientAlive");
	dynamic_call("keepClientAlive(int&)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call keepClientAlive");
	_code = tmp_list.at(0).toInt();
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished keepClientAlive");
}
QString RPC_mbk04_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call time_stamp");
	dynamic_call("time_stamp()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call time_stamp");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished time_stamp");
	return res.toString();
}
void RPC_mbk04_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call toProtocol");
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call toProtocol");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished toProtocol");
}
void RPC_mbk04_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << QVariant(message);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call toLog");
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call toLog");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished toLog");
}
void RPC_mbk04_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << QVariant(key);
	tmp_list << QVariant(status);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call changeStatusFunc");
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call changeStatusFunc");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished changeStatusFunc");
}
void RPC_mbk04_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call TestModules");
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call TestModules");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished TestModules");
}
void RPC_mbk04_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call SetDepModules");
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call SetDepModules");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished SetDepModules");
}
void RPC_mbk04_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call ReconfigModules");
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call ReconfigModules");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished ReconfigModules");
}
void RPC_mbk04_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call TestAllModules");
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call TestAllModules");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished TestAllModules");
}
int RPC_mbk04_SLOT_Object::MBK04_TEST_ZAGRUZIT(QString IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call MBK04_TEST_ZAGRUZIT");
	dynamic_call("MBK04_TEST_ZAGRUZIT(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call MBK04_TEST_ZAGRUZIT");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished MBK04_TEST_ZAGRUZIT");
	return res.toInt();
}
int RPC_mbk04_SLOT_Object::MBK04_TEST_PARAMETRY(int CHASTOTA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(CHASTOTA);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call MBK04_TEST_PARAMETRY");
	dynamic_call("MBK04_TEST_PARAMETRY(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call MBK04_TEST_PARAMETRY");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished MBK04_TEST_PARAMETRY");
	return res.toInt();
}
int RPC_mbk04_SLOT_Object::MBK04_TEST_PUSK()
{
	if(!connected) return 1;
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call MBK04_TEST_PUSK");
	dynamic_call("MBK04_TEST_PUSK()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call MBK04_TEST_PUSK");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished MBK04_TEST_PUSK");
	return res.toInt();
}
int RPC_mbk04_SLOT_Object::MBK04_TEST_SOXR_REZULTAT(QString IMYA_FAJLA)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(IMYA_FAJLA);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call MBK04_TEST_SOXR_REZULTAT");
	dynamic_call("MBK04_TEST_SOXR_REZULTAT(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call MBK04_TEST_SOXR_REZULTAT");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished MBK04_TEST_SOXR_REZULTAT");
	return res.toInt();
}
int RPC_mbk04_SLOT_Object::MBK04_KONF_MFSK24E(QVariantList MASKA1, QVariantList NOV_ZNACH1)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(MASKA1);
	tmp_list << QVariant(NOV_ZNACH1);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call MBK04_KONF_MFSK24E");
	dynamic_call("MBK04_KONF_MFSK24E(QVariantList, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call MBK04_KONF_MFSK24E");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished MBK04_KONF_MFSK24E");
	return res.toInt();
}
int RPC_mbk04_SLOT_Object::MBK04_IMP_KOM_MFSK24E(QVariantList MASKA1, double T)
{
	if(!connected) return 1;
	QVariantList tmp_list;
	tmp_list << QVariant(MASKA1);
	tmp_list << QVariant(T);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call MBK04_IMP_KOM_MFSK24E");
	dynamic_call("MBK04_IMP_KOM_MFSK24E(QVariantList, double)", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call MBK04_IMP_KOM_MFSK24E");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished MBK04_IMP_KOM_MFSK24E");
	return res.toInt();
}
void RPC_mbk04_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call getStatus");
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call getStatus");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished getStatus");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_mbk04_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished call Modules");
	SRPCSignalClass::Instance().toLog("mbk04 dynamic_call finished Modules");
	return res.toList();
}
