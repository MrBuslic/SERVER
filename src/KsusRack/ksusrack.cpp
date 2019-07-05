// ksusrack.cpp - реализация функций класса KsusRack

#include "ksusrack.h"

#include <QtCore>


KsusRack::KsusRack(const QString &name, const QString &ip, quint16 port, QObject *parent) :
	QTcpSocket(parent),
	ip_(ip),
	port_(port),
	command_counter_(0),
	awaited_command_(NULL_COMMAND),
	connection_timeout_(3000),
	report_(),
	report_stream_(&report_, QIODevice::ReadOnly),
	timer_(this),
	machine_(this)
{
	int id = qRegisterMetaType<KsusRackCommand::Ptr>();

	this->QObject::setObjectName(name);
	setReadBufferSize(0);
	timer_.setSingleShot(true);

	connection_commands_list_.append("connect");
	connection_commands_list_.append("disconnect");

	QState* working_states = new QState(&machine_);
	QState* ready_read_waiting = new QState(working_states);
	QHistoryState* ready_read_waiting_h = new QHistoryState(ready_read_waiting);
	QState* connection_states = new QState(working_states);
	QState* disconnected = new QState(&machine_);
	QState* connecting = new QState(connection_states);
	QState* connected = new QState(ready_read_waiting); // Очередь пуста
	QState* waiting_report = new QState(ready_read_waiting); // В очереди есть команды
	QState* sending = new QState(ready_read_waiting);
	ready_read_waiting->setInitialState(connected);
	QState* processing_report = new QState(working_states);
	QState* disconnecting = new QState(connection_states);
	QState* timeout = new QState(working_states);
	machine_.setInitialState(disconnected);

	connect(disconnected, SIGNAL(entered()), this, SLOT(disconnectedOnEntry()));
	connect(connecting, SIGNAL(entered()), this, SLOT(connectingOnEntry()));
	connect(connected, SIGNAL(entered()), this, SLOT(connectedOnEntry()));
	connect(sending, SIGNAL(entered()), this, SLOT(sendingOnEntry()));
	connect(waiting_report, SIGNAL(entered()), this, SLOT(waitingReportOnEntry()));
	connect(processing_report, SIGNAL(entered()), this, SLOT(processingReportOnEntry()));
	connect(disconnecting, SIGNAL(entered()), this, SLOT(disconnectingOnEntry()));
	connect(timeout, SIGNAL(entered()), this, SLOT(timeoutOnEntry()));
	connect(ready_read_waiting, SIGNAL(entered()), this, SLOT(readyReadWaitingOnEntry()));
	connect(this, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(ksusrackError()));
	
	// working_state
	working_states->addTransition(this, SIGNAL(ksusRackErrors()), disconnected);

	// disconnected
	CommandSignalTransition* disconnected_1 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), connecting, "connect", ksus_rack_codes::new_command);
	disconnected->addTransition(disconnected_1);
	CommandSignalTransition* disconnected_2 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), processing_report, "disconnect", ksus_rack_codes::new_command);
	disconnected->addTransition(disconnected_2);
	CommandSignalTransition* disconnected_3 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), processing_report, "ksusrack", ksus_rack_codes::new_command);
	disconnected->addTransition(disconnected_3);

	// connection_states
	connection_states->addTransition(&timer_, SIGNAL(timeout()), timeout);

	// connecting
	connecting->addTransition(this, SIGNAL(connected()), processing_report);

	// Сначала следует добавлять наиболее частые для конкретного состояния переходы
	// connected
	CommandSignalTransition* connected_1 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), sending, "ksusrack", ksus_rack_codes::new_command);
	connected->addTransition(connected_1);
	CommandSignalTransition* connected_2 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), processing_report, "connect");
	connected->addTransition(connected_2);
	CommandSignalTransition* connected_3 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), disconnecting, "disconnect");
	connected->addTransition(connected_3);

	// disconnecting
	disconnecting->addTransition(this, SIGNAL(disconnected()), processing_report);

	// sending
	sending->addTransition(this, SIGNAL(waits()), waiting_report);
	CommandSignalTransition* sending_1 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), connected, "ksusrack");
	sending->addTransition(sending_1);

	// waiting_report
	waiting_report->addTransition(&timer_, SIGNAL(timeout()), timeout);

	// ready_read_waiting
	ready_read_waiting->addTransition(this, SIGNAL(readyRead()), processing_report);

	// processing report
	CommandSignalTransition* processing_report_1 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), disconnected, "ksusrack", ksus_rack_codes::connection_error);
	processing_report->addTransition(processing_report_1);
	CommandSignalTransition* processing_report_2 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), connected, "ksusrack");
	processing_report->addTransition(processing_report_2);
	CommandSignalTransition* processing_report_3 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), connected, "connect", ksus_rack_codes::success);
	processing_report->addTransition(processing_report_3);
	CommandSignalTransition* processing_report_4 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), disconnected, "disconnect", ksus_rack_codes::success);
	processing_report->addTransition(processing_report_4);
	processing_report->addTransition(this, SIGNAL(reports()), ready_read_waiting_h);

	// timeout
	CommandSignalTransition* timeout_1 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), disconnected, "connect", ksus_rack_codes::connection_error);
	timeout->addTransition(timeout_1);
	CommandSignalTransition* timeout_2 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), connected, "disconnect", ksus_rack_codes::connection_error);
	timeout->addTransition(timeout_2);
	CommandSignalTransition* timeout_3 = new CommandSignalTransition(this, SIGNAL(commands(KsusRackCommand::Ptr)), connected, "ksusrack");
	timeout->addTransition(timeout_3);

	machine_.start();
}

