// icbk.cpp - реализация функций класса Icbk

#include "icbk.h"

Icbk::Icbk(QObject* parent) :
	QObject(parent),
	result_(0),
	awaited_message_(0),
	rns_(0),
	mko_packet_number_(0)
{
	setObjectName("Имитатор ЦБК");
	createCodeLists();
	createVariables();
	resetVariables();
	makeMessageLists();
	makeMachinesMap();

	connect(this, SIGNAL(directive()), this, SLOT(processDirective()));
}

Icbk::~Icbk()
{
}

void Icbk::insertOperation(quint8 command, quint8 operation, quint8 arguments_number)
{
	operation_code_list_[command][operation] = arguments_number;
}

void Icbk::createCodeLists()
{
	command_code_list_ << 0x01 << 0x37 << 0x62;

	insertOperation(command_code_list_[0], 0, 0);

	insertOperation(command_code_list_[1], 0, 1);

	insertOperation(command_code_list_[2], 0x01, 0);
	insertOperation(command_code_list_[2], 0x02, 1);
	insertOperation(command_code_list_[2], 0x03, 3);
	insertOperation(command_code_list_[2], 0x04, 0);
	insertOperation(command_code_list_[2], 0x05, 2);
	insertOperation(command_code_list_[2], 0x06, 2);
	insertOperation(command_code_list_[2], 0x07, 3);
	insertOperation(command_code_list_[2], 0x08, 1);
	insertOperation(command_code_list_[2], 0x09, 0);
	insertOperation(command_code_list_[2], 0x0C, 1);
	insertOperation(command_code_list_[2], 0x0F, 1);
	insertOperation(command_code_list_[2], 0x10, 1);
	insertOperation(command_code_list_[2], 0x11, 1);
	insertOperation(command_code_list_[2], 0x13, 0);
	insertOperation(command_code_list_[2], 0x14, 0);
	insertOperation(command_code_list_[2], 0x15, 2);
	insertOperation(command_code_list_[2], 0x16, 3);
	insertOperation(command_code_list_[2], 0x17, 0);
	insertOperation(command_code_list_[2], 0x18, 2);
	insertOperation(command_code_list_[2], 0x19, 2);
	insertOperation(command_code_list_[2], 0x1A, 0);
	insertOperation(command_code_list_[2], 0x1B, 0);
	insertOperation(command_code_list_[2], 0x1C, 0);
	insertOperation(command_code_list_[2], 0x1D, 5);
	insertOperation(command_code_list_[2], 0x1E, 2);
}

