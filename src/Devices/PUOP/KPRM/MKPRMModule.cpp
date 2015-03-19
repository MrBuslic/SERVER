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
#include <fstream>
#include <iterator>
#pragma warning (pop)
int MKPRMModuleDevice::receive_frames_count = 0;
QString MKPRMModuleDevice::mode = "";

static ParamStruct getParamFromSettingsFile(QString group_name, QSettings& settings)
{
	settings.beginGroup(group_name);
    //Заполнение magic таблицы значений параметров мезонина КПРМ для заданных режимов
    ParamStruct ps(settings.value("inputs").toInt(), settings.value("mask_len").toInt(), 
			settings.value("feedback").toInt(), settings.value("inv_state").toInt(), 
			settings.value("sync_state").toInt(), settings.value("sync_lvl").toInt(), 
			settings.value("adjust_lvl_start").toInt(), settings.value("adjust_lvl_str").toInt());
	settings.endGroup();
	return ps;
}

static void SetCodecs()
{
    QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
}

void MKPRMModuleDevice::setFrameWaitTime(int frameTime)
{
	frame_time = frameTime;
}

MKPRMModuleDevice::MKPRMModuleDevice(ViRsrc _addr) : 
	HWMezonine(_addr), success_convert(false), frame_time(0), 
	read_interrupt(false), cur_type(DIRECT)
{	
	SetCodecs();
	SErrorLog::Instance().writeln(QDir::currentPath());
	
	QList<FrameParams::StrsPair> tmp_modes_list = fp.getSettingsModeNamesList();
	QString settings_f_name = fp.getFname();
	if(updateDefaultMkprmParamsSettings(settings_f_name))
	{
		QSettings settings(settings_f_name, QSettings::IniFormat);
		foreach(FrameParams::StrsPair tmp_mode_val, tmp_modes_list)
			register_data[tmp_mode_val.second] = \
			getParamFromSettingsFile(QString("KEY_VALUES_INTO_REGISTERS/%1").\
			arg(tmp_mode_val.first), 
			settings);
	}

	init();
	mkprm_receiver.setDevice(this);
}


QList<BYTE> MKPRMModuleDevice::readShiEtalons(bool file_sub_name, QString file_index)
{
	QString fileName = QString("%1/shi_etalons/%2%3.HEX").\
		arg(QCoreApplication::applicationDirPath()).arg(file_sub_name ? "14_" : "12_").\
		arg(file_index);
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
		throw MKPRM_Err(QString("Неверный режим: %1").arg(mode).toLocal8Bit(), 0);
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
	int stat = unmkprm_init(get_rsrc_addr(), 1/*производить идентификацию*/, 
		1/*сбрасывать настройки при инициализации*/, &handler);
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

	mkprm_receiver.setMode(_mode, Get_PAR_REZH());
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

MKPRMModuleDevice::vectx3& MKPRMModuleDevice::getReceiveFrames()
{
	if(!success_convert)
		throw MKPRM_Err("Мезонин КПРМ: Ошибка запроса принятых кадров.\n"
		"Кадры отсутствуют или произошел сбой при их чтении. \n"
		"Выполните оператор ПРИНЯТЬ_ВЧ.", 0);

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

int MKPRMModuleDevice::configPSP(int mask_len, int feedback, 
	int inv_state, int sync_state)
{
	ViInt32 strlen = 0;
	int stat = unmkprm_config_psp(this->handler, mask_len, feedback,
		inv_state, sync_state, &strlen);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации ПСП %i (%s)", stat);

	return  strlen;
}

void MKPRMModuleDevice::configLevels(int sync_lvl, int adjust_lvl_start,
	int adjust_lvl_str)
{
	int stat = unmkprm_config_sync_level(this->handler, sync_lvl);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации порога "
		"синхронизации %i (%s)", stat);

	stat = unmkprm_config_adjust_level(this->handler, adjust_lvl_start);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации порога "
		"подстройки начального %i (%s)", stat);
	
	stat = unmkprm_config_adjust_level2(this->handler, adjust_lvl_str);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка конфигурации порога "
		"подстройки строкового %i (%s)", stat);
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
		format_message("Мезонин КПРМ: Ошибка остановки запущенного"
		" процесса приема %i (%s)", stat);
}

