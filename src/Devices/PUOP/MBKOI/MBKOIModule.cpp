#include "MBASEModule.h"
#include <QTextCodec>
#include "MBKOIModule.h"
#include <unmbkoi.h>

#include <boost/format.hpp>

MBKOIModule::MBKOIModule()
{
	SMBASEModule::Instance().SearchMezonines<MBKOIModule, MBKOIModuleDevice>(*this);
}

int MBKOIModule::getModelCode()
{
	return UNMBKOI_MODEL_CODE;
}

void MBKOIModuleDevice::init()
{
	int stat = unmbkoi_init(addr, 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации мезонина БКОИ %i (%s)", stat);
}

void MBKOIModuleDevice::deinit()
{
    unmbkoi_close(handler);
}

void MBKOIModuleDevice::start(bool cycle)
{
    if (int stat = unmbkoi_start(handler, cycle))
        format_message("Ошибка запуска выдачи на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::stop()
{
    if (int stat = unmbkoi_stop(handler))
        format_message("Ошибка остановки выдачи на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::reset()
{
    if (int stat = unmbkoi_reset(handler))
        format_message("Ошибка сброса мезонина БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::enableOutputs(bool ch1, bool ch2, bool ch3)
{
    if (int stat = unmbkoi_chan_select(handler, ch1, ch2, ch3))
        format_message("Ошибка установки режима каналов на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::setDataLength(int length)
{
    if (int stat = unmbkoi_data_len(handler, length))
        format_message("Ошибка установки объёма передаваемых данных на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::loadData(const QVariantList& data, int dataOffset)
{
    int dataSz = data.length();
    boost::shared_array<ViInt8> dataBuf = boost::shared_array<ViInt8>(new ViInt8[dataSz]);
    std::transform(data.begin(), data.end(), dataBuf.get(), [](QVariant val){return char(val.toInt());});
    if (int stat = unmbkoi_load_data(handler, dataOffset, dataSz, dataBuf.get()))
        format_message("Ошибка передачи данных в мезонин БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::setInfoOutputMode(bool ch1, bool ch2, bool ch3)
{
    if (int stat = unmbkoi_invers(handler, ch1, ch2, ch3))
        format_message("Ошибка установки инверсиии на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::setTransChannel(CHANNEL_TRANS_MODE mode)
{
    if (int stat = unmbkoi_config_trans_ctrl(handler, mode))
        format_message("Ошибка установки канала управления передачей на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::configSync(CHANNEL_TRANS_MODE ch1mode, CHANNEL_TRANS_MODE ch2mode, CHANNEL_TRANS_MODE ch3mode)
{
    if (int stat = unmbkoi_config_sync(handler, ch1mode, ch2mode, ch3mode))
        format_message("Ошибка конфигурирования импульсов прерываний на мезонине БКОИ %i (%s)", stat);
};

bool MBKOIModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MBKOIModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmbkoi_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования мезонина БКОИ %1 (%s)", self_status);
		
		err_msg = device+": протестирован успешно";

		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}

void MBKOIModule::connectExits(int out1, int out2)
{
	int stat = unmbkoi_ext_connect((**this)->handler, out1, out2);
	if(stat)
		(**this)->format_message("Мезонин БКОИ: Ошибка подключения выходов БКОИ %1 (%s)", stat); 
}

void MBKOIModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmbkoi_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин БКОИ: Ошибка соединения с носителем %i (%s)", stat);
}

void MBKOIModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmbkoi_error_message (handler, err_code, tmp);
	throw MBKOI_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}
