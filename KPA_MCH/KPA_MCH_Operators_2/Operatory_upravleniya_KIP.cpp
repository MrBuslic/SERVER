#include "application.h"
#include "QtCore/qmath.h"

int MApplication::IZMERIT_MOSHHNOST_impl(QString TRAKT, double ZATUXANIE, int CHASTOTA, int POLOSA, int ATTENYUACIYA, double& IMYA_PEREM)
{
	/*if(TRAKT != "МТ" || TRAKT != "АТ")	
	{
		toProtocol("Недопустимое значение аргумента ТРАКТ");
		return ARGUMENT_ERROR;
	}*/
	E4440A * e4440a = nullptr;
	switch(e4440a_m_.get_sa_map().value(TRAKT))
	{
		case 1: e4440a = &e4440a_m_; break;
		case 2: e4440a = &e4440a_a_; break;
		default: return ARGUMENT_ERROR;	
	}

	toProtocol("Настройка анализатора спектра...");
	// Блокировка клавиш управления анализатором спектра
	if(e4440a->sendCommand("syst:klock 1", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Установка единиц измерения - Вт
	if(e4440a->sendCommand("unit:pow w", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Включение анализатора спектра в режим измерения мощности
	if(e4440a->sendCommand("conf:chp", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Установка количества измерений для усреднения
	if(e4440a->sendCommand("chp:aver:count 500", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Включение режима непрерывных измерений
	if(e4440a->sendCommand("init:cont on", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Установка центральной частоты измерения
	if(e4440a->sendCommand(QString("freq:cent %1 mhz").arg(CHASTOTA), false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}
	
	// Установка полосы измерений
	if(e4440a->sendCommand(QString("chp:band:int %1 mhz").arg(POLOSA), false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Установка входного аттенюатора АС на указанное значение
	if(e4440a->sendCommand(QString("pow:att %1").arg(ATTENYUACIYA), false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	toProtocol("Измерение мощности...");
	// Снятие измеряемой величины
	if(e4440a->sendCommand("fetch:chp:chp?", true, 500000))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	double result = e4440a->get_message().toDouble() * qPow(10, (ZATUXANIE + ATTENYUACIYA)/10);
	QString result_str = QString::number(result, 'g', 4);

	toProtocol("Установка анализатора спектра в исходное состояние...");
	// Отключение режима измерения мощности
	if(e4440a->sendCommand("conf:san", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Установка ширины полосы - 400 МГц
	if(e4440a->sendCommand("freq:span 400 mhz", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	if(e4440a->sendCommand("sens:det:func aver", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	// Отключение блокировки клавиш управления анализатором спектра
	if(e4440a->sendCommand("syst:klock 0", false))
	{
		showKsusRackMessages(*e4440a);
		return DRIVER_ERROR;
	}

	showKsusRackMessages(*e4440a);
	IMYA_PEREM = result_str.toDouble();

	return SUCCESS;
}