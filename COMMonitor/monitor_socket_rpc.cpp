	#include "monitor_socket_rpc.h"

int monitor_Socket_RPC_SLOT_Object::obj_num = 0;
int monitor_Socket_RPC_SIGNAL_Object::obj_num = 0;
int monitor_Socket_RPC_SIGNAL_Object::call_number = 0;
int monitor_Socket_RPC_SLOT_Thread::obj_num = 0;

	monitor_Socket_RPC_SIGNAL_Thread::monitor_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("monitor_Socket_RPC_SIGNAL_Thread");
	}

	void monitor_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new monitor_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("monitor signal thread started");
		exec();
	}

	monitor_Socket_RPC_SIGNAL_Server::monitor_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void monitor_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("monitor signal client connected");
		std::shared_ptr<monitor_Socket_RPC_SIGNAL_Object> tmp_obj(new monitor_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	monitor_Socket_RPC_SLOT_Server_Thread::monitor_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	monitor_Socket_RPC_SLOT_Server::monitor_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MonAppl* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void monitor_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new monitor_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("monitor slot thread started");
		exec();
	}

	void monitor_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<monitor_Socket_RPC_SLOT_Object>(new monitor_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	monitor_Socket_RPC_SLOT_Thread::monitor_Socket_RPC_SLOT_Thread(MonAppl* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("monitor_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void monitor_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("monitor slot client connected");
		std::shared_ptr<monitor_Socket_RPC_SLOT_Thread> tmp_obj(new monitor_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	monitor_Socket_RPC_SLOT_Object::monitor_Socket_RPC_SLOT_Object(MonAppl* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("monitor_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &monitor_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["getPanelNames(QStringList&)"] = &monitor_Socket_RPC_SLOT_Object::getPanelNames;
		operators_map["getLastError(QString&)"] = &monitor_Socket_RPC_SLOT_Object::getLastError;
		operators_map["checkAlive()"] = &monitor_Socket_RPC_SLOT_Object::checkAlive;
		operators_map["setupOKsWatcher(bool)"] = &monitor_Socket_RPC_SLOT_Object::setupOKsWatcher;
		operators_map["setupTPOWatcher(bool)"] = &monitor_Socket_RPC_SLOT_Object::setupTPOWatcher;
		operators_map["getMArray_MBK04(QVariantList&, int, double)"] = &monitor_Socket_RPC_SLOT_Object::getMArray_MBK04;
		operators_map["getMArray_MBK04_Full(QVariantList&, int, double)"] = &monitor_Socket_RPC_SLOT_Object::getMArray_MBK04_Full;
		operators_map["getMArray_MKO(QVariantList&, int, double)"] = &monitor_Socket_RPC_SLOT_Object::getMArray_MKO;
		operators_map["getOKs_MKO(QVariantList&, QVariantList&, double)"] = &monitor_Socket_RPC_SLOT_Object::getOKs_MKO;
		operators_map["getOKRawWord(int&, int&)"] = &monitor_Socket_RPC_SLOT_Object::getOKRawWord;
		operators_map["reconfigOKsWatcher(QVariantList&, QVariantList&)"] = &monitor_Socket_RPC_SLOT_Object::reconfigOKsWatcher;
		operators_map["reconfigMCAOkNPK(QVariantList&, QVariantList&, bool&)"] = &monitor_Socket_RPC_SLOT_Object::reconfigMCAOkNPK;
		operators_map["configMCANPK(QVariantList&, QVariantList&, bool&)"] = &monitor_Socket_RPC_SLOT_Object::configMCANPK;
		operators_map["setupMkoXChgWatch(int, int, int, double, double, double, QVariantList&, bool, int, int&)"] = &monitor_Socket_RPC_SLOT_Object::setupMkoXChgWatch;
		operators_map["getMkoXChgMatchedMessages(int, bool&, QVariantList&)"] = &monitor_Socket_RPC_SLOT_Object::getMkoXChgMatchedMessages;
		operators_map["terminateMkoXChgWatch(int, bool&, int&)"] = &monitor_Socket_RPC_SLOT_Object::terminateMkoXChgWatch;
		operators_map["getXChgState(int, int&)"] = &monitor_Socket_RPC_SLOT_Object::getXChgState;
		operators_map["timeStamp(QString&)"] = &monitor_Socket_RPC_SLOT_Object::timeStamp;
		operators_map["getTBV()"] = &monitor_Socket_RPC_SLOT_Object::getTBV;
		operators_map["getUTC()"] = &monitor_Socket_RPC_SLOT_Object::getUTC;
		operators_map["getCBKConfig()"] = &monitor_Socket_RPC_SLOT_Object::getCBKConfig;
		operators_map["set_awaited_ks(int)"] = &monitor_Socket_RPC_SLOT_Object::set_awaited_ks;
		operators_map["clear_awaited_ks(int)"] = &monitor_Socket_RPC_SLOT_Object::clear_awaited_ks;
		operators_map["set_spobu_timer_active(bool)"] = &monitor_Socket_RPC_SLOT_Object::set_spobu_timer_active;
		operators_map["resetOnboardTimeTracker()"] = &monitor_Socket_RPC_SLOT_Object::resetOnboardTimeTracker;
		operators_map["startCyclogram(QString&, QVariantList&)"] = &monitor_Socket_RPC_SLOT_Object::startCyclogram;
		operators_map["stopCyclogram()"] = &monitor_Socket_RPC_SLOT_Object::stopCyclogram;
		operators_map["isRunningCyclogram()"] = &monitor_Socket_RPC_SLOT_Object::isRunningCyclogram;
		operators_map["getCyclogramResult(QVariantList&)"] = &monitor_Socket_RPC_SLOT_Object::getCyclogramResult;
		operators_map["getCyclogramStepsState(QVariantList&)"] = &monitor_Socket_RPC_SLOT_Object::getCyclogramStepsState;
		operators_map["getCyclogramDeviceState(QString&)"] = &monitor_Socket_RPC_SLOT_Object::getCyclogramDeviceState;
		operators_map["reset_monitor()"] = &monitor_Socket_RPC_SLOT_Object::reset_monitor;
		operators_map["setBAOFlags(bool, bool)"] = &monitor_Socket_RPC_SLOT_Object::setBAOFlags;
		operators_map["setBAOType(bool)"] = &monitor_Socket_RPC_SLOT_Object::setBAOType;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["TBV()"] = &monitor_Socket_RPC_SLOT_Object::TBV;
		operators_map["UTC()"] = &monitor_Socket_RPC_SLOT_Object::UTC;
		operators_map["CBK_CONF()"] = &monitor_Socket_RPC_SLOT_Object::CBK_CONF;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	monitor_Socket_RPC_SIGNAL_Object::monitor_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("monitor_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void monitor_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void monitor_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void monitor_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void monitor_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(toLogList(QVariantList)), this, SLOT(toLogList(QVariantList)));
		disconnect(app, SIGNAL(toProtocolList(QVariantList)), this, SLOT(toProtocolList(QVariantList)));
		disconnect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)));
		disconnect(app, SIGNAL(TpoDataError(QString)), this, SLOT(TpoDataError(QString)));
		disconnect(app, SIGNAL(keepClientAlive(int&)), this, SLOT(keepClientAlive(int&)));
		disconnect(app, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(KSFound(int, int, QVariantList, int)));
		disconnect(app, SIGNAL(OnboardTimeTick(int, QDateTime)), this, SLOT(OnboardTimeTick(int, QDateTime)));
		disconnect(app, SIGNAL(newPUPS(int)), this, SLOT(newPUPS(int)));
		disconnect(app, SIGNAL(newBAOData(QString, int)), this, SLOT(newBAOData(QString, int)));
		disconnect(app, SIGNAL(BvStateChanged(int)), this, SLOT(BvStateChanged(int)));
		disconnect(app, SIGNAL(tmChanged(QVariantList)), this, SLOT(tmChanged(QVariantList)));
	}
	void monitor_Socket_RPC_SIGNAL_Object::set_app(MonAppl* _app)
	{
		app = _app;
		connect(app, SIGNAL(toLogList(QVariantList)), this, SLOT(toLogList(QVariantList)), Qt::DirectConnection);
		data_map.insert("toLogList(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toProtocolList(QVariantList)), this, SLOT(toProtocolList(QVariantList)), Qt::DirectConnection);
		data_map.insert("toProtocolList(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)), Qt::DirectConnection);
		data_map.insert("NPKError(int, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(TpoDataError(QString)), this, SLOT(TpoDataError(QString)), Qt::DirectConnection);
		data_map.insert("TpoDataError(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepClientAlive(int&)), this, SLOT(keepClientAlive(int&)), Qt::DirectConnection);
		data_map.insert("keepClientAlive(int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
		data_map.insert("KSFound(int, int, QVariantList, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(OnboardTimeTick(int, QDateTime)), this, SLOT(OnboardTimeTick(int, QDateTime)), Qt::DirectConnection);
		data_map.insert("OnboardTimeTick(int, QDateTime)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(newPUPS(int)), this, SLOT(newPUPS(int)), Qt::DirectConnection);
		data_map.insert("newPUPS(int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(newBAOData(QString, int)), this, SLOT(newBAOData(QString, int)), Qt::DirectConnection);
		data_map.insert("newBAOData(QString, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(BvStateChanged(int)), this, SLOT(BvStateChanged(int)), Qt::DirectConnection);
		data_map.insert("BvStateChanged(int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(tmChanged(QVariantList)), this, SLOT(tmChanged(QVariantList)), Qt::DirectConnection);
		data_map.insert("tmChanged(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void monitor_Socket_RPC_SLOT_Object::read_data()
	{
		//LARGE_INTEGER _freq;
		//LARGE_INTEGER tmp1;
		//LARGE_INTEGER tmp2;
		int tmp_size;
		int tmp_bytes = rpc_socket->bytesAvailable();
		if (tmp_bytes < 4)
			return;
		QByteArray tmp_size_arr = rpc_socket->read(4);
		QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
		tmp_size_stream >> tmp_size;
		while (1)
		{
			tmp_bytes = rpc_socket->bytesAvailable();
			if (tmp_bytes >= tmp_size)
			break;
			rpc_socket->waitForReadyRead(500);
		}
		SRPCSignalClass::Instance().toLog(QString(" %1 new data %2 bytes").arg(objectName()).arg(tmp_size));
		QByteArray tmp_arr = rpc_socket->read(tmp_size);
		QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
		int call_n;
		tmp_stream >> call_n;
		QString op_name;
		tmp_stream >> op_name;
		SRPCSignalClass::Instance().toLog(QString("%1 op_name %2 call_n %3").arg(objectName()).arg(op_name).arg(call_n));
		OPERATORS_MAP::iterator op_itr = operators_map.find(op_name);
		QVariant res = 1;
		with_return = false;
		QVariantList var_list;
		tmp_stream >> var_list;
		if (op_itr != operators_map.end())
			res = (this->*op_itr.value())(var_list);
		//QueryPerformanceCounter(&tmp2);
		//double tmp_time = (tmp2.QuadPart-tmp1.QuadPart)*1e6/_freq.QuadPart;
		//qDebug() << tmp_time;
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		if (!with_return)
		{
			tmp_stream2 << QString("response");
			tmp_stream2 << res;
		}
		else
		{
			tmp_stream2 << QString("response_return");
			tmp_stream2 << res;
			tmp_stream2 << var_list;
		}
		QByteArray tmp_arr3;
		QDataStream tmp_stream3(&tmp_arr3, QIODevice::WriteOnly);
		tmp_stream3 << tmp_arr2.size();
		rpc_socket->write(tmp_arr3+tmp_arr2);
		for (int i = 0; i<3; ++i)
		{
			if (rpc_socket->waitForBytesWritten(3000))
				break; 
			else
				SRPCSignalClass::Instance().toLog(QString(" == == == == == == == == == == == == == = %1 response wait failed %2").arg(objectName()).arg(rpc_socket->errorString()));
		}
		SRPCSignalClass::Instance().toLog(QString(" %1 %2 call_n %3 response sent %4 %5 %6").arg(objectName()).arg(op_name).arg(call_n).arg(tmp_arr2.size()).arg(tmp_arr3.size()).arg(tmp_arr3.data())); 
	}

	void monitor_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void monitor_Socket_RPC_SIGNAL_Object::read_data()
	{
		int tmp_size;
		while (rpc_socket->bytesAvailable())
		{
			int tmp_bytes = rpc_socket->bytesAvailable();
			while (tmp_bytes < 4)
			{
				rpc_socket->waitForReadyRead(100);
				tmp_bytes = rpc_socket->bytesAvailable();
			}
			QByteArray tmp_size_arr = rpc_socket->read(4);
			QDataStream tmp_size_stream(&tmp_size_arr, QIODevice::ReadOnly);
			tmp_size_stream >> tmp_size;
			while (1)
			{
				tmp_bytes = rpc_socket->bytesAvailable();
				if (tmp_bytes >= tmp_size)
					break;
				rpc_socket->waitForReadyRead(100);
			}
			QByteArray tmp_arr = rpc_socket->read(tmp_size);
			QDataStream tmp_stream(&tmp_arr, QIODevice::ReadOnly);
			QVariantList signal_data;
			QString signal_name;
			tmp_stream >> signal_name;
			if (signal_name == "connect")
			{
				tmp_stream >> signal_name;
				if (!data_map.contains(signal_name))
					return;
				SRPCSignalClass::Instance().toLog(QString("%1 connect signal %2").arg(objectName()).arg(signal_name));
				data_map[signal_name]->signal_needed = true;
			}
			else
			if (signal_name == "disconnect")
			{
				tmp_stream >> signal_name;
				if (!data_map.contains(signal_name))
					return;
				SRPCSignalClass::Instance().toLog(QString("%1 disconnect signal %2").arg(objectName()).arg(signal_name));
				data_map[signal_name]->signal_needed = false;
			}
			else
			{
				if (!data_map.contains(signal_name))
					return;
				auto& descriptor = *data_map[signal_name].get();
				SRPCSignalClass::Instance().toLog(QString("%1 signal %2 received data").arg(objectName()).arg(signal_name));
				if (signal_name.toLocal8Bit().size() != tmp_size)
					tmp_stream >> signal_data;
				descriptor.signal_data = signal_data;
//				data_map[signal_name]->cond.wakeAll();
				descriptor.mutex.unlock();
			}
		}
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	void monitor_Socket_RPC_SIGNAL_Object::toLogList(QVariantList message_list)
	{
		auto& descriptor = *data_map["toLogList(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLogList(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLogList  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message_list;
		SRPCSignalClass::Instance().toLog(QString("toLogList  call_number %2 message_list =  %1").arg(RPCSignalClass::QVariantToString(message_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogList sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogList finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::toProtocolList(QVariantList message_list)
	{
		auto& descriptor = *data_map["toProtocolList(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toProtocolList(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toProtocolList  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message_list;
		SRPCSignalClass::Instance().toLog(QString("toProtocolList  call_number %2 message_list =  %1").arg(RPCSignalClass::QVariantToString(message_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocolList sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocolList finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::NPKError(int code, QString msg)
	{
		auto& descriptor = *data_map["NPKError(int, QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("NPKError(int, QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal NPKError  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << code;
		SRPCSignalClass::Instance().toLog(QString("NPKError  call_number %2 code =  %1").arg(RPCSignalClass::QVariantToString(code)).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("NPKError  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal NPKError sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal NPKError finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::TpoDataError(QString msg)
	{
		auto& descriptor = *data_map["TpoDataError(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("TpoDataError(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal TpoDataError  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("TpoDataError  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal TpoDataError sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal TpoDataError finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::keepClientAlive(int& code)
	{
		auto& descriptor = *data_map["keepClientAlive(int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("keepClientAlive(int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal keepClientAlive  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << code;
		SRPCSignalClass::Instance().toLog(QString("keepClientAlive  call_number %2 code =  %1").arg(RPCSignalClass::QVariantToString(code)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal keepClientAlive sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		code = data_map["keepClientAlive(int&)"]->signal_data.at(0).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal keepClientAlive finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::KSFound(int KS, int chan, QVariantList data, int os)
	{
		auto& descriptor = *data_map["KSFound(int, int, QVariantList, int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("KSFound(int, int, QVariantList, int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal KSFound  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << KS;
		SRPCSignalClass::Instance().toLog(QString("KSFound  call_number %2 KS =  %1").arg(RPCSignalClass::QVariantToString(KS)).arg(call_number));
		tmp_stream << chan;
		SRPCSignalClass::Instance().toLog(QString("KSFound  call_number %2 chan =  %1").arg(RPCSignalClass::QVariantToString(chan)).arg(call_number));
		tmp_stream << data;
		SRPCSignalClass::Instance().toLog(QString("KSFound  call_number %2 data =  %1").arg(RPCSignalClass::QVariantToString(data)).arg(call_number));
		tmp_stream << os;
		SRPCSignalClass::Instance().toLog(QString("KSFound  call_number %2 os =  %1").arg(RPCSignalClass::QVariantToString(os)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal KSFound sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal KSFound finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::OnboardTimeTick(int tickId, QDateTime utcStamp)
	{
		auto& descriptor = *data_map["OnboardTimeTick(int, QDateTime)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("OnboardTimeTick(int, QDateTime)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal OnboardTimeTick  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << tickId;
		SRPCSignalClass::Instance().toLog(QString("OnboardTimeTick  call_number %2 tickId =  %1").arg(RPCSignalClass::QVariantToString(tickId)).arg(call_number));
		tmp_stream << utcStamp;
		SRPCSignalClass::Instance().toLog(QString("OnboardTimeTick  call_number %2 utcStamp =  %1").arg(RPCSignalClass::QVariantToString(utcStamp)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal OnboardTimeTick sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal OnboardTimeTick finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::newPUPS(int pups)
	{
		auto& descriptor = *data_map["newPUPS(int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("newPUPS(int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal newPUPS  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << pups;
		SRPCSignalClass::Instance().toLog(QString("newPUPS  call_number %2 pups =  %1").arg(RPCSignalClass::QVariantToString(pups)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal newPUPS sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal newPUPS finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::newBAOData(QString name, int com_code)
	{
		auto& descriptor = *data_map["newBAOData(QString, int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("newBAOData(QString, int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal newBAOData  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << name;
		SRPCSignalClass::Instance().toLog(QString("newBAOData  call_number %2 name =  %1").arg(RPCSignalClass::QVariantToString(name)).arg(call_number));
		tmp_stream << com_code;
		SRPCSignalClass::Instance().toLog(QString("newBAOData  call_number %2 com_code =  %1").arg(RPCSignalClass::QVariantToString(com_code)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal newBAOData sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal newBAOData finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::BvStateChanged(int state)
	{
		auto& descriptor = *data_map["BvStateChanged(int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("BvStateChanged(int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal BvStateChanged  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << state;
		SRPCSignalClass::Instance().toLog(QString("BvStateChanged  call_number %2 state =  %1").arg(RPCSignalClass::QVariantToString(state)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal BvStateChanged sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal BvStateChanged finished").arg(objectName()));
	}
	void monitor_Socket_RPC_SIGNAL_Object::tmChanged(QVariantList tm_list)
	{
		auto& descriptor = *data_map["tmChanged(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("tmChanged(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal tmChanged  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << tm_list;
		SRPCSignalClass::Instance().toLog(QString("tmChanged  call_number %2 tm_list =  %1").arg(RPCSignalClass::QVariantToString(tm_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal tmChanged sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal tmChanged finished").arg(objectName()));
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant monitor_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant monitor_Socket_RPC_SLOT_Object::getPanelNames(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QStringList panel_list = _values.at(0).value<QStringList>();
			app->getPanelNames(panel_list);
			_values[0] = panel_list;
			SRPCSignalClass::Instance().toLog(QString("%1 panel_list = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getLastError(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString errstr = _values.at(0).value<QString>();
			app->getLastError(errstr);
			_values[0] = errstr;
			SRPCSignalClass::Instance().toLog(QString("%1 errstr = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::checkAlive(QVariantList& _values)
	{
		try
		{
			app->checkAlive();
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::setupOKsWatcher(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool activeFlag = _values.at(0).value<bool>();
			app->setupOKsWatcher(activeFlag);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::setupTPOWatcher(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool activeFlag = _values.at(0).value<bool>();
			app->setupTPOWatcher(activeFlag);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getMArray_MBK04(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList outValues = _values.at(0).value<QVariantList>();
			int arrayID = _values.at(1).value<int>();
			double timeAt = _values.at(2).value<double>();
			app->getMArray_MBK04(outValues, arrayID, timeAt);
			_values[0] = outValues;
			SRPCSignalClass::Instance().toLog(QString("%1 outValues = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getMArray_MBK04_Full(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList outValues = _values.at(0).value<QVariantList>();
			int arrayID = _values.at(1).value<int>();
			double timeAt = _values.at(2).value<double>();
			app->getMArray_MBK04_Full(outValues, arrayID, timeAt);
			_values[0] = outValues;
			SRPCSignalClass::Instance().toLog(QString("%1 outValues = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getMArray_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList outValues = _values.at(0).value<QVariantList>();
			int arrayID = _values.at(1).value<int>();
			double timeAt = _values.at(2).value<double>();
			app->getMArray_MKO(outValues, arrayID, timeAt);
			_values[0] = outValues;
			SRPCSignalClass::Instance().toLog(QString("%1 outValues = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getOKs_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList outValues = _values.at(0).value<QVariantList>();
			QVariantList okIDs = _values.at(1).value<QVariantList>();
			double timeAt = _values.at(2).value<double>();
			app->getOKs_MKO(outValues, okIDs, timeAt);
			_values[0] = outValues;
			SRPCSignalClass::Instance().toLog(QString("%1 outValues = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = okIDs;
			SRPCSignalClass::Instance().toLog(QString("%1 okIDs = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getOKRawWord(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int outValue = _values.at(0).value<int>();
			int okId = _values.at(1).value<int>();
			app->getOKRawWord(outValue, okId);
			_values[0] = outValue;
			SRPCSignalClass::Instance().toLog(QString("%1 outValue = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = okId;
			SRPCSignalClass::Instance().toLog(QString("%1 okId = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::reconfigOKsWatcher(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList oksToAdd = _values.at(0).value<QVariantList>();
			QVariantList oksToRemove = _values.at(1).value<QVariantList>();
			app->reconfigOKsWatcher(oksToAdd, oksToRemove);
			_values[0] = oksToAdd;
			SRPCSignalClass::Instance().toLog(QString("%1 oksToAdd = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = oksToRemove;
			SRPCSignalClass::Instance().toLog(QString("%1 oksToRemove = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::reconfigMCAOkNPK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList oksToAdd = _values.at(0).value<QVariantList>();
			QVariantList oksToRemove = _values.at(1).value<QVariantList>();
			bool result = _values.at(2).value<bool>();
			app->reconfigMCAOkNPK(oksToAdd, oksToRemove, result);
			_values[0] = oksToAdd;
			SRPCSignalClass::Instance().toLog(QString("%1 oksToAdd = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = oksToRemove;
			SRPCSignalClass::Instance().toLog(QString("%1 oksToRemove = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			_values[2] = result;
			SRPCSignalClass::Instance().toLog(QString("%1 result = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::configMCANPK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList cmdToAdd = _values.at(0).value<QVariantList>();
			QVariantList cmdToRemove = _values.at(1).value<QVariantList>();
			bool result = _values.at(2).value<bool>();
			app->configMCANPK(cmdToAdd, cmdToRemove, result);
			_values[0] = cmdToAdd;
			SRPCSignalClass::Instance().toLog(QString("%1 cmdToAdd = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = cmdToRemove;
			SRPCSignalClass::Instance().toLog(QString("%1 cmdToRemove = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			_values[2] = result;
			SRPCSignalClass::Instance().toLog(QString("%1 result = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::setupMkoXChgWatch(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _line = _values.at(0).value<int>();
			int _addr = _values.at(1).value<int>();
			int _saddr = _values.at(2).value<int>();
			double _timeStart = _values.at(3).value<double>();
			double _timeEnd = _values.at(4).value<double>();
			double _waitTime = _values.at(5).value<double>();
			QVariantList _dataWords = _values.at(6).value<QVariantList>();
			bool _rxFlag = _values.at(7).value<bool>();
			int _swd = _values.at(8).value<int>();
			int xchgId = _values.at(9).value<int>();
			app->setupMkoXChgWatch(_line, _addr, _saddr, _timeStart, _timeEnd, _waitTime, _dataWords, _rxFlag, _swd, xchgId);
			_values[6] = _dataWords;
			SRPCSignalClass::Instance().toLog(QString("%1 _dataWords = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[6])));
			_values[9] = xchgId;
			SRPCSignalClass::Instance().toLog(QString("%1 xchgId = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[9])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getMkoXChgMatchedMessages(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int xchgId = _values.at(0).value<int>();
			bool success = _values.at(1).value<bool>();
			QVariantList result = _values.at(2).value<QVariantList>();
			app->getMkoXChgMatchedMessages(xchgId, success, result);
			_values[1] = success;
			SRPCSignalClass::Instance().toLog(QString("%1 success = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			_values[2] = result;
			SRPCSignalClass::Instance().toLog(QString("%1 result = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::terminateMkoXChgWatch(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int xchgId = _values.at(0).value<int>();
			bool success = _values.at(1).value<bool>();
			int outState = _values.at(2).value<int>();
			app->terminateMkoXChgWatch(xchgId, success, outState);
			_values[1] = success;
			SRPCSignalClass::Instance().toLog(QString("%1 success = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			_values[2] = outState;
			SRPCSignalClass::Instance().toLog(QString("%1 outState = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[2])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getXChgState(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int id = _values.at(0).value<int>();
			int state = _values.at(1).value<int>();
			app->getXChgState(id, state);
			_values[1] = state;
			SRPCSignalClass::Instance().toLog(QString("%1 state = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::timeStamp(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString tim_str = _values.at(0).value<QString>();
			app->timeStamp(tim_str);
			_values[0] = tim_str;
			SRPCSignalClass::Instance().toLog(QString("%1 tim_str = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getTBV(QVariantList& _values)
	{
		try
		{
			double res = app->getTBV();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 0.0;
		}
		catch(...)
		{
			return 0.0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getUTC(QVariantList& _values)
	{
		try
		{
			QDateTime res = app->getUTC();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return QDateTime();
		}
		catch(...)
		{
			return QDateTime();
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getCBKConfig(QVariantList& _values)
	{
		try
		{
			QVariantList res = app->getCBKConfig();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return QVariantList();
		}
		catch(...)
		{
			return QVariantList();
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::set_awaited_ks(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KS = _values.at(0).value<int>();
			app->set_awaited_ks(KS);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::clear_awaited_ks(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KS = _values.at(0).value<int>();
			app->clear_awaited_ks(KS);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::set_spobu_timer_active(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool flag = _values.at(0).value<bool>();
			app->set_spobu_timer_active(flag);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::resetOnboardTimeTracker(QVariantList& _values)
	{
		try
		{
			app->resetOnboardTimeTracker();
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::startCyclogram(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString fname = _values.at(0).value<QString>();
			QVariantList stepsToRun = _values.at(1).value<QVariantList>();
			bool res = app->startCyclogram(fname, stepsToRun);
			_values[0] = fname;
			SRPCSignalClass::Instance().toLog(QString("%1 fname = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = stepsToRun;
			SRPCSignalClass::Instance().toLog(QString("%1 stepsToRun = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return false;
		}
		catch(...)
		{
			return false;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::stopCyclogram(QVariantList& _values)
	{
		try
		{
			bool res = app->stopCyclogram();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return false;
		}
		catch(...)
		{
			return false;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::isRunningCyclogram(QVariantList& _values)
	{
		try
		{
			bool res = app->isRunningCyclogram();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return false;
		}
		catch(...)
		{
			return false;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getCyclogramResult(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList messages = _values.at(0).value<QVariantList>();
			bool res = app->getCyclogramResult(messages);
			_values[0] = messages;
			SRPCSignalClass::Instance().toLog(QString("%1 messages = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return false;
		}
		catch(...)
		{
			return false;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getCyclogramStepsState(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList steps = _values.at(0).value<QVariantList>();
			bool res = app->getCyclogramStepsState(steps);
			_values[0] = steps;
			SRPCSignalClass::Instance().toLog(QString("%1 steps = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return false;
		}
		catch(...)
		{
			return false;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::getCyclogramDeviceState(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString device = _values.at(0).value<QString>();
			bool res = app->getCyclogramDeviceState(device);
			_values[0] = device;
			SRPCSignalClass::Instance().toLog(QString("%1 device = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return false;
		}
		catch(...)
		{
			return false;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::reset_monitor(QVariantList& _values)
	{
		try
		{
			app->reset_monitor();
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::setBAOFlags(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool flag = _values.at(0).value<bool>();
			bool warm = _values.at(1).value<bool>();
			app->setBAOFlags(flag, warm);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
	QVariant monitor_Socket_RPC_SLOT_Object::setBAOType(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			bool bao_type = _values.at(0).value<bool>();
			app->setBAOType(bao_type);
			return 0;
		}
		catch(const std::exception &)
		{
			return 0;
		}
		catch(...)
		{
			return 0;
		}
	}
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
	QVariant monitor_Socket_RPC_SLOT_Object::TBV(QVariantList& _values)
	{
		return app->getTBV();
	}
	QVariant monitor_Socket_RPC_SLOT_Object::UTC(QVariantList& _values)
	{
		return app->getUTC();
	}
	QVariant monitor_Socket_RPC_SLOT_Object::CBK_CONF(QVariantList& _values)
	{
		return app->getCBKConfig();
	}

