	#include "kpa_mch2_socket_rpc.h"

int kpa_mch2_Socket_RPC_SLOT_Object::obj_num = 0;
int kpa_mch2_Socket_RPC_SIGNAL_Object::obj_num = 0;
int kpa_mch2_Socket_RPC_SIGNAL_Object::call_number = 0;
int kpa_mch2_Socket_RPC_SLOT_Thread::obj_num = 0;

	kpa_mch2_Socket_RPC_SIGNAL_Thread::kpa_mch2_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("kpa_mch2_Socket_RPC_SIGNAL_Thread");
	}

	void kpa_mch2_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new kpa_mch2_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("kpa_mch2 signal thread started");
		exec();
	}

	kpa_mch2_Socket_RPC_SIGNAL_Server::kpa_mch2_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void kpa_mch2_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("kpa_mch2 signal client connected");
		std::shared_ptr<kpa_mch2_Socket_RPC_SIGNAL_Object> tmp_obj(new kpa_mch2_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	kpa_mch2_Socket_RPC_SLOT_Server_Thread::kpa_mch2_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	kpa_mch2_Socket_RPC_SLOT_Server::kpa_mch2_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void kpa_mch2_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new kpa_mch2_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("kpa_mch2 slot thread started");
		exec();
	}

	void kpa_mch2_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<kpa_mch2_Socket_RPC_SLOT_Object>(new kpa_mch2_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	kpa_mch2_Socket_RPC_SLOT_Thread::kpa_mch2_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("kpa_mch2_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void kpa_mch2_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("kpa_mch2 slot client connected");
		std::shared_ptr<kpa_mch2_Socket_RPC_SLOT_Thread> tmp_obj(new kpa_mch2_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	kpa_mch2_Socket_RPC_SLOT_Object::kpa_mch2_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("kpa_mch2_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &kpa_mch2_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["stopWorking()"] = &kpa_mch2_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &kpa_mch2_Socket_RPC_SLOT_Object::is_alive;
		operators_map["time_stamp()"] = &kpa_mch2_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["toProtocol(QString&)"] = &kpa_mch2_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["toLog(QString&)"] = &kpa_mch2_Socket_RPC_SLOT_Object::toLog;
		operators_map["changeStatusFunc(QString, QString)"] = &kpa_mch2_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["connect_to_monitor()"] = &kpa_mch2_Socket_RPC_SLOT_Object::connect_to_monitor;
		operators_map["proceedPI8data(QByteArray)"] = &kpa_mch2_Socket_RPC_SLOT_Object::proceedPI8data;
		operators_map["PODKLYUCHIT_PK_MT()"] = &kpa_mch2_Socket_RPC_SLOT_Object::PODKLYUCHIT_PK_MT;
		operators_map["OTKLYUCHIT_PK_MT()"] = &kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_PK_MT;
		operators_map["USTANOVIT_REZHIMY_IMSS_PR(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIMY_IMSS_PR;
		operators_map["USTANOVIT_REZHIMY_IMSS_OSB(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIMY_IMSS_OSB;
		operators_map["USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIMY_IMSS_SIMPLEKS;
		operators_map["OTKLYUCHIT_IMSS(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMSS;
		operators_map["OTKLYUCHIT_PEVM_PK_MT()"] = &kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_PEVM_PK_MT;
		operators_map["USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIM_KONTROLYA_IMSS;
		operators_map["ZAGRUZIT_DANNYE_KANALOV(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::ZAGRUZIT_DANNYE_KANALOV;
		operators_map["ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::ZAPUSTIT_KOMPLEKSNUYU_PROVERKU;
		operators_map["OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::OSTANOVIT_KOMPLEKSNUYU_PROVERKU;
		operators_map["POLUCHIT_SOST_PK_MT(QVariantList&)"] = &kpa_mch2_Socket_RPC_SLOT_Object::POLUCHIT_SOST_PK_MT;
		operators_map["USTANOVIT_DLINU_TESTA(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_DLINU_TESTA;
		operators_map["USTANOVIT_TIP_IDCK(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_TIP_IDCK;
		operators_map["USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_ZATUXANIE_VYX_IMSS;
		operators_map["USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_ZATUXANIE_VYX_BPR;
		operators_map["VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD;
		operators_map["VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::VKLYUCHIT_OPORNYJ_SIGNAL_BPR;
		operators_map["POLUCHIT_DANNYE_PI8(QString, QString, int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::POLUCHIT_DANNYE_PI8;
		operators_map["OSTANOVIT_PRIYOM_DANNYX_PI8()"] = &kpa_mch2_Socket_RPC_SLOT_Object::OSTANOVIT_PRIYOM_DANNYX_PI8;
		operators_map["SBROSIT_BUFER_DANNYX_PI8()"] = &kpa_mch2_Socket_RPC_SLOT_Object::SBROSIT_BUFER_DANNYX_PI8;
		operators_map["USTANOVIT_CHASTOTU_BPR(int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_CHASTOTU_BPR;
		operators_map["PODKLYUCHIT_IKNS()"] = &kpa_mch2_Socket_RPC_SLOT_Object::PODKLYUCHIT_IKNS;
		operators_map["OTKLYUCHIT_IKNS()"] = &kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_IKNS;
		operators_map["NACHAT_RABOTU_IKNS()"] = &kpa_mch2_Socket_RPC_SLOT_Object::NACHAT_RABOTU_IKNS;
		operators_map["ZAVERSHIT_RABOTU_IKNS()"] = &kpa_mch2_Socket_RPC_SLOT_Object::ZAVERSHIT_RABOTU_IKNS;
		operators_map["ZAGRUZIT_SCENARIJ_IKNS(int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::ZAGRUZIT_SCENARIJ_IKNS;
		operators_map["NACHAT_SEANS_IKNS()"] = &kpa_mch2_Socket_RPC_SLOT_Object::NACHAT_SEANS_IKNS;
		operators_map["ZAVERSHIT_SEANS_IKNS()"] = &kpa_mch2_Socket_RPC_SLOT_Object::ZAVERSHIT_SEANS_IKNS;
		operators_map["KONTROL_VYP_SCENARIYA_IKNS(int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::KONTROL_VYP_SCENARIYA_IKNS;
		operators_map["VYPOLNIT_SCENARIJ_IKNS(int, int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::VYPOLNIT_SCENARIJ_IKNS;
		operators_map["PEREDAT_MASSIV_MDI(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_MASSIV_MDI;
		operators_map["PEREDAT_MASSIV_MKI(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_MASSIV_MKI;
		operators_map["PEREDAT_IOK_BALOI(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_IOK_BALOI;
		operators_map["KONTROL_BALOI_ZAVERSHEN(QString)"] = &kpa_mch2_Socket_RPC_SLOT_Object::KONTROL_BALOI_ZAVERSHEN;
		operators_map["PEREDAT_MASSIV_KPI(QVariantList)"] = &kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_MASSIV_KPI;
		operators_map["PODKLYUCHIT_PRIBOR(QString)"] = &kpa_mch2_Socket_RPC_SLOT_Object::PODKLYUCHIT_PRIBOR;
		operators_map["OTKLYUCHIT_PRIBOR(QString)"] = &kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_PRIBOR;
		operators_map["DOBAVIT_PRIBOR(QString, QString, int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::DOBAVIT_PRIBOR;
		operators_map["UDALIT_PRIBOR(QString)"] = &kpa_mch2_Socket_RPC_SLOT_Object::UDALIT_PRIBOR;
		operators_map["ZAGRUZIT_KOMANDU(QString, QString, int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::ZAGRUZIT_KOMANDU;
		operators_map["POLUCHIT_SOOBSHHENIE(QString, QVariantList&)"] = &kpa_mch2_Socket_RPC_SLOT_Object::POLUCHIT_SOOBSHHENIE;
		operators_map["USTANOVIT_MARKER(QString, int, double, int)"] = &kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_MARKER;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	kpa_mch2_Socket_RPC_SIGNAL_Object::kpa_mch2_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("kpa_mch2_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void kpa_mch2_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void kpa_mch2_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void kpa_mch2_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void kpa_mch2_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)));
		disconnect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)));
		disconnect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)));
		disconnect(app, SIGNAL(toLogs(QString)), this, SLOT(toLogs(QString)));
		disconnect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)));
		disconnect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
		disconnect(app, SIGNAL(newPI8datas(QVariant)), this, SLOT(newPI8datas(QVariant)));
	}
	void kpa_mch2_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)), Qt::DirectConnection);
		data_map.insert("timeStamp(QString&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)), Qt::DirectConnection);
		data_map.insert("QueryOption(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)), Qt::DirectConnection);
		data_map.insert("toProtocols(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogs(QString)), this, SLOT(toLogs(QString)), Qt::DirectConnection);
		data_map.insert("toLogs(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)), Qt::DirectConnection);
		data_map.insert("toLogsList(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)), Qt::DirectConnection);
		data_map.insert("changeStatus(QString, QString, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)), Qt::DirectConnection);
		data_map.insert("emitAskReconnect(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList&, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(newPI8datas(QVariant)), this, SLOT(newPI8datas(QVariant)), Qt::DirectConnection);
		data_map.insert("newPI8datas(QVariant)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void kpa_mch2_Socket_RPC_SLOT_Object::read_data()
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

	void kpa_mch2_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void kpa_mch2_Socket_RPC_SIGNAL_Object::read_data()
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

	void kpa_mch2_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::toLogs(QString message)
	{
		auto& descriptor = *data_map["toLogs(QString)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("toLogs(QString)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal toLogs  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << message;
		SRPCSignalClass::Instance().toLog(QString("toLogs  call_number %2 message =  %1").arg(RPCSignalClass::QVariantToString(message)).arg(call_number));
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList& args, int& res)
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::keepAlive()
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
	void kpa_mch2_Socket_RPC_SIGNAL_Object::newPI8datas(QVariant new_data)
	{
		auto& descriptor = *data_map["newPI8datas(QVariant)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("newPI8datas(QVariant)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal newPI8datas  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << new_data;
		SRPCSignalClass::Instance().toLog(QString("newPI8datas  call_number %2 new_data =  %1").arg(RPCSignalClass::QVariantToString(new_data)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal newPI8datas sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal newPI8datas finished").arg(objectName()));
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant kpa_mch2_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::toLog(QVariantList& _values)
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)
	{
		try
		{
			bool res = app->connect_to_monitor();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::proceedPI8data(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QByteArray data = _values.at(0).value<QByteArray>();
			app->proceedPI8data(data);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PODKLYUCHIT_PK_MT(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_PK_MT();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_PK_MT(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_PK_MT();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIMY_IMSS_PR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_REZHIMY_IMSS_PR(NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIMY_IMSS_OSB(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_REZHIMY_IMSS_OSB(NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_NOMER_LIN1_KLYUCH1_POLOSA_PPRCH1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_REZHIMY_IMSS_SIMPLEKS(NOMER_IMSS1_NOMER_LIN1_KLYUCH1_POLOSA_PPRCH1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_IMSS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1 = _values.at(0).value<QVariantList>();
			int res = app->OTKLYUCHIT_IMSS(NOMER_IMSS1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_PEVM_PK_MT(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_PEVM_PK_MT();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_REZHIM_KONTROLYA_IMSS(NOMER_IMSS1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::ZAGRUZIT_DANNYE_KANALOV(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1 = _values.at(0).value<QVariantList>();
			int res = app->ZAGRUZIT_DANNYE_KANALOV(TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1 = _values.at(0).value<QVariantList>();
			int res = app->ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1 = _values.at(0).value<QVariantList>();
			int res = app->OSTANOVIT_KOMPLEKSNUYU_PROVERKU(NOMER_IMSS1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::POLUCHIT_SOST_PK_MT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA_MASSIVA = _values.at(0).value<QVariantList>();
			int res = app->POLUCHIT_SOST_PK_MT(IMYA_MASSIVA);
			_values[0] = IMYA_MASSIVA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_MASSIVA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			with_return = true;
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_DLINU_TESTA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_DLINA_TESTA1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_DLINU_TESTA(NOMER_IMSS1_DLINA_TESTA1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_TIP_IDCK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_TIP_IDCK(NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_ZATUXANIE_VYX_IMSS(NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1 = _values.at(0).value<QVariantList>();
			int res = app->USTANOVIT_ZATUXANIE_VYX_BPR(NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1 = _values.at(0).value<QVariantList>();
			int res = app->VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1 = _values.at(0).value<QVariantList>();
			int res = app->VKLYUCHIT_OPORNYJ_SIGNAL_BPR(NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::POLUCHIT_DANNYE_PI8(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA = _values.at(0).value<QString>();
			QString REZHIM_ZAPISI = _values.at(1).value<QString>();
			int PERIODICHNOST_OPROSA = _values.at(2).value<int>();
			int res = app->POLUCHIT_DANNYE_PI8(IMYA_FAJLA, REZHIM_ZAPISI, PERIODICHNOST_OPROSA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OSTANOVIT_PRIYOM_DANNYX_PI8(QVariantList& _values)
	{
		try
		{
			int res = app->OSTANOVIT_PRIYOM_DANNYX_PI8();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::SBROSIT_BUFER_DANNYX_PI8(QVariantList& _values)
	{
		try
		{
			int res = app->SBROSIT_BUFER_DANNYX_PI8();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_CHASTOTU_BPR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int CHASTOTA_BPR = _values.at(0).value<int>();
			int res = app->USTANOVIT_CHASTOTU_BPR(CHASTOTA_BPR);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PODKLYUCHIT_IKNS(QVariantList& _values)
	{
		try
		{
			int res = app->PODKLYUCHIT_IKNS();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_IKNS(QVariantList& _values)
	{
		try
		{
			int res = app->OTKLYUCHIT_IKNS();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::NACHAT_RABOTU_IKNS(QVariantList& _values)
	{
		try
		{
			int res = app->NACHAT_RABOTU_IKNS();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::ZAVERSHIT_RABOTU_IKNS(QVariantList& _values)
	{
		try
		{
			int res = app->ZAVERSHIT_RABOTU_IKNS();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::ZAGRUZIT_SCENARIJ_IKNS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_SCENARIYA = _values.at(0).value<int>();
			int res = app->ZAGRUZIT_SCENARIJ_IKNS(NOMER_SCENARIYA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::NACHAT_SEANS_IKNS(QVariantList& _values)
	{
		try
		{
			int res = app->NACHAT_SEANS_IKNS();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::ZAVERSHIT_SEANS_IKNS(QVariantList& _values)
	{
		try
		{
			int res = app->ZAVERSHIT_SEANS_IKNS();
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::KONTROL_VYP_SCENARIYA_IKNS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VREMYA_OZHIDANIYA = _values.at(0).value<int>();
			int res = app->KONTROL_VYP_SCENARIYA_IKNS(VREMYA_OZHIDANIYA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::VYPOLNIT_SCENARIJ_IKNS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_SCENARIYA = _values.at(0).value<int>();
			int VREMYA_OZHIDANIYA = _values.at(1).value<int>();
			int res = app->VYPOLNIT_SCENARIJ_IKNS(NOMER_SCENARIYA, VREMYA_OZHIDANIYA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_MASSIV_MDI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SD1 = _values.at(0).value<QVariantList>();
			int res = app->PEREDAT_MASSIV_MDI(SD1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_MASSIV_MKI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SD1 = _values.at(0).value<QVariantList>();
			int res = app->PEREDAT_MASSIV_MKI(SD1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_IOK_BALOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SD1 = _values.at(0).value<QVariantList>();
			int res = app->PEREDAT_IOK_BALOI(SD1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::KONTROL_BALOI_ZAVERSHEN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZULTAT = _values.at(0).value<QString>();
			int res = app->KONTROL_BALOI_ZAVERSHEN(REZULTAT);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PEREDAT_MASSIV_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList SD1 = _values.at(0).value<QVariantList>();
			int res = app->PEREDAT_MASSIV_KPI(SD1);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::PODKLYUCHIT_PRIBOR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			int res = app->PODKLYUCHIT_PRIBOR(IMYA_PRIBORA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::OTKLYUCHIT_PRIBOR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			int res = app->OTKLYUCHIT_PRIBOR(IMYA_PRIBORA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::DOBAVIT_PRIBOR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			QString SETEVOJ_ADRES = _values.at(1).value<QString>();
			int PORT = _values.at(2).value<int>();
			int res = app->DOBAVIT_PRIBOR(IMYA_PRIBORA, SETEVOJ_ADRES, PORT);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::UDALIT_PRIBOR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			int res = app->UDALIT_PRIBOR(IMYA_PRIBORA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::ZAGRUZIT_KOMANDU(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			QString KOMANDA = _values.at(1).value<QString>();
			int VREMYA_OZHIDANIYA = _values.at(2).value<int>();
			int res = app->ZAGRUZIT_KOMANDU(IMYA_PRIBORA, KOMANDA, VREMYA_OZHIDANIYA);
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::POLUCHIT_SOOBSHHENIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			QVariantList IMYA_STROKI = _values.at(1).value<QVariantList>();
			int res = app->POLUCHIT_SOOBSHHENIE(IMYA_PRIBORA, IMYA_STROKI);
			_values[1] = IMYA_STROKI;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA_STROKI = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
			with_return = true;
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
	QVariant kpa_mch2_Socket_RPC_SLOT_Object::USTANOVIT_MARKER(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_PRIBORA = _values.at(0).value<QString>();
			int NOMER_MARKERA = _values.at(1).value<int>();
			double SMESHHENIE_CHASTOTY = _values.at(2).value<double>();
			int CENTRALNAYA_CHASTOTA = _values.at(3).value<int>();
			int res = app->USTANOVIT_MARKER(IMYA_PRIBORA, NOMER_MARKERA, SMESHHENIE_CHASTOTY, CENTRALNAYA_CHASTOTA);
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
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////

