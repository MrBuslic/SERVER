// icbkstatemachine.cpp - реализация функций класса IcbkStateMachine

#include "icbkstatemachine.h"

int IcbkStateMachine::global_id_ = 0;

IcbkStateMachine::IcbkStateMachine(QString name, QObject* parent) :
	QStateMachine(parent),
	timer_(this),
	result_(1)
{
	this->setObjectName(name);
	id_ = global_id_++;
	timer_.setSingleShot(true);
	connect(&timer_, SIGNAL(timeout()), this, SIGNAL(nexts()));
	connect(this, SIGNAL(finished()), &timer_, SLOT(stop()));
	connect(this, SIGNAL(stopped()), &timer_, SLOT(stop()));

	// Вставка пустого состояния для удобства индексирования состояний
	addIcbkState(&IcbkStateMachine::next);
}

// Аргумент - указатель на слот автомата, который будет выполняться при входе в состояние
void IcbkStateMachine::addIcbkState(SMFunc function)
{
	// родительское состояние для рабочего, нужно для работы финального состояния
	QState* icbkState = new QState(this);
	QState* working_state = new QState(icbkState);
	states_.append(icbkState);
	// добавляем финальное состояние для каждого промежуточного
	QFinalState* final = new QFinalState(icbkState);
	icbkState->setInitialState(working_state);
	// переход в финальное состояние по сигналу родительского автомата
	working_state->addTransition(this, SIGNAL(nexts()), final);
		
	if(function)
		connect(working_state, &QState::entered, this, function);
}

void IcbkStateMachine::start()
{
	command_numbers_.clear();
	result_ = 1;
	QStateMachine::start();
}

// Добавляет состояние, в котором автомат ждёт срабатывания таймера через заданный промежуток времени
void IcbkStateMachine::addTimerState(int pause)
{
	addIcbkState();
	pauses_.insert(states_.last(), pause);
	connect(states_.last(), SIGNAL(entered()), this, SLOT(pause()));
}

void IcbkStateMachine::addStopState()
{
	addIcbkState();
	connect(states_.last(), SIGNAL(entered()), this, SLOT(stop()));
}

void IcbkStateMachine::addIcbkMachine(IcbkStateMachine* machine, bool connect_stop_signal)
{
	machine->setParent(this);
	states_.append(static_cast<QState*>(machine));
	child_machines_.append(machine);
	// связываем сигнал об остановке дочернего автомата с родительским
	if(connect_stop_signal)
		connect(machine, SIGNAL(stopped()), this, SLOT(stop()));
	// передаём сигнал о команде ИБКУПИ в дочерний автомат
	connect(this, SIGNAL(commands(KsusRackCommand::Ptr)), machine, SLOT(checkCommand(KsusRackCommand::Ptr)));
}

void IcbkStateMachine::makeTransitions()
{
	QFinalState* final = new QFinalState(this);
	for (int i = 0; i < states_.size(); i++)
	{
		if(i != (states_.size() - 1))
			states_[i]->addTransition(states_[i], SIGNAL(finished()), states_[i + 1]);
	}
		
	// переход в финальное состояние родительского автомата
	states_.last()->addTransition(states_.last(), SIGNAL(finished()), final);
	// При переходе в финальное состояние проставляем результат работы автомата
	connect(final, SIGNAL(entered()), this, SLOT(setSuccess()));

	this->setInitialState((states_.size() > 1) ? states_[1] : states_[0]);

}

void IcbkStateMachine::setInterface(StateMachineInterface * ptr)
{
	methods_interface_ = ptr;
	// Установка интерфейса для всех дочерних автоматов
	foreach(IcbkStateMachine* buf, child_machines_)
		buf->setInterface(ptr);
}

void IcbkStateMachine::checkCommand(KsusRackCommand::Ptr ptr)
{
	// Сигнал с командой ИБКУПИ не передаётся дочерним автоматам, если главный не запущен
	if(this->isRunning())
		emit commands(ptr);

	//if (this->objectName() == "ЗАПАБ")
	//{
	//	qDebug() << command_numbers_.size();
	//}

	//if (this->isRunning() && (!command_numbers_.isEmpty() && (ptr->getNumber() == command_numbers_.head())))
	if (this->isRunning() && (command_numbers_.contains(ptr->getNumber())))
	{
		switch (ptr->getStatus())
		{
			case ksus_rack_codes::success:	command_numbers_.removeOne(ptr->getNumber());
											// Автомат переходит в следующее состояние, только если все отправленные команды выполнились
											if(command_numbers_.isEmpty())
												emit nexts();
											break;
			case ksus_rack_codes::connection_error:
			case ksus_rack_codes::timeout:
			case ksus_rack_codes::error:	command_numbers_.clear(); //Странная штука с постановкой номера в commands_number
											methods_interface_->toProtocol(QString("Ошибка при работе автомата %1. Автомат остановлен.").arg(this->objectName()));
											stop();
											break;
			default: break;
		}
	}
}

void IcbkStateMachine::pause()
{
	QMap<QState*, int>::const_iterator i = pauses_.constBegin();
	while(i != pauses_.constEnd())
	{
		if(configuration().contains(i.key()))
		{
			timer_.start(i.value());
			break;
		}
		++i;
	}	
}

// Конечный автомат ИЦБК верхнего уровня (не может быть вложенным), базовый класс
TopLevelMachine::TopLevelMachine(QString name, QObject* parent) :
	IcbkStateMachine(name, parent)
{
	connect(this, SIGNAL(finished()), this, SLOT(end()));
	connect(this, SIGNAL(stopped()), this, SLOT(end()));
}

