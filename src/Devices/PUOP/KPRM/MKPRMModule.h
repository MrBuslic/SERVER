#pragma once
#include "hwmodule.h"
#include <tuple>

#pragma warning (push, 0)
#include <QVector>
#include <qtimer.h>
#pragma warning (pop)

#ifdef TEST_ENV
#include <bitset>
#endif
/**
 *!\class ParamStruct
 *	\brief Структура параметров записываемых в контроллер КПРМ
 *	
 */
struct ParamStruct
{
public:
	/**
	*	\brief Конструктор класса ParamStruct
	*/
    ParamStruct(int _inputs = 0,int _mask_len = 0, int _feedback = 0,
                int _inv_state = 0, int _sync_state = 0, int _sync_lvl = 0,
                int _adjust_lvl_start = 0, int _adjust_lvl_str = 0)
                : inputs(_inputs), mask_len(_mask_len), feedback(_feedback),
                  inv_state(_inv_state), sync_state(_sync_state), sync_lvl(_sync_lvl),
                  adjust_lvl_start(_adjust_lvl_start), adjust_lvl_str(_adjust_lvl_str)
    {}
	///Тип входов
    int inputs;
	///Длина регистра маски
    int mask_len;
	///Отводы обратной связи
    int feedback;
	///Маска инверсии
    int inv_state;
	///Маска синхронизации
    int sync_state;
	///Порог синхронизации
    int sync_lvl;
	///Порог подстройки начальный
    int adjust_lvl_start;
	///Порог подстройки строковый
    int adjust_lvl_str;
};
/**
 *!\class MKPRM_Err
 *	\brief Генератор исключений
 *	
 */
class MKPRM_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MKPRM_Err
	*/
	MKPRM_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код исключения
	int code;
};
/**
 *!\class MKPRMModuleDevice
 * \brief Устройство МКПРМ
 */