KsusRack::~KsusRack()
{
	machine_.stop();
}

void KsusRack::disconnectedOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "disconnected state" << timeStamp();
		abort();
		timer_.stop();
		report_.clear();
		clearCommandQueue();
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в disconnectedOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::connectingOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "connecting state" << timeStamp();
		timer_.start(connection_timeout_);
		command_queue_.head()->setStatus(ksus_rack_codes::first_report);

		if(command_queue_.head()->getSenderId() == 0)
			report_wait_mutex_.lock(); // перед подключением ждём, пока мютекс освободится в функции sendCommand
		connectToHost(ip_, port_);
		if(command_queue_.head()->getSenderId() == 0)
			report_wait_mutex_.unlock();
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в connectingOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::connectedOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "connected state" << timeStamp();
		QMutexLocker locker(&command_queue_mutex_);
		if (command_queue_.size())
			emit commands(command_queue_.head());
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в connectedOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::disconnectingOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "disconnecting state" << timeStamp();
		timer_.start(connection_timeout_);
		command_queue_.head()->setStatus(ksus_rack_codes::first_report);

		if(command_queue_.head()->getSenderId() == 0)
			report_wait_mutex_.lock(); // перед отключением ждём, пока мютекс освободится в функции sendCommand
		disconnectFromHost();
		if(command_queue_.head()->getSenderId() == 0)
			report_wait_mutex_.unlock();
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в disconnectingOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::sendingOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "sending state" << timeStamp();
		QMutexLocker locker(&command_queue_mutex_);
		KsusRackCommand::Ptr command = command_queue_.head();

		if(command->getSenderId() == 0)
			report_wait_mutex_.lock(); // перед отправкой команды ждём, пока мютекс освободится в функции sendCommand
		if(command->getStatus() == ksus_rack_codes::new_command)
			this->write(command->getData()); // отправляем команду
		if(command->getSenderId() == 0)
			report_wait_mutex_.unlock();

		if(command->getNeedReport())
		{
			command_queue_.head()->setStatus(ksus_rack_codes::first_report);
			emit waits();
		}
		else
		{
			command->setStatus(ksus_rack_codes::success);
			removeCommandFromQueue();
		}
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в sendingOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::waitingReportOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "waiting_report state" << timeStamp();
		if(!timer_.isActive())
			timer_.start(command_queue_.head()->getReportTimeout());


		if (bytesAvailable())
		{
			qDebug() << "bytesAvailable in waiting on Entry!";
			emit readyRead();
		}
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в waitingReportOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::processingReportOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "processing_report state" << timeStamp();
		QString report_status = "";
		KsusRackCommand::Ptr command = std::make_shared<KsusRackCommand>();
		QString command_name = "";
		report_status = this->receive();

		qDebug() << this->objectName() << "receive:" << report_status << timeStamp();
		if(report_status == "message")
		{
			emit reports();
			emit messages(report_);
	
		}		
		else if(report_status == "chunk")
			emit reports();
		else
		{
			timer_.stop();
			QMutexLocker locker(&command_queue_mutex_);
			if(!command_queue_.size())
			{
				ksusrackError(QString("Принято донесение от %1 при пустой очереди команд").arg(this->objectName()), false);
				emit reports();
				return;
			}
			command = command_queue_.head(); // указатель на последнюю отправленную команду
			command_name = command->getName();
			if(getConnectionCommandList().contains(command->getName()))
				command->setStatus(ksus_rack_codes::success);
			else // все команды, кроме подключения/отключения
			{
				if(this->state() == QAbstractSocket::UnconnectedState)
				{
					toProtocol(QString("Выполнение команды невозможно, так как соединение с %1 не установлено").arg(this->objectName()));
					toProtocol(QString("Команда: %1; Номер: %2").arg(command->getName()).arg(command->getNumber()));
					command->setStatus(ksus_rack_codes::connection_error);
				}
				else if(command->getStatus() < ksus_rack_codes::first_report || command->getStatus() > ksus_rack_codes::connection_error)
				{
					ksusrackError(QString("Принято донесение от %1 при отсутствии отправленной команды").arg(this->objectName()), false);
					emit reports();
					return;
				}			
				else
					command->setStatus(this->processReport(command));
			}

			if(command->getStatus() > ksus_rack_codes::success && command->getStatus() < ksus_rack_codes::connection_error) // если ждём N-го донесения
				emit reports();
			else
				removeCommandFromQueue();
		}
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в processingReportOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::timeoutOnEntry()
{
	try
	{
		qDebug() << objectName() << ":" << "timeout state" << timeStamp();
		QMutexLocker locker(&command_queue_mutex_);
		KsusRackCommand::Ptr command = command_queue_.head(); // указатель на последнюю отправленную команду
		if(getConnectionCommandList().contains(command->getName()))
			command->setStatus(ksus_rack_codes::connection_error);
		else
		{
			toProtocol(QString("Таймаут ожидания донесения от %1").arg(this->objectName()));
			toProtocol(QString("Команда: %1, номер: %2").arg(command->getName()).arg(command->getNumber()));
			command->setStatus(ksus_rack_codes::timeout);
		}
		removeCommandFromQueue();
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в timeoutOnEntry()").arg(this->objectName()));
	}
}