void TopLevelMachine::end()
{
	emit machineEndeds(result_);
}


// Конечный автомат ИЦБК для обработки сообщений БАЛОИ
MessageMachine::MessageMachine(quint16 message_code, bool make_transtitons, QObject* parent) :
	TopLevelMachine(QString("%1").arg(message_code, 4, 16, QChar('0')).toUpper(), parent),
	iok_reading_(false),
	iok_reading_machine_(13, 1, 31, this)
{
	connect(this, SIGNAL(commands(KsusRackCommand::Ptr)), &iok_reading_machine_, SLOT(checkCommand(KsusRackCommand::Ptr)));

	if(make_transtitons)
		makeTransitions();
}

void MessageMachine::end()
{
	if(iok_reading_)
		iok_reading_machine_.start();

	if(result_)
		methods_interface_->toProtocol(QString("Ошибка при обработке сообщения БАЛОИ %1").arg(this->objectName()));

	TopLevelMachine::end();
}

void MessageMachine::setInterface(StateMachineInterface * ptr)
{
	iok_reading_machine_.setInterface(ptr);
	IcbkStateMachine::setInterface(ptr);
}

// Включение приёма СП13
Vkl13Machine::Vkl13Machine(quint8 channel, QObject* parent) :
	TopLevelMachine("Включение_приёма_СП13", parent),
	channel_(channel)
{
	addIcbkState(&Vkl13Machine::state_1);

	makeTransitions();
}

void Vkl13Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QVariantList arg;
	arg.append(channel_);

	command_numbers_.append(methods_interface_->sendCommand("Начать приём Запрос 13", arg, true));

	arg.clear();
	arg.append(2);
	arg.append(0);
	command_numbers_.append(methods_interface_->sendCommand("Обслуживание сигнала Запрос 13", arg));
}

// Отключение приёма СП13
Otkl13Machine::Otkl13Machine(QObject* parent) :
	TopLevelMachine("Отключение_приёма_СП13", parent)
{
	addIcbkState(&Otkl13Machine::state_1);

	makeTransitions();
}

void Otkl13Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QVariantList arg;
	command_numbers_.append(methods_interface_->sendCommand("Остановить приём Запрос 13", arg));
	command_numbers_.append(methods_interface_->sendCommand("Привести в исходное состояние", arg));
}

// Автомат для выполнения чтения по МКО
MkoReadMachine::MkoReadMachine(int address, int subaddress, int sd_number, QObject* parent) :
	IcbkStateMachine("ЧТАБ", parent),
	address_(address),
	subaddress_(subaddress),
	sd_number_(sd_number)
{
	addIcbkState(&MkoReadMachine::state_1);
	makeTransitions();
}

void MkoReadMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QVariantList arg;
	arg.append(true);
	arg.append(address_);
	arg.append(subaddress_);
	arg.append(sd_number_);
	arg.append(1); // индекс буфера ОС в ИБКУПИ
	command_numbers_.append(methods_interface_->sendCommand("Передать сообщение по МКО", arg, true));

	arg.clear();
	arg.append(0);
	arg.append(methods_interface_->makeMkoCommandWord(true, address_, subaddress_, sd_number_));
	arg.append(1); // индекс буфера МКО в ИБКУПИ
	command_numbers_.append(methods_interface_->sendCommand("Сообщить значение хранимого параметра", arg));
}

// Автомат для выполнения записи по МКО
MkoWriteMachine::MkoWriteMachine(int address, int subaddress, QVariantList sd, QObject* parent) :
	IcbkStateMachine("ЗАПАБ", parent),
	address_(address),
	subaddress_(subaddress),
	sd_(sd)
{
	addIcbkState(&MkoWriteMachine::state_1);
	makeTransitions();
}

void MkoWriteMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QVariantList arg;
	arg.append(false);
	arg.append(address_);
	arg.append(subaddress_);
	arg.append(QVariant(sd_));
	arg.append(1); // индекс буфера ОС в ИБКУПИ
	command_numbers_.append(methods_interface_->sendCommand("Передать сообщение по МКО", arg));
	//qDebug() << command_numbers_.size();
}

MkoPacketMachine::MkoPacketMachine(QObject* parent) :
	IcbkStateMachine("Циклическая выдача пакета сообщений МКО", parent)
{
	addIcbkState(&MkoPacketMachine::state_1);
	addIcbkState(&MkoPacketMachine::state_2);

	addIcbkState(&MkoPacketMachine::state_3);
	states_[3]->addTransition(this, SIGNAL(moves()), states_[1]);

	makeTransitions();
}

void MkoPacketMachine::addMessage(bool read_write, int address, int subaddress, int sd_number, QVariantList sd)
{
	QVariantList message;
	message.append(read_write);
	message.append(address);
	message.append(subaddress);
	message.append(read_write ? sd_number : QVariant(sd));
	message.append(0xFF); // индекс буфера в ИБКУПИ

	if(read_write)
	{
		QVariantList arg;
		arg.append(0);
		arg.append(methods_interface_->makeMkoCommandWord(read_write, address, subaddress, sd_number));
		arg.append(1); // индекс буфера в ИБКУПИ

		get_parameter_blocks_.append(QVariant(arg));
	}

	messages_.append(QVariant(message));
}

void MkoPacketMachine::state_1()
{
	command_numbers_.append(methods_interface_->sendCommand("Передать пакет сообщений по МКО", messages_, get_parameter_blocks_.size()));

	for(int i = 0; i < get_parameter_blocks_.size(); i++)
		command_numbers_.append(methods_interface_->sendCommand("Сообщить значение хранимого параметра", get_parameter_blocks_[i].toList(), (i + 1) != get_parameter_blocks_.size()));
}

