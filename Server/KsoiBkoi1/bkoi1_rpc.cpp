#include "bkoi1_rpc.h"

void RPC_bkoi1_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("bkoi1 slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("bkoi1 slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("bkoi1 slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_bkoi1_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("bkoi1 signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("bkoi1 signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("bkoi1 signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_bkoi1_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_bkoi1_SLOT_Object>(new RPC_bkoi1_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_bkoi1_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_bkoi1_SIGNAL_Object>(new RPC_bkoi1_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_bkoi1_SIGNAL_Object::read_data()
{
	SRPCSignalClass::Instance().toLog("bkoi1 signal new data");
	QByteArray tmp_arr = _sock->read(_sock->bytesAvailable());
	QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
	while(!tmp_stream.atEnd())
	{
		QString op_name;
		tmp_stream >> op_name;

		SRPCSignalClass::Instance().toLog("bkoi1 new signal " + op_name);

		if (op_name == "timeStamp(QString&)")
		{
			QString tim_str;
			tmp_stream >> tim_str;
			emit timeStamp(tim_str);
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			QVariantList return_list;
			return_list << tim_str;
			tmp_stream2 << return_list;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
		}
		if (op_name == "dataReady()")
		{
			emit dataReady();
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
		}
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
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			return_list << message;
			return_list << accepted;
			tmp_stream2 << return_list;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			return_list << service_name;
			return_list << return_code;
			tmp_stream2 << return_list;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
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
			return_list << name;
			return_list << args;
			return_list << res;
			tmp_stream2 << return_list;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
		}
		if (op_name == "keepAlive()")
		{
			emit keepAlive();
			QByteArray tmp_arr2;
			QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
			tmp_stream2 << op_name;
			_sock->write(tmp_arr2);
			_sock->waitForBytesWritten(3000);
			SRPCSignalClass::Instance().toLog("bkoi1 signal finished " + op_name);
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_bkoi1_SLOT_Object::setDefaultPath(const QString& path)
{
	QVariantList tmp_list;
	tmp_list << path;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call setDefaultPath");
	dynamic_call("setDefaultPath(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call setDefaultPath");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished setDefaultPath");
}
void RPC_bkoi1_SLOT_Object::stopWorking()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call stopWorking");
	dynamic_call("stopWorking()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call stopWorking");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished stopWorking");
}
bool RPC_bkoi1_SLOT_Object::is_alive()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call is_alive");
	dynamic_call("is_alive()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call is_alive");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished is_alive");
	return res.toBool();
}
void RPC_bkoi1_SLOT_Object::keepClientAlive(int& _code)
{
	QVariantList tmp_list;
	tmp_list << _code;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call keepClientAlive");
	dynamic_call("keepClientAlive(int&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call keepClientAlive");
	_code = tmp_list.at(0).toInt();
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished keepClientAlive");
}
QString RPC_bkoi1_SLOT_Object::time_stamp()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call time_stamp");
	dynamic_call("time_stamp()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call time_stamp");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished time_stamp");
	return res.toString();
}
void RPC_bkoi1_SLOT_Object::toProtocol(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << message;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call toProtocol");
	dynamic_call("toProtocol(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call toProtocol");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished toProtocol");
}
void RPC_bkoi1_SLOT_Object::toLog(const QString& message)
{
	QVariantList tmp_list;
	tmp_list << message;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call toLog");
	dynamic_call("toLog(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call toLog");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished toLog");
}
void RPC_bkoi1_SLOT_Object::changeStatusFunc(QString key, QString status)
{
	QVariantList tmp_list;
	tmp_list << key;
	tmp_list << status;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call changeStatusFunc");
	dynamic_call("changeStatusFunc(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call changeStatusFunc");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished changeStatusFunc");
}
void RPC_bkoi1_SLOT_Object::TestModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call TestModules");
	dynamic_call("TestModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call TestModules");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished TestModules");
}
void RPC_bkoi1_SLOT_Object::SetDepModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call SetDepModules");
	dynamic_call("SetDepModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call SetDepModules");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished SetDepModules");
}
void RPC_bkoi1_SLOT_Object::ReconfigModules(QVariantList modules)
{
	QVariantList tmp_list;
	tmp_list << QVariant(modules);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call ReconfigModules");
	dynamic_call("ReconfigModules(QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call ReconfigModules");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished ReconfigModules");
}
void RPC_bkoi1_SLOT_Object::TestAllModules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call TestAllModules");
	dynamic_call("TestAllModules()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call TestAllModules");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished TestAllModules");
}
int RPC_bkoi1_SLOT_Object::USTANOVIT_OBMEN_MKO(int NOMER)
{
	QVariantList tmp_list;
	tmp_list << NOMER;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call USTANOVIT_OBMEN_MKO");
	dynamic_call("USTANOVIT_OBMEN_MKO(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call USTANOVIT_OBMEN_MKO");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished USTANOVIT_OBMEN_MKO");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	QVariantList tmp_list;
	tmp_list << LINIYA;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call USTANOVIT_LINIYA_MKO");
	dynamic_call("USTANOVIT_LINIYA_MKO(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call USTANOVIT_LINIYA_MKO");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished USTANOVIT_LINIYA_MKO");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH, int CHISLO, int POZ, int BIT)
{
	QVariantList tmp_list;
	tmp_list << IMYA;
	tmp_list << ZNACH;
	tmp_list << CHISLO;
	tmp_list << POZ;
	tmp_list << BIT;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call USTANOVIT_ISKAZHENIYA_MKO");
	dynamic_call("USTANOVIT_ISKAZHENIYA_MKO(QString, int, int, int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call USTANOVIT_ISKAZHENIYA_MKO");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished USTANOVIT_ISKAZHENIYA_MKO");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::SNYAT_ISKAZHENIYA_MKO()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call SNYAT_ISKAZHENIYA_MKO");
	dynamic_call("SNYAT_ISKAZHENIYA_MKO()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call SNYAT_ISKAZHENIYA_MKO");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished SNYAT_ISKAZHENIYA_MKO");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1)
{
	QVariantList tmp_list;
	tmp_list << A;
	tmp_list << P_A;
	tmp_list << QVariant(SD1);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call ZAPIS_AB_NEP");
	dynamic_call("ZAPIS_AB_NEP(int, int, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call ZAPIS_AB_NEP");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished ZAPIS_AB_NEP");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::CHTENIE_AB_NEP(int A, int P_A, int CHSD)
{
	QVariantList tmp_list;
	tmp_list << A;
	tmp_list << P_A;
	tmp_list << CHSD;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call CHTENIE_AB_NEP");
	dynamic_call("CHTENIE_AB_NEP(int, int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call CHTENIE_AB_NEP");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished CHTENIE_AB_NEP");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VYDAT_OU_NEP(QString IMYA, int A)
{
	QVariantList tmp_list;
	tmp_list << IMYA;
	tmp_list << A;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call VYDAT_OU_NEP");
	dynamic_call("VYDAT_OU_NEP(QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call VYDAT_OU_NEP");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished VYDAT_OU_NEP");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZADAT_NAPRYAZHENIE(int NAPR, int KANAL)
{
	QVariantList tmp_list;
	tmp_list << NAPR;
	tmp_list << KANAL;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call ZADAT_NAPRYAZHENIE");
	dynamic_call("ZADAT_NAPRYAZHENIE(int, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call ZADAT_NAPRYAZHENIE");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished ZADAT_NAPRYAZHENIE");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::PEREZAGRUZIT_MONITOR()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call PEREZAGRUZIT_MONITOR");
	dynamic_call("PEREZAGRUZIT_MONITOR()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call PEREZAGRUZIT_MONITOR");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished PEREZAGRUZIT_MONITOR");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::VYGRUZKA_PRIYOM_USU(QString IMYA)
{
	QVariantList tmp_list;
	tmp_list << IMYA;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call VYGRUZKA_PRIYOM_USU");
	dynamic_call("VYGRUZKA_PRIYOM_USU(QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call VYGRUZKA_PRIYOM_USU");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished VYGRUZKA_PRIYOM_USU");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::ZAPUSK_PRIYOM_USU(int KOD, QString RAZR, int GLUB)
{
	QVariantList tmp_list;
	tmp_list << KOD;
	tmp_list << RAZR;
	tmp_list << GLUB;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call ZAPUSK_PRIYOM_USU");
	dynamic_call("ZAPUSK_PRIYOM_USU(int, QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call ZAPUSK_PRIYOM_USU");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished ZAPUSK_PRIYOM_USU");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::UST_VYX_MFSK24E(QVariantList MASKA, QVariantList NOV_ZNACH)
{
	QVariantList tmp_list;
	tmp_list << QVariant(MASKA);
	tmp_list << QVariant(NOV_ZNACH);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call UST_VYX_MFSK24E");
	dynamic_call("UST_VYX_MFSK24E(QVariantList, QVariantList)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call UST_VYX_MFSK24E");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished UST_VYX_MFSK24E");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::IMP_KOM_MFSK24E(QVariantList MASKA, double T)
{
	QVariantList tmp_list;
	tmp_list << QVariant(MASKA);
	tmp_list << T;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call IMP_KOM_MFSK24E");
	dynamic_call("IMP_KOM_MFSK24E(QVariantList, double)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call IMP_KOM_MFSK24E");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished IMP_KOM_MFSK24E");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::PREOBRAZ_KADR_V_KU10_USU(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	QVariantList tmp_list;
	tmp_list << IMYA_VX_DIR;
	tmp_list << IMYA_VYX_DIR;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call PREOBRAZ_KADR_V_KU10_USU");
	dynamic_call("PREOBRAZ_KADR_V_KU10_USU(QString, QString)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call PREOBRAZ_KADR_V_KU10_USU");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished PREOBRAZ_KADR_V_KU10_USU");
	return res.toInt();
}
int RPC_bkoi1_SLOT_Object::POBIT_SRAVN_KADR_USU(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N)
{
	QVariantList tmp_list;
	tmp_list << IMYA_KADRA;
	tmp_list << ETALON_SHPK;
	tmp_list << ETALON_UPK;
	tmp_list << N;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call POBIT_SRAVN_KADR_USU");
	dynamic_call("POBIT_SRAVN_KADR_USU(QString, QString, QString, int)", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call POBIT_SRAVN_KADR_USU");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished POBIT_SRAVN_KADR_USU");
	return res.toInt();
}
void RPC_bkoi1_SLOT_Object::getStatus()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call getStatus");
	dynamic_call("getStatus()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call getStatus");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished getStatus");
}
bool RPC_bkoi1_SLOT_Object::connect_to_monitor()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call connect_to_monitor");
	dynamic_call("connect_to_monitor()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call connect_to_monitor");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished connect_to_monitor");
	return res.toBool();
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

QVariantList RPC_bkoi1_SLOT_Object::Modules()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call Modules");
	dynamic_call("Modules()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call Modules");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished Modules");
	return res.toList();
}
QVariantList RPC_bkoi1_SLOT_Object::MKO_buf()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call MKO_buf");
	dynamic_call("MKO_buf()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call MKO_buf");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished MKO_buf");
	return res.toList();
}
int RPC_bkoi1_SLOT_Object::prop_OS()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call prop_OS");
	dynamic_call("prop_OS()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call prop_OS");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished prop_OS");
	return res.toInt();
}
bool RPC_bkoi1_SLOT_Object::prop_EXCHANGE_FLAG()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call prop_EXCHANGE_FLAG");
	dynamic_call("prop_EXCHANGE_FLAG()", tmp_list);
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished call prop_EXCHANGE_FLAG");
	SRPCSignalClass::Instance().toLog("bkoi1 dynamic_call finished prop_EXCHANGE_FLAG");
	return res.toBool();
}
