	#include "bkoi2_socket_rpc.h"

int bkoi2_Socket_RPC_SLOT_Object::obj_num = 0;
int bkoi2_Socket_RPC_SIGNAL_Object::obj_num = 0;
int bkoi2_Socket_RPC_SIGNAL_Object::call_number = 0;
int bkoi2_Socket_RPC_SLOT_Thread::obj_num = 0;

	bkoi2_Socket_RPC_SIGNAL_Thread::bkoi2_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("bkoi2_Socket_RPC_SIGNAL_Thread");
	}

	void bkoi2_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new bkoi2_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("bkoi2 signal thread started");
		exec();
	}

	bkoi2_Socket_RPC_SIGNAL_Server::bkoi2_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void bkoi2_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("bkoi2 signal client connected");
		std::shared_ptr<bkoi2_Socket_RPC_SIGNAL_Object> tmp_obj(new bkoi2_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	bkoi2_Socket_RPC_SLOT_Server_Thread::bkoi2_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	bkoi2_Socket_RPC_SLOT_Server::bkoi2_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void bkoi2_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new bkoi2_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("bkoi2 slot thread started");
		exec();
	}

	void bkoi2_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<bkoi2_Socket_RPC_SLOT_Object>(new bkoi2_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	bkoi2_Socket_RPC_SLOT_Thread::bkoi2_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("bkoi2_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void bkoi2_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("bkoi2 slot client connected");
		std::shared_ptr<bkoi2_Socket_RPC_SLOT_Thread> tmp_obj(new bkoi2_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	bkoi2_Socket_RPC_SLOT_Object::bkoi2_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("bkoi2_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &bkoi2_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["stopWorking()"] = &bkoi2_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &bkoi2_Socket_RPC_SLOT_Object::is_alive;
		operators_map["keepClientAlive(int&)"] = &bkoi2_Socket_RPC_SLOT_Object::keepClientAlive;
		operators_map["time_stamp()"] = &bkoi2_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["toProtocol(QString&)"] = &bkoi2_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["toLog(QString&)"] = &bkoi2_Socket_RPC_SLOT_Object::toLog;
		operators_map["changeStatusFunc(QString, QString)"] = &bkoi2_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["TestModules(QVariantList)"] = &bkoi2_Socket_RPC_SLOT_Object::TestModules;
		operators_map["SetDepModules(QVariantList)"] = &bkoi2_Socket_RPC_SLOT_Object::SetDepModules;
		operators_map["ReconfigModules(QVariantList)"] = &bkoi2_Socket_RPC_SLOT_Object::ReconfigModules;
		operators_map["TestAllModules()"] = &bkoi2_Socket_RPC_SLOT_Object::TestAllModules;
		operators_map["ZAGRUZKA_VYDACHA_BKOI(QString, QString, QString)"] = &bkoi2_Socket_RPC_SLOT_Object::ZAGRUZKA_VYDACHA_BKOI;
		operators_map["ZAGRUZKA_VYDACHA_BKOI_PARAL(QString, QString, QString, QString)"] = &bkoi2_Socket_RPC_SLOT_Object::ZAGRUZKA_VYDACHA_BKOI_PARAL;
		operators_map["ZAPUSK_VYDACHA_BKOI()"] = &bkoi2_Socket_RPC_SLOT_Object::ZAPUSK_VYDACHA_BKOI;
		operators_map["SBROS_VYDACHA_BKOI()"] = &bkoi2_Socket_RPC_SLOT_Object::SBROS_VYDACHA_BKOI;
		operators_map["VKL_PIT_BKOI(QString)"] = &bkoi2_Socket_RPC_SLOT_Object::VKL_PIT_BKOI;
		operators_map["VKL_PIT_POMEXA_BKOI()"] = &bkoi2_Socket_RPC_SLOT_Object::VKL_PIT_POMEXA_BKOI;
		operators_map["VYKL_PIT_POMEXA_BKOI()"] = &bkoi2_Socket_RPC_SLOT_Object::VYKL_PIT_POMEXA_BKOI;
		operators_map["VYKL_PIT_BKOI()"] = &bkoi2_Socket_RPC_SLOT_Object::VYKL_PIT_BKOI;
		operators_map["VKL_PIT_SERVIS()"] = &bkoi2_Socket_RPC_SLOT_Object::VKL_PIT_SERVIS;
		operators_map["VYKL_PIT_SERVIS()"] = &bkoi2_Socket_RPC_SLOT_Object::VYKL_PIT_SERVIS;
		operators_map["TOK_BKOI()"] = &bkoi2_Socket_RPC_SLOT_Object::TOK_BKOI;
		operators_map["TOK_SERVIS()"] = &bkoi2_Socket_RPC_SLOT_Object::TOK_SERVIS;
		operators_map["ZAPIS_KADR_USU(QString, QString)"] = &bkoi2_Socket_RPC_SLOT_Object::ZAPIS_KADR_USU;
		operators_map["ZAPUSK_PRIYOM_USU(int, QString, int, QString)"] = &bkoi2_Socket_RPC_SLOT_Object::ZAPUSK_PRIYOM_USU;
		operators_map["PREOBRAZ_KADR_V_KU10_USU(QString, QString)"] = &bkoi2_Socket_RPC_SLOT_Object::PREOBRAZ_KADR_V_KU10_USU;
		operators_map["POBIT_SRAVN_KADR_USU(QString, QString, QString, int)"] = &bkoi2_Socket_RPC_SLOT_Object::POBIT_SRAVN_KADR_USU;
		operators_map["POBIT_SRAVN_FAJLY_USU(QString, QString, int, int)"] = &bkoi2_Socket_RPC_SLOT_Object::POBIT_SRAVN_FAJLY_USU;
		operators_map["setDefaultPath(QString&)"] = &bkoi2_Socket_RPC_SLOT_Object::setDefaultPath;
		operators_map["getStatus()"] = &bkoi2_Socket_RPC_SLOT_Object::getStatus;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["Modules()"] = &bkoi2_Socket_RPC_SLOT_Object::Modules;
		operators_map["BKOI_U()"] = &bkoi2_Socket_RPC_SLOT_Object::BKOI_U;
		operators_map["BKOI_I()"] = &bkoi2_Socket_RPC_SLOT_Object::BKOI_I;
		operators_map["SERVICE_U()"] = &bkoi2_Socket_RPC_SLOT_Object::SERVICE_U;
		operators_map["SERVICE_I()"] = &bkoi2_Socket_RPC_SLOT_Object::SERVICE_I;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	bkoi2_Socket_RPC_SIGNAL_Object::bkoi2_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("bkoi2_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void bkoi2_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void bkoi2_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void bkoi2_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void bkoi2_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)));
		disconnect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)));
		disconnect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)));
		disconnect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)));
		disconnect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)));
		disconnect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)));
		disconnect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)));
		disconnect(app, SIGNAL(changeSPStatus(QString)), this, SLOT(changeSPStatus(QString)));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)), Qt::DirectConnection);
		data_map.insert("SelfTestStart(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)), Qt::DirectConnection);
		data_map.insert("SelfTestComplete(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)), Qt::DirectConnection);
		data_map.insert("QueryOption(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)), Qt::DirectConnection);
		data_map.insert("toProtocols(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)), Qt::DirectConnection);
		data_map.insert("toLogs(QString, int)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)), Qt::DirectConnection);
		data_map.insert("toLogsList(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)), Qt::DirectConnection);
		data_map.insert("changeStatus(QString, QString, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)), Qt::DirectConnection);
		data_map.insert("emitAskReconnect(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList&, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeSPStatus(QString)), this, SLOT(changeSPStatus(QString)), Qt::DirectConnection);
		data_map.insert("changeSPStatus(QString)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void bkoi2_Socket_RPC_SLOT_Object::read_data()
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

	void bkoi2_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void bkoi2_Socket_RPC_SIGNAL_Object::read_data()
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

	void bkoi2_Socket_RPC_SIGNAL_Object::SelfTestStart(QString msg)
	{
		auto& descriptor = *data_map["SelfTestStart(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("SelfTestStart(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal SelfTestStart  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("SelfTestStart  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestStart sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestStart finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::SelfTestComplete(QString msg)
	{
		auto& descriptor = *data_map["SelfTestComplete(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("SelfTestComplete(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal SelfTestComplete  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << msg;
		SRPCSignalClass::Instance().toLog(QString("SelfTestComplete  call_number %2 msg =  %1").arg(RPCSignalClass::QVariantToString(msg)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestComplete sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal SelfTestComplete finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
	{
		auto& descriptor = *data_map["QueryOption(QString, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("QueryOption(QString, int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal QueryOption  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("QueryOption  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		tmp_stream << accepted;
		SRPCSignalClass::Instance().toLog(QString("QueryOption  call_number %2 accepted =  %1").arg(RPCSignalClass::QVariantToString(accepted)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal QueryOption sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		accepted = data_map["QueryOption(QString, int&)"]->signal_data.at(1).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal QueryOption finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
	{
		auto& descriptor = *data_map["toProtocols(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toProtocols(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toProtocols  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toProtocols  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocols sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toProtocols finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::toLogs(QString message, int msgType)
	{
		auto& descriptor = *data_map["toLogs(QString, int)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLogs(QString, int)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLogs  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toLogs  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
		tmp_stream << msgType;
		SRPCSignalClass::Instance().toLog(QString("toLogs  call_number %2 msgType =  %1").arg(RPCSignalClass::QVariantToString(msgType)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogs sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogs finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
	{
		auto& descriptor = *data_map["toLogsList(QVariantList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLogsList(QVariantList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLogsList  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message_list;
		SRPCSignalClass::Instance().toLog(QString("toLogsList  call_number %2 message_list =  %1").arg(RPCSignalClass::QVariantToString(message_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogsList sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal toLogsList finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
	{
		auto& descriptor = *data_map["changeStatus(QString, QString, QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("changeStatus(QString, QString, QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal changeStatus  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << key;
		SRPCSignalClass::Instance().toLog(QString("changeStatus  call_number %2 key =  %1").arg(RPCSignalClass::QVariantToString(key)).arg(call_number));
		tmp_stream << status;
		SRPCSignalClass::Instance().toLog(QString("changeStatus  call_number %2 status =  %1").arg(RPCSignalClass::QVariantToString(status)).arg(call_number));
		tmp_stream << time;
		SRPCSignalClass::Instance().toLog(QString("changeStatus  call_number %2 time =  %1").arg(RPCSignalClass::QVariantToString(time)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeStatus sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeStatus finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
	{
		auto& descriptor = *data_map["emitAskReconnect(QString, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("emitAskReconnect(QString, int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal emitAskReconnect  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << service_name;
		SRPCSignalClass::Instance().toLog(QString("emitAskReconnect  call_number %2 service_name =  %1").arg(RPCSignalClass::QVariantToString(service_name)).arg(call_number));
		tmp_stream << return_code;
		SRPCSignalClass::Instance().toLog(QString("emitAskReconnect  call_number %2 return_code =  %1").arg(RPCSignalClass::QVariantToString(return_code)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitAskReconnect sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		return_code = data_map["emitAskReconnect(QString, int&)"]->signal_data.at(1).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitAskReconnect finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList& args, int& res)
	{
		auto& descriptor = *data_map["emitRemoteCall(QString, QVariantList&, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("emitRemoteCall(QString, QVariantList&, int&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal emitRemoteCall  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << name;
		SRPCSignalClass::Instance().toLog(QString("emitRemoteCall  call_number %2 name =  %1").arg(RPCSignalClass::QVariantToString(name)).arg(call_number));
		tmp_stream << args;
		SRPCSignalClass::Instance().toLog(QString("emitRemoteCall  call_number %2 args =  %1").arg(RPCSignalClass::QVariantToString(args)).arg(call_number));
		tmp_stream << res;
		SRPCSignalClass::Instance().toLog(QString("emitRemoteCall  call_number %2 res =  %1").arg(RPCSignalClass::QVariantToString(res)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitRemoteCall sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		args = data_map["emitRemoteCall(QString, QVariantList&, int&)"]->signal_data.at(1).toList();
		res = data_map["emitRemoteCall(QString, QVariantList&, int&)"]->signal_data.at(2).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitRemoteCall finished").arg(objectName()));
	}
	void bkoi2_Socket_RPC_SIGNAL_Object::changeSPStatus(QString state)
	{
		auto& descriptor = *data_map["changeSPStatus(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("changeSPStatus(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal changeSPStatus  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << state;
		SRPCSignalClass::Instance().toLog(QString("changeSPStatus  call_number %2 state =  %1").arg(RPCSignalClass::QVariantToString(state)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeSPStatus sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal changeSPStatus finished").arg(objectName()));
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant bkoi2_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant bkoi2_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
	{
		try
		{
			app->stopWorking();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
	{
		try
		{
			bool res = app->is_alive();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return false;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return false;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::keepClientAlive(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int _code = _values.at(0).value<int>();
			app->keepClientAlive(_code);
			_values[0] = _code;
			SRPCSignalClass::Instance().toLog(QString("%1 _code = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
	{
		try
		{
			QString res = app->time_stamp();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return QString();
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return QString();
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString message = _values.at(0).value<QString>();
			app->toProtocol(message);
			_values[0] = message;
			SRPCSignalClass::Instance().toLog(QString("%1 message = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::toLog(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString message = _values.at(0).value<QString>();
			app->toLog(message);
			_values[0] = message;
			SRPCSignalClass::Instance().toLog(QString("%1 message = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString key = _values.at(0).value<QString>();
			QString status = _values.at(1).value<QString>();
			app->changeStatusFunc(key, status);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::TestModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->TestModules(modules);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::SetDepModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->SetDepModules(modules);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::ReconfigModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->ReconfigModules(modules);
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::TestAllModules(QVariantList& _values)
	{
		try
		{
			app->TestAllModules();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::ZAGRUZKA_VYDACHA_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			QString VYX_NAPR = _values.at(2).value<QString>();
			int res = app->ZAGRUZKA_VYDACHA_BKOI(IMYA, REZHIM, VYX_NAPR);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::ZAGRUZKA_VYDACHA_BKOI_PARAL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_SHPK = _values.at(0).value<QString>();
			QString IMYA_UPK = _values.at(1).value<QString>();
			QString VYX_NAPR_SHPK = _values.at(2).value<QString>();
			QString VYX_NAPR_UPK = _values.at(3).value<QString>();
			int res = app->ZAGRUZKA_VYDACHA_BKOI_PARAL(IMYA_SHPK, IMYA_UPK, VYX_NAPR_SHPK, VYX_NAPR_UPK);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::ZAPUSK_VYDACHA_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->ZAPUSK_VYDACHA_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::SBROS_VYDACHA_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->SBROS_VYDACHA_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::VKL_PIT_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			int res = app->VKL_PIT_BKOI(NAPR);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::VKL_PIT_POMEXA_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->VKL_PIT_POMEXA_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::VYKL_PIT_POMEXA_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->VYKL_PIT_POMEXA_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::VYKL_PIT_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->VYKL_PIT_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::VKL_PIT_SERVIS(QVariantList& _values)
	{
		try
		{
			int res = app->VKL_PIT_SERVIS();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::VYKL_PIT_SERVIS(QVariantList& _values)
	{
		try
		{
			int res = app->VYKL_PIT_SERVIS();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::TOK_BKOI(QVariantList& _values)
	{
		try
		{
			int res = app->TOK_BKOI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::TOK_SERVIS(QVariantList& _values)
	{
		try
		{
			int res = app->TOK_SERVIS();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::ZAPIS_KADR_USU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString RAZR = _values.at(0).value<QString>();
			QString IMYA = _values.at(1).value<QString>();
			int res = app->ZAPIS_KADR_USU(RAZR, IMYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::ZAPUSK_PRIYOM_USU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD = _values.at(0).value<int>();
			QString RAZR = _values.at(1).value<QString>();
			int GLUB = _values.at(2).value<int>();
			QString IMYA = _values.at(3).value<QString>();
			int res = app->ZAPUSK_PRIYOM_USU(KOD, RAZR, GLUB, IMYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::PREOBRAZ_KADR_V_KU10_USU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_VX_DIR = _values.at(0).value<QString>();
			QString IMYA_VYX_DIR = _values.at(1).value<QString>();
			int res = app->PREOBRAZ_KADR_V_KU10_USU(IMYA_VX_DIR, IMYA_VYX_DIR);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::POBIT_SRAVN_KADR_USU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_KADRA = _values.at(0).value<QString>();
			QString ETALON_SHPK = _values.at(1).value<QString>();
			QString ETALON_UPK = _values.at(2).value<QString>();
			int N = _values.at(3).value<int>();
			int res = app->POBIT_SRAVN_KADR_USU(IMYA_KADRA, ETALON_SHPK, ETALON_UPK, N);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::POBIT_SRAVN_FAJLY_USU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA1 = _values.at(0).value<QString>();
			QString IMYA_FAJLA2 = _values.at(1).value<QString>();
			int NOMER = _values.at(2).value<int>();
			int CHBN = _values.at(3).value<int>();
			int res = app->POBIT_SRAVN_FAJLY_USU(IMYA_FAJLA1, IMYA_FAJLA2, NOMER, CHBN);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 1;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 1;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::setDefaultPath(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString path = _values.at(0).value<QString>();
			app->setDefaultPath(path);
			_values[0] = path;
			SRPCSignalClass::Instance().toLog(QString("%1 path = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::getStatus(QVariantList& _values)
	{
		try
		{
			app->getStatus();
			return 0;
		}
		catch(const std::exception &err)
		{
			app->toProtocols_send(err.what());
			return 0;
		}
		catch(...)
		{
			app->toProtocols_send("Неизвестное исключение");
			return 0;
		}
	}
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
	QVariant bkoi2_Socket_RPC_SLOT_Object::Modules(QVariantList& _values)
	{
		return app->QueryTestList();
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::BKOI_U(QVariantList& _values)
	{
		return app->getBKOI_U();
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::BKOI_I(QVariantList& _values)
	{
		return app->getBKOI_I();
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::SERVICE_U(QVariantList& _values)
	{
		return app->getSERVICE_U();
	}
	QVariant bkoi2_Socket_RPC_SLOT_Object::SERVICE_I(QVariantList& _values)
	{
		return app->getSERVICE_I();
	}