void MkoPacketMachine::state_2()
{
	timer_.start(period_);
}

void MkoPacketMachine::state_3()
{
	emit moves();
}

// Автомат для отправки сообщений в БАЛОИ
MessageSendMachine::MessageSendMachine(quint16 message_code, int length, QObject* parent) :
	TopLevelMachine("Передача сообщения в БАЛОИ", parent),
	message_code_(message_code),
	length_(length)
{
	addIcbkState(&MessageSendMachine::state_1);
	makeTransitions();
}

void MessageSendMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	
	QVariantList message = methods_interface_->makeBaloiMessage(message_code_, length_);
	
	QVariantList arg;
	arg.append(1);
	arg.append(message.size() * 2);
	arg.append(message.size() * 2);
	arg.append(QVariant(message));
	command_numbers_.append(methods_interface_->sendCommand("Установить значение хранимого параметра", arg, true));

	arg.clear();
	arg.append(1);
	arg.append(0);
	arg.append(message_code_);
	command_numbers_.append(methods_interface_->sendCommand("Передать сообщение в БАЛОИ", arg));
}

// Включение_БПА_АТ
VklBpaAtMachine::VklBpaAtMachine(bool LPCH, int pause, QObject* parent) :
	IcbkStateMachine("Включение_БПА_АТ", parent),
	LPCH_(LPCH),
	pause_(pause)
{
	addIcbkState(&VklBpaAtMachine::state_1);
	addIcbkMachine(new MkoWriteMachine(12, 17));
	addTimerState(40);
	addIcbkMachine(new MkoReadMachine(12, 16, 1));
	addIcbkState(&VklBpaAtMachine::state_5);

	makeTransitions();
}

void VklBpaAtMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QVariantList sd;
	sd.append(methods_interface_->k_brtk_a(LPCH_));
	static_cast<MkoWriteMachine*>(states_[2])->setSd(sd);
	emit nexts();
}

void VklBpaAtMachine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if(methods_interface_->getMkoData()[0] == 0)
		timer_.start(pause_);
	else
	{
		methods_interface_->toProtocol("Ошибка ЗОБ при включении БПА АТ");
		methods_interface_->setVariable("САА_УСТАНОВЛЕНА", 0);
		methods_interface_->setVariable("ЛПЧ_ВКЛЮЧЕНА", 0);
		stop();
	}
}

// Контроль_ЗТМ
KontrolZtmMachine::KontrolZtmMachine(bool LPCH, QObject* parent) :
	IcbkStateMachine("Контроль_ЗТМ", parent),
	LPCH_(LPCH)
{
	addIcbkMachine(new MkoReadMachine(12, 17, 14));
	addIcbkState(&KontrolZtmMachine::state_2);
	makeTransitions();
}

void KontrolZtmMachine::state_2()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();
	quint16 ztm_1 = ((LPCH_ ? 0x10020 : 0x10000) >> methods_interface_->getVariable("КОМПЛЕКТ_АЛПС")) | (0x2000 >> methods_interface_->getVariable("КОМПЛЕКТ_МФС")) | 0x3E1;
	quint16 ztm_2 = (0x200 >> methods_interface_->getVariable("БУФАР")) | 0xFE00;

	quint16 mask = LPCH_ ? 0xFFFD : 0xFFE1;

	if (((sd[0] & mask) == ztm_1) && ((sd[1] & 0xFFC0) == ztm_2))
		emit nexts();
	else
		stop();
}

// Отключение_каналов_АФАР
OtklAfarMachine::OtklAfarMachine(QObject* parent) :
	IcbkStateMachine("Отключение_каналов_АФАР", parent)
{
	QVariantList sd;
	for(int i = 0; i < 28; i++)
		sd.append(0x3F00);

	addIcbkMachine(new MkoWriteMachine(18, 1, sd));
	addIcbkMachine(new MkoWriteMachine(18, 2, sd));
	addIcbkMachine(new MkoWriteMachine(18, 3, sd));
	addIcbkMachine(new MkoWriteMachine(18, 4, sd));
	makeTransitions();
};

// Включение_АФАР
VklAfarMachine::VklAfarMachine(QObject* parent) :
	IcbkStateMachine("Включение_АФАР", parent),
	i_(0),
	j_(0)
{
	addIcbkState(&VklAfarMachine::state_1);
	addIcbkMachine(new OtklAfarMachine());
	addTimerState(100);

	addIcbkMachine(new MkoWriteMachine(18, 9));
	states_[1]->addTransition(this, SIGNAL(moves()), states_[4]);

	addIcbkState(&VklAfarMachine::state_5);
	addIcbkState(&VklAfarMachine::state_6);

	addIcbkMachine(new MkoReadMachine(18, 29, 2));
	addIcbkState(&VklAfarMachine::state_8);

	addIcbkMachine(new MessageSendMachine(0x35D4, 0));
	addStopState();

	addIcbkState(&VklAfarMachine::state_11);
	states_[6]->addTransition(this, SIGNAL(moves()), states_[11]);
	states_[8]->addTransition(this, SIGNAL(moves()), states_[11]);

	addIcbkMachine(new MkoWriteMachine(18, 0));

	addIcbkState(&VklAfarMachine::state_13);
	states_[13]->addTransition(this, SIGNAL(moves()), states_[11]);

	addIcbkState(&VklAfarMachine::state_14);
	states_[14]->addTransition(this, SIGNAL(moves()), states_[11]);

	makeTransitions();
};

void VklAfarMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	for (int i = 0; i < 4; i++)
	for (int j = 0; j < 28; j++)
		vkl_prd_0_[i][j] = 0x3F00;

	methods_interface_->setVariable("ИНДЕКС_АФАР", (methods_interface_->getVariable("РЕЖИМ_БРТК") == 2) ? methods_interface_->getVariable("НОМЕР_ЧЕТВЕРТИ") : 0);

	// Установка параметров для записи
	QVariantList sd;
	sd.append(methods_interface_->getVariable("ВКЛ_АФАР_БУМ", methods_interface_->getVariable("ИНДЕКС_АФАР"), 0));
	sd.append(methods_interface_->getVariable("ВКЛ_АФАР_БУМ", methods_interface_->getVariable("ИНДЕКС_АФАР"), 1));
	static_cast<MkoWriteMachine*>(states_[13])->setSd(sd);

	if(methods_interface_->getVariable("ДН_ВВЕДЕНА"))
		emit nexts();
	else
		emit moves();
}

void VklAfarMachine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_БУМ", methods_interface_->getVariable("КОНТРОЛЬ_БУМ")));
}

void VklAfarMachine::state_6()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if (methods_interface_->getVariable("КОНТРОЛЬ_БУМ"))
		emit nexts();
	else
		emit moves();
}

void VklAfarMachine::state_8()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();

	if((sd[0] & 0x0FFF) == methods_interface_->getVariable("ТМ_АФАР_БУМ", methods_interface_->getVariable("ИНДЕКС_АФАР"), 0)
		&& (sd[1] == methods_interface_->getVariable("ТМ_АФАР_БУМ", methods_interface_->getVariable("ИНДЕКС_АФАР"), 1)))
		emit moves();
	else
	{
		methods_interface_->setVariable("ДН_ВВЕДЕНА", 0);
		methods_interface_->toProtocol("Ошибка при включении БУМ");
		emit nexts();
	}
}

void VklAfarMachine::state_11()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	// Заполнение массива СД
	for(int m = 0; m < (j_ == 3 ? 4 : 7); m++)
		vkl_prd_0_[j_][i_ + m * 4] = methods_interface_->getVariable("ВКЛ_АФАР_ПРД", methods_interface_->getVariable("ИНДЕКС_АФАР"), j_, i_ + m * 4);

	// Установка параметров для записи
	MkoWriteMachine* writing_machine = static_cast<MkoWriteMachine*>(states_[12]);
	writing_machine->setSubaddress(j_ + 1);
	QVariantList sd;
	for(int i = 0; i < (j_ == 3 ? 16 : 28); i++)
		sd.append(vkl_prd_0_[j_][i]);
	writing_machine->setSd(sd);

	emit nexts();
}

void VklAfarMachine::state_13()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	j_++;
	if(j_ == 4)
	{
		if(i_ < 3)
			timer_.start(100);
		else if(i_ == 3)
			timer_.start(methods_interface_->getVariable("ПАУЗА_АФАР"));
		else
			emit nexts();
	}
	else
		emit moves();
}

void VklAfarMachine::state_14()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	i_++;
	if(i_ == 5)
		timer_.start(methods_interface_->getVariable("ПАУЗА_ПРД"));
	else
		emit moves();
}

// Контроль_АФАР
KontrolAfarMachine::KontrolAfarMachine(QObject* parent) :
	IcbkStateMachine("Контроль_АФАР", parent)
{
	addIcbkMachine(new MkoReadMachine(18, 29, 9));
	addIcbkState(&KontrolAfarMachine::state_2);

	addIcbkMachine(new MessageSendMachine(0x35D4, 0));
	
	addStopState();
	states_[2]->addTransition(this, SIGNAL(moves()), states_.last());

	makeTransitions();
};

void KontrolAfarMachine::state_2()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();
	int i;
	for(i = 0; i < 9; i++)
	{
		if(i < 2)
		{
			if((sd[i] & (i ? 0xFFFF : 0x0FFF)) == methods_interface_->getVariable("ТМ_АФАР_БУМ", methods_interface_->getVariable("ИНДЕКС_АФАР"), i))
				continue;
			else
				break;
		}
		else
		{
			if((sd[i] & (i == 8 ? 0xF000 : 0xFFFF)) == methods_interface_->getVariable("ТМ_АФАР_ПРД", methods_interface_->getVariable("ИНДЕКС_АФАР"), i))
				continue;
			else
				break;
		}
	}

	if(i != 9)
	{
		methods_interface_->setVariable("ДН_ВВЕДЕНА", 0);
		methods_interface_->toProtocol("Ошибка при включении АФАР");
		emit nexts();
	}
	else
	{
		methods_interface_->setVariable("ДН_ВВЕДЕНА", methods_interface_->getVariable("РЕЖИМ_БРТК"));
		emit moves();
	}
}

