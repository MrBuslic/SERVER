#pragma once
#include "hwmodule.h"
#include "OLSModule.h"
typedef QList<int> CHAN_LIST;
///Класс описывающий ошибки имитатора кадра
class FRAME_Err : public std::exception
{
public:

	FRAME_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

typedef boost::shared_array<BYTE> BYTE_ARRAY;

enum OLS4_CHANNELS
{
	FRAME_T_1 = 32,
	FRAME_T_2 = 33,
	FRAME_D_1 = 34,
	FRAME_D_2 = 35
};

class FrameDataIncluder
{
public:
	FrameDataIncluder()
	{
	}
	enum KVIT {DA_SCHZK=0, NET_SCHZK, DA_KPI, NET_KPI};
	void setMode(QString _mode)
	{
		mode = _mode;
	}
	void setModeParams(QList<int> _params)
	{
		params = _params;
	}
	//pi15_str_indent - для режима ПИ15 количество строк до начала информации. По умолчанию 1;
	//В ПИ15 информация СЧБК лежит столбцом из 32 байт окруженных нулями
	void includeSCHBK(BYTE* frame_data, BYTE* SCHBK, int len, int pi15_str_indent = 1) const 
	{
		int bytes_in_str = params[1];
	
		if(mode == "ПИ15")
		{
			int j = 0;

			for(int i = params[20] - 1, end = params[21]; i < end; ++i)//заполняем нулями всю полочу СЧБК
				frame_data[i * bytes_in_str + params[22] - 1] = 0;
			
			int start_str = params[20] - 1 + pi15_str_indent; //делаем отступ нулевой информацией
			int stop_str = ((start_str + len) > params[21]) ? params[21] : start_str + len;
			int ind_in_str = params[22] - 1;
			for(int i = start_str; i < stop_str; ++i)
			{
				if(len <= j)
					j = 0;

				frame_data[i * bytes_in_str + ind_in_str] = SCHBK[j++];
			}
		}
		else
		{
			int j = 0;
			int cur_ind = (params[20] - 1) * bytes_in_str + (params[22]+PSP_SIZE) - 1;
			for(int i = 0; i < params[23]; ++i)
			{
				if(len <= j)
					j = 0;

				frame_data[cur_ind++] = SCHBK[j++];
			}
		}
	}

	void includeSCHBI(BYTE* frame_data, BYTE* SCHBI, int len) const
	{
		int bytes_in_str = params[1], j = 0;
		int cur_ind = (params[17] - 1) * bytes_in_str + (params[18]+PSP_SIZE) - 1; 
		for(int i = 0; i < params[19]; ++i)
		{
			if(len <= j)
				j = 0;

			frame_data[cur_ind++] = SCHBI[j++];
		}
	}

