#include "PSThread.h"
#include "PSModule.h"


void PSThread::run()
{
	PSModule& ps_handler = SPSModule::Instance();

	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	bkoi_dev = *ps_handler;
	ps_handler.switchDevice("ИП Agilent N6705 СЕРВИС");
	service_dev = *ps_handler;
	while (1)
	{
		if (!bkoi_dev->PS_IS_ON())
		{
			BKOI_U = 0;
			BKOI_I = 0;
		}
		else
		{
			BKOI_U = bkoi_dev->PS_GET_VOLT();
			BKOI_I = bkoi_dev->PS_GET_CURR();
		}

		
		if (!service_dev->PS_IS_ON())
		{
			SERVICE_U = 0;
			SERVICE_I = 0;
		}
		else
		{
			SERVICE_U = service_dev->PS_GET_VOLT();
			SERVICE_I = service_dev->PS_GET_CURR();
		}
		QString bu_str = QString("%1%2В</font>").arg(((BKOI_U>25)&&(BKOI_U<29)) ? "<font color=\"green\">": "<font color=\"red\">").arg(BKOI_U, 0, 'f', 3);
		QString bi_str = QString("%1%2А</font>").arg(((BKOI_I>-0.1) && (BKOI_I<4)) ? "<font color=\"green\">" : "<font color=\"red\">").arg(BKOI_I, 0, 'f', 3);
		QString su_str = QString("%1%2В</font>").arg(((SERVICE_U>5) && (SERVICE_U<7)) ? "<font color=\"green\">" : "<font color=\"red\">").arg(SERVICE_U, 0, 'f', 3);
		QString si_str = QString("%1%2А</font>").arg(((SERVICE_I>-0.1) && (SERVICE_I<1.5)) ? "<font color=\"green\">" : "<font color=\"red\">").arg(SERVICE_I, 0, 'f', 3);
		emit changeSPStatus(QString("БКОИ: напряжение %1; ток %2 СЕРВИС: напр. %3; ток %4").arg(bu_str).arg(bi_str).arg(su_str).arg(si_str));
		Sleep(500);
	}
}