// Отключение_АТ
OtklAtMachine::OtklAtMachine(QObject* parent) :
	IcbkStateMachine("Отключение_АТ", parent)
{
	addIcbkState(&OtklAtMachine::state_1);
	addIcbkState(&OtklAtMachine::state_2);
	
	QVariantList buf;
	buf.append(0);
	buf.append(0);
	addIcbkMachine(new MkoWriteMachine(18, 9, buf));
	addIcbkState(&OtklAtMachine::state_4);
	addIcbkState(&OtklAtMachine::state_5);
	addIcbkState(&OtklAtMachine::state_6);
	addIcbkMachine(new MkoWriteMachine(18, 9));
	addIcbkState(&OtklAtMachine::state_8);

	addIcbkState(&OtklAtMachine::state_9);
	states_[9]->addTransition(this, SIGNAL(moves()), states_[6]);

	buf.removeLast();
	addIcbkMachine(new MkoWriteMachine(12, 17, buf));
	states_[1]->addTransition(this, SIGNAL(moves()), states_[10]);
	states_[5]->addTransition(this, SIGNAL(moves()), states_[10]);

	addTimerState(40);
	addIcbkMachine(new MkoReadMachine(12, 16, 1));	
	addIcbkState(&OtklAtMachine::state_13);
	addIcbkMachine(new MkoReadMachine(12, 17, 14));
	addIcbkState(&OtklAtMachine::state_15);

	addIcbkMachine(new MessageSendMachine(0x5382, 0));
	states_[13]->addTransition(this, SIGNAL(moves()), states_[16]);

	addIcbkState(&OtklAtMachine::state_17);
	states_[15]->addTransition(this, SIGNAL(moves()), states_[17]);

	makeTransitions();
};

void OtklAtMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if (methods_interface_->getVariable("БУФАР"))
		emit nexts();
	else
		emit moves();
}

void OtklAtMachine::state_2()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if (methods_interface_->getVariable("РЕЖИМ_БРТК") == 2)
		emit nexts();
	else
		emit moves();
}

void OtklAtMachine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_БУМ", 2));
}

void OtklAtMachine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	emit moves();
}

void OtklAtMachine::state_6()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	switch (i_)
	{
		case 0:	sd_otkl_[0] = 0x07FE;
				sd_otkl_[1] = 0xFF80;
				break;
		case 1:	sd_otkl_[0] = 0x07FE;
				sd_otkl_[1] = 0xE000;
				break;
		case 2:	sd_otkl_[0] = 0x07F0;
				sd_otkl_[1] = 0x0000;
				break;
		case 3:	sd_otkl_[0] = 0x0000;
				sd_otkl_[1] = 0x0000;
				break;
		default: break;
	}

	QVariantList sd;
	sd.append(sd_otkl_[0]);
	sd.append(sd_otkl_[1]);

	// Установка параметров для записи
	static_cast<MkoWriteMachine*>(states_[7])->setSd(sd);
	emit nexts();
}

void OtklAtMachine::state_8()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_БУМ", 2));
}

void OtklAtMachine::state_9()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	i_++;
	if(i_ == 4)
		emit nexts();
	else
		emit moves();
}

void OtklAtMachine::state_13()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();
	if(sd[0])
	{
		methods_interface_->toProtocol("Ошибка ЗОБ при отключении БПА АТ");
		emit moves();
	}
	else
		timer_.start(methods_interface_->getVariable("ПАУЗА_МФС"));
}

void OtklAtMachine::state_15()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();
	if(((sd[0] & 0xFDFF) == 0) && ((sd[1] & 0xFDC0) == 0))
		emit moves();
	else
	{
		methods_interface_->toProtocol("Ошибка ЗТМ при отключении БПА АТ");
		emit nexts();
	}
}

void OtklAtMachine::state_17()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->sbrosPriznakov();
	emit nexts();
}

// Операция_0x0962
Operation0962Machine::Operation0962Machine(QObject* parent) :
	TopLevelMachine("Операция_0x0962", parent)
{
	addIcbkState(&Operation0962Machine::state_1);
	addIcbkMachine(new VklBpaAtMachine(0, 0));
	addIcbkMachine(new VklBpaAtMachine(1, 0));
	addIcbkMachine(new KontrolZtmMachine(1));
	addIcbkMachine(new VklAfarMachine());
	addIcbkMachine(new KontrolAfarMachine());

	makeTransitions();
}

void Operation0962Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	// Состояние для простановки пауз в автоматах
	VklBpaAtMachine* ptr = static_cast<VklBpaAtMachine*>(states_[2]);
	ptr->setPause(methods_interface_->getVariable("ПАУЗА_МФС"));

	ptr = static_cast<VklBpaAtMachine*>(states_[3]);
	ptr->setPause(methods_interface_->getVariable("ПАУЗА_ЛПЧ"));

	emit nexts();
}

// Контроль_исправности
KontrolIsprMachine::KontrolIsprMachine(QObject* parent) :
	TopLevelMachine("Контроль_исправности", parent)
{
	addIcbkState(&KontrolIsprMachine::state_1);
	addIcbkMachine(new MessageSendMachine(0x71BE, 0));
	addTimerState(12000);

	addIcbkState(&KontrolIsprMachine::state_4);
	states_[4]->addTransition(this, SIGNAL(moves()), states_[1]);

	makeTransitions();
}

void KontrolIsprMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	int kontrol_ispr = methods_interface_->getVariable("КОНТРОЛЬ_ИСПРАВНОСТИ");
	if (kontrol_ispr >= 3)
	{
		methods_interface_->toProtocol("На три запроса исправности не получено ответа");
		stop();
	}
	else
	{
		methods_interface_->setVariable("КОНТРОЛЬ_ИСПРАВНОСТИ", kontrol_ispr + 1);
		emit nexts();
	}		
}

void KontrolIsprMachine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	emit moves();
}