void Icbk::createVariables()
{
	QList<quint16> size;

	variables_.insert("РЕЖИМ_БРТК", IcbkVariable(24, 1, 3));
	variables_.insert("КОМПЛЕКТ_АОС", IcbkVariable());
	variables_.insert("КОМПЛЕКТ_АПД_МТ", IcbkVariable());
	variables_.insert("САА_УСТАНОВЛЕНА", IcbkVariable(0, 0, 3));
	variables_.insert("ДН_ВВЕДЕНА", IcbkVariable(0, 0, 3));
	variables_.insert("ЛПЧ_ВКЛЮЧЕНА", IcbkVariable(0, 0, 1));
	variables_.insert("ИНДЕКС_АФАР", IcbkVariable(40, 0, 4));

	size << 30;
	variables_.insert("СОСТ_БАЛОИ", IcbkVariable(0, 0, 65535, size));
	variables_.insert("КОНТРОЛЬ_ИСПРАВНОСТИ", IcbkVariable(0, 0, 3));

	size.clear();
	size << 3;
	variables_.insert("КОД_СЕВ", IcbkVariable(0, 0, 65535, size));
	variables_.insert("КОД_ДБ", IcbkVariable(33, 0, 65535));
	variables_.insert("КОМПЛЕКТ_АЛПС", IcbkVariable(1, 1, 3));
	variables_.insert("КОМПЛЕКТ_МФС", IcbkVariable(2, 1, 3));
	variables_.insert("БУФАР", IcbkVariable(3, 0, 3));

	size.clear();
	size << 26 << 32;
	variables_.insert("КПИ_ЭТАЛОН", IcbkVariable(34, 0, 65535, size, 32));
	variables_.insert("КПИ_ДЛИНА", IcbkVariable(35, 0, 65535));

	size.clear();
	size << 2;
	variables_.insert("КПИ_КВИТАНЦИЯ", IcbkVariable(36, 0, 65535, size, 2));
	variables_.insert("НОМЕР_ЧЕТВЕРТИ", IcbkVariable(6, 1, 4));
	variables_.insert("КОНТРОЛЬ_БУМ", IcbkVariable(22, 0, 1));
	variables_.insert("ОТКЛ_БПА_АТ", IcbkVariable(41, 0, 1));

	size.clear();
	size << 2;
	variables_.insert("ПАУЗА_АОС", IcbkVariable(31, 0, 300, size, 2));
	variables_.insert("ПАУЗА_МФС", IcbkVariable(8, 0, 10000, size, 2));

	size.clear();
	size << 3;
	variables_.insert("ПАУЗА_БУМ", IcbkVariable(9, 0, 10000, size, 3));
	variables_.insert("ПАУЗА_ПРД", IcbkVariable(10, 0, 10000));
	variables_.insert("ПАУЗА_АФАР", IcbkVariable(39, 0, 10000));
	variables_.insert("ПАУЗА_ЛПЧ", IcbkVariable(12, 0, 10000));

	size.clear();
	size << 5 << 2;
	variables_.insert("ВКЛ_АФАР_БУМ", IcbkVariable(13, 0, 65535, size, 10));
	variables_.insert("ТМ_АФАР_БУМ", IcbkVariable(14, 0, 65535, size, 10));

	size.clear();
	size << 5 << 4 << 28;
	variables_.insert("ВКЛ_АФАР_ПРД", IcbkVariable(15, 0, 65535, size, 28));

	size.clear();
	size << 5 << 9;
	variables_.insert("ТМ_АФАР_ПРД", IcbkVariable(16, 0, 65535, size, 9));

	size.clear();
	size << 8;
	variables_.insert("ОТКЛ_АФАР", IcbkVariable(21, 0, 65535, size, 8));

	size.clear();
	size << 32 << 32;
	variables_.insert("СД_СООБЩЕНИЯ", IcbkVariable(38, 0, 65535, size, 32));
}

void Icbk::resetVariables()
{
	variables_["РЕЖИМ_БРТК"].getData() = 1;
	variables_["КОМПЛЕКТ_АОС"].getData() = 0;
	variables_["КОМПЛЕКТ_АПД_МТ"].getData() = 0;
	variables_["САА_УСТАНОВЛЕНА"].getData() = 0;
	variables_["ДН_ВВЕДЕНА"].getData() = 0;
	variables_["ЛПЧ_ВКЛЮЧЕНА"].getData() = 0;
	variables_["ИНДЕКС_АФАР"].getData() = 0;
	//variables_["СОСТ_БАЛОИ"].getData() = 1;
	variables_["КОНТРОЛЬ_ИСПРАВНОСТИ"].getData() = 0;
	//variables_["КОД_СЕВ"].getData() = 1;
	variables_["КОД_ДБ"].getData() = 0;
	variables_["КОМПЛЕКТ_АЛПС"].getData() = 1;
	variables_["КОМПЛЕКТ_МФС"].getData() = 1;
	variables_["БУФАР"].getData() = 1;
	//variables_["КПИ_ЭТАЛОН"].getData() = 1;
	variables_["КПИ_ДЛИНА"].getData() = 1;
	//variables_["КПИ_КВИТАНЦИЯ"].getData() = 1;
	variables_["НОМЕР_ЧЕТВЕРТИ"].getData() = 1;
	variables_["КОНТРОЛЬ_БУМ"].getData() = 1;
	variables_["ОТКЛ_БПА_АТ"].getData() = 1;
	variables_["ПАУЗА_АОС"].getData(0) = 10;
	variables_["ПАУЗА_АОС"].getData(1) = 60;
	variables_["ПАУЗА_МФС"].getData(0) = 3000;
	variables_["ПАУЗА_МФС"].getData(1) = 1500;
	variables_["ПАУЗА_БУМ"].getData(0) = 400;
	variables_["ПАУЗА_БУМ"].getData(1) = 2500;
	variables_["ПАУЗА_БУМ"].getData(2) = 300;
	variables_["ПАУЗА_ПРД"].getData() = 3000;
	variables_["ПАУЗА_АФАР"].getData() = 100;
	variables_["ПАУЗА_ЛПЧ"].getData() = 100;
	//variables_["ВКЛ_АФАР_БУМ"].getData() = 1;
	//variables_["ТМ_АФАР_БУМ"].getData() = 1;
	//variables_["ВКЛ_АФАР_ПРД"].getData() = 1;
	//variables_["ТМ_АФАР_ПРД"].getData() = 1;
	variables_["ОТКЛ_АФАР"].getData(0) = 0x000E;
	variables_["ОТКЛ_АФАР"].getData(1) = 0xFFFE;
	variables_["ОТКЛ_АФАР"].getData(2) = 0x0000;
	variables_["ОТКЛ_АФАР"].getData(3) = 0x1FFE;
	variables_["ОТКЛ_АФАР"].getData(4) = 0x0000;
	variables_["ОТКЛ_АФАР"].getData(5) = 0x001E;
	variables_["ОТКЛ_АФАР"].getData(6) = 0x0000;
	variables_["ОТКЛ_АФАР"].getData(7) = 0x0000;
	//variables_["СД_СООБЩЕНИЯ"].getData() = 1;
}

