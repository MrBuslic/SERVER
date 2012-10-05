#include "MBASEModule.h"
#include "MKPRMModule.h"

#pragma warning (push, 0)
#include <QTextCodec>
#include <unmkprm.h>
#include <boost/format.hpp>
#include <boost/assign.hpp>
#include <qcoreapplication.h>
#include <qiodevice.h>
#include <qsettings.h>
#include <qdir.h>
#pragma warning (pop)
#include <fstream>
#include <iterator>
int MKPRMModuleDevice::receive_frames_count = 0;
QString MKPRMModuleDevice::mode = "";

static ParamStruct getParamFromSettingsFile(QString group_name, QSettings& settings)
{
	settings.beginGroup(group_name);
    //Заполнение magic таблицы значений параметров мезонина КПРМ для заданных режимов
    ParamStruct ps(settings.value("inputs").toInt(), settings.value("mask_len").toInt(), settings.value("feedback").toInt(), settings.value("inv_state").toInt(), settings.value("sync_state").toInt(), settings.value("sync_lvl").toInt(), settings.value("adjust_lvl_start").toInt(), settings.value("adjust_lvl_str").toInt());
	settings.endGroup();
	return ps;
}

static void SetCodecs()
{
    QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
}

/*ViBoolean _VI_FUNCH my_handler(ViSession mvi, ViInt32 reason, ViAddr userData)
{
	if(reason == UNMKPRM_IRQ_RECV_PACKET)
		static_cast<MKPRMModuleDevice*>(userData)->receive_data_handler();
	
	return 1;
}

void MKPRMModuleDevice::receive_data_handler()
{
	read_timer->stop();
	long data_read, str_count;
	const QList<int>& par_rez = Get_PAR_REZH();
	readPacket(frame_size, basic_frames_data.get(), data_read, str_count);
	if(data_read == frame_size)
	{
		++cur_read_frame;
		if(need_frames == cur_read_frame)
		{
			QStringList msg;
			convertDataToFrames(frame_size * need_frames, need_frames - 1, par_rez[0], par_rez[1], basic_frames_data.get(), msg);
			if(!msg.isEmpty())
				foreach(QString str, msg)
					SSignalClass::Instance().toProtocol(str);
			stop();
			cur_read_frame = 0;
			finish_read = true;
		}
		else
			read_timer->start(frame_time + 100);
	}
	else
	{
		stop();
		throw MKPRM_Err((boost::format("ОШИБКА: принято неверное количество байт %i(строк %i)") % data_read % str_count % frame_size).str().c_str(), 1);
	}

}*/

void MKPRMModuleDevice::setReadOptions(int needFrames, int frameSize, int frameTime)
{
	need_frames = needFrames;
	frame_size = frameSize;
	frame_time = frameTime;
}

MKPRMModuleDevice::MKPRMModuleDevice(ViRsrc _addr) : 
	HWMezonine(_addr), success_convert(false), cur_read_frame(0), 
	need_frames(0), frame_size(0), frame_time(0), read_interrupt(false)
{	
	SetCodecs();
	SErrorLog::Instance().writeln(QDir::currentPath());

	QSettings settings(QCoreApplication::applicationDirPath() + "/mkprm_params.txt", QSettings::IniFormat);
	QList<int> tmp_list;
	settings.beginGroup("PARAM_REZ_DATA/PI15");
	QStringList keys = settings.childKeys();
	if(keys.count() == 26)
	{
		foreach(QString key, keys)
			tmp_list.insert(key.toInt(), settings.value(key).toInt());

		params_mode_map.insert("ПИ15", tmp_list);
	}
	settings.endGroup();
	tmp_list.clear();
	settings.beginGroup("PARAM_REZ_DATA/PI8");
	keys = settings.childKeys();
	if(keys.count() == 26)
	{
		foreach(QString key, keys)
			tmp_list.insert(key.toInt(), settings.value(key).toInt());
			
		params_mode_map.insert("ПИ8", tmp_list);
	}
	settings.endGroup();

	tmp_list.clear();
	settings.beginGroup("PARAM_REZ_DATA/VTF");
	keys = settings.childKeys();
	if(keys.count() == 26)
	{
		foreach(QString key, keys)
			tmp_list.insert(key.toInt(), settings.value(key).toInt());
			
		params_mode_map.insert("ВТФ", tmp_list);
	}
	settings.endGroup();

    register_data["ПИ15"] = getParamFromSettingsFile("KEY_VALUES_INTO_REGISTERS/PI15", settings);
    register_data["ПИ8"] = getParamFromSettingsFile("KEY_VALUES_INTO_REGISTERS/PI8", settings);
    register_data["ПИ8_БРТК"] = getParamFromSettingsFile("KEY_VALUES_INTO_REGISTERS/PI8_BRTK", settings);
    register_data["ВТФ"] = getParamFromSettingsFile("KEY_VALUES_INTO_REGISTERS/VTF", settings);
	
	init();
}


