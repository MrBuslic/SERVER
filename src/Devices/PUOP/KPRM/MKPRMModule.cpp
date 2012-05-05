#include "MBASEModule.h"
#include <QTextCodec>
#include "MKPRMModule.h"
#include <unmkprm.h>
#include <boost/format.hpp>

MKPRMModule::MKPRMModule()
{
	SMBASEModule::Instance().SearchMezonines<MKPRMModule, MKPRMModuleDevice>(*this);
}

int MKPRMModule::getModelCode()
{
	return UNMKPRM_MODEL_CODE;
}

void MKPRMModuleDevice::init()
{
	int stat = unmkprm_init(addr, 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации мезонина КПРМ %i (%s)", stat);
}
void MKPRMModuleDevice::createParamTable()
{
	params_mode_map.insert("ПИ15", QList<int>()	<< 3136 << 2396 << 2 << 3134 << 68 << 2324 << 2 << 3134 << 4 << 64 << 1 << 3135 << 3 << 2393 << 1 
												<< 3135 << 2394 << 1 << 561 << 128 << 1 << 3135 << 9 << 1 << 0x40 << 0x10);
	params_mode_map.insert("ВТФ", QList<int>()	<< 16 << 592 << 2 << 4 << 67 << 565 << 2 << 14 << 4 << 584 << 1 << 15 << 3 << 588 << 1 << 15 << 590 
												<< 1 << 71 << 128 << 1 << 1 << 263 << 32 << 0x97 << 0xEA);
	QList<int> pi8_list;
	pi8_list << 6 << 636 << 2 << 4 << 67 << 565 << 2 << 4 << 3 << 64 << 1 << 5 << 3 << 633 << 1 << 5 << 634 << 1 << 71 << 128 << 1 << 1 << 263 << 32 << 0x1A << 0xAD;
	params_mode_map.insert("ПИ8", pi8_list);
	params_mode_map.insert("ПИ8_БРТК", pi8_list);

	//Заполнение magic таблицы значений параметров мезонина КПРМ для заданных режимов////////////////////////////////////////////////
	params.insert(params.begin(), MAP_KPRM_PARAMS::value_type("ПИ15",     KPRM_PARAMS(UNMKPRM_INP_75, 0x40, 0x6000, 0x34d3, 0x01f8)));
	params.insert(params.begin(), MAP_KPRM_PARAMS::value_type("ПИ8",      KPRM_PARAMS(UNMKPRM_INP_75, 0x70, 0x1b00, 0x050b, 0x196e)));
	params.insert(params.begin(), MAP_KPRM_PARAMS::value_type("ПИ8_БРТК", KPRM_PARAMS(UNMKPRM_INP_50, 0x70, 0x1b00, 0x050b, 0x196e)));
	params.insert(params.begin(), MAP_KPRM_PARAMS::value_type("ВТФ",      KPRM_PARAMS(UNMKPRM_INP_75, 0x70, 0x1b00, 0x0021, 0x10dd)));
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}

void MKPRMModuleDevice::deinit()
{
	unmkprm_close(handler);
}
void MKPRMModuleDevice::set_mode(QString _mode)
{
	mode = mode;
	mode_params = params_mode_map[mode];
}

bool MKPRMModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MKPRMModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmkprm_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования мезонина КПРМ %i (%s)", self_status);
		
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

void MKPRMModuleDevice::inputeType(int type)
{
	int stat = unmkprm_inp_type(this->handler,type);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка задания типа входа %i (%s)", stat);
}

int MKPRMModuleDevice::configPSP(int mask_len, int feedback, int inv_state, int sync_state)
{
	ViInt32 strlen = 0;
	int stat = unmkprm_config_psp(this->handler, mask_len, feedback, inv_state, sync_state, &strlen);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации ПСП %i (%s)", stat);

	return  strlen; //16 * (strlen - 1) - 15 = Nbits - количество бит в строке
}

void MKPRMModuleDevice::start()
{
	int stat = unmkprm_start(this->handler);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка запуск приема %i (%s)", stat);
}

void MKPRMModuleDevice::stop()
{
	int stat = unmkprm_stop(this->handler);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка остановки запущенного процесса приема %i (%s)", stat);
}

void MKPRMModuleDevice::setWorkMode(int mode, int size)
{
	int stat = mode ? unmkprm_mode_cycle(this->handler,size) : unmkprm_mode_block(this->handler,size);
	if(stat)
		format_message(QString("Мезонин КПРМ: Ошибка установки %1 режима %i (%s)").arg(mode ? "непрерывного" : "блочного").toStdString().c_str(), stat);
}
void MKPRMModuleDevice::reset()
{
	int stat = unmkprm_reset(this->handler);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка установки сброса в состояние по умолчанию  %1 (%s)", stat);
}
bool MKPRMModuleDevice::readyData(int need_data, ViInt32& str_count)
{
	ViInt32 ready_data_count = 0;
	int stat = unmkprm_num_ready_data (this->handler, &ready_data_count, &str_count);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка остановки запущенного процесса приема %i (%s)", stat);
	return (need_data == ready_data_count);
}
void MKPRMModuleDevice::readStrBlock(int start_str, int str_count, ViPInt8 data, ViPInt8 mask)
{
	int stat = unmkprm_read_str_block(this->handler, start_str, str_count, data,mask, VI_NULL);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка чтения блока строк %i (%s)", stat);
}

void MKPRMModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmkprm_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка соединения с носителем %i (%s)", stat);
}


void MKPRMModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmkprm_error_message (handler, err_code, tmp);
	throw MKPRM_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}