QString Icbk::getVariableName(quint8 number)
{
	QMap<QString, IcbkVariable>::iterator i;
	for(i = variables_.begin(); i != variables_.end(); i++)
		if(i.value().getNumber() == number)
			return i.key();

	return "";
}

void Icbk::makeMessageLists()
{
	message_to_baloi_list_.append(0x17C6);
	message_to_baloi_list_.append(0x11C0);
	message_to_baloi_list_.append(0x4796);
	message_to_baloi_list_.append(0x71B1);
	message_to_baloi_list_.append(0x72B2);
	message_to_baloi_list_.append(0x3CDD);
	message_to_baloi_list_.append(0x12C3);
	message_to_baloi_list_.append(0x18C9);
	message_to_baloi_list_.append(0x77B7);
	message_to_baloi_list_.append(0x78B8);
	message_to_baloi_list_.append(0x1ECF);
	message_to_baloi_list_.append(0x22A3);
	message_to_baloi_list_.append(0x3FDE);
	message_to_baloi_list_.append(0x4293);
	message_to_baloi_list_.append(0x27A6);
	message_to_baloi_list_.append(0x28A9);
	message_to_baloi_list_.append(0x2BAA);
	message_to_baloi_list_.append(0x2EAF);
	message_to_baloi_list_.append(0x2DAC);
	message_to_baloi_list_.append(0x35D4);
	message_to_baloi_list_.append(0x36D7);
	message_to_baloi_list_.append(0x30D1);
	message_to_baloi_list_.append(0x33D2);
	message_to_baloi_list_.append(0x4B9A);
	message_to_baloi_list_.append(0x14C5);
	message_to_baloi_list_.append(0x6FEE);
	message_to_baloi_list_.append(0x6CED);
	message_to_baloi_list_.append(0x71BE);


	message_from_baloi_list_.append(0xC011);
	message_from_baloi_list_.append(0xC312);
	message_from_baloi_list_.append(0xA524);
	message_from_baloi_list_.append(0xC514);
	message_from_baloi_list_.append(0xA021);
	message_from_baloi_list_.append(0xCC1D);
	message_from_baloi_list_.append(0xB474);
	message_from_baloi_list_.append(0xC918);
	message_from_baloi_list_.append(0xA627);
	message_from_baloi_list_.append(0xA928);
	message_from_baloi_list_.append(0x8D5C);
	message_from_baloi_list_.append(0xCF1E);
	message_from_baloi_list_.append(0x8756);
	message_from_baloi_list_.append(0xC617);
	message_from_baloi_list_.append(0xCA1B);
	message_from_baloi_list_.append(0xE160);
	message_from_baloi_list_.append(0xB171);
	message_from_baloi_list_.append(0xB272);
	message_from_baloi_list_.append(0x8B5A);
	message_from_baloi_list_.append(0xAA2B);
	message_from_baloi_list_.append(0xAC2D);
	message_from_baloi_list_.append(0xAF2E);
	message_from_baloi_list_.append(0xD233);
	message_from_baloi_list_.append(0xD435);
	message_from_baloi_list_.append(0xD736);
	message_from_baloi_list_.append(0xD839);
	message_from_baloi_list_.append(0x9041);
	message_from_baloi_list_.append(0xDB3A);
	message_from_baloi_list_.append(0xDE3F);
	message_from_baloi_list_.append(0x9647);
	message_from_baloi_list_.append(0xDD3C);
	message_from_baloi_list_.append(0x8455);
	message_from_baloi_list_.append(0x9948);
	message_from_baloi_list_.append(0x9342);
	message_from_baloi_list_.append(0x9A4B);
	message_from_baloi_list_.append(0x9C4D);
	message_from_baloi_list_.append(0xD130);
	message_from_baloi_list_.append(0xA322);
	message_from_baloi_list_.append(0xE766);
	message_from_baloi_list_.append(0xE465);
}

