// icbk.cpp - реализация функций класса Icbk

#include "icbk.h"

Icbk::Icbk(Ibkupi * ibkupi, QObject* parent) :
	QObject(parent),
	ibkupi_(ibkupi),
	last_rns_(0),
	last_code_(0)
{
	setObjectName("Имитатор ЦБК");
	createCodeLists();
	createVariables();
	resetVariables();
	makeMessageLists();
}

Icbk::~Icbk()
{

}


void Icbk::createCodeLists()
{
	command_code_list_ << 0x37 << 0x62;

	operation_code_list_[command_code_list_[0]] << 0x00;
	operation_code_list_[command_code_list_[1]] << 0x01 << 0x02 << 0x03 << 0x04 << 0x05 << 0x06 << 0x07 << 0x08 << 0x09 << 0x0C << 0x0F;
	operation_code_list_[command_code_list_[1]] << 0x10 << 0x11 << 0x13 << 0x14 << 0x15 << 0x16 << 0x17 << 0x18 << 0x19 << 0x1A << 0x1B;
}


void Icbk::createVariables()
{
	QList<quint16> size;

	/*variables_.insert("РЕЖИМ_БРТК", IcbkVariable(24, 1, 3));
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
	variables_.insert("КПИ_ЭТАЛОН", IcbkVariable(34, 0, 65535, size));
	variables_.insert("КПИ_ДЛИНА", IcbkVariable(35, 0, 65535));

	size.clear();
	size << 2;
	variables_.insert("КПИ_КВИТАНЦИЯ", IcbkVariable(36, 0, 65535, size));
	variables_.insert("НОМЕР_ЧЕТВЕРТИ", IcbkVariable(6, 1, 4));
	variables_.insert("КОНТРОЛЬ_БУМ", IcbkVariable(22, 0, 1));
	variables_.insert("ОТКЛ_БПА_АТ", IcbkVariable(41, 0, 1));

	size.clear();
	size << 2;
	variables_.insert("ПАУЗА_АОС", IcbkVariable(31, 0, 100000, size));
	variables_.insert("ПАУЗА_МФС", IcbkVariable(8, 0, 10000));

	size.clear();
	size << 3;
	variables_.insert("ПАУЗА_БУМ", IcbkVariable(9, 0, 10000, size));
	variables_.insert("ПАУЗА_ПРД", IcbkVariable(10, 0, 10000));
	variables_.insert("ПАУЗА_АФАР", IcbkVariable(39, 0, 10000));
	variables_.insert("ПАУЗА_ЛПЧ", IcbkVariable(12, 0, 10000));

	size.clear();
	size << 5 << 2;
	variables_.insert("ВКЛ_АФАР_БУМ", IcbkVariable(13, 0, 65535, size));
	variables_.insert("ТМ_АФАР_БУМ", IcbkVariable(14, 0, 65535, size));

	size.clear();
	size << 5 << 4 << 28;
	variables_.insert("ВКЛ_АФАР_ПРД", IcbkVariable(15, 0, 65535, size));

	size.clear();
	size << 5 << 9;
	variables_.insert("ТМ_АФАР_ПРД", IcbkVariable(16, 0, 65535, size));

	size.clear();
	size << 8;
	variables_.insert("ОТКЛ_АФАР", IcbkVariable(21, 0, 65535, size));

	size.clear();
	size << 32 << 32;
	variables_.insert("СД_СООБЩЕНИЯ", IcbkVariable(38, 0, 65535, size));*/
}

