	#include "bkoi1_socket_rpc.h"

int bkoi1_Socket_RPC_SLOT_Object::obj_num = 0;
int bkoi1_Socket_RPC_SIGNAL_Object::obj_num = 0;
int bkoi1_Socket_RPC_SIGNAL_Object::call_number = 0;
int bkoi1_Socket_RPC_SLOT_Thread::obj_num = 0;

	bkoi1_Socket_RPC_SIGNAL_Thread::bkoi1_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("bkoi1_Socket_RPC_SIGNAL_Thread");
	}

	void bkoi1_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new bkoi1_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("bkoi1 signal thread started");
		exec();
	}

	bkoi1_Socket_RPC_SIGNAL_Server::bkoi1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void bkoi1_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("bkoi1 signal client connected");
		std::shared_ptr<bkoi1_Socket_RPC_SIGNAL_Object> tmp_obj(new bkoi1_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	bkoi1_Socket_RPC_SLOT_Server_Thread::bkoi1_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	bkoi1_Socket_RPC_SLOT_Server::bkoi1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void bkoi1_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new bkoi1_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("bkoi1 slot thread started");
		exec();
	}

	void bkoi1_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<bkoi1_Socket_RPC_SLOT_Object>(new bkoi1_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	bkoi1_Socket_RPC_SLOT_Thread::bkoi1_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("bkoi1_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void bkoi1_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("bkoi1 slot client connected");
		std::shared_ptr<bkoi1_Socket_RPC_SLOT_Thread> tmp_obj(new bkoi1_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	bkoi1_Socket_RPC_SLOT_Object::bkoi1_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("bkoi1_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &bkoi1_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["setDefaultPath(QString&)"] = &bkoi1_Socket_RPC_SLOT_Object::setDefaultPath;
		operators_map["stopWorking()"] = &bkoi1_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &bkoi1_Socket_RPC_SLOT_Object::is_alive;
		operators_map["keepClientAlive(int&)"] = &bkoi1_Socket_RPC_SLOT_Object::keepClientAlive;
		operators_map["time_stamp()"] = &bkoi1_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["toProtocol(QString&)"] = &bkoi1_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["toLog(QString&)"] = &bkoi1_Socket_RPC_SLOT_Object::toLog;
		operators_map["changeStatusFunc(QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["TestModules(QVariantList)"] = &bkoi1_Socket_RPC_SLOT_Object::TestModules;
		operators_map["SetDepModules(QVariantList)"] = &bkoi1_Socket_RPC_SLOT_Object::SetDepModules;
		operators_map["ReconfigModules(QVariantList)"] = &bkoi1_Socket_RPC_SLOT_Object::ReconfigModules;
		operators_map["TestAllModules()"] = &bkoi1_Socket_RPC_SLOT_Object::TestAllModules;
		operators_map["USTANOVIT_OBMEN_MKO(int)"] = &bkoi1_Socket_RPC_SLOT_Object::USTANOVIT_OBMEN_MKO;
		operators_map["USTANOVIT_LINIYA_MKO(QString)"] = &bkoi1_Socket_RPC_SLOT_Object::USTANOVIT_LINIYA_MKO;
		operators_map["USTANOVIT_ISKAZHENIYA_MKO(QString, int, int, int, int)"] = &bkoi1_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO;
		operators_map["SNYAT_ISKAZHENIYA_MKO()"] = &bkoi1_Socket_RPC_SLOT_Object::SNYAT_ISKAZHENIYA_MKO;
		operators_map["ZAPIS_AB_NEP(int, int, QVariantList)"] = &bkoi1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP;
		operators_map["CHTENIE_AB_NEP(int, int, int)"] = &bkoi1_Socket_RPC_SLOT_Object::CHTENIE_AB_NEP;
		operators_map["VYDAT_OU_NEP(QString, int)"] = &bkoi1_Socket_RPC_SLOT_Object::VYDAT_OU_NEP;
		operators_map["ZADAT_NAPRYAZHENIE(int, int)"] = &bkoi1_Socket_RPC_SLOT_Object::ZADAT_NAPRYAZHENIE;
		operators_map["ZAPIS_AB_NEP_FAJL(int, int, QString, int)"] = &bkoi1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP_FAJL;
		operators_map["PEREZAGRUZIT_MONITOR()"] = &bkoi1_Socket_RPC_SLOT_Object::PEREZAGRUZIT_MONITOR;
		operators_map["UST_VYX_MFSK24E(QVariantList, QVariantList)"] = &bkoi1_Socket_RPC_SLOT_Object::UST_VYX_MFSK24E;
		operators_map["IMP_KOM_MFSK24E(QVariantList, double)"] = &bkoi1_Socket_RPC_SLOT_Object::IMP_KOM_MFSK24E;
		operators_map["KONTROL_SI_BAO(QString, QString, QString, double, double, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::KONTROL_SI_BAO;
		operators_map["KONTROL_BAO_DEFEKT(QString, QVariantList, QVariantList, int, int, int, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::KONTROL_BAO_DEFEKT;
		operators_map["PREOBRAZ_KADR_V_KU10_BKOI(QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::PREOBRAZ_KADR_V_KU10_BKOI;
		operators_map["POBIT_SRAVN_KADR_BKOI(QString, QString, QString, int)"] = &bkoi1_Socket_RPC_SLOT_Object::POBIT_SRAVN_KADR_BKOI;
		operators_map["KONTROL_SI_SPO_BO(QString, QVariantList)"] = &bkoi1_Socket_RPC_SLOT_Object::KONTROL_SI_SPO_BO;
		operators_map["SRAVN_SI_BKOI(QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::SRAVN_SI_BKOI;
		operators_map["POBIT_SRAVN_FAJLY_BKOI(QString, QString, int, int)"] = &bkoi1_Socket_RPC_SLOT_Object::POBIT_SRAVN_FAJLY_BKOI;
		operators_map["KONTROL_SP_TEST_BKOI(QString, QString, int, int, int, QVariantList, int)"] = &bkoi1_Socket_RPC_SLOT_Object::KONTROL_SP_TEST_BKOI;
		operators_map["KONTROL_SP_TEST_BKOI_FAJL(QString, QString, int, int, int, QString, int)"] = &bkoi1_Socket_RPC_SLOT_Object::KONTROL_SP_TEST_BKOI_FAJL;
		operators_map["KONTROL_STR_GAS(QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::KONTROL_STR_GAS;
		operators_map["REZHIM_PRIYOM_BKOI(QString)"] = &bkoi1_Socket_RPC_SLOT_Object::REZHIM_PRIYOM_BKOI;
		operators_map["ZAPUSK_PRIYOM_BKOI(QString, int)"] = &bkoi1_Socket_RPC_SLOT_Object::ZAPUSK_PRIYOM_BKOI;
		operators_map["VYGRUZKA_PRIYOM_BKOI(QString)"] = &bkoi1_Socket_RPC_SLOT_Object::VYGRUZKA_PRIYOM_BKOI;
		operators_map["RCVS_NACHAT_PRIYOM_CVS(QString, int)"] = &bkoi1_Socket_RPC_SLOT_Object::RCVS_NACHAT_PRIYOM_CVS;
		operators_map["RCVS_STOP_PRIYOM_CVS()"] = &bkoi1_Socket_RPC_SLOT_Object::RCVS_STOP_PRIYOM_CVS;
		operators_map["RCVS_OPROS(int&)"] = &bkoi1_Socket_RPC_SLOT_Object::RCVS_OPROS;
		operators_map["VKLYUCHIT_NI_RTRCVS()"] = &bkoi1_Socket_RPC_SLOT_Object::VKLYUCHIT_NI_RTRCVS;
		operators_map["VYKLYUCHIT_NI_RTRCVS()"] = &bkoi1_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI_RTRCVS;
		operators_map["ISPOLZOVAT_BI_RTRCVS(QString, QString, QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::ISPOLZOVAT_BI_RTRCVS;
		operators_map["VKLYUCHIT_REG_RTRCVS(QString, QString, QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::VKLYUCHIT_REG_RTRCVS;
		operators_map["ISTOCHNIK_RTRCVS(QString, QString)"] = &bkoi1_Socket_RPC_SLOT_Object::ISTOCHNIK_RTRCVS;
		operators_map["DOSTAVKA_RTRCVS(QString)"] = &bkoi1_Socket_RPC_SLOT_Object::DOSTAVKA_RTRCVS;
		operators_map["getStatus()"] = &bkoi1_Socket_RPC_SLOT_Object::getStatus;
		operators_map["connect_to_monitor()"] = &bkoi1_Socket_RPC_SLOT_Object::connect_to_monitor;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["Modules()"] = &bkoi1_Socket_RPC_SLOT_Object::Modules;
		operators_map["MKO_buf()"] = &bkoi1_Socket_RPC_SLOT_Object::MKO_buf;
		operators_map["prop_OS()"] = &bkoi1_Socket_RPC_SLOT_Object::prop_OS;
		operators_map["prop_EXCHANGE_FLAG()"] = &bkoi1_Socket_RPC_SLOT_Object::prop_EXCHANGE_FLAG;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	bkoi1_Socket_RPC_SIGNAL_Object::bkoi1_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("bkoi1_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void bkoi1_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void bkoi1_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void bkoi1_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void bkoi1_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SIGNAL SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
		if (_err == QAbstractSocket::SocketError::SocketTimeoutError)
			return;
		disconnect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)));
		disconnect(app, SIGNAL(dataReady()), this, SLOT(dataReady()));
		disconnect(app, SIGNAL(SelfTestStart(QString)), this, SLOT(SelfTestStart(QString)));
		disconnect(app, SIGNAL(SelfTestComplete(QString)), this, SLOT(SelfTestComplete(QString)));
		disconnect(app, SIGNAL(QueryOption(QString, int&)), this, SLOT(QueryOption(QString, int&)));
		disconnect(app, SIGNAL(toProtocols(QString)), this, SLOT(toProtocols(QString)));
		disconnect(app, SIGNAL(toLogs(QString, int)), this, SLOT(toLogs(QString, int)));
		disconnect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)));
		disconnect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList&, int&)), this, SLOT(emitRemoteCall(QString, QVariantList&, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
	}
	void bkoi1_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
	{
		app = _app;
		connect(app, SIGNAL(timeStamp(QString&)), this, SLOT(timeStamp(QString&)), Qt::DirectConnection);
		data_map.insert("timeStamp(QString&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(dataReady()), this, SLOT(dataReady()), Qt::DirectConnection);
		data_map.insert("dataReady()", std::shared_ptr<SignalData>(new SignalData()));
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
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));

	}

	void bkoi1_Socket_RPC_SLOT_Object::read_data()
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

	void bkoi1_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void bkoi1_Socket_RPC_SIGNAL_Object::read_data()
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

	void bkoi1_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::dataReady()
	{
		auto& descriptor = *data_map["dataReady()"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("dataReady()");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal dataReady  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal dataReady sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal dataReady finished").arg(objectName()));
	}
	void bkoi1_Socket_RPC_SIGNAL_Object::SelfTestStart(QString msg)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::SelfTestComplete(QString msg)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::toLogs(QString message, int msgType)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList& args, int& res)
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
	void bkoi1_Socket_RPC_SIGNAL_Object::keepAlive()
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
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant bkoi1_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant bkoi1_Socket_RPC_SLOT_Object::setDefaultPath(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::keepClientAlive(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::toLog(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::TestModules(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::SetDepModules(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ReconfigModules(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::TestAllModules(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::USTANOVIT_OBMEN_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			int res = app->USTANOVIT_OBMEN_MKO(NOMER);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::USTANOVIT_LINIYA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString LINIYA = _values.at(0).value<QString>();
			int res = app->USTANOVIT_LINIYA_MKO(LINIYA);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIYA_MKO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int ZNACH = _values.at(1).value<int>();
			int CHISLO = _values.at(2).value<int>();
			int POZ = _values.at(3).value<int>();
			int BIT = _values.at(4).value<int>();
			int res = app->USTANOVIT_ISKAZHENIYA_MKO(IMYA, ZNACH, CHISLO, POZ, BIT);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::SNYAT_ISKAZHENIYA_MKO(QVariantList& _values)
	{
		try
		{
			int res = app->SNYAT_ISKAZHENIYA_MKO();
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QVariantList SD1 = _values.at(2).value<QVariantList>();
			int res = app->ZAPIS_AB_NEP(A, P_A, SD1);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::CHTENIE_AB_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			int CHSD = _values.at(2).value<int>();
			int res = app->CHTENIE_AB_NEP(A, P_A, CHSD);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::VYDAT_OU_NEP(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int A = _values.at(1).value<int>();
			int res = app->VYDAT_OU_NEP(IMYA, A);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ZADAT_NAPRYAZHENIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NAPR = _values.at(0).value<int>();
			int KANAL = _values.at(1).value<int>();
			int res = app->ZADAT_NAPRYAZHENIE(NAPR, KANAL);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ZAPIS_AB_NEP_FAJL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int A = _values.at(0).value<int>();
			int P_A = _values.at(1).value<int>();
			QString IMYA_FAILA = _values.at(2).value<QString>();
			int ZAD = _values.at(3).value<int>();
			int res = app->ZAPIS_AB_NEP_FAJL(A, P_A, IMYA_FAILA, ZAD);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::PEREZAGRUZIT_MONITOR(QVariantList& _values)
	{
		try
		{
			int res = app->PEREZAGRUZIT_MONITOR();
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::UST_VYX_MFSK24E(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList MASKA = _values.at(0).value<QVariantList>();
			QVariantList NOV_ZNACH = _values.at(1).value<QVariantList>();
			int res = app->UST_VYX_MFSK24E(MASKA, NOV_ZNACH);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::IMP_KOM_MFSK24E(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList MASKA = _values.at(0).value<QVariantList>();
			double T = _values.at(1).value<double>();
			int res = app->IMP_KOM_MFSK24E(MASKA, T);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::KONTROL_SI_BAO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString ET_SHPK = _values.at(1).value<QString>();
			QString ET_UPK = _values.at(2).value<QString>();
			double MO_POGRESH = _values.at(3).value<double>();
			double SKO_POGRESH = _values.at(4).value<double>();
			QString IMYA_FAJLA_GAS = _values.at(5).value<QString>();
			int res = app->KONTROL_SI_BAO(IMYA_DIR, ET_SHPK, ET_UPK, MO_POGRESH, SKO_POGRESH, IMYA_FAJLA_GAS);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::KONTROL_BAO_DEFEKT(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QVariantList D_SHPK1 = _values.at(1).value<QVariantList>();
			QVariantList D_UPK1 = _values.at(2).value<QVariantList>();
			int STOLB = _values.at(3).value<int>();
			int STR = _values.at(4).value<int>();
			int AMP = _values.at(5).value<int>();
			QString IMYA_FAJLA_GAS = _values.at(6).value<QString>();
			int res = app->KONTROL_BAO_DEFEKT(IMYA_DIR, D_SHPK1, D_UPK1, STOLB, STR, AMP, IMYA_FAJLA_GAS);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::PREOBRAZ_KADR_V_KU10_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_VX_DIR = _values.at(0).value<QString>();
			QString IMYA_VYX_DIR = _values.at(1).value<QString>();
			int res = app->PREOBRAZ_KADR_V_KU10_BKOI(IMYA_VX_DIR, IMYA_VYX_DIR);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::POBIT_SRAVN_KADR_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_KADRA = _values.at(0).value<QString>();
			QString ETALON_SHPK = _values.at(1).value<QString>();
			QString ETALON_UPK = _values.at(2).value<QString>();
			int N = _values.at(3).value<int>();
			int res = app->POBIT_SRAVN_KADR_BKOI(IMYA_KADRA, ETALON_SHPK, ETALON_UPK, N);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::KONTROL_SI_SPO_BO(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QVariantList ETALON1 = _values.at(1).value<QVariantList>();
			int res = app->KONTROL_SI_SPO_BO(IMYA_DIR, ETALON1);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::SRAVN_SI_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString FAJL_ETALON = _values.at(0).value<QString>();
			QString PUT_K_KADRAM = _values.at(1).value<QString>();
			int res = app->SRAVN_SI_BKOI(FAJL_ETALON, PUT_K_KADRAM);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::POBIT_SRAVN_FAJLY_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_FAJLA1 = _values.at(0).value<QString>();
			QString IMYA_FAJLA2 = _values.at(1).value<QString>();
			int NOMER = _values.at(2).value<int>();
			int CHBN = _values.at(3).value<int>();
			int res = app->POBIT_SRAVN_FAJLY_BKOI(IMYA_FAJLA1, IMYA_FAJLA2, NOMER, CHBN);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::KONTROL_SP_TEST_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			int STR_NACH = _values.at(2).value<int>();
			int STR_KON = _values.at(3).value<int>();
			int CHBN = _values.at(4).value<int>();
			QVariantList ETALON1 = _values.at(5).value<QVariantList>();
			int TAKT = _values.at(6).value<int>();
			int res = app->KONTROL_SP_TEST_BKOI(IMYA_DIR, REZHIM, STR_NACH, STR_KON, CHBN, ETALON1, TAKT);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::KONTROL_SP_TEST_BKOI_FAJL(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString REZHIM = _values.at(1).value<QString>();
			int STR_NACH = _values.at(2).value<int>();
			int STR_KON = _values.at(3).value<int>();
			int CHBN = _values.at(4).value<int>();
			QString IMYA_FAJLA = _values.at(5).value<QString>();
			int TAKT = _values.at(6).value<int>();
			int res = app->KONTROL_SP_TEST_BKOI_FAJL(IMYA_DIR, REZHIM, STR_NACH, STR_KON, CHBN, IMYA_FAJLA, TAKT);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::KONTROL_STR_GAS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DIR = _values.at(0).value<QString>();
			QString ETALON = _values.at(1).value<QString>();
			int res = app->KONTROL_STR_GAS(IMYA_DIR, ETALON);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::REZHIM_PRIYOM_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int res = app->REZHIM_PRIYOM_BKOI(REZHIM);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ZAPUSK_PRIYOM_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REZHIM = _values.at(0).value<QString>();
			int KADROV = _values.at(1).value<int>();
			int res = app->ZAPUSK_PRIYOM_BKOI(REZHIM, KADROV);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::VYGRUZKA_PRIYOM_BKOI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int res = app->VYGRUZKA_PRIYOM_BKOI(IMYA);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::RCVS_NACHAT_PRIYOM_CVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PUT = _values.at(0).value<QString>();
			int CHIS_CVS = _values.at(1).value<int>();
			int res = app->RCVS_NACHAT_PRIYOM_CVS(PUT, CHIS_CVS);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::RCVS_STOP_PRIYOM_CVS(QVariantList& _values)
	{
		try
		{
			int res = app->RCVS_STOP_PRIYOM_CVS();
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::RCVS_OPROS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int REZ = _values.at(0).value<int>();
			int res = app->RCVS_OPROS(REZ);
			_values[0] = REZ;
			SRPCSignalClass::Instance().toLog(QString("%1 REZ = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::VKLYUCHIT_NI_RTRCVS(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_NI_RTRCVS();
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::VYKLYUCHIT_NI_RTRCVS(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_NI_RTRCVS();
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ISPOLZOVAT_BI_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString FZU1 = _values.at(0).value<QString>();
			QString FZU2 = _values.at(1).value<QString>();
			QString FZU3 = _values.at(2).value<QString>();
			QString FZU4 = _values.at(3).value<QString>();
			int res = app->ISPOLZOVAT_BI_RTRCVS(FZU1, FZU2, FZU3, FZU4);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::VKLYUCHIT_REG_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SHPK_OSN = _values.at(0).value<QString>();
			QString SHPK_REZ = _values.at(1).value<QString>();
			QString UPK_OSN = _values.at(2).value<QString>();
			QString UPK_REZ = _values.at(3).value<QString>();
			int res = app->VKLYUCHIT_REG_RTRCVS(SHPK_OSN, SHPK_REZ, UPK_OSN, UPK_REZ);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::ISTOCHNIK_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString REAL_IMIT = _values.at(0).value<QString>();
			QString RPR_RFS_IMIT = _values.at(1).value<QString>();
			int res = app->ISTOCHNIK_RTRCVS(REAL_IMIT, RPR_RFS_IMIT);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::DOSTAVKA_RTRCVS(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString DOSTAVKA = _values.at(0).value<QString>();
			int res = app->DOSTAVKA_RTRCVS(DOSTAVKA);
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::getStatus(QVariantList& _values)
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
	QVariant bkoi1_Socket_RPC_SLOT_Object::connect_to_monitor(QVariantList& _values)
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
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
	QVariant bkoi1_Socket_RPC_SLOT_Object::Modules(QVariantList& _values)
	{
		return app->QueryTestList();
	}
	QVariant bkoi1_Socket_RPC_SLOT_Object::MKO_buf(QVariantList& _values)
	{
		return app->QueryMKOBuf();
	}
	QVariant bkoi1_Socket_RPC_SLOT_Object::prop_OS(QVariantList& _values)
	{
		return app->get_OS();
	}
	QVariant bkoi1_Socket_RPC_SLOT_Object::prop_EXCHANGE_FLAG(QVariantList& _values)
	{
		return app->get_exchange_flag();
	}

