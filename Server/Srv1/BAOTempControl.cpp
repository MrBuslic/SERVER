#include "BAOTempControl.h"

void BAOTempControlThread::run()
{
	sem = new QSemaphore(0);
	on = false;
	while (!on)
	{
		init();
		if (mode != MApplication::MODE_ERR)
		{
			if (check_blk())
			{
				if (check_sku())
					checkTerm();
			}
		}
		on = sem->tryAcquire(1, 300000);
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
	counter = 1;
	type = new_type;
	dt1 = 0;
	dt2 = 0;
	dt7 = 0;
	dt8 = 0;
	dt3 = 0;
	dt4 = 0;
	dt5 = 0;
	dt6 = 0;
	dt9 = 0;
	dt11 = 0;
	dt12 = 0;
	mode = parent->get_mode();
}

bool BAOTempControlThread::check_blk()
{
	if (SUCCESS != parent->read_ab(17, 1, 31, res))
	{
		while (counter <= 3)
		{
			counter++;
			sleep(4);
			if (SUCCESS == parent->read_ab(17, 1, 31, res))
				return true;
		}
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
	if (mode == MApplication::MODE_TPO)
	{
		if (SUCCESS != parent->write_ab(14, 2, QVariantList() << 0xE020))
			return false;
		if (SUCCESS != parent->write_ab(15, 2, QVariantList() << 0xE020))
			return false;
		if (SUCCESS != parent->write_ab(16, 2, QVariantList() << 0xE020))
			return false;
		if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0xE020))
			return false;
	}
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
		if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0x8400))
			return false;

		if (SUCCESS != parent->read_ab(17, 1, 31, res))
			return false;
		return check_sku();
	case 1:

		if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0x8A00))
			return false;
		SKU = 2;
		sleep(25);
		if (SUCCESS != parent->write_ab(17, 2, QVariantList() << 0x8400))
			return false;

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
	if (SUCCESS != parent->read_ab(17, 10, 31, res))
		return false;
	if (res.length() < 10)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(0).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt3 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt4 = static_cast<double>(res.at(3).toInt() & 0x07FF);
	dt5 = static_cast<double>(res.at(4).toInt() & 0x07FF);
	dt6 = static_cast<double>(res.at(5).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	dt9 = static_cast<double>(res.at(8).toInt() & 0x07FF);
	dt11 = static_cast<double>(res.at(9).toInt() & 0x07FF);
	dt12 = static_cast<double>(res.at(10).toInt() & 0x07FF);
	calculateTemp(0.5);
	return true;
}

bool BAOTempControlThread::getTermOsnPri()
{
	if (SUCCESS != parent->read_ab(17, 1, 31, res))
		return false;
	if (res.length() < 10)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt3 = static_cast<double>(res.at(3).toInt() & 0x07FF);
	dt4 = static_cast<double>(res.at(4).toInt() & 0x07FF);
	dt5 = static_cast<double>(res.at(5).toInt() & 0x07FF);
	dt6 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(8).toInt() & 0x07FF);
	dt9 = static_cast<double>(res.at(9).toInt() & 0x07FF);
	dt11 = static_cast<double>(res.at(10).toInt() & 0x07FF);
	dt12 = static_cast<double>(res.at(11).toInt() & 0x07FF);
	calculateTemp(0.25);
	return true;
}