QList<BYTE> MKPRMModuleDevice::readShiEtalons(QString name)
{
	QString fileName = QString("%1/shi_etalons/%2.HEX").arg(QCoreApplication::applicationDirPath()).arg(name);
	QFile file(fileName);
	QList<BYTE> ret_list;
	if(file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		QTextStream in(&file);
		QStringList et_list = in.readAll().split(" ");
		bool ok = false;
		foreach(QString val, et_list)
		{
			BYTE tmp_val = val.toUInt(&ok, 16);
			if(ok)
				ret_list.push_back(tmp_val);
		}
	}
	return ret_list;
}

const QList<int>& MKPRMModuleDevice::Get_PAR_REZH()
{
	if(params_mode_map.contains(mode))
		return params_mode_map[mode];
    else
	{
        throw MKPRM_Err("Неверный режим", 0);
		return QList<int>();
	}
};

MKPRMModule::MKPRMModule()
{
	RenewDevices();
}

void MKPRMModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MKPRMModule, MKPRMModuleDevice>(*this);
}

int MKPRMModule::getModelCode()
{
	return UNMKPRM_MODEL_CODE;
}

void MKPRMModuleDevice::init()
{
	int stat = unmkprm_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации мезонина КПРМ %i (%s)", stat);
}

void MKPRMModuleDevice::deinit()
{
	if(int stat = unmkprm_close(handler))
		format_message("Ошибка деинициализации мезонина КПРМ %i (%s)", stat);
}

void MKPRMModuleDevice::set_mode(QString _mode)
{
	if(register_data.contains(_mode))
		mode = _mode;
    else
        throw MKPRM_Err("Неверный режим", 0);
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
		(**this)->tested = true;
		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}

MKPRMModuleDevice::vectx3 MKPRMModuleDevice::getReceiveFrames()
{
	if(!success_convert)
		throw MKPRM_Err("Мезонин КПРМ: Ошибка запроса принятых кадров. \nКадры отсутствуют или произошел сбой при их чтении. \nВыполните оператор ПРИНЯТЬ_ВЧ.", 0);

	return receive_frames;
}