// Контроль_БАУ
KontrolBauMachine::KontrolBauMachine(QObject* parent) :
	TopLevelMachine("Контроль_БАУ", parent)
{
	QVariantList sd;
	sd.append(0xABBA);
	addIcbkMachine(new MkoWriteMachine(12, 13, sd));
	//addIcbkMachine(new MkoReadMachine(12, 17, 5));
	addTimerState(12000);

	addIcbkState(&KontrolBauMachine::state_3);
	states_[3]->addTransition(this, SIGNAL(moves()), states_[1]);

	makeTransitions();
}

void KontrolBauMachine::state_3()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	emit moves();
}



C312Machine::C312Machine(QObject* parent) :
	MessageMachine(0xC312, false, parent)
{
	addIcbkState(&C312Machine::state_1);
	addIcbkMachine(new MessageSendMachine(0x17C6, 3));

	makeTransitions();
}

void C312Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	for(int i = 0; i < 3; i++)
		methods_interface_->setVariable("СД_СООБЩЕНИЯ", methods_interface_->getVariable("КОД_СЕВ", i), i);
	emit nexts();
}

A524Machine::A524Machine(QObject* parent) :
	MessageMachine(0xA524, false, parent)
{
	addIcbkState(&A524Machine::state_1);

	makeTransitions();
}

void A524Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if(methods_interface_->getMessageData()[3] != 0x00FF)
		methods_interface_->toProtocol("Изделие 14Р735 неисправно");
	emit nexts();
}

C514Machine::C514Machine(QObject* parent) :
	MessageMachine(0xC514, false, parent)
{
	addIcbkState(&C514Machine::state_1);
	addIcbkMachine(new MessageSendMachine(0x11C0, 30));

	makeTransitions();
}

void C514Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	for(int i = 0; i < 30; i++)
		methods_interface_->setVariable("СД_СООБЩЕНИЯ", methods_interface_->getVariable("СОСТ_БАЛОИ", i), i);
	emit nexts();
}

A021Machine::A021Machine(QObject* parent) :
	MessageMachine(0xA021, false, parent)
{
	addIcbkMachine(new MkoReadMachine(12, 17, 5));
	addIcbkState(&A021Machine::state_2);
	addIcbkMachine(new MessageSendMachine(0x5988, 0));
	addStopState();

	addIcbkMachine(new MessageSendMachine(0x4796, 0));
	states_[2]->addTransition(this, SIGNAL(moves()), states_[5]);

	makeTransitions();
}

void A021Machine::state_2()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();
	if(((sd[4] & 0x3800) >> 11) && ((sd[4] & 0x600) == 0x600))
	{
		switch((sd[4] & 0x3800) >> 11)
		{
			case 1: methods_interface_->setVariable("КОМПЛЕКТ_АОС", 0xFFFF);
				break;
			case 2: methods_interface_->setVariable("КОМПЛЕКТ_АОС", 0xFF00);
				break;
			case 4: methods_interface_->setVariable("КОМПЛЕКТ_АОС", 0x00FF);
				break;
			default: break;
		}

		emit moves();
	}
	else
	{
		methods_interface_->toProtocol("АОС неисправна");
		emit nexts();
	}	
}

B474Machine::B474Machine(QObject* parent) :
	MessageMachine(0xB474, false, parent)
{
	addIcbkState(&B474Machine::state_1);
	addIcbkMachine(new MkoReadMachine(21, 14, 7));
	addIcbkState(&B474Machine::state_3);
	addIcbkMachine(new MessageSendMachine(0x72B2, 2));
	addStopState();

	addIcbkMachine(new MessageSendMachine(0x71B1, 2));
	states_[3]->addTransition(this, SIGNAL(moves()), states_[6]);

	makeTransitions();
}

void B474Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->setVariable("КОМПЛЕКТ_АПД_МТ", methods_interface_->getMessageData()[3]);
	emit nexts();
}

void B474Machine::state_3()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMkoData();

	methods_interface_->setVariable("СД_СООБЩЕНИЯ", methods_interface_->getVariable("КОМПЛЕКТ_АОС"), 0);
	methods_interface_->setVariable("СД_СООБЩЕНИЯ", methods_interface_->getVariable("КОМПЛЕКТ_АПД_МТ"), 1);

	if(methods_interface_->getMkoData()[3] & 0x800)
		emit moves();
	else
	{
		methods_interface_->toProtocol("Нет синхронизации АОС и АПД МТ");
		emit nexts();
	}
}

C918Machine::C918Machine(QObject* parent) :
	MessageMachine(0xC918, false, parent)
{
	addIcbkState(&C918Machine::state_1);

	makeTransitions();
}

void C918Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	QList<quint16> sd = methods_interface_->getMessageData();

	if((sd[3] & 0x000F) == 2)
		methods_interface_->setVariable("РЕЖИМ_БРТК", 1);

	for(int i = 0; i < 30; i++)
		methods_interface_->setVariable("СОСТ_БАЛОИ", sd[i], i);

	emit nexts();
}

BE71Machine::BE71Machine(QObject* parent) :
	MessageMachine(0xBE71, false, parent)
{
	addIcbkState(&BE71Machine::state_1);
	makeTransitions();
}

void BE71Machine::state_1()
{
	methods_interface_->setVariable("КОНТРОЛЬ_ИСПРАВНОСТИ", 0);
	emit nexts();
}

D233Machine::D233Machine(QObject* parent) :
	MessageMachine(0xD233, false, parent)
{
	addIcbkState(&D233Machine::state_1);

	makeTransitions();
}

void D233Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->setVariable("РЕЖИМ_БРТК", 2);
	emit nexts();
}

D435Machine::D435Machine(QObject* parent) :
	MessageMachine(0xD435, false, parent)
{
	addIcbkState(&D435Machine::state_1);

	makeTransitions();
}