void MKPRMModuleDevice::setWorkMode(int _mode, int size)
{
	int stat = _mode ? unmkprm_mode_cycle(this->handler,size) 
		: unmkprm_mode_block(this->handler,size);
	if(stat)
		format_message(QString("Мезонин КПРМ: Ошибка установки %1 "
		"режима %i (%s)").arg(_mode ? "непрерывного" : "блочного").\
		toStdString().c_str(), stat);
}

void MKPRMModuleDevice::reset()
{
	int stat = unmkprm_reset(this->handler);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка установки сброса в "
		"состояние по умолчанию  %1 (%s)", stat);
}

bool MKPRMModuleDevice::readyData(int need_data)
{
	ViInt32 ready_data_count = 0;
	ViInt32 str_count = 0;
	int stat = unmkprm_num_ready_data (this->handler, 
		&ready_data_count, &str_count);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка остановки запущенного "
		"процесса приема %i (%s)", stat);
	return (need_data <= ready_data_count);
}

void MKPRMModuleDevice::readStrBlock(const int& size, int start_str, 
	int str_count, unsigned char* data, unsigned char* mask)
{
	boost::shared_array<ViInt8> tmp_data(new ViInt8[size]);
	boost::shared_array<ViInt8> tmp_mask(new ViInt8[size]);

	int stat = unmkprm_read_str_block(this->handler, start_str, 
		str_count, tmp_data.get(), tmp_mask.get(), VI_NULL);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка чтения блока строк %i (%s)", stat);
	
	std::copy(tmp_data.get(), tmp_data.get() + size, data);
	std::copy(tmp_mask.get(), tmp_mask.get() + size, data);
}