bool BAOTempControlThread::getTermRez400()
{
	if (parent->read_ab(17, 5, 31, res))
		return false;
	if (res.length() < 8)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt3 = static_cast<double>(res.at(3).toInt() & 0x07FF);
	dt4 = static_cast<double>(res.at(4).toInt() & 0x07FF);
	dt5 = static_cast<double>(res.at(5).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	dt9 = static_cast<double>(res.at(8).toInt() & 0x07FF);
	dt12 = static_cast<double>(res.at(9).toInt() & 0x07FF);
	calculateTemp(0.25);
	return true;
}

bool BAOTempControlThread::getTermOsn400()
{
	if (parent->read_ab(17, 1, 31, res))
		return false;
	if (res.length() < 8)
	{
		emit toProtocol("Не удалось прочитать требуемое количество данных");
		return false;
	}
	dt1 = static_cast<double>(res.at(1).toInt() & 0x07FF);
	dt2 = static_cast<double>(res.at(2).toInt() & 0x07FF);
	dt3 = static_cast<double>(res.at(3).toInt() & 0x07FF);
	dt4 = static_cast<double>(res.at(4).toInt() & 0x07FF);
	dt5 = static_cast<double>(res.at(5).toInt() & 0x07FF);
	dt7 = static_cast<double>(res.at(6).toInt() & 0x07FF);
	dt8 = static_cast<double>(res.at(7).toInt() & 0x07FF);
	dt9 = static_cast<double>(res.at(8).toInt() & 0x07FF);
	dt12 = static_cast<double>(res.at(9).toInt() & 0x07FF);
	calculateTemp(0.25);
	return true;
}

void BAOTempControlThread::calculateTemp(double cmr)
{
	dt1 = dt1 * cmr - 273;
	dt2 = dt2 * cmr - 273;
	dt3 = dt3 * cmr - 273;
	dt4 = dt4 * cmr - 273;
	dt5 = dt5 * cmr - 273;
	dt6 = dt6 * cmr - 273;
	dt7 = dt7 * cmr - 273;
	dt8 = dt8 * cmr - 273;
	dt9 = dt9 * cmr - 273;
	dt11 = dt11 * cmr - 273;
	dt12 = dt12 * cmr - 273;
}

void BAOTempControlThread::checkTerm()
{
	switch (type)
	{
	case TYPE::BAOPRI:
	{
		if ((dt1 < -192.0f) || (dt1 > -188.0f))
		{
			emit toProtocol("Ошибка температуры основного уровня (ДТ1СГО)");
	    }
		emit toProtocol(QString("ДТ1СГО = %1 °C").arg(dt1));
		if ((dt2 < -192.0f) || (dt2 > -188.0f))
		{
			emit toProtocol("Ошибка температуры основного уровня (ДТ2СГО)");
		}
		emit toProtocol(QString("ДТ2СГО = %1 °C").arg(dt2));
		if ((dt7 < -97.0f) || (dt7 > -79.0f))
		{
			emit toProtocol("Ошибка температуры охранного уровня (ДТ7СГО)");
		}
		emit toProtocol(QString("ДТ7СГО = %1 °C").arg(dt7));

		if ((dt8 < -93.0f) || (dt8 > -79.0f))
		{
			emit toProtocol("Ошибка температуры охранного уровня (ДТ8СГО)");
		}
		emit toProtocol(QString("ДТ8СГО = %1 °C").arg(dt8));

		emit toProtocol(QString("ДТ3СГО = %1 °C").arg(dt3));
		emit toProtocol(QString("ДТ4СГО = %1 °C").arg(dt4));
		emit toProtocol(QString("ДТ5СГО = %1 °C").arg(dt5));
		emit toProtocol(QString("ДТ6СГО = %1 °C").arg(dt6));
		emit toProtocol(QString("ДТ9СГО = %1 °C").arg(dt9));
		emit toProtocol(QString("ДТ11СГО = %1 °C").arg(dt11));
		emit toProtocol(QString("ДТ12СГО = %1 °C").arg(dt12));
		break;
	}
	case TYPE::BAO400:
		if ((dt1 < -192.0f) || (dt1 > -188.0f))
		{
			emit toProtocol("Ошибка температуры основного уровня (ДТ1-ТМ)");
		}
		emit toProtocol(QString("ДТ1-ТМ = %1 °C").arg(dt1));
		if ((dt2 < -192.0f) || (dt2 > -188.0f))
		{
			emit toProtocol("Ошибка температуры основного уровня (ДТ2-ТМ)");
		}
		emit toProtocol(QString("ДТ2-ТМ = %1 °C").arg(dt2));
		if ((dt7 < -93.0f) || (dt7 > -79.0f))
		{
			emit toProtocol("Ошибка температуры охранного уровня (ДТ7-ТМ)");
		}
		emit toProtocol(QString("ДТ7-ТМ = %1 °C").arg(dt7));

		if ((dt8 < -93.0f) || (dt8 > -79.0f))
		{
			emit toProtocol("Ошибка температуры охранного уровня (ДТ8-ТМ)");
		}
		emit toProtocol(QString("ДТ8-ТМ= %1 °C").arg(dt8));

		emit toProtocol(QString("ДТ3-ТМ = %1 °C").arg(dt3));
		emit toProtocol(QString("ДТ4-ТМ = %1 °C").arg(dt4));
		emit toProtocol(QString("ДТ5-ТМ = %1 °C").arg(dt5));
		emit toProtocol(QString("ДТ9-ТМ = %1 °C").arg(dt9));
		emit toProtocol(QString("ДТ12-ТМ = %1 °C").arg(dt12));
		break;
	}
}

void BAOTempControlThread::setType(int _type)
{
	new_type = TYPE(_type);
}
