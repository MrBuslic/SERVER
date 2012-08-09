#include "application.h"
#include "asn_server.h"

void MApplication::ExecuteASNCmd(int cmd, QString str)
{
	toProtocol(str);

	switch(cmd)
	{
		case 100://начать контроль АСН
		case 102://подключить КПА
		case 103://контроль СМ
			break;
		case 101://подать питание
		{
			VKLYUCHIT_IBP(27.0, 0);
			PODAT_BS_BKUPI(QVariantList() << "ВСЕ");
			break;
		}
		case 104://включение полукомплекта 1 основная шина
		{
			VYDAT_KU_S("В1Л-03", "О");
			Sleep(30000);
			break;
		}
		case 105://включение полукомплекта 2 основная шина
		{
			VYDAT_KU_S("В2Л-03", "О");
			Sleep(30000);
			break;
		}
		case 106://включение полукомплекта 1 резервная шина
		{
			VYDAT_KU_S("В1Л-03", "Р");
			Sleep(30000);
			break;
		}
		case 107://включение полукомплекта 2 резервная шина
		{
			VYDAT_KU_S("В2Л-03", "Р");
			Sleep(30000);
			break;
		}
		case 108://выключение обоих полукомплектов по основной шине
		{
			VYDAT_KU_S("Х-03", "О");
			break;
		}
		case 109:
		{
			VYDAT_KU_S("Х-03", "Р");
			break;
		}
		case 110://включить имитатор
		{
			//Выдать сигнал клиенту
			this->ask_user("Включите имитатор");
			break;
		}
		case 111://выключить имитатор
		{
			//Выдать сигнал клиенту
			this->ask_user("Выключите имитатор");
			break;
		}
		case 112://включить защиту по основной шине
		{
			VYDAT_KU_S("ВЗАЩ-03", "Р");
			break;
		}
		case 113://выключить защиту по основной шине
		{
			VYDAT_KU_S("ХЗАЩ-03", "Р");
			break;
		}
		case 116://изменить уровень
		{
			//Выдать сигнал клиенту
			this->ask_user("Измените уровень");
			break;
		}
		default:
			toProtocol("Принята неизвестная команда");
	};
};


int MApplication::PODKL_KPA_ASN_impl(QString file)
{
	int res = SUCCESS;
	try
	{
		asn_servLib::ASNAppl asn;
		asn.setControl("mkpa:mkpa@192.168.1.14/{78482130-8866-4efd-a4f5-4d1b7a89617d}");
		connect(&asn, SIGNAL(SRVExecute(int, QString)), this, SLOT(ExecuteASNCmd(int, QString)),Qt::DirectConnection);
		connect(&asn, SIGNAL(cbk_interupt()), this, SLOT(Interupt()), Qt::DirectConnection);
		connect(&asn, SIGNAL(asn_error(QString)), this, SLOT(toLog(QString)), Qt::DirectConnection);
		res = asn.Run_(file);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	
	return res;
}
int MApplication::OTKLYUCHIT_KPA_ASN_impl(QString TEKST)
{
	bool res = true;
	try 
	{ 
		//SASNModule::Instance().Test();
	}
	catch(std::exception& err)
	{
		toProtocol(err.what());
		res = false;
	}
	return res;
}
