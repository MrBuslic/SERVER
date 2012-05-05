#include "RBStdModule.h"
#include <qtextcodec.h>

#pragma warning (push, 1)
#include <unrbstd.h>
#pragma warning (pop)

RBStdModuleDevice::RBStdModuleDevice(ViRsrc _addr) : HWDevice()
{
	int stat = unrbstd_init(_addr, 1, 1, &handler);
	if(stat)
	{
		throw std::exception("модуль Рубидиевый стандарт: Ошибка инициализации");
	}
}

RBStdModuleDevice::~RBStdModuleDevice()
{
	unrbstd_close(handler);
}

RBStdModule::RBStdModule()
{
	SearchDevices<RBStdModuleDevice>("Рубидиевиый стандарт", UNRBSTD_MODEL_CODE);

	//add_dep("БЭЧ");
}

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
		throw RBStd_Err(tmp_str, stat);
	}

	return true;
};

void RBStdModuleDevice::format_message(const char* msg, int err_code) const
{
	char tmp[max_buf_size];
	unrbstd_error_message (handler, err_code, tmp);
	throw RBStd_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}

void RBStdModuleDevice::throw_error(int stat)
{
	if (stat < 0)
		format_message("Ошибка рубидиевого стандарта 0x%X (%s)", stat);
}

void RBStdModuleDevice::SetPowerState(ChPowerMode mode, ChPowerOp op)
{
	throw_error(unrbstd_power(handler, mode, op));
};

bool RBStdModuleDevice::GetPowerState(ChPowerMode mode)
{
	ViInt32 state;
	throw_error(unrbstd_power_state(handler, mode, &state));
	return (state == Op_On);
};

void RBStdModuleDevice::SetChannelState(int chan, ChPowerOp op)
{
	throw_error(unrbstd_switch(handler, chan, op));
};

bool RBStdModuleDevice::GetChannelState(int chan)
{
	ViInt32 state;
	throw_error(unrbstd_switch_state(handler, chan, &state));
	return (state == Op_On);
};