void D435Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->setVariable("РЕЖИМ_БРТК", 3);
	emit nexts();
}

D839Machine::D839Machine(QObject* parent) :
	MessageMachine(0xD839, false, parent)
{
	addIcbkState(&D839Machine::state_1);
	addIcbkMachine(new VklBpaAtMachine(0, 0), false);

	addIcbkMachine(new KontrolZtmMachine(0), false);
	states_[1]->addTransition(this, SIGNAL(moves()), states_[3]);

	addIcbkState(&D839Machine::state_4);

	addIcbkState(&D839Machine::state_5);
	states_[3]->addTransition(states_[3], SIGNAL(stopped()), states_[5]);

	addIcbkMachine(new MkoWriteMachine(12, 17));

	addIcbkState(&D839Machine::state_7);
	states_[5]->addTransition(this, SIGNAL(moves()), states_[7]);

	addIcbkMachine(new MessageSendMachine(0x2BAA, 0));
	states_[2]->addTransition(states_[2], SIGNAL(stopped()), states_[8]);

	addStopState();

	addIcbkState(&D839Machine::state_10);
	states_[4]->addTransition(this, SIGNAL(moves()), states_[10]);

	addIcbkMachine(new MessageSendMachine(0xFFFF, 0));

	makeTransitions();
}

void D839Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();

	static_cast<VklBpaAtMachine*>(states_[2])->setPause(methods_interface_->getVariable("ПАУЗА_МФС"));
	static_cast<KontrolZtmMachine*>(states_[3])->setLpch(methods_interface_->getVariable("ЛПЧ_ВКЛЮЧЕНА"));

	if(methods_interface_->getVariable("САА_УСТАНОВЛЕНА"))
		emit moves();
	else
		emit nexts();
}

void D839Machine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	emit moves();
}


void D839Machine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if(methods_interface_->getVariable("ОТКЛ_БПА_АТ"))
	{
		QVariantList sd;
		quint16 bufar = methods_interface_->getVariable("ОТКЛ_БПА_АТ");
		sd.append(bufar ? (0x80 >> bufar) : 0);
		static_cast<MkoWriteMachine*>(states_[6])->setSd(sd);
		emit nexts();
	}		
	else
		emit moves();
}

void D839Machine::state_7()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->toProtocol("Ошибка ЗТМ при включении БПА АТ");
	methods_interface_->sbrosPriznakov();
	emit nexts();
}

void D839Machine::state_10()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->setVariable("САА_УСТАНОВЛЕНА", methods_interface_->getVariable("РЕЖИМ_БРТК"));
	static_cast<MessageSendMachine*>(states_[11])->setMessageCode(methods_interface_->getVariable("РЕЖИМ_БРТК") == 2 ? 0x27A6 : 0x28A9);

	emit nexts();
}

_9041Machine::_9041Machine(QObject* parent) :
	MessageMachine(0x9041, false, parent)
{
	addIcbkState(&_9041Machine::state_1);
	addIcbkMachine(new MessageSendMachine(0x2EAF, 1));

	makeTransitions();
}

void _9041Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->setVariable("СД_СООБЩЕНИЯ", methods_interface_->getVariable("КОД_ДБ"), 0);
	emit nexts();
}

DB3AMachine::DB3AMachine(QObject* parent) :
	MessageMachine(0xDB3A, false, parent)
{
	addIcbkState(&DB3AMachine::state_1);
	addIcbkState(&DB3AMachine::state_2);
	addIcbkMachine(new VklAfarMachine());
	
	addIcbkState(&DB3AMachine::state_4);
	states_[2]->addTransition(this, SIGNAL(moves()), states_[4]);

	addIcbkMachine(new KontrolAfarMachine());

	addIcbkMachine(new MessageSendMachine(0x2DAC, 0));
	states_[1]->addTransition(this, SIGNAL(moves()), states_[6]);
	states_[4]->addTransition(this, SIGNAL(moves()), states_[6]);

	makeTransitions();
}

void DB3AMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if(methods_interface_->getVariable("БУФАР"))
		emit nexts();		
	else
		emit moves();
}

void DB3AMachine::state_2()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if(methods_interface_->getVariable("ДН_ВВЕДЕНА") == methods_interface_->getVariable("РЕЖИМ_БРТК"))
		emit moves();
	else
		emit nexts();
}

void DB3AMachine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if(methods_interface_->getVariable("ЛПЧ_ВКЛЮЧЕНА"))
		emit nexts();
	else
		emit moves();
}

DE3FMachine::DE3FMachine(QObject* parent) :
	MessageMachine(0xDE3F, false, parent)
{
	addIcbkState(&DE3FMachine::state_1);
	addIcbkMachine(new VklBpaAtMachine(1, 0));

	addIcbkMachine(new KontrolZtmMachine(1), false);
	states_[1]->addTransition(this, SIGNAL(moves()), states_[3]);

	addIcbkState(&DE3FMachine::state_4);

	addIcbkState(&DE3FMachine::state_5);
	states_[3]->addTransition(states_[3], SIGNAL(stopped()), states_[5]);

	addIcbkMachine(new MessageSendMachine(0x33D2, 0));
	addStopState();

	addIcbkMachine(new MessageSendMachine(0x30D1, 0));
	states_[4]->addTransition(this, SIGNAL(moves()), states_[8]);

	makeTransitions();
}

void DE3FMachine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	static_cast<VklBpaAtMachine*>(states_[2])->setPause(methods_interface_->getVariable("ПАУЗА_ЛПЧ"));

	if(methods_interface_->getVariable("ЛПЧ_ВКЛЮЧЕНА"))
		emit moves();
	else
		emit nexts();
}

