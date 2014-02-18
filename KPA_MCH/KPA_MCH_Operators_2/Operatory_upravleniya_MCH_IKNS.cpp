#include "application.h"

int MApplication::PODKLYUCHIT_IKNS_impl()
{
	int res = ikns_.connectToRack();
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::OTKLYUCHIT_IKNS_impl()
{
	int res = ikns_.disconnectFromRack();
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::NACHAT_RABOTU_IKNS_impl()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	ikns_.sendCommand("Начало работы");
	res = ikns_.getReport();
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::ZAVERSHIT_RABOTU_IKNS_impl()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	ikns_.sendCommand("Завершение работы");
	res = ikns_.getReport();
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::ZAGRUZIT_SCENARIJ_IKNS_impl(int NOMER_SCENARIYA)
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if(NOMER_SCENARIYA < 0 || NOMER_SCENARIYA > 255) {
		toProtocol("Недопустимое значение аргумента НОМЕР_СЦЕНАРИЯ");
		return ARGUMENT_ERROR;
	}

	int res;
	ikns_.sendCommand("Загрузить сценарий", NOMER_SCENARIYA);
	res = ikns_.getReport(90000);
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::NACHAT_SEANS_IKNS_impl()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	ikns_.sendCommand("Начать сеанс");
	res = ikns_.getReport();
	// Ожидание докладов о запуске сообщений АТ
	Sleep(300);
	QCoreApplication::processEvents();
	showKsusRackMessages(ikns_);
	quint8 at_message_count = ikns_.get_at_message_count();
	if(at_message_count)
		toProtocol(QString("Запущена проверка выдачи %1 %2 в АТ").arg(at_message_count).arg(at_message_count > 1 ? "сообщений" : "сообщения"));
	return res;
}

int MApplication::ZAVERSHIT_SEANS_IKNS_impl()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	ikns_.sendCommand("Завершить сеанс");
	res = ikns_.getReport();
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::KONTROL_VYP_SCENARIYA_IKNS_impl(int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if(VREMYA_OZHIDANIYA < 0 ||  VREMYA_OZHIDANIYA > 1200)
	{
		toProtocol("Недопустимое значение аргумента ВРЕМЯ_ОЖИДАНИЯ");
		return ARGUMENT_ERROR;
	}
	
	ikns_.set_show_ikns_reports(true);
	int time = VREMYA_OZHIDANIYA;
	ikns_.sendCommand("Проверить связь");
	int res = ikns_.getReport();
	if(!res)
	{
		while(ikns_.get_ikns_state() == 01 && (time > 0)) // Выполнение проверки
		{
			if(time == VREMYA_OZHIDANIYA)
				toProtocol("Идет выполнение проверки...");
			Sleep(5000);
			//QCoreApplication::processEvents();
			showKsusRackMessages(ikns_);
			time -= 5;
			ikns_.sendCommand("Проверить связь");
			res = ikns_.getReport();
			if(res)
				return res;
		}
		ikns_.set_show_ikns_reports(false);

		if(time <= 0)
		{
			toProtocol("Превышено время ожидания завершения сценария");		
			return DRIVER_ERROR;
		}

		switch(ikns_.get_ikns_state())
		{
		case 02: toProtocol("Сценарий проверки завершен успешно");
				 return SUCCESS;
		case 03: toProtocol("Ошибка завершения сценария проверки");		
				 return DRIVER_ERROR;
		case 04: toProtocol("Получено донесение \"Готов к работе\"");		
				 return DRIVER_ERROR;
		case 05: toProtocol("Получено донесение \"Не готов к работе\"");		
				 return DRIVER_ERROR;
		default: return DRIVER_ERROR;
		}
	}
	else
		return res;
}

int MApplication::VYPOLNIT_SCENARIJ_IKNS_impl(int NOMER_SCENARIYA, int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	if(NOMER_SCENARIYA < 0 || NOMER_SCENARIYA > 255)
	{
		toProtocol("Недопустимое значение аргумента НОМЕР_СЦЕНАРИЯ");
		return ARGUMENT_ERROR;
	}
	if(VREMYA_OZHIDANIYA < 0 ||  VREMYA_OZHIDANIYA > 1200)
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
		if(!ikns_.get_at_message_count())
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

int MApplication::PEREDAT_MASSIV_MDI_impl(QVariantList SD1)
{
	return SUCCESS;
}

int MApplication::PEREDAT_MASSIV_MKI_impl(QVariantList SD1_)
{
	return SUCCESS;
}

int MApplication::PEREDAT_IOK_BALOI_impl(QVariantList SD1)
{
	return SUCCESS;
}

int MApplication::KONTROL_BALOI_ZAVERSHEN_impl(QString REZULTAT)
{
	return SUCCESS;
}

int MApplication::PEREDAT_MASSIV_KPI_impl(QVariantList SD1)
{
	return NOT_IMPLEMENTED;
}