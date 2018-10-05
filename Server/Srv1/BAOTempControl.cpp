#include "BAOTempControl.h"

void BAOTempControlThread::run()
{
	sem = new QSemaphore(0);
	on = false;
	while (!on)
	{
		init();
		if (parent->get_mode())
		{
			if (check_blk())
			{
				if (check_sku())
					checkTerm();
			}
		}
		on = sem->tryAcquire(1, 600000);
	}
	delete sem;
}

void BAOTempControlThread::stop()
{
	sem->release(1);
}

void BAOTempControlThread::init()
{
	SKU = 0;
	BLK = 0;
	type = new_type;
	dt1 = 0;
	dt2 = 0;
	dt7 = 0;
	dt8 = 0;
}

bool BAOTempControlThread::check_blk()
{
	if (SUCCESS != parent->read_ab(17, 1, 31, res))
	{

		if (vkl_blk())
			return check_blk();
		else
		{
			emit toProtocol("Ошибка включения БЛК БАО");
			return false;
		}
	}
	return true;
}

bool BAOTempControlThread::vkl_blk()
{
	if (BLK >= 1)
	{
		return false;
	}

	if (SUCCESS != parent->write_ab(4, 28, QVariantList() << 0x3010))
		return false;
	BLK++;
	sleep(36);
	if (SUCCESS != parent->write_ab(14, 2, QVariantList() << 0xE020))
		return false;
	if (SUCCESS != parent->write_ab(15, 2, QVariantList() << 0xE020))
		return false;
	if (SUCCESS != parent->write_ab(16, 2, QVariantList() << 0xE020))
		return false;
	if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0xE020))
		return false;
	return true;
}

bool BAOTempControlThread::check_sku()
{
	if (res.length() < 20)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}

	int tmp_sd = res.at(19).toInt();
	switch ((tmp_sd >> 11) & 0x3)
	{
	case 0:
		return vkl_sku();
	case 1:
	{
			  switch (type)
			  {
			  case TYPE::BAOPRI:
				  return getTermRezPri();
			  case TYPE::BAO400:
				  return getTermRez400();
			  default:
				  emit toProtocol("Не определен тип БАО");
				  return false;
			  }
	}
	case 2:
	case 3:
		switch (type)
		{
		case TYPE::BAOPRI:
			return getTermOsnPri();
		case TYPE::BAO400:
			return getTermOsn400();
		default:
			emit toProtocol("Не определен тип БАО");
			return false;
		}
	default:
		return false;
	}
}

bool BAOTempControlThread::vkl_sku()
{
	switch (SKU)
	{
	case 0:
		if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0x8800))
			return false;
		SKU = 1;
		sleep(25);
		if (SUCCESS != parent->read_ab(17, 1, 31, res))
			return false;
		return check_sku();
	case 1:

		if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0x8A00))
			return false;
		SKU = 2;
		sleep(25);
		if (SUCCESS != parent->read_ab(17, 1, 31, res))
			return false;
		return check_sku();
	case 2:
		emit toProtocol("Ошибка включения СКУ");
	default:
		;
	}
	return false;
}

bool BAOTempControlThread::getTermRezPri()
{
	if (SUCCESS != parent->read_ab(17, 10, 10, res))
		return false;
	if (res.length() < 10)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(0).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	calculateTemp(0.5);
	return true;
}

bool BAOTempControlThread::getTermOsnPri()
{
	if (SUCCESS != parent->read_ab(17, 1, 10, res))
		return false;
	if (res.length() < 10)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(8).toInt() & 0x07FF);
	calculateTemp(0.25);
	return true;
}

bool BAOTempControlThread::getTermRez400()
{
	if (parent->read_ab(17, 5, 8, res))
		return false;
	if (res.length() < 8)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	calculateTemp(0.25);
	return true;
}

bool BAOTempControlThread::getTermOsn400()
{
	if (parent->read_ab(17, 1, 8, res))
		return false;
	if (res.length() < 8)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	calculateTemp(0.25);
	return true;
}

void BAOTempControlThread::calculateTemp(double cmr)
{
	dt1 = dt1 * cmr;
	dt2 = dt2 * cmr;
	dt7 = dt7 * cmr;
	dt8 = dt8 * cmr;
}

void BAOTempControlThread::checkTerm()
{
	if ((dt1 < 81.0f) || (dt1 > 85.0f))
	{
		emit toProtocol("Ошибка температуры основного уровня (ДТ1СГО)");
	}
	emit toProtocol(QString("ДТ1СГО = %1").arg(dt1));
	if ((dt2 < 81.0f) || (dt2 > 85.0f))
	{
		emit toProtocol("Ошибка температуры основного уровня (ДТ2СГО)");
	}
	emit toProtocol(QString("ДТ2СГО = %1").arg(dt2));

	if ((dt7 < 180.0f) || (dt7 > 215.0f))
	{
		emit toProtocol("Ошибка температуры охранного уровня (ДТ7СГО)");
	}
	emit toProtocol(QString("ДТ7СГО = %1").arg(dt7));

	if ((dt8 < 180.0f) || (dt8 > 215.0f))
	{
		emit toProtocol("Ошибка температуры охранного уровня (ДТ8СГО)");
	}
	emit toProtocol(QString("ДТ8СГО = %1").arg(dt8));
}

void BAOTempControlThread::setType(int _type)
{
	new_type = TYPE(_type);
}