ParamStruct MKPRMModuleDevice::getKPRMParams()
{
	if(register_data.contains(mode))
		return register_data[mode];
    else
        throw MKPRM_Err("Неверный режим", 0);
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
void MKPRMModuleDevice::configLevels(int sync_lvl, int adjust_lvl_start, int adjust_lvl_str)
{
	cur_read_frame = 0;
	int stat = unmkprm_config_sync_level(this->handler, sync_lvl);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации порога синхронизации %i (%s)", stat);

	stat = unmkprm_config_adjust_level(this->handler, adjust_lvl_start);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации порога подстройки начального %i (%s)", stat);
	
	stat = unmkprm_config_adjust_level2(this->handler, adjust_lvl_str);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации порога подстройки строкового %i (%s)", stat);
}

void MKPRMModuleDevice::start()
{
	cur_str_num = 0;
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
	/*stat = unmkprm_install_handler(this->handler, &my_handler, this);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка установки обработчика прерываний 0x%X (%s)", stat);*/
}

bool MKPRMModuleDevice::readyData(int need_data/*, ViInt32& str_count*/)
{
	ViInt32 ready_data_count = 0;
	ViInt32 str_count = 0;
	int stat = unmkprm_num_ready_data (this->handler, &ready_data_count, &str_count);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка остановки запущенного процесса приема %i (%s)", stat);
	return (need_data <= ready_data_count);
}

void MKPRMModuleDevice::readStrBlock(const int& size, int start_str, int str_count, unsigned char* data, unsigned char* mask)
{
	boost::shared_array<ViInt8> tmp_data(new ViInt8[size]);
	boost::shared_array<ViInt8> tmp_mask(new ViInt8[size]);

	int stat = unmkprm_read_str_block(this->handler, start_str, str_count, tmp_data.get(), tmp_mask.get(), VI_NULL);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка чтения блока строк %i (%s)", stat);
	
	std::copy(tmp_data.get(), tmp_data.get() + size, data);
	std::copy(tmp_mask.get(), tmp_mask.get() + size, data);
}
bool MKPRMModuleDevice::readPacket(ViInt32 size, ViInt32 interval_read, BYTE* data, long& cur_data_read)
{
	read_interrupt = false;

	boost::shared_array<ViInt8> tmp_data(new ViInt8[interval_read]);
	boost::shared_array<ViInt8> tmp_mask(new ViInt8[interval_read]);

	long cur_read_bytes = 0, data_read = 0, str_count = 0;
	DWORD wait_time = frame_time + GetTickCount();

	while((cur_read_bytes != size) && !read_interrupt)
	{
		int remain_data = size - cur_read_bytes;
		int stat = unmkprm_read_packet(this->handler, ((remain_data > interval_read) ? interval_read : remain_data), tmp_data.get(), tmp_mask.get(), &data_read, &str_count);
		if(stat)
			format_message("Мезонин КПРМ: Ошибка чтения пакета данных %i (%s)", stat);

		/*if((cur_read_bytes + data_read) > size)
			data_read = size - cur_read_bytes;*/

		std::copy(tmp_data.get(), tmp_data.get() + data_read, data + cur_read_bytes);
		cur_read_bytes += data_read;
		if(wait_time <= GetTickCount())
		{
			stop();
			SSignalClass::Instance().toProtocol("Превышен интервал ожидания кадра!");
			read_interrupt = true;
		}
	}

	cur_data_read = cur_read_bytes;
	return !read_interrupt;
}

bool MKPRMModuleDevice::readStrPacket(long need_str, long bytes_in_str, BYTE* data, long& str_read)
{
	const int request_range = 100;
	ViInt32 arr_size = request_range * bytes_in_str;
	read_interrupt = false;

	boost::shared_array<ViInt8> tmp_data(new ViInt8[arr_size]);
	boost::shared_array<ViInt8> tmp_mask(new ViInt8[arr_size]);

	long cur_read_strs = 0, str_count = 0;
	DWORD wait_time = frame_time + GetTickCount();

	while((cur_read_strs != need_str) && !read_interrupt)
	{
		int remain_strs = need_str - cur_read_strs;
		int stat = unmkprm_read_str_packet(this->handler, ((remain_strs > request_range) ? request_range : remain_strs), tmp_data.get(), tmp_mask.get(), &str_count);
		if(stat)
			format_message("Мезонин КПРМ: Ошибка чтения пакета данных %i (%s)", stat);

		/*if((cur_read_strs + str_count) > need_str)
			str_count = need_str - cur_read_strs;*/

		std::copy(tmp_data.get(), tmp_data.get() + (str_count * bytes_in_str), data + (cur_read_strs * bytes_in_str));
		cur_read_strs += str_count;
		if(wait_time <= GetTickCount())
		{
			stop();
			SSignalClass::Instance().toProtocol("Превышен интервал ожидания кадра!");
			read_interrupt = true;
			str_read = cur_read_strs;
		}
	}
	
	return !read_interrupt;
}

void MKPRMModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmkprm_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка соединения с носителем %i (%s)", stat);
	reset();
}

void MKPRMModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmkprm_error_message (handler, err_code, tmp);
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MKPRM_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MKPRMModuleDevice::allocMemory(long bytes)
{
	int stat = unmkprm_alloc(handler, bytes);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка выделения памяти носителю %i (%s)", stat);
}

void MKPRMModuleDevice::convertDataToFrames(unsigned int size, int N, int str_count, int bytes_in_str, BYTE* data, QStringList& msg)
{
	cur_str_num = (data[1] << 8) | data[0];
	/*if((data[0] != 2) || data[1])
		return msg.push_back("Ошибка номера строки принятой КПРМ");*/

	receive_frames_count = 0;
	receive_frames.clear();

	readFrames(size, N, str_count, bytes_in_str, 2, data, msg);
}