void KsusRack::readyReadWaitingOnEntry()
{
	//qDebug() << objectName() << ":" << "ready_read_waiting state" << timeStamp();
	if(bytesAvailable())
		emit readyRead();
}

void KsusRack::smartSleep(quint16 wait_time)
{
	for(quint32 i = 0; i <= wait_time; i += 100)
	{
		QThread::msleep(100);
		QCoreApplication::processEvents();
	}
}

quint16 KsusRack::makeNewCommandNumber()
{
	if(command_counter_ == 0xFFFF)
		command_counter_ = 0;
	else
		command_counter_++;

	return command_counter_;
}

int KsusRack::sendCommand(QString name, QVariantList arg, int sender_id, bool chain, bool need_report, int waiting_time)
{
	try
	{
		int res = ksus_rack_codes::error;
		KsusRackCommand::Ptr new_command = addCommand(name, arg, sender_id, chain, need_report, waiting_time);
		if(sender_id == 0) // если sender_id равен 0, функция выполняется в потоке оператора
		{
			report_wait_mutex_.lock();
			setAwaitedCommand(new_command->getNumber());
			if(!chain)
				emit commands(new_command);
			if(!report_received_.wait(&report_wait_mutex_, waiting_time))
			{
				toProtocol(QString("Обработка команды в %1 не выполнена").arg(this->objectName()));
				toProtocol(QString("Команда: %1, номер: %2").arg(new_command->getName()).arg(new_command->getNumber()));
			}
			else
				res = new_command->getStatus();
			setAwaitedCommand(NULL_COMMAND);
			report_wait_mutex_.unlock();
		}
		else if(!chain)
			emit commands(new_command);

		if (sender_id == 0)
			return res;
		else
			return ksus_rack_codes::success;
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
		return 1;
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в sendCommand()").arg(this->objectName()));
		return 1;
	}
}