bool MKPRMModuleDevice::readStrPacket(long need_str, 
	long bytes_in_str, char* data, long& str_read)
{
	const int request_range = 100;
	ViInt32 arr_size = request_range * bytes_in_str;
	read_interrupt = false;

	boost::shared_array<ViInt8> tmp_data(new ViInt8[arr_size]);
	boost::shared_array<ViInt8> tmp_mask(new ViInt8[arr_size]);

	long cur_read_strs = 0, str_count = 0;
	//FILE* fi = fopen("c:/kadr.txt", "wb+");
	QTime time;
	time.start();
	while((cur_read_strs != need_str) && !read_interrupt)
	{
		int remain_strs = need_str - cur_read_strs;
		int stat = unmkprm_read_str_packet(this->handler, 
			((remain_strs > request_range) ? request_range : remain_strs), 
			tmp_data.get(), tmp_mask.get(), &str_count);
		if(stat)
			format_message("Мезонин КПРМ: Ошибка чтения пакета "
			"данных %i (%s)", stat);
	
		std::copy(tmp_data.get(), 
			tmp_data.get() + (str_count * bytes_in_str), 
			data + (cur_read_strs * bytes_in_str));
		//fwrite(tmp_data.get(), str_count * bytes_in_str, 1, fi);

		cur_read_strs += str_count;
		if(frame_time <= time.elapsed())
		{
			stop();
			SSignalClass::Instance().toProtocol("Превышен интервал ожидания кадра!");
			read_interrupt = true;
			str_read = cur_read_strs;
		}
	}
	//fclose(fi);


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
	char tmp[max_buf_size] = {0};
	unmkprm_error_message (handler, err_code, tmp);
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MKPRM_Err((boost::format(msg) % err_code % 
		codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MKPRMModuleDevice::allocMemory(long bytes)
{
	int stat = unmkprm_alloc(handler, bytes);
	if(stat)
		format_message("Мезонин КПРМ: Ошибка выделения памяти "
		"носителю %i (%s)", stat);
}

void MKPRMModuleDevice::convertDataToFrames(unsigned int size, 
	int N, int str_count, int bytes_in_str, BYTE* data, QStringList& msg)
{
	cur_str_num = (data[1] << 8) | data[0];

	receive_frames_count = 0;
	receive_frames.clear();

	readFrames(size, N, str_count, bytes_in_str, 2, data, msg);
}


void MKPRMModuleDevice::readFrames(unsigned int size, int N, 
	int str_count, int bytes_in_str, int frame_start, const BYTE* data, 
	QStringList& msg)
{	
	bool need_recurse = false;
	do
	{
		for(frame_start; frame_start < int(size) - 1; frame_start += (bytes_in_str + 2))
		{
			if((data[frame_start] == 0xFF) && (data[frame_start + 1] == 0xFF))
				break;
		}

		if(unsigned int(frame_start) >= (size - 1))
			return msg.push_back(QString("Не удалось найти начало кадра. %1")
				.arg(receive_frames_count ? QString("Принято %1 кадров из %2")\
				.arg(receive_frames_count).arg(N) : ""));

		need_recurse = false;
		bool stop = false;
		cur_str_num = (data[frame_start - 1] << 8) | data[frame_start - 2] + 1;
		for(int frame_n = receive_frames_count; frame_n < N; ++frame_n)
		{
			int str_start = frame_start;

			for(int str_n = 0; str_n < str_count - 1; ++str_n)
			{
				WORD real_str_num = (data[str_start + bytes_in_str + 1] << 8) |\
					data[str_start + bytes_in_str];
				if(real_str_num != cur_str_num)
				{
					msg.push_back(QString("Ошибка номера строки кадра %1 "
						"текущий номер %2 ожидаемый %3 (поиск отсутствия начала "
						"кадра в строках)").arg(receive_frames_count + 1).\
						arg(real_str_num).arg(cur_str_num));

					frame_start = str_start + bytes_in_str + 2; 
					need_recurse = true;
					stop = true;
					break;
				}
				if((data[str_start + bytes_in_str + 2] == 0xFF) && \
					(data[str_start + bytes_in_str + 3] == 0xFF))
				{
					msg.push_back(QString("Неожиданное начало кадра %1 "
						"на %2 строке(принято кадров %3)")\
						.arg(frame_n).arg(str_n + 2).arg(receive_frames_count));
					frame_start += bytes_in_str + 2;
					need_recurse = true;
					stop = true;
					break;
				}	
				++cur_str_num;
				str_start += bytes_in_str + 2;
			}

			if(stop)
				break;

			if((data[str_start + bytes_in_str + 2] == 0xFF) && \
				 (data[str_start + bytes_in_str + 3] == 0xFF))
			{
				++receive_frames_count;

				/////////Добавление_в_массив3//////
				QList<QByteArray> n_frame;
				for(int j = 0; j < str_count; ++j)
				{
					QByteArray n_str;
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
				msg.push_back(QString("Не найден импульс начала нового кадра!"
					"(номер кадра %1, принято кадров %2)")\
					.arg(frame_n).arg(receive_frames_count));

				frame_start = str_start + bytes_in_str + 2;
			
				need_recurse = true;
				break;
			}
		
		}
	}
	while(need_recurse);
}

void MKPRMModuleDevice::checkForZeroBits(const BYTE& val, int par_rez_num, 
	int& cur_fill_bits, int& words, QList<unsigned short>& local_array)
{
	if((par_rez_num != 12) && (par_rez_num != 13))
		return;

	unsigned short basic_val = (par_rez_num == 12) ? 2 : 0;

	if((val == 0x0F) || (val == 0xF0))
	{
		if(local_array.count() <= words)
			local_array.push_back(0);

		WORD tmp_val = local_array[words];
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
			throw QString("Неидентифицируемый код в поле квитанций "
			"СЧЗК %1"/*в кадре %2 в строке %3"*/).arg(val)/*.arg(frame).arg(str)*/;
}

bool MKPRMModuleDevice::updateDefaultMkprmParamsSettings(QString fileName)
{
	bool settings_file_exists = QFile::exists(fileName);
	QSettings settings(fileName, QSettings::IniFormat);
	params_mode_map = fp.getParams();
	
	QMap<QString, QString> name_map = fp.getSettingsModeNamesMap();

	MKPRMModuleDevice::MAP_KPRM_PARAMS  default_register_data;
	//Заполнение magic таблицы значений параметров мезонина КПРМ для заданных режимов
	default_register_data["ПИ15"] = \
		ParamStruct(UNMKPRM_INP_75, 0x0F, 0x6000, 0x0AD3, 0x00FC, 480, 3, 3);
	default_register_data["ПИ8"] = \
	ParamStruct(UNMKPRM_INP_75, 0x0D, 0x1b00, 0x19B1, 0x1CB7, 360, 2, 2);
	default_register_data["ПИ8_БРТК"] = \
		ParamStruct(UNMKPRM_INP_50, 0x0D, 0x1b00, 0x19B1, 0x1CB7, 360, 2, 2);
	default_register_data["ВТФ"] =  \
		ParamStruct(UNMKPRM_INP_75, 0x0D, 0x1b00, 0x01AD, 0x086E, 360, 2, 2);

	if(!settings_file_exists)
		register_data = default_register_data;

	for(QMap<QString, ParamStruct>::const_iterator itr(default_register_data.begin()), 
		end(default_register_data.end()); itr != end; ++itr)
	{

		settings.beginGroup(QString("KEY_VALUES_INTO_REGISTERS/%1").\
			arg(name_map.value(itr.key())));
		ParamStruct param_struct = itr.value();
		if(!settings.contains("inputs"))
			settings.setValue("inputs", param_struct.inputs);
		if(!settings.contains("mask_len"))
			settings.setValue("mask_len", param_struct.mask_len);
		if(!settings.contains("feedback"))
			settings.setValue("feedback", param_struct.feedback);
		if(!settings.contains("inv_state"))
			settings.setValue("inv_state", param_struct.inv_state);
		if(!settings.contains("sync_state"))
			settings.setValue("sync_state", param_struct.sync_state);
		if(!settings.contains("sync_lvl"))
			settings.setValue("sync_lvl", param_struct.sync_lvl);
		if(!settings.contains("adjust_lvl_start"))
			settings.setValue("adjust_lvl_start", param_struct.adjust_lvl_start);
		if(!settings.contains("adjust_lvl_str"))
			settings.setValue("adjust_lvl_str", param_struct.adjust_lvl_str);

		settings.endGroup();
	}
	return settings_file_exists;
}

void MKPRMModuleDevice::startReceiveFrames(quint32 N)
{
	mkprm_receiver.setMaxReceiveFrames(N);
	cur_type = THREAD;
	//stopReceiveFrames();
	if(!mkprm_receiver.isRunning())
		mkprm_receiver.start();
}

void MKPRMModuleDevice::getReceiveFramesByTh(QList<FrameInf>& list)
{
	mkprm_receiver.getCBKInfDescriptor().getReceiveData(list);
}

int MKPRMModuleDevice::getReceiveFramesCount()
{
	return (cur_type == THREAD) ? mkprm_receiver.receiveFramesCount() : receive_frames_count;
}

MKPRMReceiver::MKPRMReceiver(QObject* parent) 
	: QThread(parent), imit_inf(false), frame_num(0), frame_for_sync_num(-1),
	default_frames_path(QCoreApplication::applicationDirPath() + "/MKPRM"), 
	frame_name_templ("frame%1.bin")
{
	frames_path = default_frames_path;
	QDir dir(frames_path);
	if(!dir.exists())
		dir.mkdir(frames_path);
	else
	{
		foreach(QString dirFile, dir.entryList(QDir::NoDotAndDotDot | QDir::Files))
			dir.remove(dirFile);
	}
}
void MKPRMReceiver::kpiSend()
{
	frame_for_sync_num = (frame_num + 1 > pfi.getMaxFrames()) ? 1 : frame_num + 1;
}

void MKPRMReceiver::stopSendFrameInf()
{
	frame_for_sync_num = 0;
}

void MKPRMReceiver::run()
{
	//-----------------Настройки МКПРМ-----------------
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	int strs_int_frame = par_rez[0];
	int bytes_in_str = par_rez[1];
	int size = strs_int_frame * bytes_in_str;
	int full_size = size * 4;//выделяем память под 4 т.к. для пи 15 это максимум, но устройство само перетрет
	working = true;
	// FIXME: Artem: разобраться, можно ли за один раз 
	mkprm_dev->allocMemory(full_size);//веселый мкпрм, менять постоянно число
	mkprm_dev->allocMemory(full_size * 4);

	mkprm_dev->setWorkMode(MKPRMModuleDevice::CYCLE, size);

	int wait_time = (cur_mode == "ВТФ") ? 22000 : 10000;
	mkprm_dev->setFrameWaitTime(wait_time);
	//-------------------------------------------------
	pfi.clearData();
	frame_num = 0;
	mkprm_dev->start();
	
	while((frame_num < need_frames) && working)
	{
		++frame_num;
		
		QString inf_str = QString("\nОбработка информации принятого кадра №%1 %2")
			.arg(frame_num)
			.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy")
			);

		if(frame_num > pfi.getMaxFrames())
		{
			frame_num = 1;
			need_frames -= pfi.getMaxFrames();
		}
		SSignalClass::Instance().toProtocol(QString("Прием кадра №%1").\
			arg(frame_num));
		
		QFile frame_file(QString("%1/%2").arg(frames_path).\
			arg(frame_name_templ.arg(frame_num)));
		if(!frame_file.open(QIODevice::WriteOnly))
			return;

		QByteArray receive_inf;
	
		long str_read = 0;
		if(!mkprm_dev->readFrameData(receive_inf, str_read))
		{
			SSignalClass::Instance().toProtocol(\
				QString("Количество принятых строк %1 не соответствует ожидаемому %2").\
				arg(str_read).arg(strs_int_frame).toStdString().c_str()
				);
			continue;
		}

		if(receive_inf.count() != size)
		{
			SSignalClass::Instance().toProtocol(\
				QString("Ошибка: длина кадра %1 не соответствует требуемой %2 (кол-во строк %3)")\
				.arg(receive_inf.count()).arg(size).arg(str_read).toStdString().c_str()
				);
			continue;
		}

		if((cur_mode == "ПИ8") || (cur_mode == "ПИ15"))
		{
			QString bkoi_str;
			if(!pfi.getBKOIDesc().checkTextInf(receive_inf, bkoi_str))
				inf_str += "\n" + bkoi_str;
		}
		
		FrameInf fi;
		QString fetch_inf_str = pfi.fetchInf(receive_inf, fi, imit_inf);
		emit frameInfToFile(inf_str);
		emit frameInfToFile(fetch_inf_str);

		////////////////////////////КАК СДЕЛАЮ ОКНО В КЛИЕНТЕ УБРАТЬ!/////////////////////////
		//SSignalClass::Instance().toProtocol("\n" + inf_str);
		//SSignalClass::Instance().toProtocol("\n" + fetch_inf_str);
		/////////////////////////////////////////////////////////////////////////////////////

		int need_next_frame_num = (frame_for_sync_num + 1 > pfi.getMaxFrames()) 
									? 1 : frame_for_sync_num +1;

		bool need_sync = (frame_for_sync_num != 0);/* && ((frame_num == frame_for_sync_num) 
																										|| (frame_num == need_next_frame_num));*/
		if(need_sync)
		{
			emit frameForSyncReceived(fi);
			if(frame_num == (frame_for_sync_num + 10))
				frame_for_sync_num = 0;
		}
		emit frameReceived(fi, need_sync);
		frame_file.write(receive_inf, receive_inf.count());
		frame_file.close();
		emit frameInfToFile(QString("Обработан кадр №%1").arg(frame_num));
	}
	emit frameInfToFile("Прием кадров остановлен.");
	mkprm_dev->stop();
}

bool MKPRMModuleDevice::readFrameData(QByteArray& data, long& str_read)
{
	try
	{
		auto par_rez = Get_PAR_REZH();
		const int request_range = 100, need_str = par_rez[0], bytes_in_str = par_rez[1];
		ViInt32 arr_size = request_range * (bytes_in_str+ 2);
		WORD cur_read_strs = 0;
		long str_count = 0;
		str_read = 0;
		int str_num_err_count = -1;

		boost::shared_array<ViInt8> tmp_data(new ViInt8[arr_size]);
		boost::shared_array<ViInt8> tmp_mask(new ViInt8[arr_size]);

		QTime time;
		time.start();

		read_interrupt = false;
	
		const int max_err = 5;
		bool find_kks = false;

		while((str_read != need_str) && !read_interrupt)
		{
			int remain_strs = need_str - str_read;
			int stat = unmkprm_read_str_packet(this->handler, 
				((remain_strs > request_range) ? request_range : remain_strs), 
				tmp_data.get(), tmp_mask.get(), &str_count);
			if(stat)
				format_message("Мезонин КПРМ: Ошибка чтения пакета данных %i (%s)", stat);
		
			arr_size = str_count * (bytes_in_str + 2);
			for(int i = 0; i < arr_size; i += bytes_in_str)
			{
				BYTE first = tmp_data[i];
				BYTE second = tmp_data[i + 1];
			
				WORD real_str_num = WORD(WORD(second) << 8) | first;

				if(!cur_read_strs)
					cur_read_strs = real_str_num;
				
				if(!real_str_num  && (cur_read_strs == 0xffff))//обнуление, если мкпрм тупит
					cur_read_strs = 0;

				if(real_str_num != cur_read_strs)
				{
					if(++str_num_err_count < max_err)
						SSignalClass::Instance().toProtocol(\
						QString("Ошибка номера строки кадра: текущий номер %1 "
						"ожидаемый %2 (поиск отсутствия начала кадра в строках)")\
						.arg(real_str_num).arg(cur_read_strs));

					if(str_num_err_count == max_err)
						throw QString("Превышено допустимое число ошибок номера строки");

				}

				i += 2;
				if((BYTE(tmp_data[i]) == 0xFF) && (BYTE(tmp_data[i + 1]) == 0xFF))
				{
					if(find_kks)
						throw QString("Ошибка: найден очередной ККС в кадре "
						"в строке №%1 неверное количество строк кадра принято %1 требуется %2")
							.arg(str_read).arg(need_str);

					find_kks = true;
				}
				if(find_kks)
				{
					std::copy(tmp_data.get() + i, tmp_data.get() + i + bytes_in_str, 
						std::back_inserter(data));
					++str_read;
				}
				if(cur_read_strs != 0xffff) 
					++cur_read_strs;
			}

			if(frame_time <= time.elapsed())
				throw QString("Превышен интервал ожидания кадра!");
		}

		return true;
	}
	catch(QString& err)
	{
		stop();
		SSignalClass::Instance().toProtocol(err);
	}
	return false;
}

QString MKPRMModuleDevice::receiveFrame(QByteArray& ba)
{
	try
	{
		success_convert = false;
		auto par_rez = Get_PAR_REZH();
		int need_str = par_rez[0], bytes_in_str = par_rez[1];

		if(ba.count() < (need_str * bytes_in_str))
			return QString("Ошибка: размер файла %1 не соответствует "
			"требуемому %2").arg(ba.count()).arg(need_str * bytes_in_str);

		receive_frames_count = 0;
		receive_frames.clear();
		/////////Добавление_в_массив3//////
		QList<QByteArray> n_frame;
		for(int j = 0; j < need_str; ++j)
		{
			QByteArray n_str;
			n_str.resize(bytes_in_str);
			std::copy(ba.begin() + j * bytes_in_str, 
				ba.begin() + j * bytes_in_str + bytes_in_str, n_str.begin());

			n_frame.push_back(n_str);
		}
		++receive_frames_count;
		receive_frames.push_back(n_frame);
		success_convert = true;
		return "";
	}
	catch(std::exception& e)
	{
		return e.what();
	}
}

bool MKPRMModuleDevice::stopReceiveFrames()
{
	if(mkprm_receiver.isRunning())
	{
		mkprm_receiver.stopReceiveFrames();
		return mkprm_receiver.wait(30000);
	}
	return true;
}

MKPRMReceiver& MKPRMModuleDevice::getFrameReceiver()
{
	return mkprm_receiver;
}

ProcessFrameInf& MKPRMModuleDevice::getCBKInfDescriptor()
{
	return mkprm_receiver.getCBKInfDescriptor();
}

QList<QByteArray> MKPRMModuleDevice::getFrameStrs(int frameNum, int startStrNum, int endStrNum, QString& res)
{
	QList<QByteArray> ret_list;
	res = mkprm_receiver.getFrameStrs(frameNum, startStrNum, endStrNum, ret_list);
	return ret_list;
}

/*
void  MKPRMReceiver::receiveFrame(QByteArray& ba)
{
	pfi.clearData();
	QString res_str = QString("Обработка информации принятого кадра №%1").\
		arg(frame_num);
	FrameInf fi;
	res_str += pfi.fetchInf(ba, fi, imit_inf);

	frame_num = 1;
}
*/
QString MKPRMReceiver::getFrameStrs(int frameNum, int startStrNum, 
	int endStrNum, QList<QByteArray> & ret_list)
{
	QString res = "";
	QString f_name = QString("%1/%2").arg(frames_path).arg(frame_name_templ.arg(frameNum));
	int bytes_in_str = mkprm_dev->Get_PAR_REZH().value(1, 0);
	return FrameTcpReceiver::readFrameStrs(f_name, startStrNum, endStrNum, bytes_in_str, ret_list);
}

void MKPRMReceiver::stopReceiveFrames()
{
	working = false;
}

bool MKPRMReceiver::setFramesPath(const QString& new_path)
{
	frames_path = new_path;

	frames_path.trimmed();
	if(frames_path.isEmpty())
		frames_path = default_frames_path;
	else
	{
		if(!frames_path.contains(QRegExp("^\\w\\:.*")))
			frames_path = QCoreApplication::applicationDirPath() + ((frames_path.at(0) != '/') ? "/"  : "") + frames_path;
	}
	
	QDir dir(frames_path);
	if(!dir.exists())
	{
		if(!dir.mkdir(frames_path))
			return false;
	}
	else
	{
		bool res = true;
		foreach(QString dirFile, dir.entryList(QDir::NoDotAndDotDot | QDir::Files))
			res &= dir.remove(dirFile);
	}

	return true;
}