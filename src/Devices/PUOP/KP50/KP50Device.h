#ifndef KP50DEVICE_H
#define KP50DEVICE_H

#include "hwmodule.h"

///Описание ошибок КП100-30
class KP50_Err : public std::exception
{
public:
	KP50_Err(const char* msg, int err_code = -1) : std::exception(msg), code(err_code){}
	int code;
};

enum KP50_CHANNELS
{
	KPALL_CHANNELS,
	KPCHANNEL_1,
	KPCHANNEL_2,
	KPCHANNEL_3,
	KPLAST
};

KP50_CHANNELS operator ++ (KP50_CHANNELS& V);
KP50_CHANNELS operator ++ (KP50_CHANNELS& V,int);


class KP50ModuleDevice : public HWDevice
{
public:
	KP50ModuleDevice(ViRsrc _addr);
	~KP50ModuleDevice();

	/**
	 *  \brief получение номера канала по имени
	 *
	 *  \param memo - имя канала
	 */
	KP50_CHANNELS get_chan_nom(const char* memo);

	/**
	 *  \brief получение имени канала по номеру
	 *
	 *  \param n - номер канала
	 */
	const char* get_chan_memo(KP50_CHANNELS n);

	/**
	 *  \brief переключение состояния канала
	 *
	 *  \param n - номер канала
	 *  \param on - состояние канала
	 */
	int switch_chan(KP50_CHANNELS n, bool on);

	/**
	 *
	 *  \brief проверка соответствия статуса всех каналов переданному
	 *
	 *  \param on - статус для сравнения
	 *  
	 *  \return число несовпадений
	 */
	int check_allchan_state(bool on);

	/**
	 *
	 *  \brief получение статуса канала
	 *
	 *  \param n - номер канала
	 *  
	 *  \return статус канала (включен/выключен)
	 */
	bool get_chan_state(KP50_CHANNELS n);

	/**
	 *
	 *  \brief проверка работоспособности канала
	 *
	 *  \param n - номер канала
	 *  \param msg - сообщение об ошибке. передается по ссылке
	 *
	 *  \return состояние устройства (код ошибки, 0 если исправно)
	 */
	int get_status(KP50_CHANNELS n, std::string& msg);

	/**
	 *  \brief получение тока канала
	 *
	 *  \param n - номер канала
	 */
	double get_i(KP50_CHANNELS n);

	/**
	 *  \brief получение входного напряжения канала
	 *
	 *  \param n - номер канала
	 */
	double get_uin(KP50_CHANNELS n);

	/**
	 *  \brief получение выходного напряжения канала
	 *
	 *  \param n - номер канала
	 */
	double get_uout(KP50_CHANNELS n);
	
	/**
	 *  \brief получение мощности канала по имени
	 *
	 *  \param memo - имя канала
	 */
	double get_ChannelPower(const char* memo);

	/**
	 *  \brief получение мощности канала по номеру
	 *
	 *  \param chan - номер канала
	 */
	double get_ChannelPower(KP50_CHANNELS chan);

	/**
	 *  \brief ыключение/отключение исключений
	 *
	 *  \param enable - признак включения/выключения
	 */
	void ThrowExceptions(bool enable);

	/**
	 *  \biref выдача сооющений об ошибках, если они есть
	 */
	void FormExceptionOnErrors();
protected:
	/**
	 *   \brief получение текста ошибки по коду
	 * 
	 *  Получение текста ошибки по ее коду и выдача соответствующего исключения
	 */
	void get_error(KP50_CHANNELS chan, int stat);
	double get_param(KP50_CHANNELS n, ViStatus (__stdcall * func)(ViSession _vi, ViInt16 _chan, ViReal64*));

private:
	typedef std::list<std::string> STRLIST;
	ViSession handler;

	bool throw_exceptions;

	friend class KP50Module;

	static const char* lines[]; 
	static const int line_count;
	static const int max_buf_size = 256;

	STRLIST errors;
};

#endif