void Icbk::resetVariables()
{
	//variables_["РЕЖИМ_БРТК"].getData() = 1;
	//variables_["КОМПЛЕКТ_АОС"].getData() = 0;
	//variables_["КОМПЛЕКТ_АПД_МТ"].getData() = 0;
	//variables_["САА_УСТАНОВЛЕНА"].getData() = 0;
	//variables_["ДН_ВВЕДЕНА"].getData() = 0;
	//variables_["ЛПЧ_ВКЛЮЧЕНА"].getData() = 0;
	//variables_["ИНДЕКС_АФАР"].getData() = 0;
	////variables_["СОСТ_БАЛОИ"].getData() = 1;
	//variables_["КОНТРОЛЬ_ИСПРАВНОСТИ"].getData() = 0;
	////variables_["КОД_СЕВ"].getData() = 1;
	//variables_["КОД_ДБ"].getData() = 0;
	//variables_["КОМПЛЕКТ_АЛПС"].getData() = 1;
	//variables_["КОМПЛЕКТ_МФС"].getData() = 1;
	//variables_["БУФАР"].getData() = 1;
	////variables_["КПИ_ЭТАЛОН"].getData() = 1;
	//variables_["КПИ_ДЛИНА"].getData() = 1;
	////variables_["КПИ_КВИТАНЦИЯ"].getData() = 1;
	//variables_["НОМЕР_ЧЕТВЕРТИ"].getData() = 1;
	//variables_["КОНТРОЛЬ_БУМ"].getData() = 1;
	//variables_["ОТКЛ_БПА_АТ"].getData() = 1;
	//variables_["ПАУЗА_АОС"].getData(0) = 10000;
	//variables_["ПАУЗА_АОС"].getData(1) = 60000;
	//variables_["ПАУЗА_МФС"].getData() = 3000;
	//variables_["ПАУЗА_БУМ"].getData(0) = 400;
	//variables_["ПАУЗА_БУМ"].getData(1) = 2500;
	//variables_["ПАУЗА_БУМ"].getData(2) = 300;
	//variables_["ПАУЗА_ПРД"].getData() = 3000;
	//variables_["ПАУЗА_АФАР"].getData() = 100;
	//variables_["ПАУЗА_ЛПЧ"].getData() = 100;
	////variables_["ВКЛ_АФАР_БУМ"].getData() = 1;
	////variables_["ТМ_АФАР_БУМ"].getData() = 1;
	////variables_["ВКЛ_АФАР_ПРД"].getData() = 1;
	////variables_["ТМ_АФАР_ПРД"].getData() = 1;
	//variables_["ОТКЛ_АФАР"].getData(0) = 0x000E;
	//variables_["ОТКЛ_АФАР"].getData(1) = 0xFFFE;
	//variables_["ОТКЛ_АФАР"].getData(2) = 0x0000;
	//variables_["ОТКЛ_АФАР"].getData(3) = 0x1FFE;
	//variables_["ОТКЛ_АФАР"].getData(4) = 0x0000;
	//variables_["ОТКЛ_АФАР"].getData(5) = 0x001E;
	//variables_["ОТКЛ_АФАР"].getData(6) = 0x0000;
	//variables_["ОТКЛ_АФАР"].getData(7) = 0x0000;
	////variables_["СД_СООБЩЕНИЯ"].getData() = 1;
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

int Icbk::sendDirective(QList<quint16> KS, QList<quint16> SD)
{
	quint8 command_code = KS[0] & 0x00FF;
	quint8 operation_code = (KS[0] & 0xFF00) >> 8;

	if(!command_code_list_.contains(command_code))
	{
		toProtocol(QString("%1: Неверный код команды").arg(this->objectName()));
		return ARGUMENT_ERROR;
	}
	if(!operation_code_list_[command_code].contains(operation_code))
	{
		toProtocol(QString("%1: Неверный код операции").arg(this->objectName()));
		return ARGUMENT_ERROR;
	}

	return processDirective(command_code, operation_code, KS, SD);
}

int Icbk::processDirective(quint8 command_code, quint8 operation_code, QList<quint16> KS, QList<quint16> SD)
{
	QVariantList buf;
	switch(command_code)
	{
		case 0x37: return SUCCESS;
		case 0x62: switch (operation_code)
		{
			case 0x01:
			case 0x02: return SUCCESS;
			/*case 0x03: variables_["КОД_СЕВ"].getData(0) = KS[1];
				       variables_["КОД_СЕВ"].getData(1) = KS[2];
					   variables_["КОД_СЕВ"].getData(2) = KS[3];
					   return SUCCESS;*/
			case 0x04: buf.append(last_code_);
					   emit setMkoBufers(0, buf);
					   buf.clear();
					   return SUCCESS;
			case 0x05: ;
			default: return ARGUMENT_ERROR;
		}
		default: return ARGUMENT_ERROR;
	}
}