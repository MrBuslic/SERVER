	#include "kpa_mch1_socket_rpc.h"

int kpa_mch1_Socket_RPC_SLOT_Object::obj_num = 0;
int kpa_mch1_Socket_RPC_SIGNAL_Object::obj_num = 0;
int kpa_mch1_Socket_RPC_SIGNAL_Object::call_number = 0;
int kpa_mch1_Socket_RPC_SLOT_Thread::obj_num = 0;

	kpa_mch1_Socket_RPC_SIGNAL_Thread::kpa_mch1_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("kpa_mch1_Socket_RPC_SIGNAL_Thread");
	}

	void kpa_mch1_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new kpa_mch1_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("kpa_mch1 signal thread started");
		exec();
	}

	kpa_mch1_Socket_RPC_SIGNAL_Server::kpa_mch1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void kpa_mch1_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("kpa_mch1 signal client connected");
		std::shared_ptr<kpa_mch1_Socket_RPC_SIGNAL_Object> tmp_obj(new kpa_mch1_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	kpa_mch1_Socket_RPC_SLOT_Server_Thread::kpa_mch1_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	kpa_mch1_Socket_RPC_SLOT_Server::kpa_mch1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void kpa_mch1_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new kpa_mch1_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("kpa_mch1 slot thread started");
		exec();
	}

	void kpa_mch1_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<kpa_mch1_Socket_RPC_SLOT_Object>(new kpa_mch1_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	kpa_mch1_Socket_RPC_SLOT_Thread::kpa_mch1_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("kpa_mch1_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void kpa_mch1_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("kpa_mch1 slot client connected");
		std::shared_ptr<kpa_mch1_Socket_RPC_SLOT_Thread> tmp_obj(new kpa_mch1_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	kpa_mch1_Socket_RPC_SLOT_Object::kpa_mch1_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("kpa_mch1_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &kpa_mch1_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["stopWorking()"] = &kpa_mch1_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &kpa_mch1_Socket_RPC_SLOT_Object::is_alive;
		operators_map["time_stamp()"] = &kpa_mch1_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["toProtocol(QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["toLog(QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::toLog;
		operators_map["changeStatusFunc(QString, QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["connect_to_monitor()"] = &kpa_mch1_Socket_RPC_SLOT_Object::connect_to_monitor;
		operators_map["PODKLYUCHIT_PK_SEP()"] = &kpa_mch1_Socket_RPC_SLOT_Object::PODKLYUCHIT_PK_SEP;
		operators_map["OTKLYUCHIT_PK_SEP()"] = &kpa_mch1_Socket_RPC_SLOT_Object::OTKLYUCHIT_PK_SEP;
		operators_map["PODAT_PIT_SHA1140()"] = &kpa_mch1_Socket_RPC_SLOT_Object::PODAT_PIT_SHA1140;
		operators_map["SNYAT_PIT_SHA1140()"] = &kpa_mch1_Socket_RPC_SLOT_Object::SNYAT_PIT_SHA1140;
		operators_map["IZMENIT_PARAMETRY_IP(double, int, QString, int)"] = &kpa_mch1_Socket_RPC_SLOT_Object::IZMENIT_PARAMETRY_IP;
		operators_map["CHTENIE_PARAMETROV_PK_SEP(QVariantList&)"] = &kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_PK_SEP;
		operators_map["PODKLYUCHIT_IBKUPI()"] = &kpa_mch1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IBKUPI;
		operators_map["OTKLYUCHIT_IBKUPI()"] = &kpa_mch1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IBKUPI;
		operators_map["PRIVESTI_IBKUPI_V_ISX()"] = &kpa_mch1_Socket_RPC_SLOT_Object::PRIVESTI_IBKUPI_V_ISX;
		operators_map["PODKLYUCHIT_MKO_IBKUPI()"] = &kpa_mch1_Socket_RPC_SLOT_Object::PODKLYUCHIT_MKO_IBKUPI;
		operators_map["OTKLYUCHIT_MKO_IBKUPI()"] = &kpa_mch1_Socket_RPC_SLOT_Object::OTKLYUCHIT_MKO_IBKUPI;
		operators_map["USTANOVIT_LINIYA_MKO(QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::USTANOVIT_LINIYA_MKO;
		operators_map["ZAPIS_AB_TPO(int, int, QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::ZAPIS_AB_TPO;
		operators_map["CHTENIE_AB_TPO(int, int, int)"] = &kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_AB_TPO;
		operators_map["VYDAT_OU_TPO(QString, int)"] = &kpa_mch1_Socket_RPC_SLOT_Object::VYDAT_OU_TPO;
		operators_map["VYDAT_KU_S(QString, QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::VYDAT_KU_S;
		operators_map["NACHAT_VYDACHU_SEK_METOK(QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::NACHAT_VYDACHU_SEK_METOK;
		operators_map["OSTANOVIT_VYDACHU_SEK_METOK()"] = &kpa_mch1_Socket_RPC_SLOT_Object::OSTANOVIT_VYDACHU_SEK_METOK;
		operators_map["VYDAT_DIR(QVariantList, QVariantList, int)"] = &kpa_mch1_Socket_RPC_SLOT_Object::VYDAT_DIR;
		operators_map["ZHDAT_SOOBSHHENIE_CBK(int, QString, int, int)"] = &kpa_mch1_Socket_RPC_SLOT_Object::ZHDAT_SOOBSHHENIE_CBK;
		operators_map["RAZRESHIT_PRERYV(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::RAZRESHIT_PRERYV;
		operators_map["ZAGRUZIT_DANNYE_PI8(QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::ZAGRUZIT_DANNYE_PI8;
		operators_map["NACHAT_PEREDACHU_PI8(QString, QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::NACHAT_PEREDACHU_PI8;
		operators_map["OSTANOVIT_PEREDACHU_PI8()"] = &kpa_mch1_Socket_RPC_SLOT_Object::OSTANOVIT_PEREDACHU_PI8;
		operators_map["KONTROL_OK(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::KONTROL_OK;
		operators_map["KONTROL_OKK(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::KONTROL_OKK;
		operators_map["CHTENIE_OK(QVariantList&, QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_OK;
		operators_map["CHTENIE_OKK(QVariantList&, QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_OKK;
		operators_map["KONTROL_TEMP(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::KONTROL_TEMP;
		operators_map["CHTENIE_TEMP(QVariantList&, QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_TEMP;
		operators_map["PUSK_NARABOTKI(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::PUSK_NARABOTKI;
		operators_map["PUSK(QString, QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::PUSK;
		operators_map["PUSK_TAJMER(QString, int, QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::PUSK_TAJMER;
		operators_map["OSTANOV(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::OSTANOV;
		operators_map["OSTANOV_NARABOTKI(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::OSTANOV_NARABOTKI;
		operators_map["OZHIDANIE(double, QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::OZHIDANIE;
		operators_map["OBNULENIE_SCHETCHIKA(QVariantList)"] = &kpa_mch1_Socket_RPC_SLOT_Object::OBNULENIE_SCHETCHIKA;
		operators_map["CHTENIE_SCHETCHIKA(QString, int&)"] = &kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_SCHETCHIKA;
		operators_map["newSEPdata(QString)"] = &kpa_mch1_Socket_RPC_SLOT_Object::newSEPdata;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["MKO_buf()"] = &kpa_mch1_Socket_RPC_SLOT_Object::MKO_buf;
		operators_map["prop_OS()"] = &kpa_mch1_Socket_RPC_SLOT_Object::prop_OS;
		operators_map["IBEP_P()"] = &kpa_mch1_Socket_RPC_SLOT_Object::IBEP_P;
		operators_map["SEP_P()"] = &kpa_mch1_Socket_RPC_SLOT_Object::SEP_P;
		operators_map["SEP_I()"] = &kpa_mch1_Socket_RPC_SLOT_Object::SEP_I;
		operators_map["SEP_U()"] = &kpa_mch1_Socket_RPC_SLOT_Object::SEP_U;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	kpa_mch1_Socket_RPC_SIGNAL_Object::kpa_mch1_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("kpa_mch1_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void kpa_mch1_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void kpa_mch1_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void kpa_mch1_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void kpa_mch1_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)));
		disconnect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)));
		disconnect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)));
		disconnect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)));
		disconnect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)));
		disconnect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList, int&)), this, SLOT(emitRemoteCall(QString, QVariantList, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
		disconnect(app, SIGNAL(changeSPStatus(QString)), this, SLOT(changeSPStatus(QString)));
	}
	void kpa_mch1_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)), Qt::DirectConnection);
		data_map.insert("timeStamp(QString&)", std::shared_ptr<SignalData>(new SignalData()));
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
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList, int&)), this, SLOT(emitRemoteCall(QString, QVariantList, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeSPStatus(QString)), this, SLOT(changeSPStatus(QString)), Qt::DirectConnection);
		data_map.insert("changeSPStatus(QString)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void kpa_mch1_Socket_RPC_SLOT_Object::read_data()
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

	void kpa_mch1_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void kpa_mch1_Socket_RPC_SIGNAL_Object::read_data()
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

	void kpa_mch1_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
	{
		auto& descriptor = *data_map["timeStamp(QString&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("timeStamp(QString&)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal timeStamp  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << tim_str;
		SRPCSignalClass::Instance().toLog(QString("timeStamp  call_number %2 tim_str =  %1").arg(RPCSignalClass::QVariantToString(tim_str)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal timeStamp sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		tim_str = data_map["timeStamp(QString&)"]->signal_data.at(0).toString();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal timeStamp finished").arg(objectName()));
	}
	void kpa_mch1_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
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
	void kpa_mch1_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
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
	void kpa_mch1_Socket_RPC_SIGNAL_Object::toLogs(QString message, int msgType)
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
	void kpa_mch1_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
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
	void kpa_mch1_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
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
	void kpa_mch1_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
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
	void kpa_mch1_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList args, int& res)
	{
		auto& descriptor = *data_map["emitRemoteCall(QString, QVariantList, int&)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("emitRemoteCall(QString, QVariantList, int&)");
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
		res = data_map["emitRemoteCall(QString, QVariantList, int&)"]->signal_data.at(2).toInt();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal emitRemoteCall finished").arg(objectName()));
	}
	void kpa_mch1_Socket_RPC_SIGNAL_Object::keepAlive()
	{
		auto& descriptor = *data_map["keepAlive()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("keepAlive()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal keepAlive  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal keepAlive sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal keepAlive finished").arg(objectName()));
	}
	void kpa_mch1_Socket_RPC_SIGNAL_Object::changeSPStatus(QString state)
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant kpa_mch1_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
	{
		try
		{
			app->stopWorking();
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
	{
		try
		{
			bool res = app->is_alive();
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
	{
		try
		{
			QString res = app->time_stamp();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return QString();
		}
		catch(...)
		{
			return QString();
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString message = _values.at(0).value<QString>();
			app->toProtocol(message);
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::toLog(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString message = _values.at(0).value<QString>();
			app->toLog(message);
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString key = _values.at(0).value<QString>();
			QString status = _values.at(1).value<QString>();
			app->changeStatusFunc(key, status);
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)
	{
		try
		{
			bool res = app->connect_to_monitor();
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PODKLYUCHIT_PK_SEP(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_PK_SEP();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OTKLYUCHIT_PK_SEP(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_PK_SEP();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PODAT_PIT_SHA1140(QVariantList& _values)
	{
		try
		{
			int res = app->PODAT_PIT_SHA1140();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::SNYAT_PIT_SHA1140(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_PIT_SHA1140();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::IZMENIT_PARAMETRY_IP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double NAPRYAZHENIE = _values.at(0).value<double>();
			int TOK = _values.at(1).value<int>();
			QString ZASHHITA_PO_TOKU = _values.at(2).value<QString>();
			int PERENAPRYAZHENIE = _values.at(3).value<int>();
			int res = app->IZMENIT_PARAMETRY_IP(NAPRYAZHENIE, TOK, ZASHHITA_PO_TOKU, PERENAPRYAZHENIE);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_PK_SEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_PARAMETROV_PK_SEP(IMYA_MASSIVA);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PODKLYUCHIT_IBKUPI(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_IBKUPI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OTKLYUCHIT_IBKUPI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IBKUPI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PRIVESTI_IBKUPI_V_ISX(QVariantList& _values)
	{
		try
		{
			int res = app->PRIVESTI_IBKUPI_V_ISX();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PODKLYUCHIT_MKO_IBKUPI(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_MKO_IBKUPI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OTKLYUCHIT_MKO_IBKUPI(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_MKO_IBKUPI();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::USTANOVIT_LINIYA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString LINIYA = _values.at(0).value<QString>();
			int res = app->USTANOVIT_LINIYA_MKO(LINIYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::ZAPIS_AB_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QVariantList SD1 = _values.at(2).value<QVariantList>();
			int res = app->ZAPIS_AB_TPO(A, P_A, SD1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_AB_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			int CHSD = _values.at(2).value<int>();
			int res = app->CHTENIE_AB_TPO(A, P_A, CHSD);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::VYDAT_OU_TPO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int A = _values.at(1).value<int>();
			int res = app->VYDAT_OU_TPO(IMYA, A);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::VYDAT_KU_S(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString VYX = _values.at(1).value<QString>();
			int res = app->VYDAT_KU_S(IMYA, VYX);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::NACHAT_VYDACHU_SEK_METOK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString KANAL = _values.at(0).value<QString>();
			int res = app->NACHAT_VYDACHU_SEK_METOK(KANAL);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OSTANOVIT_VYDACHU_SEK_METOK(QVariantList& _values)
	{
		try
		{
			int res = app->OSTANOVIT_VYDACHU_SEK_METOK();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::VYDAT_DIR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList KS1 = _values.at(0).value<QVariantList>();
			QVariantList SD1 = _values.at(1).value<QVariantList>();
			int VREMYA_OZHIDANIYA = _values.at(2).value<int>();
			int res = app->VYDAT_DIR(KS1, SD1, VREMYA_OZHIDANIYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::ZHDAT_SOOBSHHENIE_CBK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD_SOOBSHHENIYA = _values.at(0).value<int>();
			QString INFO = _values.at(1).value<QString>();
			int PODADRES = _values.at(2).value<int>();
			int VREMYA_OZHIDANIYA = _values.at(3).value<int>();
			int res = app->ZHDAT_SOOBSHHENIE_CBK(KOD_SOOBSHHENIYA, INFO, PODADRES, VREMYA_OZHIDANIYA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::RAZRESHIT_PRERYV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList N1 = _values.at(0).value<QVariantList>();
			int res = app->RAZRESHIT_PRERYV(N1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::ZAGRUZIT_DANNYE_PI8(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAZVANIE_FAJLA = _values.at(0).value<QString>();
			int res = app->ZAGRUZIT_DANNYE_PI8(NAZVANIE_FAJLA);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::NACHAT_PEREDACHU_PI8(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM_VYDACHI = _values.at(0).value<QString>();
			QVariantList NOMER_KANALA1_KODY_UPRAVLENIYA1 = _values.at(1).value<QVariantList>();
			int res = app->NACHAT_PEREDACHU_PI8(REZHIM_VYDACHI, NOMER_KANALA1_KODY_UPRAVLENIYA1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OSTANOVIT_PEREDACHU_PI8(QVariantList& _values)
	{
		try
		{
			int res = app->OSTANOVIT_PEREDACHU_PI8();
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::KONTROL_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_OK(NOM1_ZNACH1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::KONTROL_OKK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOM1_ZNACH1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_OKK(NOM1_ZNACH1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_OK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_OK(IMYA_MASSIVA, NOMER1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_OKK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList NOMER1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_OKK(IMYA_MASSIVA, NOMER1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::KONTROL_TEMP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList DATCHIK1_MIN1_MAKS1 = _values.at(0).value<QVariantList>();
			int res = app->KONTROL_TEMP(DATCHIK1_MIN1_MAKS1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_TEMP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			QVariantList DATCHIK1 = _values.at(1).value<QVariantList>();
			int res = app->CHTENIE_TEMP(IMYA_MASSIVA, DATCHIK1);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PUSK_NARABOTKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->PUSK_NARABOTKI(IMYA1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PUSK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString EI = _values.at(1).value<QString>();
			int res = app->PUSK(IMYA, EI);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::PUSK_TAJMER(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int T = _values.at(1).value<int>();
			QString EI = _values.at(2).value<QString>();
			int res = app->PUSK_TAJMER(IMYA, T, EI);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OSTANOV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->OSTANOV(IMYA1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OSTANOV_NARABOTKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->OSTANOV_NARABOTKI(IMYA1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OZHIDANIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double T = _values.at(0).value<double>();
			QString ED = _values.at(1).value<QString>();
			int res = app->OZHIDANIE(T, ED);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::OBNULENIE_SCHETCHIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA1 = _values.at(0).value<QVariantList>();
			int res = app->OBNULENIE_SCHETCHIKA(IMYA1);
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::CHTENIE_SCHETCHIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_SCH = _values.at(0).value<QString>();
			int IMYA_PER = _values.at(1).value<int>();
			int res = app->CHTENIE_SCHETCHIKA(IMYA_SCH, IMYA_PER);
			_values[1] = IMYA_PER;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_PER = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
			SRPCSignalClass::Instance().toLog(QString("%1 return = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(res)));
			return res;
		}
		catch(const std::exception &)
		{
			return 1;
		}
		catch(...)
		{
			return 1;
		}
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::newSEPdata(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString sep_string = _values.at(0).value<QString>();
			app->newSEPdata(sep_string);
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
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::MKO_buf(QVariantList& _values)
	{
		return app->QueryMKOBuf();
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::prop_OS(QVariantList& _values)
	{
		return app->get_OS();
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::IBEP_P(QVariantList& _values)
	{
		return app->get_OS();
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::SEP_P(QVariantList& _values)
	{
		return app->get_SEP_P();
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::SEP_I(QVariantList& _values)
	{
		return app->get_SEP_I();
	}
	QVariant kpa_mch1_Socket_RPC_SLOT_Object::SEP_U(QVariantList& _values)
	{
		return app->get_SEP_U();
	}