KsusRackCommand::Ptr KsusRack::addCommand(QString name, QVariantList arg, int sender_id, bool chain, bool need_report, int report_timeout)
{
	try
	{
		KsusRackCommand::Ptr new_command = nullptr;
		{
			QMutexLocker locker(&command_queue_mutex_);
			if (connection_commands_list_.contains(name))
				new_command = std::make_shared<KsusRackCommand>(makeNewCommandNumber(), name, QVariantList());
			else
				new_command = makeCommand(makeNewCommandNumber(), name, arg, chain, need_report, report_timeout);
			new_command->setSenderId(sender_id);
			command_queue_.enqueue(new_command);
			qDebug() << objectName() << ":" << "command " << name << " added to queue " << timeStamp() << "queue size: " << command_queue_.size();
		}
		//if(!chain)
		//	emit commands(new_command);
		return new_command;
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
		return nullptr;
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в addCommand()").arg(this->objectName()));
		return nullptr;
	}
}

void KsusRack::clearCommandQueue()
{
	try
	{
		QMutexLocker locker(&command_queue_mutex_);
		KsusRackCommand::Ptr command = nullptr;
		int size = command_queue_.size();
		if(size)
		{
			for(int i = 0; i < size; i++)
			{
				command_queue_.head()->setStatus(ksus_rack_codes::connection_error); // проставляем ошибку
				removeCommandFromQueue();
			}
		}
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в clearCommandQueue()").arg(this->objectName()));
	}
}

void KsusRack::ksusrackError(QString error_string, bool emit_signal)
{
	if(!machine_.configuration().contains(machine_.initialState())) // если автомат не в состоянии disconnected
		toProtocols(QString("Ошибка при работе с %1: %2").arg(this->objectName(), error_string == "" ? this->errorString() : error_string));
	if(emit_signal)
		emit ksusRackErrors();
}

void KsusRack::removeCommandFromQueue(bool emit_signal)
{
	try
	{
		KsusRackCommand::Ptr command = command_queue_.dequeue();
		if(emit_signal)
			emit commands(command); // удаляем команду из очереди

		if (command->getNumber() == awaited_command_)
			report_received_.wakeAll(); // освобождаем поток оператора
		

		// Если команда выполнилась с ошибкой, и следующая команда связана с ней, удаляем следующую
		if(command->getStatus() != ksus_rack_codes::success && command->getChain())
		{
			command_queue_.head()->setStatus(ksus_rack_codes::error);
			// При удалении сигнал с командой не передаётся
			removeCommandFromQueue(false);
		}
	}
	catch (std::exception &err)
	{
		toProtocol(err.what());
	}
	catch (...)
	{
		toProtocol(QString("Неизвестное исключение: %1 в removeCommandFromQueue()").arg(this->objectName()));
	}
}