void Icbk::makeMachinesMap()
{
	operator_machines_.insert("Передача сообщений БАЛОИ", new MessageSendMachine(0, 0, this));
	operator_machines_.insert("Включение приёма СП13", new Vkl13Machine(1, this));
	operator_machines_.insert("Отключение приёма СП13", new Otkl13Machine(this));
	operator_machines_.insert("Имитация приема сообщения ВВЕСТИ ДН", new Operation0962Machine(this));

	foreach(QStateMachine* buf, operator_machines_)
	{
		connect(this, SIGNAL(ibkupiCommands(KsusRackCommand::Ptr)), buf, SLOT(checkCommand(KsusRackCommand::Ptr)));
		connect(buf, SIGNAL(machineEndeds(int)), this, SLOT(operatorMachineEnded(int)));
	}


	cycle_machines_.insert("Контроль исправности", new KontrolIsprMachine(this));
	cycle_machines_.insert("Контроль БАУ", new KontrolBauMachine(this));

	foreach(QStateMachine* buf, cycle_machines_)
		connect(this, SIGNAL(ibkupiCommands(KsusRackCommand::Ptr)), buf, SLOT(checkCommand(KsusRackCommand::Ptr)));


	message_machines_.insert(0xC011, new MessageMachine(0xC011, true, this));
	message_machines_.insert(0x8B5A, new MessageMachine(0x8B5A, true, this));
	message_machines_.insert(0x8D5C, new MessageMachine(0x8D5C, true, this));
	message_machines_.insert(0xCF1E, new MessageMachine(0xCF1E, true, this));
	message_machines_.insert(0x1728, new MessageMachine(0x1728, true, this));
	message_machines_.insert(0xAF2E, new MessageMachine(0xAF2E, true, this));
	message_machines_.insert(0xD736, new MessageMachine(0xD736, true, this));
	message_machines_.insert(0x9342, new MessageMachine(0x9342, true, this));
	message_machines_.insert(0x9647, new MessageMachine(0x9647, true, this));
	message_machines_.insert(0xCA1B, new MessageMachine(0xCA1B, true, this));
	message_machines_.insert(0xC617, new MessageMachine(0xC617, true, this));
	message_machines_.insert(0xAC2D, new MessageMachine(0xAC2D, true, this));
	message_machines_.insert(0xAA2B, new MessageMachine(0xAA2B, true, this));
	message_machines_.insert(0xE766, new MessageMachine(0xE766, true, this));
	message_machines_.insert(0xE465, new MessageMachine(0xE465, true, this));


	message_machines_.insert(0xC312, new C312Machine(this));
	message_machines_.insert(0xA524, new A524Machine(this));
	message_machines_.insert(0xC514, new C514Machine(this));
	message_machines_.insert(0xA021, new A021Machine(this));
	message_machines_.insert(0xB474, new B474Machine(this));
	message_machines_.insert(0xC918, new C918Machine(this));
	message_machines_.insert(0xBE71, new BE71Machine(this));
	message_machines_.insert(0xD233, new D233Machine(this));
	message_machines_.insert(0xD435, new D435Machine(this));
	message_machines_.insert(0xD839, new D839Machine(this));
	message_machines_.insert(0x9041, new _9041Machine(this));
	message_machines_.insert(0xDB3A, new DB3AMachine(this));
	message_machines_.insert(0xDE3F, new DE3FMachine(this));
	message_machines_.insert(0xDD3C, new DD3CMachine(this));
	message_machines_.insert(0x8455, new _8455Machine(this));
	message_machines_.insert(0x8756, new _8756Machine(this));
	message_machines_.insert(0xB171, new B171Machine(this));
	message_machines_.insert(0xB272, new B272Machine(this));
	message_machines_.insert(0xA627, new A627Machine(this));
	message_machines_.insert(0xA928, new A928Machine(this));
	message_machines_.insert(0xCC1D, new CC1DMachine(this));

	message_machines_.insert(0x9A4B, new AtErrorMachine(this));
	message_machines_.insert(0x9C4D, new AtErrorMachine(this));
	message_machines_.insert(0x9948, new AtErrorMachine(this));
	message_machines_.insert(0x9342, new AtErrorMachine(this));



	foreach(QStateMachine* buf, message_machines_)
		connect(this, SIGNAL(ibkupiCommands(KsusRackCommand::Ptr)), buf, SLOT(checkCommand(KsusRackCommand::Ptr)));
}