	void includeKVIT(BYTE* frame_data, int kvit_num, int line_num) const
	{

		int bytes_in_str = params[1];
		int par_num = ((kvit_num == DA_KPI) || (kvit_num == NET_KPI)) ? 13 : 12;
		BYTE kvit = ((kvit_num == NET_SCHZK) || (kvit_num == NET_KPI)) ? 0x0f : 0xf0;
		
		frame_data[(line_num - 1)* bytes_in_str + (params[par_num]+PSP_SIZE)] = kvit;
	}
	void includeCBK(BYTE* frame_data, BYTE* CBK, int cbk_count)
	{
		QList<BYTE*> frames;
		frames.push_back(frame_data);
		insertInf(&frames, CBK, cbk_count, mode, 2, 1, 10);
	}
	void includeSP(BYTE* frame_data, BYTE* SP, int len) const
	{
		int bytes_in_str = params[1], k = 0;
		int must_miss = (mode == "ПИ15") ? 800 : 1;//для ПИ15 минус 800 строк
		for(int i = params[2] - 1; i < params[2] + params[3] - must_miss - 1; ++i)
			for(int j = (params[4]+PSP_SIZE) - 1; j < (params[4]+PSP_SIZE) + params[5] - 1; ++j)
			{
				if(len <= k)
					k = 0;

				frame_data[i * bytes_in_str + j] = SP[k++];
			}
	}
private:
	QString mode;
	QList<int> params;
	static const int PSP_SIZE = 48;
	void insertInf(QList<BYTE*>* frames, BYTE* cbk_inf_arr, int cbk_inf_size, QString _mode, int start_str, int start_frame, int distance_str)
	{
		int str_start_ind = params[6], str_end_ind = params[7], byte_num = params[8]+PSP_SIZE, bytes_in_str = params[1];
		unsigned long cur_cbk_arr_ind = 0;
		int str_count = 1;
		int cur_frame_str = str_start_ind - 1 + start_str;
		int writes_in_frame = 0;
		int need_str = 0;
		bool prev_frame_data = false;

		--start_frame;
		
		if(_mode.toUpper() == "IK15")
		{
				for(int i = start_frame, end = frames->count(); i < end; ++i)
				{
					str_count = 1;
					//Clear cbk inf in frame
					BYTE* frame_data = frames->value(i);
					for(int j = str_start_ind, end_j = str_end_ind + 1; j < end_j; ++j)
						std::fill(frame_data + j * bytes_in_str + byte_num -1, frame_data + j * bytes_in_str + byte_num + 63, 0);//2 байта - номер буфера, 2 байта - номер строки, 64 байта - инф цбк

					if (need_str == 0)
						need_str = static_cast<int>(ceil(static_cast<double>(cbk_inf_size - cur_cbk_arr_ind) / 64));

					/////////////////////////
					while(((cur_frame_str + need_str) < (str_end_ind + 1)) && (((writes_in_frame ==1 )&& prev_frame_data) || !writes_in_frame))
					{
						++writes_in_frame;
						writeCBKINF(cur_frame_str, cur_frame_str + need_str, bytes_in_str, cbk_inf_size, byte_num, cur_cbk_arr_ind, cbk_inf_arr, frame_data, str_count);

						cur_frame_str += distance_str;
						if(cur_frame_str > str_end_ind)
						{
							cur_frame_str = cur_frame_str - str_end_ind;
							writes_in_frame = 0;
							break;
						}

						need_str = static_cast<int>(ceil(static_cast<double>(cbk_inf_size - cur_cbk_arr_ind) / 64));
					}

					prev_frame_data = false;

					if(((cur_frame_str + need_str) > str_end_ind) && (writes_in_frame < 2) && ((i +1) != end))
					{
						need_str = cur_frame_str + need_str - str_end_ind;
						writeCBKINF(cur_frame_str, str_end_ind, bytes_in_str, cbk_inf_size, byte_num, cur_cbk_arr_ind, cbk_inf_arr, frame_data, str_count);
						cur_frame_str = str_start_ind;
						prev_frame_data = true;
					}
					else
						writes_in_frame = 0;
				}
		}
	}
	void writeCBKINF(int& cur_str, int end_str, int bytes_in_str, int cbk_inf_size, int byte_num, unsigned long& cur_ind, BYTE* cbk_inf_arr, BYTE* frame_data, int& str_count)
	{
	
		int cbk_end = 0;
		for(; cur_str <= end_str; ++cur_str)
		{
			++str_count;
			cbk_end = cur_ind + 64;
			int start_write_ind = cur_str * bytes_in_str + byte_num - 1;
			WORD id = (cbk_inf_arr[cur_ind] << 8) | cbk_inf_arr[cur_ind + 1];
			if(id == 0xf081)//увеличиваем бортовое время
			{
				WORD tbv = (cbk_inf_arr[cur_ind + 2] << 8) | cbk_inf_arr[cur_ind + 3];
				++tbv;
				cbk_inf_arr[cur_ind + 2] = BYTE(tbv >> 8);
				cbk_inf_arr[cur_ind + 3] = BYTE(tbv);
			}
			if(cbk_end >= cbk_inf_size) 
			{
				std::copy(cbk_inf_arr + cur_ind, cbk_inf_arr + cbk_inf_size, frame_data + start_write_ind);
				cur_ind = 0;
				break;
			}
			else
			{
				std::copy(cbk_inf_arr + cur_ind, cbk_inf_arr + cbk_end, frame_data + start_write_ind);
				cur_ind += 64;
			}
		}
	}
};


/**
*	\class FRAMEModuleDevice
*	\brief Класс для имитации кадра
*/
class FRAMEModuleDevice : public HWDevice
{
public:
	
	/**
	*	\brief Конструктор класса FRAMEModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	FRAMEModuleDevice(ViRsrc _addr);
	~FRAMEModuleDevice(){}
	///Инициализация модуля кадра
	void init();
	void deinit();
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code)
	{
		char tmp[max_buf_size];
		//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
		throw FRAME_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
	}
	///Выдача группы каналов через ОЛС
	void set_channels(const Chan_group& chan_group);
	/**
	*	\brief Получение указателя на связанный ОЛС
	*	\return указатель на связанный ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
	void modify_frame(BYTE_ARRAY _frame);
private:
	///Группа каналов для имитации кадра
	Chan_group frame_group;
	double t_width;
	static const int d_width = 125;/*125мкс*/
	static const int STRING_SIZE = 684;//todo FIX!!!
	static const int STRING_COUNT = 6;
	static const int FRAME_SIZE = STRING_SIZE*STRING_COUNT*8;
	///Связь с модулем
	friend class FRAMEModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

/**
*	\class FRAMEModule
*	\brief Класс модуля кадра
*/
class FRAMEModule : public Dereferencer<FRAMEModuleDevice>
{
private:
	///Конструктор класса FRAMEModule
	FRAMEModule();
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<FRAMEModule>;
	BYTE_ARRAY frame;
	BYTE_ARRAY psp;
	FrameDataIncluder data_includer;
	void add_psp();
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices(){}
	/**
	*	\brief Создание зависимости
	*	\param dep_name - имя зависимого модуля
	*	\param dev_name - имя устройства в модуле для проставления зависимости
	*	\param _dev - указатель на зависимое устройство
	*
	*	\return Ссылка на текущий модуль
	*/
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "кадр";
	}

	void set_schbk(int SCHBK);
	void set_schbi(int SCHBI);
	void set_kvit(int _kvit, int line_num = 2);
	void set_inf(BYTE_ARRAY inf_cbk, int _len);
	void set_sp(BYTE_ARRAY sp, int _len);
	void init_frame(BYTE_ARRAY _frame);
	void set_psp(BYTE_ARRAY _psp);


	void setMode(QString _mode);
	void setModeParams(QList<int> _params);
};
SINGLETON_DEF(FRAMEModule);

