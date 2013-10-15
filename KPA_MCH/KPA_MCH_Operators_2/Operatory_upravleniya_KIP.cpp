#include "application.h"
#include "QtCore/qmath.h"

int MApplication::IZMERIT_MOSHHNOST_impl(QString TRAKT, double ZATUXANIE, int CHASTOTA, int POLOSA, int ATTENYUACIYA, double& IMYA_PEREM)
{
	toProtocol("Настройка анализатора спектра...");

	// Блокировка клавиш управления анализатором спектра
	if(e4440a_.sendCommand("syst:klock 1", false))
		return DRIVER_ERROR;

	// Установка единиц измерения - Вт
	if(e4440a_.sendCommand("unit:pow w", false))
		return DRIVER_ERROR;

	// Включение анализатора спектра в режим измерения мощности
	if(e4440a_.sendCommand("conf:chp", false))
		return DRIVER_ERROR;

	// Установка количества измерений для усреднения
	if(e4440a_.sendCommand("chp:aver:count 500", false))
		return DRIVER_ERROR;

	// Включение режима непрерывных измерений
	if(e4440a_.sendCommand("init:cont on", false))
		return DRIVER_ERROR;

	// Установка центральной частоты измерения
	if(e4440a_.sendCommand(QString("freq:cent %1 mhz").arg(CHASTOTA), false))
		return DRIVER_ERROR;
	
	// Установка полосы измерений
	if(e4440a_.sendCommand(QString("chp:band:int %1 mhz").arg(POLOSA), false))
		return DRIVER_ERROR;

	// Установка входного аттенюатора АС на указанное значение
	if(e4440a_.sendCommand(QString("pow:att %1").arg(ATTENYUACIYA), false))
		return DRIVER_ERROR;

	toProtocol("Измерение мощности...");
	// Снятие измеряемой величины
	if(e4440a_.sendCommand("fetch:chp:chp?", true, 500000))
		return DRIVER_ERROR;

	double result = e4440a_.get_message().toDouble() * qPow(10, (ZATUXANIE + ATTENYUACIYA)/10);
	QString result_str = QString::number(result, 'g', 4);

	toProtocol("Установка анализатора спектра в исходное состояние...");
	// Отключение режима измерения мощности
	if(e4440a_.sendCommand("conf:san", false))
		return DRIVER_ERROR;

	// Установка ширины полосы - 400 МГц
	if(e4440a_.sendCommand("freq:span 400 mhz", false))
		return DRIVER_ERROR;

	if(e4440a_.sendCommand("sens:det:func aver", false))
		return DRIVER_ERROR;

	// Отключение блокировки клавиш управления анализатором спектра
	if(e4440a_.sendCommand("syst:klock 0", false))
		return DRIVER_ERROR;

	IMYA_PEREM = result_str.toDouble();

	return SUCCESS;
}