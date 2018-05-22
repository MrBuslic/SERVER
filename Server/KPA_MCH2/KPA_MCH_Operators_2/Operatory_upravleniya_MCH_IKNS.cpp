#include "application.h"

int MApplication::PODKLYUCHIT_IKNS()
{
	return ikns_.sendCommand("connect", true);
	/*int res = ikns_.connectToRack();
	//showKsusRackMessages(ikns_);
	return res;*/
}

int MApplication::OTKLYUCHIT_IKNS()
{
	return ikns_.sendCommand("disconnect", true);
	/*int res = ikns_.disconnectFromRack();
	//showKsusRackMessages(ikns_);
	return res;*/
}

int MApplication::NACHAT_RABOTU_IKNS()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	res = ikns_.sendCommand("Начало работы", true);
	//showKsusRackMessages(ikns_);
	return res;
}

int MApplication::ZAVERSHIT_RABOTU_IKNS()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	res = ikns_.sendCommand("Завершение работы", true);
	//showKsusRackMessages(ikns_);
	return res;
}

int MApplication::ZAGRUZIT_SCENARIJ_IKNS(int NOMER_SCENARIYA)
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if(NOMER_SCENARIYA < 0 || NOMER_SCENARIYA > 255) {
		toProtocol("Недопустимое значение аргумента НОМЕР_СЦЕНАРИЯ");
		return ARGUMENT_ERROR;
	}

	int res;
	QVariantList arg;
	arg.append(NOMER_SCENARIYA);
	res = ikns_.sendCommand("Загрузить сценарий", true, arg);
	//showKsusRackMessages(ikns_);
	return res;
}

int MApplication::NACHAT_SEANS_IKNS()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	res = ikns_.sendCommand("Начать сеанс", true);
	
	if(!res)
		ikns_.set_show_ikns_reports(true); // внимание
	//showKsusRackMessages(ikns_);
	return res;
}

int MApplication::ZAVERSHIT_SEANS_IKNS()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	res = ikns_.sendCommand("Завершить сеанс", true);
	//res = ikns_.getReport(3000);
	ikns_.set_show_ikns_reports(false);
	//showKsusRackMessages(ikns_);
	return res;
}

int MApplication::KONTROL_VYP_SCENARIYA_IKNS(int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if(VREMYA_OZHIDANIYA < 0 ||  VREMYA_OZHIDANIYA > 4800)
	{
		toProtocol("Недопустимое значение аргумента ВРЕМЯ_ОЖИДАНИЯ");
		return ARGUMENT_ERROR;
	}
	
	int time = VREMYA_OZHIDANIYA;
	int res = ikns_.sendCommand("Проверить связь", true);
	//int res = ikns_.getReport();
	if(!res)
	{
		while ((ikns_.get_ikns_state() == 01 && (time > 0)) || (ikns_.get_ikns_state() == 04 && (time > 0))) // Выполнение проверки
		{
			if(time == VREMYA_OZHIDANIYA)
				toProtocol("Идет выполнение проверки...");
			ikns_.smartSleep(5000);
			//showKsusRackMessages(ikns_);
			time -= 5;
			res = ikns_.sendCommand("Проверить связь", true);
			//res = ikns_.getReport();
			if(res)
				return res;
		}

		if(time <= 0)
		{
			toProtocol("Превышено время ожидания завершения сценария");		
			return DRIVER_ERROR;
		}

		//showKsusRackMessages(ikns_);
		switch(ikns_.get_ikns_state())
		{
		case 02: toProtocol("Сценарий проверки завершен успешно");
				 return SUCCESS;
		case 03: toProtocol("Ошибка завершения сценария проверки");		
				 return DRIVER_ERROR;
		/*case 04: toProtocol("Получено донесение \"Готов к работе\"");		
				 return DRIVER_ERROR;*/
		case 05: toProtocol("Получено донесение \"Не готов к работе\"");		
				 return DRIVER_ERROR;
		default: return DRIVER_ERROR;
		}
	}
	else
		return res;
}

int MApplication::VYPOLNIT_SCENARIJ_IKNS(int NOMER_SCENARIYA, int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if(NOMER_SCENARIYA < 0 || NOMER_SCENARIYA > 255)
	{
		toProtocol("Недопустимое значение аргумента НОМЕР_СЦЕНАРИЯ");
		return ARGUMENT_ERROR;
	}
	if(VREMYA_OZHIDANIYA < 0 ||  VREMYA_OZHIDANIYA > 4800)
	{
		toProtocol("Недопустимое значение аргумента ВРЕМЯ_ОЖИДАНИЯ");
		return ARGUMENT_ERROR;
	}

	int res = NACHAT_RABOTU_IKNS();
	if(res)
		return res;

	res = ZAGRUZIT_SCENARIJ_IKNS(NOMER_SCENARIYA);
	if(res)
		return res;
	else
		toProtocol("Сценарий проверки загружен");

	res = NACHAT_SEANS_IKNS();
	if(res)
		return res;
	else
	{
		//if(!ikns_.get_at_message_count())
			toProtocol("Проверка запущена");
	}

	int scenario_result = KONTROL_VYP_SCENARIYA_IKNS(VREMYA_OZHIDANIYA);

	res = ZAVERSHIT_SEANS_IKNS();
	if(res)
		return res;

	res = ZAVERSHIT_RABOTU_IKNS();
	if(res)
		return res;

	return scenario_result;
}

int MApplication::PEREDAT_MASSIV_MDI(QVariantList SD1)
{
	if (checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if (SD1.size() > 128)
	{
		toProtocol("Недопустимое количество слов данных, максимум 128");
		return ARGUMENT_ERROR;
	}

	int res;
	res = ikns_.sendCommand("Массив МДИ", true, SD1);

	return res;
}

int MApplication::PEREDAT_MASSIV_MKI(QVariantList SD1)
{
	if (checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if (SD1.size() > 20)
	{
		toProtocol("Недопустимое количество слов данных, максимум 20");
		return ARGUMENT_ERROR;
	}

	int res;
	res = ikns_.sendCommand("Массив МКИ", true, SD1);

	return res;
}

int MApplication::PEREDAT_IOK_BALOI(QVariantList SD1)
{
	if (checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if (SD1.size() > 13)
	{
		toProtocol("Недопустимое количество слов данных, максимум 13");
		return ARGUMENT_ERROR;
	}

	int res;
	res = ikns_.sendCommand("ИОК БАЛОИ", true, SD1);

	return res;
}

int MApplication::KONTROL_BALOI_ZAVERSHEN(QString REZULTAT)
{
	return SUCCESS;
}

int MApplication::PEREDAT_MASSIV_KPI(QVariantList SD1)
{
	if (checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if (SD1.size() > 803)
	{
		toProtocol("Недопустимое количество слов данных, максимум 803");
		return ARGUMENT_ERROR;
	}

	int res;
	res = ikns_.sendCommand("Массив КПИ", true, SD1);
	
	return res;
}