int Icbk::sendDirective(QList<quint16> KS, QList<quint16> SD, int waiting_time)
{
	KS_ = KS;
	SD_ = SD;

	command_code_ = KS[0] & 0x00FF;
	operation_code_ = (KS[0] & 0xFF00) >> 8;
	
	if(!command_code_list_.contains(command_code_))
	{
		toProtocol(QString("%1: Неверный код команды").arg(this->objectName()));
		return ARGUMENT_ERROR;
	}

	if(!operation_code_list_[command_code_].contains(operation_code_))
	{
		toProtocol(QString("%1: Неверный код операции").arg(this->objectName()));
		return ARGUMENT_ERROR;
	}
	
	report_wait_mutex_.lock();
	emit directive();
	
	if (!report_received_.wait(&report_wait_mutex_, waiting_time))
	{
		toProtocol(QString("Обработка директивы в %1 не выполнена").arg(this->objectName()));
		result_ = LOGIC_ERROR;
	}	
	report_wait_mutex_.unlock();
	return result_;
}

void Icbk::processDirective()
{
	QVariantList buf;
	int res = 0xFF;

	if (KS_.size() != (operation_code_list_[command_code_][operation_code_] + 1))
	{
		toProtocol(QString("Обработка директивы в %1 не выполнена: недопустимое для данной операции число слов данных в первом массиве. Требуемое число слов данных - %2.").arg(this->objectName()).arg(operation_code_list_[command_code_][operation_code_] + 1));
		res = ARGUMENT_ERROR;
	}
	else
	{
		switch(command_code_)
		{
			// Псевдодиректива для оператора ЖДАТЬ_СООБЩЕНИЕ_ЦБК
			case 0x01:	break;

			case 0x37:	res = SUCCESS;
						break;

			case 0x62:	switch (operation_code_)
						{
							case 0x01:	operator_machines_["Отключение приёма СП13"]->start();
										break;
							case 0x02:	if(KS_[1] != 1 && KS_[1] != 2)
											res = ARGUMENT_ERROR;
										else
										{
											Vkl13Machine * machine_ptr = static_cast<Vkl13Machine *>(operator_machines_["Включение приёма СП13"]);
											machine_ptr->setChannel(KS_[1]);
											machine_ptr->start();
										}
										break;
							case 0x03:	variables_["КОД_СЕВ"].getData(0) = KS_[1];
										variables_["КОД_СЕВ"].getData(1) = KS_[2];
										variables_["КОД_СЕВ"].getData(2) = KS_[3];
										res = SUCCESS;
										break;
							case 0x04:	buf.append(message_.size() ? message_[0] : 0);
										emit mkoBuferData(buf);
										buf.clear();
										res = SUCCESS;
										break;
							case 0x05:	if(!message_to_baloi_list_.contains(KS_[1]))
											res = ARGUMENT_ERROR;
										else
										{
											MessageSendMachine * machine_ptr = static_cast<MessageSendMachine *>(operator_machines_["Передача сообщений БАЛОИ"]);
											machine_ptr->setMessageCode(KS_[1]);
											machine_ptr->setLength(KS_[2]);
											machine_ptr->start();
										}
										break;
							case 0x06:	if(KS_[2])
											ignored_messages_.removeOne(KS_[1]);
										else if(!ignored_messages_.contains(KS_[1]))
											ignored_messages_.append(KS_[1]);
										res = SUCCESS;
										break;
							case 0x07:	if(getVariableName(KS_[1]) != "")
											res = variables_[getVariableName(KS_[1])].setDataBlock(KS_[2], SD_);
										else
										{
											toProtocol(QString("%1: Неверный номер переменной").arg(this->objectName()));
											res = ARGUMENT_ERROR;
										}
										break;
							case 0x08:	awaited_message_ = KS_[1];
										res = SUCCESS;
										break;
							case 0x09:	operator_machines_["Имитация приема сообщения ВВЕСТИ ДН"]->start();
										break;
							case 0x0C:	res = SUCCESS;
										break;
							case 0x0F:	if(KS_[1] != 0 && KS_[1] != 1)
											res = ARGUMENT_ERROR;
										else
										{
											KS_[1] ? mko_packet_machines_[1]->start() : mko_packet_machines_[1]->stop();
											res = SUCCESS;
										}										
										break;
							case 0x10:	variables_["КОНТРОЛЬ_ИСПРАВНОСТИ"].getData(0) = 0;
										if(KS_[1] != 0 && KS_[1] != 1)
											res = ARGUMENT_ERROR;
										else
										{
											KS_[1] ? cycle_machines_["Контроль исправности"]->start() : cycle_machines_["Контроль исправности"]->stop();
											res = SUCCESS;
										}
										break;
							case 0x11:	if(KS_[1] != 0 && KS_[1] != 1)
											res = ARGUMENT_ERROR;
										else
										{
											KS_[1] ? cycle_machines_["Контроль БАУ"]->start() : cycle_machines_["Контроль БАУ"]->stop();
											res = SUCCESS;
										}
										break;
							case 0x13:	buf.append(message_.size() ? message_[2] : 0);
										emit mkoBuferData(buf);
										buf.clear();
										res = SUCCESS;
										break;
							case 0x14:
							case 0x15:
							case 0x16:
							case 0x17:
							case 0x18:	res = SUCCESS;
										break;
							case 0x19:	message_machines_[KS_[1]]->setIokReading(KS_[2]);
										res = SUCCESS;
										break;
							case 0x1A:	res = SUCCESS;
										break;
							case 0x1B:	resetVariables();
										res = SUCCESS;
										break;
							case 0x1C:	buf.append(addPacketMachine());
										emit mkoBuferData(buf);
										buf.clear();
										res = SUCCESS;
										break;
							case 0x1D:	if(checkPacketMessageParameters())
											res = ARGUMENT_ERROR;
										else if(mko_packet_machines_[KS_[1]]->isRunning())
										{
											toProtocol("Выдача пакета с заданным номером включена, добавление новых сообщений в пакет запрещено");
											res = ARGUMENT_ERROR;
										}
										else
										{
											QVariantList buf;
											foreach(quint16 sd, SD_)
												buf.append(sd);
											
											mko_packet_machines_[KS_[1]]->addMessage(KS_[2], KS_[3], KS_[4], KS_[5], buf);
											res = SUCCESS;
										}
										break;
							case 0x1E:	if(checkPacketStartParameters())
											res = ARGUMENT_ERROR;
										else if(!KS_[1] && !KS_[2])
										{
											foreach(MkoPacketMachine* buf, mko_packet_machines_)
											{
												if(buf != mko_packet_machines_[1]);
													buf->stop();
											}
												
											res = SUCCESS;
										}
										else
										{
											if(KS_[2])
											{
												mko_packet_machines_[KS_[1]]->setPeriod(KS_[2]);
												mko_packet_machines_[KS_[1]]->start();
											}
											else
												mko_packet_machines_[KS_[1]]->stop();
											res = SUCCESS;
										}
										break;
							default: res = ARGUMENT_ERROR;
						}
						break;
			default:	res = ARGUMENT_ERROR;
		}
	}

	if(res != 0xFF)
	{
		report_wait_mutex_.lock();
		result_ = res;
		report_received_.wakeAll();
		report_wait_mutex_.unlock();
	}	
}