void DE3FMachine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->setVariable("ЛПЧ_ВКЛЮЧЕНА", 1);
	emit moves();
}

void DE3FMachine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	methods_interface_->toProtocol("Ошибка ЗТМ при включении ЛПЧ");
	methods_interface_->setVariable("ЛПЧ_ВКЛЮЧЕНА", 0);
	emit nexts();
}

AtErrorMachine::AtErrorMachine(QObject* parent) :
	MessageMachine(0x0000, false, parent)
{
	addIcbkMachine(new MkoReadMachine(12, 17, 25));
	addIcbkMachine(new MkoReadMachine(13, 1, 31));
	addIcbkMachine(new OtklAtMachine());

	makeTransitions();
}

DD3CMachine::DD3CMachine(QObject* parent) :
	MessageMachine(0xDD3C, false, parent)
{
	addIcbkMachine(new OtklAtMachine());
	addIcbkMachine(new MessageSendMachine(0x4B9A, 0));

	makeTransitions();
}

_8455Machine::_8455Machine(QObject* parent) :
	MessageMachine(0x8455, false, parent)
{
	addIcbkMachine(new MessageSendMachine(0x36D7, 0));

	makeTransitions();
}

_8756Machine::_8756Machine(QObject* parent) :
	MessageMachine(0x8756, false, parent)
{
	addIcbkState(&_8756Machine::state_1);
	addIcbkMachine(new MessageSendMachine(0x3CDD, 1));

	makeTransitions();
}

void _8756Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	quint8 result = 0;
	QList<quint16> sd = methods_interface_->getMessageData();

	if(methods_interface_->getVariable("КПИ_ДЛИНА") != (sd[1] / 2))
	{
		methods_interface_->toProtocol("Ошибка при проверке КПИ, неверный размер КПИ");
		result = 1;
	}
	else
	{
		for(int i = 0; i < (methods_interface_->getVariable("КПИ_ДЛИНА")); i++)
		{
			if(methods_interface_->getVariable("КПИ_ЭТАЛОН", i) != sd[i + 3])
			{
				methods_interface_->toProtocol(QString("Ошибка при проверке КПИ, СД %1").arg(i+1));
				result = 1;
				break;
			}
		}
	}

	methods_interface_->setVariable("СД_СООБЩЕНИЯ", methods_interface_->getVariable("КПИ_КВИТАНЦИЯ", result), 0);
	emit nexts();
}

B171Machine::B171Machine(QObject* parent) :
	MessageMachine(0xB171, false, parent)
{
	QVariantList sd;
	sd.append(0x8100);
	addIcbkMachine(new MkoWriteMachine(21, 3, sd));
	addIcbkState(&B171Machine::state_1);
	addIcbkMachine(new MkoReadMachine(21, 14, 7));
	addIcbkState(&B171Machine::state_4);
	addIcbkState(&B171Machine::state_5);
	addIcbkMachine(new MessageSendMachine(0x77B7, 0));

	makeTransitions();
}

void B171Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_АОС", 0));
}

void B171Machine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if((methods_interface_->getMkoData()[3] & 0x3800) == 0x2800)
		emit nexts();
	else
	{
		methods_interface_->toProtocol("Ошибка при подключении канала 9,6 к изделию 15Э1827");
		stop();
	}	
}

void B171Machine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_АОС", 1) * 1000);
}

B272Machine::B272Machine(QObject* parent) :
MessageMachine(0xB272, false, parent)
{
	QVariantList sd;
	sd.append(0x8000);
	addIcbkMachine(new MkoWriteMachine(21, 3, sd));
	addIcbkState(&B272Machine::state_1);
	addIcbkMachine(new MkoReadMachine(21, 14, 7));
	addIcbkState(&B272Machine::state_4);
	addIcbkState(&B272Machine::state_5);
	addIcbkMachine(new MessageSendMachine(0x78B8, 0));

	makeTransitions();
}

void B272Machine::state_1()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_АОС", 0));
}

void B272Machine::state_4()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	if((methods_interface_->getMkoData()[3] & 0x2000) == 0x2000)
	{
		methods_interface_->toProtocol("Ошибка при отключении канала 9,6 от изделия 15Э1827");
		stop();
	}
	else
		emit nexts();
}

void B272Machine::state_5()
{
	qDebug() << objectName() << ":" << __FUNCTION__ << timeStamp();
	timer_.start(methods_interface_->getVariable("ПАУЗА_АОС", 1) * 1000);
}

A627Machine::A627Machine(QObject* parent) :
MessageMachine(0xA627, false, parent)
{
	addIcbkState(&A627Machine::state_1);

	makeTransitions();
}

void A627Machine::state_1()
{
	methods_interface_->toProtocol("АПД МТ неисправна");
	emit nexts();
}

A928Machine::A928Machine(QObject* parent) :
MessageMachine(0xA928, false, parent)
{
	addIcbkState(&A928Machine::state_1);

	makeTransitions();
}

void A928Machine::state_1()
{
	methods_interface_->toProtocol("АПД АТ неисправна");
	emit nexts();
}

CC1DMachine::CC1DMachine(QObject* parent) :
MessageMachine(0xCC1D, false, parent)
{
	addIcbkState(&CC1DMachine::state_1);

	makeTransitions();
}

void CC1DMachine::state_1()
{
	methods_interface_->toProtocol("Нет синхронизации с АОС");
	emit nexts();
}