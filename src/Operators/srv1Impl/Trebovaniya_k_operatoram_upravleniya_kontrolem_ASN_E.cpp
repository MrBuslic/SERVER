#include "application.h"

#include <QThread>

class ASNExecutor : public QThread
{
public:
	ASNExecutor(QObject* parent = NULL) : QThread(parent){};
protected:
	///Переопределение основной функции потока
	void run()
	{
		//ASN_servLib::ASNAppl asn;
		//asn.setControl("mkpa:mkpa@192.168.1.14/{78482130-8866-4efd-a4f5-4d1b7a89617d}");
		//connect(&asn, SIGNAL(SRVExecute(int, QString)), this, SLOT(ExecuteASNCmd(int, QString)),Qt::DirectConnection);
		//connect(&asn, SIGNAL(cbk_interupt()), this, SLOT(Interupt()), Qt::DirectConnection);
		//connect(&asn, SIGNAL(asn_error(QString)), this, SLOT(toProtocol(const QString&)), Qt::DirectConnection);


		//asn.Run_(file_name);
	};
public:
	QString file_name;
};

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
			/*todo FIX!!
			VKLYUCHIT_IBP(27.0, 0);
			PODAT_BS_BKUPI(QVariantList() << "ВСЕ");
			*/
			break;
		}
		case 104://включение полукомплекта 1 основная шина
		{
			VYDAT_KU_S("В1Л-03", "О");
			break;
		}
		case 105://включение полукомплекта 2 основная шина
		{
			VYDAT_KU_S("В2Л-03", "О");
			break;
		}
		case 106://включение полукомплекта 1 резервная шина
		{
			VYDAT_KU_S("В1Л-03", "Р");
			break;
		}
		case 107://включение полукомплекта 2 резервная шина
		{
			VYDAT_KU_S("В2Л-03", "Р");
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

int MApplication::VYPOLNIT_KPA_ASN(QString file)
{
	int res = SUCCESS;

	is_working = true;

	ASNExecutor kpa_asn;
	kpa_asn.file_name = file;
	kpa_asn.start();

	QEventLoop loop;
	while(is_working && kpa_asn.isRunning())
		while(!loop.processEvents());

	if(kpa_asn.isRunning())
	{
		kpa_asn.terminate();
		kpa_asn.wait(3000);
	}

	return res;
}

int MApplication::OTKLYUCHIT_KPA_ASN(QString TEKST)
{
	is_working = false;
	emit changeStatus("КПА2 АСН-Е", "СОЕД. РАЗОРВАНО", time_stamp());
	return SUCCESS;
}

int MApplication::PODKL_KPA_ASN()
{
	//ASN_servLib::ASNAppl asn;
	//asn.setControl("mkpa:mkpa@192.168.1.14/{78482130-8866-4efd-a4f5-4d1b7a89617d}");
	//auto res = asn.isNull();

	//emit changeStatus("КПА2 АСН-Е", res ? "ОШИБКА СОЕД." : "СОЕД. УСТАНОВЛЕНО", time_stamp());
	//return res;
	return NOT_IMPLEMENTED;
}
