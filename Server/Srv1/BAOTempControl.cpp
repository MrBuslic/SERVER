#include "BAOTempControl.h"

void BAOTempControlThread::run()
{
	while (true)
	{
		setMode(KSH); ///ПЕРЕДЕЛАТЬ ПОД ДРУГИЕ РЕЖИМЫ
		setType(BAOPRI);
		check_blk();
		if (res.isEmpty())
			return;
		check_sku();
		checkTerm();
		sleep(1800);
	}
}

void BAOTempControlThread::read_ab(int A, int P_A, int CHSD)
{
	res.clear();
	bool ready = false;
	emit read_ab_signal(A, P_A, CHSD, mode, res, ready);
	while (!ready)
		wait(100);
}

void BAOTempControlThread::check_blk()
{
	read_ab(17, 1, 31);
	if (res.isEmpty())
	{
		if (vkl_blk())
			check_blk();
		else
			emit toProtocol("Ошибка включения БЛК БАО");
	}
}

bool BAOTempControlThread::vkl_blk()
{
	if (BLK == 0)
	{
		emit write_ab(4, 28, QVariantList() << 0x3010, mode);
		BLK = 1;
		sleep(36);
		return true;
	}
	if (BLK == 1)
	{
		return false;
	}
}

void BAOTempControlThread::check_sku()
{
	int tmp_sd = res.at(19).toInt();
	tmp_sd = (tmp_sd >> 11) & 0x3;
	if (tmp_sd == 0)
	{
		vkl_sku();
		return;
	}
	if (tmp_sd == 0x1)
	{
		getTermRez();
	}
	if (tmp_sd == 0x2 || tmp_sd == 0x3)
	{
		getTermOsn();
	}
}

void BAOTempControlThread::vkl_sku()
{
	if (SKU == 0)
	{
		emit write_ab(17, 2, QVariantList() << 0x8800, mode);
		SKU = 1;
		sleep(25);
		read_ab(17, 1, 31);
		check_sku();
		return;
	}
	if (SKU == 1)
	{
		emit write_ab(17, 2, QVariantList() << 0x8A00, mode);
		SKU = 2;
		sleep(25);
		read_ab(17, 1, 31);
		check_sku();
		return;
	}
	if (SKU == 2)
	{
		emit toProtocol("Ошибка включения СКУ");
	}
}

void BAOTempControlThread::getTermRez()
{
	read_ab(17, 10, 10);
	dt1 = res.at(0).toInt() & 0x07FF;
	dt2 = res.at(1).toInt() & 0x07FF;
	dt7 = res.at(6).toInt() & 0x07FF;
	dt8 = res.at(7).toInt() & 0x07FF;
	dt1 = dt1 * 0,5;
	dt2 = dt2 * 0,5;
	dt7 = dt7 * 0,5;
	dt8 = dt8 * 0,5;
}

void BAOTempControlThread::getTermOsn()
{
	read_ab(17, 1, 10);
	dt1 = res.at(1).toInt() & 0x07FF;
	dt2 = res.at(2).toInt() & 0x07FF;
	dt7 = res.at(7).toInt() & 0x07FF;
	dt8 = res.at(8).toInt() & 0x07FF;
	dt1 = dt1 * 0,25;
	dt2 = dt2 * 0,25;
	dt7 = dt7 * 0,25;
	dt8 = dt8 * 0,25;
}

void BAOTempControlThread::checkTerm()
{
	if (81 < dt1 < 85)
	{
		emit toProtocol("Ошибка температуры основного уровня (ДТ1СГО)");
	}
	if (81 < dt2 < 85)
	{
		emit toProtocol("Ошибка температуры основного уровня (ДТ2СГО)");
	}
	if (180 < dt7 < 215)
	{
		emit toProtocol("Ошибка температуры охранного уровня (ДТ7СГО)");
	}
	if (180 < dt8 < 215)
	{
		emit toProtocol("Ошибка температуры охранного уровня (ДТ8СГО)");
	}
	emit toProtocol(QString("ДТ1СГО = %1").arg(dt1));
	emit toProtocol(QString("ДТ2СГО = %1").arg(dt2));
	emit toProtocol(QString("ДТ7СГО = %1").arg(dt7));
	emit toProtocol(QString("ДТ8СГО = %1").arg(dt8));
}


void BAOTempControlThread::setMode(int _mode)
{
	mode = MODE(_mode);
}

void BAOTempControlThread::setType(int _type)
{
	type = TYPE(_type);
}
