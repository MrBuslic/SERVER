#include "monitor_rpc.h"

void RPC_monitor_SLOT_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("monitor slot connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		SRPCSignalClass::Instance().toLog("monitor slot connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("monitor slot connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_monitor_SIGNAL_Object::connect_to_server()
{
	SRPCSignalClass::Instance().toLog(QString("monitor signal connecting %1 %2").arg(addr).arg(port));
	_sock = std::shared_ptr<QTcpSocket>(new QTcpSocket);
	_sock->connectToHost(addr,port);
	if (_sock->waitForConnected(3000))
	{
		connected = true;
		connect(_sock.get(), SIGNAL(readyRead()), this, SLOT(read_data()));
		SRPCSignalClass::Instance().toLog("monitor signal connected");
	}
	else
	{
		connected = false;
		SRPCSignalClass::Instance().toLog(QString("monitor signal connection failed %1 %2").arg(_sock->error()).arg(_sock->errorString()));
	}
}

void RPC_monitor_SLOT_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_monitor_SLOT_Object>(new RPC_monitor_SLOT_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_monitor_SIGNAL_Thread::run()
{
	rpc_obj = std::shared_ptr<RPC_monitor_SIGNAL_Object>(new RPC_monitor_SIGNAL_Object(addr, port));
	rpc_obj->connect_to_server();
	exec();
}

void RPC_monitor_SIGNAL_Object::send_connect(QString signal_name, bool _connect)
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

void RPC_monitor_SIGNAL_Object::connectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::toLogList)) {
		SRPCSignalClass::Instance().toLog("toLogList connected");
		emit connect_signal("toLogList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::toProtocolList)) {
		SRPCSignalClass::Instance().toLog("toProtocolList connected");
		emit connect_signal("toProtocolList(QVariantList)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError connected");
		emit connect_signal("NPKError(int, QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::TpoDataError)) {
		SRPCSignalClass::Instance().toLog("TpoDataError connected");
		emit connect_signal("TpoDataError(QString)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::keepClientAlive)) {
		SRPCSignalClass::Instance().toLog("keepClientAlive connected");
		emit connect_signal("keepClientAlive(int&)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::KSFound)) {
		SRPCSignalClass::Instance().toLog("KSFound connected");
		emit connect_signal("KSFound(int, int, QVariantList, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::OnboardTimeTick)) {
		SRPCSignalClass::Instance().toLog("OnboardTimeTick connected");
		emit connect_signal("OnboardTimeTick(int, QDateTime)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::newPUPS)) {
		SRPCSignalClass::Instance().toLog("newPUPS connected");
		emit connect_signal("newPUPS(int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::newBAOData)) {
		SRPCSignalClass::Instance().toLog("newBAOData connected");
		emit connect_signal("newBAOData(QString, int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::BvStateChanged)) {
		SRPCSignalClass::Instance().toLog("BvStateChanged connected");
		emit connect_signal("BvStateChanged(int)", true);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::tmChanged)) {
		SRPCSignalClass::Instance().toLog("tmChanged connected");
		emit connect_signal("tmChanged(QVariantList)", true);
	}
}

void RPC_monitor_SIGNAL_Object::disconnectNotify(const QMetaMethod & signal)
{
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::toLogList)) {
		SRPCSignalClass::Instance().toLog("toLogList disconnected");
		//emit connect_signal("toLogList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::toProtocolList)) {
		SRPCSignalClass::Instance().toLog("toProtocolList disconnected");
		//emit connect_signal("toProtocolList(QVariantList)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::NPKError)) {
		SRPCSignalClass::Instance().toLog("NPKError disconnected");
		//emit connect_signal("NPKError(int, QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::TpoDataError)) {
		SRPCSignalClass::Instance().toLog("TpoDataError disconnected");
		//emit connect_signal("TpoDataError(QString)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::keepClientAlive)) {
		SRPCSignalClass::Instance().toLog("keepClientAlive disconnected");
		//emit connect_signal("keepClientAlive(int&)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::KSFound)) {
		SRPCSignalClass::Instance().toLog("KSFound disconnected");
		//emit connect_signal("KSFound(int, int, QVariantList, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::OnboardTimeTick)) {
		SRPCSignalClass::Instance().toLog("OnboardTimeTick disconnected");
		//emit connect_signal("OnboardTimeTick(int, QDateTime)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::newPUPS)) {
		SRPCSignalClass::Instance().toLog("newPUPS disconnected");
		//emit connect_signal("newPUPS(int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::newBAOData)) {
		SRPCSignalClass::Instance().toLog("newBAOData disconnected");
		//emit connect_signal("newBAOData(QString, int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::BvStateChanged)) {
		SRPCSignalClass::Instance().toLog("BvStateChanged disconnected");
		//emit connect_signal("BvStateChanged(int)", false);
	}
	else
	if (signal == QMetaMethod::fromSignal(&RPC_monitor_SIGNAL_Object::tmChanged)) {
		SRPCSignalClass::Instance().toLog("tmChanged disconnected");
		//emit connect_signal("tmChanged(QVariantList)", false);
	}
}

void RPC_monitor_SIGNAL_Object::read_data()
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

			SRPCSignalClass::Instance().toLog("monitor new signal " + op_name);

			if (op_name == "toLogList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				emit toLogList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "toProtocolList(QVariantList)")
			{
				QVariantList message_list;
				tmp_stream >> message_list;
				emit toProtocolList(message_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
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
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "TpoDataError(QString)")
			{
				QString msg;
				tmp_stream >> msg;
				emit TpoDataError(msg);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "keepClientAlive(int&)")
			{
				int code;
				tmp_stream >> code;
				emit keepClientAlive(code);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QVariantList return_list;
				return_list << QVariant(code);
				tmp_stream2 << return_list;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "KSFound(int, int, QVariantList, int)")
			{
				int KS;
				tmp_stream >> KS;
				int chan;
				tmp_stream >> chan;
				QVariantList data;
				tmp_stream >> data;
				int os;
				tmp_stream >> os;
				emit KSFound(KS, chan, data, os);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "OnboardTimeTick(int, QDateTime)")
			{
				int tickId;
				tmp_stream >> tickId;
				QDateTime utcStamp;
				tmp_stream >> utcStamp;
				emit OnboardTimeTick(tickId, utcStamp);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "newPUPS(int)")
			{
				int pups;
				tmp_stream >> pups;
				emit newPUPS(pups);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "newBAOData(QString, int)")
			{
				QString name;
				tmp_stream >> name;
				int com_code;
				tmp_stream >> com_code;
				emit newBAOData(name, com_code);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "BvStateChanged(int)")
			{
				int state;
				tmp_stream >> state;
				emit BvStateChanged(state);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
			if (op_name == "tmChanged(QVariantList)")
			{
				QVariantList tm_list;
				tmp_stream >> tm_list;
				emit tmChanged(tm_list);
				QByteArray tmp_arr2;
				QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
				tmp_stream2 << op_name;
				QByteArray tmp_arr3;
				QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
				tmp_stream3 << tmp_arr2.size();
				_sock->write(tmp_arr3 + tmp_arr2);
				_sock->waitForBytesWritten(3000);
				SRPCSignalClass::Instance().toLog("monitor signal finished " + op_name);
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

void RPC_monitor_SLOT_Object::getPanelNames(QStringList& panel_list)
{
	QVariantList tmp_list;
	tmp_list << QVariant(panel_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getPanelNames");
	dynamic_call("getPanelNames(QStringList&)", tmp_list);
	panel_list = tmp_list.at(0).toStringList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getPanelNames");
}
void RPC_monitor_SLOT_Object::getLastError(QString& errstr)
{
	QVariantList tmp_list;
	tmp_list << QVariant(errstr);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getLastError");
	dynamic_call("getLastError(QString&)", tmp_list);
	errstr = tmp_list.at(0).toString();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getLastError");
}
void RPC_monitor_SLOT_Object::checkAlive()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call checkAlive");
	dynamic_call("checkAlive()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished checkAlive");
}
void RPC_monitor_SLOT_Object::setupOKsWatcher(bool activeFlag)
{
	QVariantList tmp_list;
	tmp_list << QVariant(activeFlag);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call setupOKsWatcher");
	dynamic_call("setupOKsWatcher(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished setupOKsWatcher");
}
void RPC_monitor_SLOT_Object::setupTPOWatcher(bool activeFlag)
{
	QVariantList tmp_list;
	tmp_list << QVariant(activeFlag);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call setupTPOWatcher");
	dynamic_call("setupTPOWatcher(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished setupTPOWatcher");
}
void RPC_monitor_SLOT_Object::getMArray_MBK04(QVariantList& outValues, const int arrayID, const double timeAt)
{
	QVariantList tmp_list;
	tmp_list << QVariant(outValues);
	tmp_list << QVariant(arrayID);
	tmp_list << QVariant(timeAt);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getMArray_MBK04");
	dynamic_call("getMArray_MBK04(QVariantList&, int, double)", tmp_list);
	outValues = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getMArray_MBK04");
}
void RPC_monitor_SLOT_Object::getMArray_MBK04_Full(QVariantList& outValues, const int arrayID, const double timeAt)
{
	QVariantList tmp_list;
	tmp_list << QVariant(outValues);
	tmp_list << QVariant(arrayID);
	tmp_list << QVariant(timeAt);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getMArray_MBK04_Full");
	dynamic_call("getMArray_MBK04_Full(QVariantList&, int, double)", tmp_list);
	outValues = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getMArray_MBK04_Full");
}
void RPC_monitor_SLOT_Object::getMArray_MKO(QVariantList& outValues, const int arrayID, const double timeAt)
{
	QVariantList tmp_list;
	tmp_list << QVariant(outValues);
	tmp_list << QVariant(arrayID);
	tmp_list << QVariant(timeAt);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getMArray_MKO");
	dynamic_call("getMArray_MKO(QVariantList&, int, double)", tmp_list);
	outValues = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getMArray_MKO");
}
void RPC_monitor_SLOT_Object::getOKs_MKO(QVariantList& outValues, const QVariantList& okIDs, const double timeAt)
{
	QVariantList tmp_list;
	tmp_list << QVariant(outValues);
	tmp_list << QVariant(okIDs);
	tmp_list << QVariant(timeAt);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getOKs_MKO");
	dynamic_call("getOKs_MKO(QVariantList&, QVariantList&, double)", tmp_list);
	outValues = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getOKs_MKO");
}
void RPC_monitor_SLOT_Object::getOKRawWord(int& outValue, const int& okId)
{
	QVariantList tmp_list;
	tmp_list << QVariant(outValue);
	tmp_list << QVariant(okId);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getOKRawWord");
	dynamic_call("getOKRawWord(int&, int&)", tmp_list);
	outValue = tmp_list.at(0).toInt();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getOKRawWord");
}
void RPC_monitor_SLOT_Object::reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove)
{
	QVariantList tmp_list;
	tmp_list << QVariant(oksToAdd);
	tmp_list << QVariant(oksToRemove);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call reconfigOKsWatcher");
	dynamic_call("reconfigOKsWatcher(QVariantList&, QVariantList&)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished reconfigOKsWatcher");
}
void RPC_monitor_SLOT_Object::reconfigMCAOkNPK(const QVariantList& oksToAdd, const QVariantList& oksToRemove, bool& result)
{
	QVariantList tmp_list;
	tmp_list << QVariant(oksToAdd);
	tmp_list << QVariant(oksToRemove);
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call reconfigMCAOkNPK");
	dynamic_call("reconfigMCAOkNPK(QVariantList&, QVariantList&, bool&)", tmp_list);
	result = tmp_list.at(2).toBool();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished reconfigMCAOkNPK");
}
void RPC_monitor_SLOT_Object::configMCANPK(const QVariantList& cmdToAdd, const QVariantList& cmdToRemove, bool& result)
{
	QVariantList tmp_list;
	tmp_list << QVariant(cmdToAdd);
	tmp_list << QVariant(cmdToRemove);
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call configMCANPK");
	dynamic_call("configMCANPK(QVariantList&, QVariantList&, bool&)", tmp_list);
	result = tmp_list.at(2).toBool();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished configMCANPK");
}
void RPC_monitor_SLOT_Object::setupMkoXChgWatch(int _line, int _addr, int _saddr, double _timeStart, double _timeEnd, double _waitTime, const QVariantList& _dataWords, bool _rxFlag, int _swd, int& xchgId)
{
	QVariantList tmp_list;
	tmp_list << QVariant(_line);
	tmp_list << QVariant(_addr);
	tmp_list << QVariant(_saddr);
	tmp_list << QVariant(_timeStart);
	tmp_list << QVariant(_timeEnd);
	tmp_list << QVariant(_waitTime);
	tmp_list << QVariant(_dataWords);
	tmp_list << QVariant(_rxFlag);
	tmp_list << QVariant(_swd);
	tmp_list << QVariant(xchgId);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call setupMkoXChgWatch");
	dynamic_call("setupMkoXChgWatch(int, int, int, double, double, double, QVariantList&, bool, int, int&)", tmp_list);
	xchgId = tmp_list.at(9).toInt();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished setupMkoXChgWatch");
}
void RPC_monitor_SLOT_Object::getMkoXChgMatchedMessages(int xchgId, bool& success, QVariantList& result)
{
	QVariantList tmp_list;
	tmp_list << QVariant(xchgId);
	tmp_list << QVariant(success);
	tmp_list << QVariant(result);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getMkoXChgMatchedMessages");
	dynamic_call("getMkoXChgMatchedMessages(int, bool&, QVariantList&)", tmp_list);
	success = tmp_list.at(1).toBool();
	result = tmp_list.at(2).toList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getMkoXChgMatchedMessages");
}
void RPC_monitor_SLOT_Object::terminateMkoXChgWatch(int xchgId, bool& success, int& outState)
{
	QVariantList tmp_list;
	tmp_list << QVariant(xchgId);
	tmp_list << QVariant(success);
	tmp_list << QVariant(outState);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call terminateMkoXChgWatch");
	dynamic_call("terminateMkoXChgWatch(int, bool&, int&)", tmp_list);
	success = tmp_list.at(1).toBool();
	outState = tmp_list.at(2).toInt();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished terminateMkoXChgWatch");
}
void RPC_monitor_SLOT_Object::getXChgState(int id, int& state)
{
	QVariantList tmp_list;
	tmp_list << QVariant(id);
	tmp_list << QVariant(state);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getXChgState");
	dynamic_call("getXChgState(int, int&)", tmp_list);
	state = tmp_list.at(1).toInt();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getXChgState");
}
void RPC_monitor_SLOT_Object::timeStamp(QString& tim_str)
{
	QVariantList tmp_list;
	tmp_list << QVariant(tim_str);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call timeStamp");
	dynamic_call("timeStamp(QString&)", tmp_list);
	tim_str = tmp_list.at(0).toString();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished timeStamp");
}
double RPC_monitor_SLOT_Object::getTBV()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getTBV");
	dynamic_call("getTBV()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getTBV");
	return res.toDouble();
}
QDateTime RPC_monitor_SLOT_Object::getUTC()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getUTC");
	dynamic_call("getUTC()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getUTC");
	return res.toDateTime();
}
QVariantList RPC_monitor_SLOT_Object::getCBKConfig()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getCBKConfig");
	dynamic_call("getCBKConfig()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getCBKConfig");
	return res.toList();
}
void RPC_monitor_SLOT_Object::set_awaited_ks(int KS)
{
	QVariantList tmp_list;
	tmp_list << QVariant(KS);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call set_awaited_ks");
	dynamic_call("set_awaited_ks(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished set_awaited_ks");
}
void RPC_monitor_SLOT_Object::clear_awaited_ks(int KS)
{
	QVariantList tmp_list;
	tmp_list << QVariant(KS);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call clear_awaited_ks");
	dynamic_call("clear_awaited_ks(int)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished clear_awaited_ks");
}
void RPC_monitor_SLOT_Object::set_spobu_timer_active(bool flag)
{
	QVariantList tmp_list;
	tmp_list << QVariant(flag);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call set_spobu_timer_active");
	dynamic_call("set_spobu_timer_active(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished set_spobu_timer_active");
}
void RPC_monitor_SLOT_Object::resetOnboardTimeTracker()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call resetOnboardTimeTracker");
	dynamic_call("resetOnboardTimeTracker()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished resetOnboardTimeTracker");
}
bool RPC_monitor_SLOT_Object::startCyclogram(const QString& fname, const QVariantList& stepsToRun)
{
	QVariantList tmp_list;
	tmp_list << QVariant(fname);
	tmp_list << QVariant(stepsToRun);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call startCyclogram");
	dynamic_call("startCyclogram(QString&, QVariantList&)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished startCyclogram");
	return res.toBool();
}
bool RPC_monitor_SLOT_Object::stopCyclogram()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call stopCyclogram");
	dynamic_call("stopCyclogram()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished stopCyclogram");
	return res.toBool();
}
bool RPC_monitor_SLOT_Object::isRunningCyclogram()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call isRunningCyclogram");
	dynamic_call("isRunningCyclogram()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished isRunningCyclogram");
	return res.toBool();
}
bool RPC_monitor_SLOT_Object::getCyclogramResult(QVariantList& messages)
{
	QVariantList tmp_list;
	tmp_list << QVariant(messages);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getCyclogramResult");
	dynamic_call("getCyclogramResult(QVariantList&)", tmp_list);
	messages = tmp_list.at(0).toList();
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getCyclogramResult");
	return res.toBool();
}
bool RPC_monitor_SLOT_Object::getCyclogramStepsState(const QVariantList& steps)
{
	QVariantList tmp_list;
	tmp_list << QVariant(steps);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getCyclogramStepsState");
	dynamic_call("getCyclogramStepsState(QVariantList&)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getCyclogramStepsState");
	return res.toBool();
}
bool RPC_monitor_SLOT_Object::getCyclogramDeviceState(const QString& device)
{
	QVariantList tmp_list;
	tmp_list << QVariant(device);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call getCyclogramDeviceState");
	dynamic_call("getCyclogramDeviceState(QString&)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished getCyclogramDeviceState");
	return res.toBool();
}
void RPC_monitor_SLOT_Object::reset_monitor()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call reset_monitor");
	dynamic_call("reset_monitor()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished reset_monitor");
}
void RPC_monitor_SLOT_Object::setBAOFlags(bool flag, bool warm)
{
	QVariantList tmp_list;
	tmp_list << QVariant(flag);
	tmp_list << QVariant(warm);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call setBAOFlags");
	dynamic_call("setBAOFlags(bool, bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished setBAOFlags");
}
void RPC_monitor_SLOT_Object::setBAOType(bool bao_type)
{
	QVariantList tmp_list;
	tmp_list << QVariant(bao_type);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call setBAOType");
	dynamic_call("setBAOType(bool)", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished setBAOType");
}

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

double RPC_monitor_SLOT_Object::TBV()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call TBV");
	dynamic_call("TBV()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished TBV");
	return res.toDouble();
}
QDateTime RPC_monitor_SLOT_Object::UTC()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call UTC");
	dynamic_call("UTC()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished UTC");
	return res.toDateTime();
}
QVariantList RPC_monitor_SLOT_Object::CBK_CONF()
{
	QVariantList tmp_list;
	SRPCSignalClass::Instance().toLog("monitor dynamic_call CBK_CONF");
	dynamic_call("CBK_CONF()", tmp_list);
	SRPCSignalClass::Instance().toLog("monitor dynamic_call finished CBK_CONF");
	return res.toList();
}
