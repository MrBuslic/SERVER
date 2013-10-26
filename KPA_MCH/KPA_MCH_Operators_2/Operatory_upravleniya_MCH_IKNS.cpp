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

int MApplication::NACHALO_RABOTY_IKNS_impl()
{
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	ikns_.sendCommand("Начало работы");
	res = ikns_.getReport();
	showKsusRackMessages(ikns_);
	return res;
}

int MApplication::ZAVERSHENIE_RABOTY_IKNS_impl()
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
	showKsusRackMessages(ikns_);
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

int MApplication::ZAPUSTIT_SCENARIJ_IKNS_impl(int NOMER_SCENARIYA)
{
	return NOT_IMPLEMENTED;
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
	
	int time = VREMYA_OZHIDANIYA;
	ikns_.sendCommand("Проверить связь");
	int res = ikns_.getReport();
	if(!res)
	{
		while(ikns_.get_ikns_state() == 01 && time) // Выполнение сценария
		{
			if(time == VREMYA_OZHIDANIYA)
				toProtocol("Идет выполнение сценария...");
			Sleep(1000);
			time--;
			ikns_.sendCommand("Проверить связь");
			res = ikns_.getReport();
			if(res)
				return res;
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
	if(checkKsusRackConnection(ikns_))
		return LOGIC_ERROR;

	int res;
	ikns_.sendCommand("Проверить связь");
	res = ikns_.getReport();
	showKsusRackMessages(ikns_);
	return res;
}