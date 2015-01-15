#include "RBStdModule.h"

#pragma warning (push, 0)
#include <QTextCodec>
#include <unrbstd.h>
#pragma warning (pop)

/*!
 * \brief
 * Инициализация устройства
 * 
 * \param _addr
 * VXI-адрес генератора
 * 
 * \throws RBStd_Err
 * При ошибке инициализации генерируется исключение типа RBStd_Err.
 * 
 */
RBStdModuleDevice::RBStdModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

/*!
 * \brief
 * Деинициализация устройства
 * 
 */
RBStdModuleDevice::~RBStdModuleDevice()
{
	deinit();
}

RBStdModule::RBStdModule()
{
	RenewDevices();
}

void RBStdModuleDevice::deinit()
{
	unrbstd_close(handler);
}

void RBStdModuleDevice::init()
{
	if(int stat = unrbstd_init(get_rsrc_addr(), 1, 1, &handler))
		throw RBStd_Err("модуль Рубидиевый стандарт: Ошибка инициализации", stat);
}

void RBStdModule::RenewDevices()
{
	SearchDevices<RBStdModuleDevice>("Рубидиевиый стандарт", UNRBSTD_MODEL_CODE);
}

/*!
 * \brief
 * Самотестирование генератора
 * 
 * \param device
 * Тестируемое устройство
 * 
 * \returns
 * true в случае прохождени самотестирования, иначе false
 * 
 * \throws RBStd_Err
 * При неудачном сбросе генератора после самотестирования генерируется исключение RBStd_Err.
 * 
 */
bool RBStdModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[RBStdModuleDevice::max_buf_size];

	ViInt16 test_res;
	err_msg = device;
	if(unrbstd_self_test((**this)->handler, &test_res, tmp_str))
	{
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg += ": протестирован успешно";

	int stat = unrbstd_reset((**this)->handler);
	if (stat)
	{
		char tmp_str[256];
		unrbstd_error_message((**this)->handler, stat, tmp_str);
    static QTextCodec* codec = QTextCodec::codecForName("CP1251");
    throw RBStd_Err(codec->toUnicode(tmp_str).toLocal8Bit().data(), stat);
	}
	(**this)->tested = true;
	return true;
};

/*!
 * \brief
 * Выдача исключения по коду возврата драйвера
 * 
 * \param msg
 * Описание ошибки
 * 
 * \param err_code
 * Код ошибки
 * 
 * \throws RBStd_Err
 * Создаёт исключение с описанием возникшей ошибки.
 * 
 * Получение подробного описания ошибки по её коду и создание ислючения.
 * 
 */
void RBStdModuleDevice::format_message(const char* msg, int err_code) const
{
	char tmp[max_buf_size] = {0};
	unrbstd_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw RBStd_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

/*!
 * \brief
 * Проверка кода возврата
 * 
 * \param stat
 * Код возврата, полученный от драйвера.
 * 
 * \throws <exception class>
 * Description of criteria for throwing this exception.
 * 
 * Проверка, является ли кода возврата кодом ошибки, и генерация в этом случае исключения.
 * 
 */
void RBStdModuleDevice::throw_error(int stat)
{
	if (stat < 0)
		format_message("Ошибка рубидиевого стандарта 0x%X (%s)", stat);
}

/*!
 * \brief
 * Установка режим питания
 * 
 * \param mode
 * Канал питания
 * 
 * \param op
 * Устанавливаемый режим
 * 
 */
void RBStdModuleDevice::SetPowerState(ChPowerMode mode, ChPowerOp op)
{
	throw_error(unrbstd_power(handler, mode, op));
};

/*!
 * \brief
 * Запрос состояния питания
 * 
 * \param mode
 * Опрашиваемый канал питания
 * 
 * \returns
 * true, если канал включён, иначе false
 * 
 */
bool RBStdModuleDevice::GetPowerState(ChPowerMode mode)
{
	ViInt32 state;
	throw_error(unrbstd_power_state(handler, mode, &state));
	return (state == Op_On);
};

/*!
 * \brief
 * Включение или выключение канала генератора
 * 
 * \param chan
 * Номер канала
 * 
 * \param op
 * Устанавливаемое состояние
 * 
 */
void RBStdModuleDevice::SetChannelState(int chan, ChPowerOp op)
{
	throw_error(unrbstd_switch(handler, chan, op));
};

/*!
 * \brief
 * Опрос состояния каналов генератора
 * 
 * \param chan
 * Номер опрашиваемого канала
 * 
 * \returns
 * true, если канал включён, иначе false
 * 
 */
bool RBStdModuleDevice::GetChannelState(int chan)
{
	ViInt32 state;
	throw_error(unrbstd_switch_state(handler, chan, &state));
	return (state == Op_On);
};