class MKPRMModuleDevice : public QObject, public HWMezonine
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MKPRMModuleDevice
	*/
	MKPRMModuleDevice(ViRsrc _addr);
	~MKPRMModuleDevice()
	{
		deinit();
	}
	///Определение типа массива кадров
	typedef QList< QList< QList <BYTE> > > vectx3;
	///Определение типа списка параметров
	typedef QMap<QString, ParamStruct> MAP_KPRM_PARAMS;
	/**
	 *  \brief Инициализиция и подключение к носителю
	 */ 
	void init();
	/**
	 *  \brief Отключение от носителя
	 */ 
	void deinit();
	/**
	 *  \brief Присоединение мезонина к носителю
	 *	\param handle - сеанс связи с носителем
	 *	\param _base_name - имя носителя
	 */ 
	void set_host(ViSession handle, QString _base_name);
	/**
	 *  \brief задает номер носителя в мезонине
	 */
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	/**
	 *  \brief Возвращает сеанс связи с инструментом
	 */ 
	ViSession get_base_handler() const
	{
		return base_handle;
	}
	/**
	 *  \brief Возвращает имя носителя 
	 */ 
	QString get_base_name() const
	{
		return base_name;
	}
	/**
	 *  \brief Возвращает VXI адрес носителя
	 */ 
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}
	/**
	 *  \brief Переключает тип входа 
	 *	\type - тип входа
	 */ 
	void inputeType(int type);
	/**
	 *  \brief Конфигурация ПСП
	 *  
	 *  Данная функция указывает длину и начальное состояние регистра маски, 
	 *	а также обратную связь для формирования маски.
	 *	\param mask_len - длина регистра маски
	 *	\param feedback - отводы обратной связи. В данном параметре передается 16-разрядное слово, 
	 *	в котором наличие единицы в каком либо из разрядов указывает на то, что соответствующий разряд 
	 *	регистра маски участвует в обратной связи.
	 *	\param inv_state - маска инверсии. В данном параметре передается 16-разрядное слово, которое 
	 *	определяет момент инверсии бита маски.
	 *	\param sync_state - маска синхронизации. В данном параметре передается 16-разрядное слово, которое 
	 *	определяет момент синхронизации (начало собственно информации).
	 *	\return длина строки.
	 */
	int configPSP(int mask_len, int feedback, int inv_state, int sync_state);
	/*
	*	\brief Выставление порогов
	*	\param sync_lvl - порог синхронизации
	*	\param adjust_lvl_start - порог подстройки начальный
	*	\param adjust_lvl_str - порог подстройки строковый
	*/
	void configLevels(int sync_lvl, int adjust_lvl_start, int adjust_lvl_str);
	/*
	*	\brief Запуск приема данных
	*/
	void start();
	/*
	*	\brief Останов приема данных
	*/
	void stop();
	///Режимы чтения данных
	enum modes {BLOCK = 0, CYCLE};
	/*
	*	\brief Задание режима чтения данных
	*	\param mode - режим
	*	\param size - размер блока(для блочного / пакета (для непрерывного) режима) в байтах
	*/
	void setWorkMode(int mode, int size);
	/*
	*	\brief Сброс в состояние по умолчанию
	*/
	void reset();
	/*
	*	\brief Запрос готовности данных
	*	\param need_data - требуемое количество принятых данных
	*/	
	bool readyData(int need_data);
	/*
	*	\brief Чтение данных принятых в блочном режиме
	*	\param size - размер приемного буфера
	*	\param start_str - индекс первой строки
	*	\param str_count - количество строк
	*	\param data - массив данных
	*	\param mask - массив маски
	*/	
	void readStrBlock(const int& size, int start_str, int str_count, BYTE* data, BYTE* mask);
	/*
	*	\brief Чтение очередного принятого пакета данных
	*	\param size - размер приемного буфера
	*	\param data - массив данных
	*	\param data_read - количество принятых байт
	*	\param str_count - количество принятых строк
	*/	
	void readPacket(ViInt32 size, BYTE* data, long& data_read, long& str_count);
	/*
	*	\brief Выделение памяти
	*	\param bytes - размер памяти в байтах
	*/	
	void allocMemory(long bytes);
	/*
	*	\brief Преобразование последовательности принятых данных в упорядоченный массив кадров
	*	Формат массива массив[номер кадра][номер строки][номер байта] = значение байта
	*	\param size - размер приемного буфера
	*	\param N - количество принятых кадров
	*	\param str_count - количество строк в кадре
	*	\param bytes_in_str - количество байт в строке
	*	\param data - массив данных
	*	\param msg - список ообщений об ошибках
	*/
	void convertDataToFrames(unsigned int size, int N, int str_count, int bytes_in_str, const BYTE* data, QStringList& msg);
	/*
	*	\brief Возвращает количество принятых кадров
	*	\return Количество принятых кадров
	*/	
	int getReceiveFramesCount()
	{
		return receive_frames_count;
	}
	/*
	*	\brief Выставляет флаг успешности преобразования принятой последовательности данных в массив кадров
	*/	
	void read_is_successful()
	{
		success_convert = true;
	}
	/*
	*	\brief Возвращает массив принятых кадров
	*	\return Массив принятых кадров
	*/	
	vectx3 getReceiveFrames();
	/*
	*	\brief Формирование массива для контроля кадровых квитанций КПИ и СЧЗК
	*	\param frame - номер кадра
	*	\param str - номер строки
	*	\param par_rez_num - номер параметра режима, по которому осуществляется проверка
	*	\param cur_fill_bits - количество бит последнего сформированного слова
	*	\param words - количество сформированных слов
	*	\param local_array - массив формируемых слов
	*/	
	void checkForZeroBits(int frame, int str, int par_rez_num, int& cur_fill_bits, int& words, QList<unsigned short>& local_array);
	/*
	*	\brief Чтение эталонов для ШИ
	*	\param name - имя массива эталона
	*/
	QList<BYTE> readShiEtalons(QString name);
	/*
	*	\brief Возвращает параметры текущего режима работы
	*	\return Параметры текущего режима работы
	*/	
	const QList<int>& Get_PAR_REZH();
	/*
	*	\brief Устанавливает режим работы
	*	\param _mode - режим работы
	*/	
    void set_mode(QString _mode);
	/*
	*	\brief Возвращает текущий режим работы
	*	\return Режим работы
	*/	
    static QString get_mode()
    {
        return mode;
    }
	/*
	*	\brief Возвращает список данных записанных в регистры(тип входов, параметры конфигурации ПСП и значения порогов)
	*	\return Список данных записанных в регистры
	*/	
	ParamStruct getKPRMParams();
	void receive_data_handler();
	bool allFramesReceive();
	///Таймер ожидания приема данных
	QTimer read_timer;
	/*
	*	\brief Установка параметров чтения кадров
	*	\param needFrames - ожидаемое количество кадров
	*	\param needFrames - размер кадра в байтах
	*	\param needFrames - время создания кадра
	*/	
	void setReadOptions(int needFrames, int frameSize, int frameTime);