void MKPRMModuleDevice::readFrames(unsigned int size, int N, int str_count, int bytes_in_str, int frame_start, const BYTE* data, QStringList& msg)
{	

	for(frame_start; frame_start < size - 1; frame_start += (bytes_in_str + 2))
	{
		unsigned int real_str_num = (data[frame_start - 1] << 8) | data[frame_start - 2];
		if(real_str_num != cur_str_num)
			return msg.push_back(QString("Ошибка номера строки кадра %1 текущий номер %2 ожидаемый %3 (поиск начала кадра)").arg(receive_frames_count + 1).arg(real_str_num).arg(cur_str_num));
		
		++cur_str_num;
		
		if((data[frame_start] == 0xFF) && (data[frame_start + 1] == 0xFF))
			break;
	}

	if(frame_start >= (size - 1))
		return msg.push_back(QString("Не удалось найти начало кадра. %1")
			.arg(receive_frames_count ? QString("Принято %1 кадров из %2").arg(receive_frames_count).arg(N) : ""));

	bool need_recurse = false;
	for(int frame_n = receive_frames_count; frame_n < N; ++frame_n)
	{
		bool lost_frames = false;
		int str_start = frame_start;

		for(int str_n = 0; str_n < str_count - 1; ++str_n)
		{
			unsigned int real_str_num = (data[str_start + bytes_in_str + 1] << 8) | data[str_start + bytes_in_str];
			if(real_str_num != cur_str_num)
				return msg.push_back(QString("Ошибка номера строки кадра %1 текущий номер %2 ожидаемый %3 (поиск отсутствия начала кадра в строках)").arg(receive_frames_count + 1).arg(real_str_num).arg(cur_str_num));
			if((data[str_start + bytes_in_str + 2] == 0xFF) && (data[str_start + bytes_in_str + 3] == 0xFF))
			{
				msg.push_back(QString("Неожиданное начало кадра %1 на %2 строке(принято кадров %3)").arg(frame_n).arg(str_n + 2).arg(receive_frames_count));
				frame_start += bytes_in_str + 2;
				lost_frames = true;
				break;
			}	
			++cur_str_num;
			str_start += bytes_in_str + 2;
		}

		if(!lost_frames)
		{
			if((data[str_start + bytes_in_str + 2] == 0xFF) && (data[str_start + bytes_in_str + 3] == 0xFF))
			{
				++receive_frames_count;

				/////////Добавление_в_массив3//////
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < str_count; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < bytes_in_str; ++k)
						n_str.push_back(data[frame_start++]);

					frame_start += 2;
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
				////////////////////////////////////
				frame_start = str_start + bytes_in_str + 2;
				++cur_str_num;
			}
			else
			{
				msg.push_back(QString("Не найден импульс начала нового кадра!(номер кадра %1, принято кадров %2)").arg(frame_n).arg(receive_frames_count));
				frame_start = str_start + bytes_in_str + 2;
			
				need_recurse = true;
				break;
			}
		}
	}
	if(need_recurse)
		readFrames(size, N, str_count, bytes_in_str, frame_start, data, msg);
}

void MKPRMModuleDevice::checkForZeroBits(int frame, int str, int par_rez_num, int& cur_fill_bits, int& words, QList<unsigned short>& local_array)
{
	if((par_rez_num != 12) && (par_rez_num != 13))
		return;

	unsigned short basic_val = (par_rez_num == 12) ? 2 : 0;
	
	int k = params_mode_map[mode][par_rez_num];
	BYTE val = receive_frames[frame][str][k - 1];

	if((val == 0x0F) || (val == 0xF0))
	{
		if(local_array.count() <= words)
			local_array.push_back(0);

		unsigned short tmp_val = local_array[words];
		local_array[words] = (tmp_val << 2) + ((val == 0x0F) ? basic_val : ++basic_val);
		cur_fill_bits += 2;

		if(cur_fill_bits == 16)
		{
			cur_fill_bits  = 0;
			++words;
		}
	}
	else
		if(val != 0)
			throw QString("Неидентифицируемый код в поле квитанций СЧЗК %1 в кадре %2 в строке %3").arg(val).arg(frame).arg(str);
}
