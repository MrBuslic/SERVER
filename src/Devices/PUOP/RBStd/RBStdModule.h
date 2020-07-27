#pragma once
#include "hwmodule.h"

/*!
 * \brief
 * Класс исключения, генерируемого при ошибках в работе рубидиевого стандарта
 * 
 */
class RBStd_Err : public std::exception
{
public:

	RBStd_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

	/*!
	 * \brief
	 * Модуль рубидиевого стандарта частоты.
	 */
class RBStdModuleDevice : public HWDevice
{
public:
	enum ChPowerMode
	{
		Mode_Ch1    = 1,
		Mode_Ch2    = 2, 
		Mode_ChBoth = 0
	};
	enum ChPowerOp
	{
		Op_On  = 1,
		Op_Off = 0
	};

	enum ChGroup
	{
		CHAN_ALL_GROUPS = 0,
		CHAN_GROUP1_MIN = 1,
		CHAN_GROUP1_MAX = 4,
		CHAN_GROUP2_MIN = 5,
		CHAN_GROUP2_MAX = 8
	};

	RBStdModuleDevice(ViRsrc _addr);
	~RBStdModuleDevice();
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	void SetPowerState(ChPowerMode mode, ChPowerOp op);
	bool GetPowerState(ChPowerMode mode);

	void SetChannelState(int chan, ChPowerOp op);
	bool GetChannelState(int chan);

private:
 	void format_message(const char* msg, int err_code) const;
	void  throw_error(int stat);

	friend class RBStdModule;

	static const int max_buf_size = 256;
};

class RBStdModule : public Dereferencer<RBStdModuleDevice>
{
private:
	RBStdModule();
	
	RBStdModuleDevice* cur_rb_device;
public:
	void RenewDevices();
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "RBStd";
	}
	static RBStdModule& Instance()
	{
		static RBStdModule inst;
		return inst;
	}
	RBStdModule(RBStdModule const&) = delete;
	RBStdModule& operator= (RBStdModule const&) = delete;
};