QVariantList Icbk::makeBaloiMessage(quint16 message_code, quint16 length)
{
	QVariantList buf;
	buf.append(message_code);
	buf.append(length * 2);
	buf.append(++rns_);
	
	for(int i = 0; i < length; i++)
		buf.append(variables_["СД_СООБЩЕНИЯ"].getData(i));

	return buf;
}

quint8 Icbk::checkPacketMessageParameters()
{
	if(!mko_packet_machines_.contains(KS_[1]))
	{
		toProtocol("Пакет сообщений МКО с заданным номером не создан");
		return 1;
	}
	if(KS_[3] > 30)
	{
		toProtocol("Адрес абонента для пакета сообщений МКО задан неправильно");
		return 1;
	}
	if(KS_[4] < 1 || KS_[4] > 30)
	{
		toProtocol("Подадрес абонента для пакет сообщений МКО задан неправильно");
		return 1;
	}
	if(KS_[5] < 1 || KS_[5] > 32)
	{
		toProtocol("Число СД для пакета сообщений МКО задано неправильно");
		return 1;
	}
	if(!KS_[2] && (KS_[5] != SD_.size()))
	{
		toProtocol("Заданное число СД для пакета сообщений МКО не совпадает с переданным");
		return 1;
	}
	return 0;
}