public slots:
	void timer_timeout();
private:
	bool finish_read;
	int frame_time;
	int frame_size;
	int need_frames;
	int cur_read_frame;
	boost::shared_array<BYTE> basic_frames_data;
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
	/*
	*	\brief Формирование упорядоченного массива кадров(рекурсивно)
	*	Формат массива массив[номер кадра][номер строки][номер байта] = значение байта
	*	\param size - размер приемного буфера
	*	\param N - количество принятых кадров
	*	\param str_count - количество строк в кадре
	*	\param bytes_in_str - количество байт в строке
	*	\param frame_start - номер кадра
	*	\param data - массив данных
	*	\param msg - строка с сообщениями об ошибках
	*/
	void readFrames(unsigned int size, int N, int str_count, int bytes_in_str, int frame_start, const BYTE* data, QStringList& msg);
	///Массив принятых кадров
	vectx3 receive_frames;
	///Флаг успешности преобразования принятой последовательности данных в массив кадров
	bool success_convert;
	///Сеанс связи с инструментом
	ViSession base_handle;
	///VXI адрес носителя
	ViRsrc addr;
	///Номер слота в мезонине
	int slot;
	///Базовое имя
	QString base_name; 
	///Вспомогательный буфер
	static const int max_buf_size = 256;
	///Текущий режим работы
    static QString mode;
	///Список данных записанных в регистры(тип входов, параметры конфигурации ПСП и значения порогов)
    MAP_KPRM_PARAMS register_data;
	///Список параметров режима
	QMap<QString, QList<int> > params_mode_map;
	///Количество принятых кадров
	static int receive_frames_count;
	friend class MKPRMModule;
#ifdef TEST_ENV
public:
	enum read_err {NO_FRAME_ERROR = 100, NO_START_FRAME, NO_NEXT_FRAME, UNXPECTED_FRAME_START, UNXPECTED_ARRAY_END};
	enum control_name {NO_FRAMES = 0, SHOW, KFK, DTK, SPEC_INF, SCHBI, SCHZK, EMPTY, SCHBK_NO_PI15, SCHBK_PI15, CBK, FULL, CBK_VTF, SHI};
	enum special_err {NO_SPECIAL_ERROR = 200, LOST_SYMBOL, SYMBOL_ERR, SHORT_LENGTH, OVERLENGTH, NO_STR_WITH_SCHBK,NO_START_SYMBOL};
	static int cur_ready_state;
	static std::bitset<4> data_ready_bs; 
	static control_name receive_frames_test;
	static read_err need_read_err;
	static special_err need_special_err;
	static int schbk_len;
	static QString test_shi_name;
#endif
};

/**
 *!\class MKPRMModule
 *	\brief Модуль для устройств (контроллер КПРМ)
 *	
 */
class MKPRMModule : public Dereferencer<MKPRMModuleDevice>
{
private:
	/**
	*	\brief Конструктор класса MKPRMModule
	*/
	MKPRMModule();

	friend struct Loki::CreateUsingNew<MKPRMModule>;
public:
	void RenewDevices();
	/*
	*	\brief Возвращает строковое имя модуля
	*	\return Строковое имя модуля
	*/
	static QString getNamePrefix()
	{
		return QString("МКПРМ");
	}
	/*
	*	\brief Самоконтроль
	*	\param device - имя устройства
	*	\return Флаг успешности самоконтроля
	*/
	bool selfTest(const QString& device);
	/*
	*	\brief Возвращает код носителя
	**	\return код носителя
	*/
	static int getModelCode();
private:
	friend class MBASEModule;
};

SINGLETON_DEF(MKPRMModule);