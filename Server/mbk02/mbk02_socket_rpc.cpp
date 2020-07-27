	#include "mbk02_socket_rpc.h"

int mbk02_Socket_RPC_SLOT_Object::obj_num = 0;
int mbk02_Socket_RPC_SIGNAL_Object::obj_num = 0;
int mbk02_Socket_RPC_SIGNAL_Object::call_number = 0;
int mbk02_Socket_RPC_SLOT_Thread::obj_num = 0;

	mbk02_Socket_RPC_SIGNAL_Thread::mbk02_Socket_RPC_SIGNAL_Thread() : QThread()
	{
		setObjectName("mbk02_Socket_RPC_SIGNAL_Thread");
	}

	void mbk02_Socket_RPC_SIGNAL_Thread::run()
	{
		rpc_srv = new mbk02_Socket_RPC_SIGNAL_Server(conn_ip, conn_port);
		rpc_srv->set_app(app);
		SRPCSignalClass::Instance().toLog("mbk02 signal thread started");
		exec();
	}

	mbk02_Socket_RPC_SIGNAL_Server::mbk02_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port)
	{
		rpc_server = new QTcpServer;
		connect(rpc_server, SIGNAL(newConnection()), this, SLOT(tcp_slot()));
		rpc_server->listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("signal server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));

	}

	void mbk02_Socket_RPC_SIGNAL_Server::tcp_slot()
	{
		SRPCSignalClass::Instance().toLog("mbk02 signal client connected");
		std::shared_ptr<mbk02_Socket_RPC_SIGNAL_Object> tmp_obj(new mbk02_Socket_RPC_SIGNAL_Object);
		tmp_obj->set_app(app);
		tmp_obj->set_socket(rpc_server->nextPendingConnection());
		rpc_objects << tmp_obj;
	}

	mbk02_Socket_RPC_SLOT_Server_Thread::mbk02_Socket_RPC_SLOT_Server_Thread() : QThread()
	{
		setObjectName("Socket_RPC_SLOT_Server_Thread");
	}

	mbk02_Socket_RPC_SLOT_Server::mbk02_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app) : QTcpServer(), app(_app)
	{
		listen(((_conn_ip == "") ? QHostAddress::Any : QHostAddress(_conn_ip)), _conn_port);
		SRPCSignalClass::Instance().toLog(QString("slot server started listen ip %1 port %2").arg(_conn_ip).arg(_conn_port));
	}


	void mbk02_Socket_RPC_SLOT_Server_Thread::run()
	{
		rpc_srv = new mbk02_Socket_RPC_SLOT_Server(conn_ip, conn_port, app);
		SRPCSignalClass::Instance().toLog("mbk02 slot thread started");
		exec();
	}

	void mbk02_Socket_RPC_SLOT_Thread::run()
	{
		rpc_obj = std::shared_ptr<mbk02_Socket_RPC_SLOT_Object>(new mbk02_Socket_RPC_SLOT_Object(app, socketDescriptor));
		exec();
	}

	mbk02_Socket_RPC_SLOT_Thread::mbk02_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor) : app(_app), socketDescriptor(_socketDescriptor)
	{
	setObjectName(QString("mbk02_Socket_RPC_SLOT_Thread_%1").arg(obj_num++));
	}

	void mbk02_Socket_RPC_SLOT_Server::incomingConnection(qintptr socketDescriptor)
	{
		SRPCSignalClass::Instance().toLog("mbk02 slot client connected");
		std::shared_ptr<mbk02_Socket_RPC_SLOT_Thread> tmp_obj(new mbk02_Socket_RPC_SLOT_Thread(app, socketDescriptor));
		tmp_obj->start();
		rpc_objects << tmp_obj;
	}

	mbk02_Socket_RPC_SLOT_Object::mbk02_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor) : QObject(), with_return(false), app(_app)
	{
	setObjectName(QString("mbk02_SLOT_Object_%1").arg(obj_num++));
		operators_map["QuerySlots()"] = &mbk02_Socket_RPC_SLOT_Object::QuerySlots;
		///////////////////////////////////////////////////////////////////////
		operators_map["stopWorking()"] = &mbk02_Socket_RPC_SLOT_Object::stopWorking;
		operators_map["is_alive()"] = &mbk02_Socket_RPC_SLOT_Object::is_alive;
		operators_map["time_stamp()"] = &mbk02_Socket_RPC_SLOT_Object::time_stamp;
		operators_map["toProtocol(QString)"] = &mbk02_Socket_RPC_SLOT_Object::toProtocol;
		operators_map["toLog(QString)"] = &mbk02_Socket_RPC_SLOT_Object::toLog;
		operators_map["changeStatusFunc(QString, QString)"] = &mbk02_Socket_RPC_SLOT_Object::changeStatusFunc;
		operators_map["TestModules(QVariantList)"] = &mbk02_Socket_RPC_SLOT_Object::TestModules;
		operators_map["SetDepModules(QVariantList)"] = &mbk02_Socket_RPC_SLOT_Object::SetDepModules;
		operators_map["ReconfigModules(QVariantList)"] = &mbk02_Socket_RPC_SLOT_Object::ReconfigModules;
		operators_map["TestAllModules()"] = &mbk02_Socket_RPC_SLOT_Object::TestAllModules;
		operators_map["USTANOVIT_MOSHHNOST_KPRD(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_MOSHHNOST_KPRD;
		operators_map["PODKLYUCHIT_KPRD_VXOD(QString)"] = &mbk02_Socket_RPC_SLOT_Object::PODKLYUCHIT_KPRD_VXOD;
		operators_map["IMYA_DISKA_KPRD(QString)"] = &mbk02_Socket_RPC_SLOT_Object::IMYA_DISKA_KPRD;
		operators_map["SFORMIROVAT_LITERY_KPRD(int, int, int, int)"] = &mbk02_Socket_RPC_SLOT_Object::SFORMIROVAT_LITERY_KPRD;
		operators_map["USTANOVIT_KPRD_CHASTOTA(int, QString)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_KPRD_CHASTOTA;
		operators_map["USTANOVIT_SKOROST_KPI(QString)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_SKOROST_KPI;
		operators_map["USTANOVIT_DLINA_KPI(QString)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_DLINA_KPI;
		operators_map["USTANOVIT_ISKAZHENIE_KPI(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIE_KPI;
		operators_map["USTANOVIT_NORMA_KPI()"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NORMA_KPI;
		operators_map["USTANOVIT_NKL_SINXR(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NKL_SINXR;
		operators_map["USTANOVIT_NKP_SINXR(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NKP_SINXR;
		operators_map["USTANOVIT_NVS_SINXR(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NVS_SINXR;
		operators_map["USTANOVIT_SCHZK_SINXR(int, int, int, int, int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_SCHZK_SINXR;
		operators_map["USTANOVIT_NK_KPI(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NK_KPI;
		operators_map["AVTO_SINXR(QString, int)"] = &mbk02_Socket_RPC_SLOT_Object::AVTO_SINXR;
		operators_map["USTANOVIT_PK1()"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_PK1;
		operators_map["USTANOVIT_PK2(int)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_PK2;
		operators_map["PEREDAT_PK1()"] = &mbk02_Socket_RPC_SLOT_Object::PEREDAT_PK1;
		operators_map["PEREDAT_PK2()"] = &mbk02_Socket_RPC_SLOT_Object::PEREDAT_PK2;
		operators_map["KONTROL_KPI1(int, int)"] = &mbk02_Socket_RPC_SLOT_Object::KONTROL_KPI1;
		operators_map["KONTROL_KPI2(QString, int)"] = &mbk02_Socket_RPC_SLOT_Object::KONTROL_KPI2;
		operators_map["KONTROL_NET_SCHZK(QString, QString)"] = &mbk02_Socket_RPC_SLOT_Object::KONTROL_NET_SCHZK;
		operators_map["KONTROL_NET_KPI(QString, QString)"] = &mbk02_Socket_RPC_SLOT_Object::KONTROL_NET_KPI;
		operators_map["KONTROL_KPI2_DINAMIKA(QString, QString, int)"] = &mbk02_Socket_RPC_SLOT_Object::KONTROL_KPI2_DINAMIKA;
		operators_map["KONTROL_RKN(QString, QString)"] = &mbk02_Socket_RPC_SLOT_Object::KONTROL_RKN;
		operators_map["VYDAT_VX1_RKN(QString, int, QString)"] = &mbk02_Socket_RPC_SLOT_Object::VYDAT_VX1_RKN;
		operators_map["VYDAT_KPRD(QString)"] = &mbk02_Socket_RPC_SLOT_Object::VYDAT_KPRD;
		operators_map["VYDAT_KPI_NEPRER(int, int)"] = &mbk02_Socket_RPC_SLOT_Object::VYDAT_KPI_NEPRER;
		operators_map["VYDAT_KPI(int, int, int, int)"] = &mbk02_Socket_RPC_SLOT_Object::VYDAT_KPI;
		operators_map["VYDAT_KPI_TEXN(int, int, QString, int)"] = &mbk02_Socket_RPC_SLOT_Object::VYDAT_KPI_TEXN;
		operators_map["KONFIG_PAUZA_KPRD(int)"] = &mbk02_Socket_RPC_SLOT_Object::KONFIG_PAUZA_KPRD;
		operators_map["MOSHHNOST_KPRD_DINAMIKA(QString, QString)"] = &mbk02_Socket_RPC_SLOT_Object::MOSHHNOST_KPRD_DINAMIKA;
		operators_map["CHTENIE_PARAMETROV_KPI(QVariantList&)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_KPI;
		operators_map["CHTENIE_PARAMETROV_SINXR(QVariantList&)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_SINXR;
		operators_map["CHTENIE_NK(int&)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_NK;
		operators_map["VKLYUCHIT_PIT_MBK02()"] = &mbk02_Socket_RPC_SLOT_Object::VKLYUCHIT_PIT_MBK02;
		operators_map["VYKLYUCHIT_PIT_MBK02()"] = &mbk02_Socket_RPC_SLOT_Object::VYKLYUCHIT_PIT_MBK02;
		operators_map["VKLYUCHIT_MBK02(int, QString)"] = &mbk02_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK02;
		operators_map["VYKLYUCHIT_MBK02(QString)"] = &mbk02_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK02;
		operators_map["IZMERIT_TOK(double&)"] = &mbk02_Socket_RPC_SLOT_Object::IZMERIT_TOK;
		operators_map["USTANOVIT_LITERU_MBK02(int, QString)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_LITERU_MBK02;
		operators_map["USTANOVIT_LITERU_MBK02_KOD(int, QString)"] = &mbk02_Socket_RPC_SLOT_Object::USTANOVIT_LITERU_MBK02_KOD;
		operators_map["SMENIT_ANTENNU_MBK02()"] = &mbk02_Socket_RPC_SLOT_Object::SMENIT_ANTENNU_MBK02;
		operators_map["CHTENIE_LITERY_MBK02(int&, QString)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_LITERY_MBK02;
		operators_map["CHTENIE_LITERY_MBK02_KOD(int&, QString)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_LITERY_MBK02_KOD;
		operators_map["CHTENIE_OK_MBK02(int&, QString)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_OK_MBK02;
		operators_map["START_REG_MBK02()"] = &mbk02_Socket_RPC_SLOT_Object::START_REG_MBK02;
		operators_map["STOP_REG_MBK02()"] = &mbk02_Socket_RPC_SLOT_Object::STOP_REG_MBK02;
		operators_map["STAT_MBK02(int&, int&)"] = &mbk02_Socket_RPC_SLOT_Object::STAT_MBK02;
		operators_map["SLOVO_MBK02(QString&)"] = &mbk02_Socket_RPC_SLOT_Object::SLOVO_MBK02;
		operators_map["OZHIDANIE(int)"] = &mbk02_Socket_RPC_SLOT_Object::OZHIDANIE;
		operators_map["CHTENIE_ARU_MBK02(QVariantList&)"] = &mbk02_Socket_RPC_SLOT_Object::CHTENIE_ARU_MBK02;
		operators_map["getStatus()"] = &mbk02_Socket_RPC_SLOT_Object::getStatus;
		///////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////
		operators_map["Modules()"] = &mbk02_Socket_RPC_SLOT_Object::Modules;
		rpc_socket = new QTcpSocket();
		rpc_socket->setSocketDescriptor(socketDescriptor);
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	mbk02_Socket_RPC_SIGNAL_Object::mbk02_Socket_RPC_SIGNAL_Object() : QObject()
	{
		setObjectName(QString("mbk02_SIGNAL_Object_%1").arg(obj_num++));
		connect(this, SIGNAL(send_signal(QByteArray*)), this, SLOT(send_signal_slot(QByteArray*)), Qt::BlockingQueuedConnection);
	}

	void mbk02_Socket_RPC_SIGNAL_Object::send_signal_func(QByteArray* _arr)
	{
		QMutexLocker locker(&signal_mutex);
		emit send_signal(_arr);
	}

	void mbk02_Socket_RPC_SLOT_Object::sock_error(QAbstractSocket::SocketError _err)
	{
		SRPCSignalClass::Instance().toLog(QString("%1 SLOT SOCK ERROR!!! %2").arg(this->objectName()).arg(_err));
	}

	void mbk02_Socket_RPC_SIGNAL_Object::set_socket(QTcpSocket* _rpc_socket)
	{
		rpc_socket = _rpc_socket;
		connect(rpc_socket, SIGNAL(readyRead()), this, SLOT(read_data()));
		connect(rpc_socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(sock_error(QAbstractSocket::SocketError)));
	}

	void mbk02_Socket_RPC_SIGNAL_Object::sock_error(QAbstractSocket::SocketError _err)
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
		disconnect(app, SIGNAL(toLogs(QString)), this, SLOT(toLogs(QString)));
		disconnect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)));
		disconnect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)));
		disconnect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)));
		disconnect(app, SIGNAL(client_list_updated(QStringList)), this, SLOT(client_list_updated(QStringList)));
		disconnect(app, SIGNAL(emitRemoteCall(QString, QVariantList, int&)), this, SLOT(emitRemoteCall(QString, QVariantList, int&)));
		disconnect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()));
		disconnect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)));
	}
	void mbk02_Socket_RPC_SIGNAL_Object::set_app(MApplication* _app)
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
		connect(app, SIGNAL(toLogs(QString)), this, SLOT(toLogs(QString)), Qt::DirectConnection);
		data_map.insert("toLogs(QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(toLogsList(QVariantList)), this, SLOT(toLogsList(QVariantList)), Qt::DirectConnection);
		data_map.insert("toLogsList(QVariantList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(changeStatus(QString, QString, QString)), this, SLOT(changeStatus(QString, QString, QString)), Qt::DirectConnection);
		data_map.insert("changeStatus(QString, QString, QString)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitAskReconnect(QString, int&)), this, SLOT(emitAskReconnect(QString, int&)), Qt::DirectConnection);
		data_map.insert("emitAskReconnect(QString, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(client_list_updated(QStringList)), this, SLOT(client_list_updated(QStringList)), Qt::DirectConnection);
		data_map.insert("client_list_updated(QStringList)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(emitRemoteCall(QString, QVariantList, int&)), this, SLOT(emitRemoteCall(QString, QVariantList, int&)), Qt::DirectConnection);
		data_map.insert("emitRemoteCall(QString, QVariantList, int&)", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(keepAlive()), this, SLOT(keepAlive()), Qt::DirectConnection);
		data_map.insert("keepAlive()", std::shared_ptr<SignalData>(new SignalData()));
		connect(app, SIGNAL(NPKError(int, QString)), this, SLOT(NPKError(int, QString)), Qt::DirectConnection);
		data_map.insert("NPKError(int, QString)", std::shared_ptr<SignalData>(new SignalData()));

	}

	void mbk02_Socket_RPC_SLOT_Object::read_data()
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

	void mbk02_Socket_RPC_SIGNAL_Object::send_signal_slot(QByteArray* _arr)
	{
		rpc_socket->write(*_arr);
		rpc_socket->waitForBytesWritten(3000);
	}

	void mbk02_Socket_RPC_SIGNAL_Object::read_data()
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

	void mbk02_Socket_RPC_SIGNAL_Object::timeStamp(QString& tim_str)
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
	void mbk02_Socket_RPC_SIGNAL_Object::dataReady()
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
	void mbk02_Socket_RPC_SIGNAL_Object::SelfTestStart(QString msg)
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
	void mbk02_Socket_RPC_SIGNAL_Object::SelfTestComplete(QString msg)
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
	void mbk02_Socket_RPC_SIGNAL_Object::QueryOption(QString message, int& accepted)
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
	void mbk02_Socket_RPC_SIGNAL_Object::toProtocols(QString message)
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
	void mbk02_Socket_RPC_SIGNAL_Object::toLogs(QString message)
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
	void mbk02_Socket_RPC_SIGNAL_Object::toLogsList(QVariantList message_list)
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
	void mbk02_Socket_RPC_SIGNAL_Object::changeStatus(QString key, QString status, QString time)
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
	void mbk02_Socket_RPC_SIGNAL_Object::emitAskReconnect(QString service_name, int& return_code)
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
	void mbk02_Socket_RPC_SIGNAL_Object::client_list_updated(QStringList addr_list)
	{
		auto& descriptor = *data_map["client_list_updated(QStringList)"].get();
		if (!descriptor.signal_needed)
			return;
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);
		tmp_stream << QString("client_list_updated(QStringList)");
		tmp_stream << (++call_number);
		SRPCSignalClass::Instance().toLog(QString("%1 from thread %2 send_signal client_list_updated  call_number %3").arg(objectName()).arg(QThread::currentThread()->objectName()).arg(call_number));
		tmp_stream << addr_list;
		SRPCSignalClass::Instance().toLog(QString("client_list_updated  call_number %2 addr_list =  %1").arg(RPCSignalClass::QVariantToString(addr_list)).arg(call_number));
		QByteArray tmp_arr2;
		QDataStream tmp_stream2(&tmp_arr2, QIODevice::WriteOnly);
		tmp_stream2 << tmp_arr.size();
		tmp_arr2 += tmp_arr;
		descriptor.mutex.lock();
		send_signal_func(&tmp_arr2);
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal client_list_updated sended").arg(objectName()));
		descriptor.mutex.lock();
		descriptor.mutex.unlock();
		SRPCSignalClass::Instance().toLog(QString("%1 send_signal client_list_updated finished").arg(objectName()));
	}
	void mbk02_Socket_RPC_SIGNAL_Object::emitRemoteCall(QString name, QVariantList args, int& res)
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
	void mbk02_Socket_RPC_SIGNAL_Object::keepAlive()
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
	void mbk02_Socket_RPC_SIGNAL_Object::NPKError(int code, QString msg)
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
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
	QVariant mbk02_Socket_RPC_SLOT_Object::QuerySlots(QVariantList& _values)
	{
		QString tmp_string;
		int _count = operators_map.keys().count();
		for (int i = 0; i < _count; ++i)
			tmp_string += operators_map.keys().at(i);
		return tmp_string;
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////

	QVariant mbk02_Socket_RPC_SLOT_Object::stopWorking(QVariantList& _values)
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
	QVariant mbk02_Socket_RPC_SLOT_Object::is_alive(QVariantList& _values)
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
	QVariant mbk02_Socket_RPC_SLOT_Object::time_stamp(QVariantList& _values)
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
	QVariant mbk02_Socket_RPC_SLOT_Object::toProtocol(QVariantList& _values)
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
	QVariant mbk02_Socket_RPC_SLOT_Object::toLog(QVariantList& _values)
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
	QVariant mbk02_Socket_RPC_SLOT_Object::changeStatusFunc(QVariantList& _values)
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
	QVariant mbk02_Socket_RPC_SLOT_Object::TestModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->TestModules(modules);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::SetDepModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->SetDepModules(modules);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::ReconfigModules(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList modules = _values.at(0).value<QVariantList>();
			app->ReconfigModules(modules);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::TestAllModules(QVariantList& _values)
	{
		try
		{
			app->TestAllModules();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_MOSHHNOST_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int MOSHH = _values.at(0).value<int>();
			int res = app->USTANOVIT_MOSHHNOST_KPRD(MOSHH);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::PODKLYUCHIT_KPRD_VXOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ANT = _values.at(0).value<QString>();
			int res = app->PODKLYUCHIT_KPRD_VXOD(ANT);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::IMYA_DISKA_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA_DISKA = _values.at(0).value<QString>();
			int res = app->IMYA_DISKA_KPRD(IMYA_DISKA);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::SFORMIROVAT_LITERY_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD_0 = _values.at(0).value<int>();
			int SHAG = _values.at(1).value<int>();
			int SDVIG_0 = _values.at(2).value<int>();
			int SDVIG_1 = _values.at(3).value<int>();
			int res = app->SFORMIROVAT_LITERY_KPRD(KOD_0, SHAG, SDVIG_0, SDVIG_1);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_KPRD_CHASTOTA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER_LITERY = _values.at(0).value<int>();
			QString RASSTROJKA = _values.at(1).value<QString>();
			int res = app->USTANOVIT_KPRD_CHASTOTA(NOMER_LITERY, RASSTROJKA);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_SKOROST_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SK = _values.at(0).value<QString>();
			int res = app->USTANOVIT_SKOROST_KPI(SK);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_DLINA_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString D = _values.at(0).value<QString>();
			int res = app->USTANOVIT_DLINA_KPI(D);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_ISKAZHENIE_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NR = _values.at(0).value<int>();
			int res = app->USTANOVIT_ISKAZHENIE_KPI(NR);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NORMA_KPI(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_NORMA_KPI();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NKL_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NKL = _values.at(0).value<int>();
			int res = app->USTANOVIT_NKL_SINXR(NKL);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NKP_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NKP = _values.at(0).value<int>();
			int res = app->USTANOVIT_NKP_SINXR(NKP);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NVS_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NVS = _values.at(0).value<int>();
			int res = app->USTANOVIT_NVS_SINXR(NVS);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_SCHZK_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int S1 = _values.at(0).value<int>();
			int S2 = _values.at(1).value<int>();
			int S3 = _values.at(2).value<int>();
			int S4 = _values.at(3).value<int>();
			int S5 = _values.at(4).value<int>();
			int res = app->USTANOVIT_SCHZK_SINXR(S1, S2, S3, S4, S5);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_NK_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NK = _values.at(0).value<int>();
			int res = app->USTANOVIT_NK_KPI(NK);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::AVTO_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PK = _values.at(0).value<QString>();
			int K = _values.at(1).value<int>();
			int res = app->AVTO_SINXR(PK, K);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_PK1(QVariantList& _values)
	{
		try
		{
			int res = app->USTANOVIT_PK1();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_PK2(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int K = _values.at(0).value<int>();
			int res = app->USTANOVIT_PK2(K);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::PEREDAT_PK1(QVariantList& _values)
	{
		try
		{
			int res = app->PEREDAT_PK1();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::PEREDAT_PK2(QVariantList& _values)
	{
		try
		{
			int res = app->PEREDAT_PK2();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONTROL_KPI1(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KPI = _values.at(0).value<int>();
			int SI = _values.at(1).value<int>();
			int res = app->KONTROL_KPI1(KPI, SI);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONTROL_KPI2(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString VS = _values.at(0).value<QString>();
			int SLOVO = _values.at(1).value<int>();
			int res = app->KONTROL_KPI2(VS, SLOVO);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONTROL_NET_SCHZK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString PR = _values.at(0).value<QString>();
			QString SOB = _values.at(1).value<QString>();
			int res = app->KONTROL_NET_SCHZK(PR, SOB);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONTROL_NET_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString KPI = _values.at(0).value<QString>();
			QString SOB = _values.at(1).value<QString>();
			int res = app->KONTROL_NET_KPI(KPI, SOB);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONTROL_KPI2_DINAMIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			QString VS = _values.at(1).value<QString>();
			int SLOVO = _values.at(2).value<int>();
			int res = app->KONTROL_KPI2_DINAMIKA(NAPR, VS, SLOVO);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONTROL_RKN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			QString PR = _values.at(1).value<QString>();
			int res = app->KONTROL_RKN(IMYA, PR);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYDAT_VX1_RKN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString IMYA = _values.at(0).value<QString>();
			int NK = _values.at(1).value<int>();
			QString PR_VNUTR = _values.at(2).value<QString>();
			int res = app->VYDAT_VX1_RKN(IMYA, NK, PR_VNUTR);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYDAT_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString ZNACH = _values.at(0).value<QString>();
			int res = app->VYDAT_KPRD(ZNACH);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYDAT_KPI_NEPRER(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int S1 = _values.at(0).value<int>();
			int Tv = _values.at(1).value<int>();
			int res = app->VYDAT_KPI_NEPRER(S1, Tv);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYDAT_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int p1 = _values.at(0).value<int>();
			int p2 = _values.at(1).value<int>();
			int p3 = _values.at(2).value<int>();
			int p4 = _values.at(3).value<int>();
			int res = app->VYDAT_KPI(p1, p2, p3, p4);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYDAT_KPI_TEXN(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int CHISLO = _values.at(0).value<int>();
			int Tz = _values.at(1).value<int>();
			QString SIMV = _values.at(2).value<QString>();
			int Tv = _values.at(3).value<int>();
			int res = app->VYDAT_KPI_TEXN(CHISLO, Tz, SIMV, Tv);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::KONFIG_PAUZA_KPRD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int CHISLO = _values.at(0).value<int>();
			int res = app->KONFIG_PAUZA_KPRD(CHISLO);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::MOSHHNOST_KPRD_DINAMIKA(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString NAPR = _values.at(0).value<QString>();
			QString SIMVOL = _values.at(1).value<QString>();
			int res = app->MOSHHNOST_KPRD_DINAMIKA(NAPR, SIMVOL);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_KPI(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_PARAMETROV_KPI(IMYA);
			_values[0] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_PARAMETROV_SINXR(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList IMYA = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_PARAMETROV_SINXR(IMYA);
			_values[0] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_NK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int IMYA = _values.at(0).value<int>();
			int res = app->CHTENIE_NK(IMYA);
			_values[0] = IMYA;
			SRPCSignalClass::Instance().toLog(QString("%1 IMYA = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VKLYUCHIT_PIT_MBK02(QVariantList& _values)
	{
		try
		{
			int res = app->VKLYUCHIT_PIT_MBK02();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYKLYUCHIT_PIT_MBK02(QVariantList& _values)
	{
		try
		{
			int res = app->VYKLYUCHIT_PIT_MBK02();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VKLYUCHIT_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOMER = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int res = app->VKLYUCHIT_MBK02(NOMER, LIN);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::VYKLYUCHIT_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString LIN = _values.at(0).value<QString>();
			int res = app->VYKLYUCHIT_MBK02(LIN);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::IZMERIT_TOK(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			double TOK = _values.at(0).value<double>();
			int res = app->IZMERIT_TOK(TOK);
			_values[0] = TOK;
			SRPCSignalClass::Instance().toLog(QString("%1 TOK = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_LITERU_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOM = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int res = app->USTANOVIT_LITERU_MBK02(NOM, LIN);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::USTANOVIT_LITERU_MBK02_KOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int res = app->USTANOVIT_LITERU_MBK02_KOD(KOD, LIN);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::SMENIT_ANTENNU_MBK02(QVariantList& _values)
	{
		try
		{
			int res = app->SMENIT_ANTENNU_MBK02();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_LITERY_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NOM = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int res = app->CHTENIE_LITERY_MBK02(NOM, LIN);
			_values[0] = NOM;
			SRPCSignalClass::Instance().toLog(QString("%1 NOM = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_LITERY_MBK02_KOD(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int KOD = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int res = app->CHTENIE_LITERY_MBK02_KOD(KOD, LIN);
			_values[0] = KOD;
			SRPCSignalClass::Instance().toLog(QString("%1 KOD = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_OK_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int OK = _values.at(0).value<int>();
			QString LIN = _values.at(1).value<QString>();
			int res = app->CHTENIE_OK_MBK02(OK, LIN);
			_values[0] = OK;
			SRPCSignalClass::Instance().toLog(QString("%1 OK = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::START_REG_MBK02(QVariantList& _values)
	{
		try
		{
			int res = app->START_REG_MBK02();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::STOP_REG_MBK02(QVariantList& _values)
	{
		try
		{
			int res = app->STOP_REG_MBK02();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::STAT_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int NULI = _values.at(0).value<int>();
			int EDINICY = _values.at(1).value<int>();
			int res = app->STAT_MBK02(NULI, EDINICY);
			_values[0] = NULI;
			SRPCSignalClass::Instance().toLog(QString("%1 NULI = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
			_values[1] = EDINICY;
			SRPCSignalClass::Instance().toLog(QString("%1 EDINICY = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[1])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::SLOVO_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QString SLOVO = _values.at(0).value<QString>();
			int res = app->SLOVO_MBK02(SLOVO);
			_values[0] = SLOVO;
			SRPCSignalClass::Instance().toLog(QString("%1 SLOVO = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::OZHIDANIE(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			int VREMYA = _values.at(0).value<int>();
			int res = app->OZHIDANIE(VREMYA);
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
	QVariant mbk02_Socket_RPC_SLOT_Object::CHTENIE_ARU_MBK02(QVariantList& _values)
	{
		try
		{
			SRPCSignalClass::Instance().toLog(QString("%1 _values = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values)));
			QVariantList ARU = _values.at(0).value<QVariantList>();
			int res = app->CHTENIE_ARU_MBK02(ARU);
			_values[0] = ARU;
			SRPCSignalClass::Instance().toLog(QString("%1 ARU = %2").arg(objectName()).arg(RPCSignalClass::QVariantToString(_values[0])));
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
	QVariant mbk02_Socket_RPC_SLOT_Object::getStatus(QVariantList& _values)
	{
		try
		{
			app->getStatus();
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
	QVariant mbk02_Socket_RPC_SLOT_Object::Modules(QVariantList& _values)
	{
		return app->QueryTestList();
	}