quint8 Icbk::checkPacketStartParameters()
{
	if(KS_[1] && !mko_packet_machines_.contains(KS_[1]))
	{
		toProtocol("Пакет сообщений МКО с заданным номером не создан");
		return 1;
	}
	if(KS_[2])
	{
		if (KS_[2] < 500 || KS_[2] > 60000)
		{
			toProtocol("Неверное значение периода выдачи пакета сообщений МКО");
			return 1;
		}
	}
	return 0;
}

quint16 Icbk::addPacketMachine()
{
	mko_packet_number_++;
	if (mko_packet_number_ == 0xFFFF)
		mko_packet_number_ = 0;
	mko_packet_machines_.insert(mko_packet_number_, new MkoPacketMachine(this));
	mko_packet_machines_[mko_packet_number_]->setInterface(machines_interface_);
	connect(this, SIGNAL(ibkupiCommands(KsusRackCommand::Ptr)), mko_packet_machines_[mko_packet_number_], SLOT(checkCommand(KsusRackCommand::Ptr)));
	return mko_packet_number_;
}

void Icbk::processBaloiMessage(quint16 ticket, QList<quint16> sd)
{
	message_ = sd;

	// Для оператора ЖДАТЬ_СООБЩЕНИЕ_ЦБК
	if(message_[0] == awaited_message_)
	{
		result_ = 0;
		report_received_.wakeAll();
	}

	// Сброс РНС при включении БАЛОИ
	if(message_[0] == 0xC011)
		rns_ = 0;

	// В случае отрицательной квитанции не обрабатываем сообщение
	if (ticket != 0x0011)
	{
		//toProtocol(QString("Ошибка при работе %1: выдана отрицательная квитанция на сообщение с кодом %2").arg(this->objectName()).arg(message_[0], 4, 16, QChar('0').toUpper()));
		return;
	}
		
	if(!message_machines_.contains(message_[0]))
	{
		toProtocol(QString("Ошибка при работе %1: нет обработчика сообщения с кодом %2").arg(this->objectName()).arg(message_[0], 4, 16, QChar('0').toUpper()));
		return;
	}

	if(!ignored_messages_.contains(message_[0]))
	{
		if(!message_machines_[message_[0]]->isRunning())
			message_machines_[message_[0]]->start();
	}
		
}

void Icbk::setMachinesInterface(StateMachineInterface* machines_interface)
{
	machines_interface_ = machines_interface;

	foreach(IcbkStateMachine* buf, operator_machines_)
		buf->setInterface(machines_interface);

	foreach(IcbkStateMachine* buf, cycle_machines_)
		buf->setInterface(machines_interface);

	foreach(IcbkStateMachine* buf, message_machines_)
		buf->setInterface(machines_interface);

	// ИОК БАЛОИ
	addPacketMachine();
	mko_packet_machines_[1]->addMessage(true, 13, 1, 31);
	mko_packet_machines_[1]->setPeriod(4000);
}

void Icbk::operatorMachineEnded(int result)
{
	result_ = result;
	report_received_.wakeAll();	
}