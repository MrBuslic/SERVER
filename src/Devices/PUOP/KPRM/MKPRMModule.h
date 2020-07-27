#pragma once
#include "hwmodule.h"
#include <tuple>
#include <frameReceiver.h>
#include "frameSettings.hpp"

#pragma warning (push, 0)
#include <QVector>
#include <qmutex.h>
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
    ParamStruct(int _inputs = 0, int _mask_len = 0, int _feedback = 0,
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
class MKPRMModuleDevice;

class MKPRMReceiver : public QThread
{
	Q_OBJECT
public:
	MKPRMReceiver(QObject* parent = 0);
	int receiveFramesCount()
	{
		int val = pfi.receiveFramesCount();
		return (val < MAX_FRAMES_IN_MEMORY) ? val : frame_num;
	}
	bool setMode(const QString& mode, QList<int> params)
	{
		cur_mode = mode;
		QString err_str = pfi.setModeParams(mode, params);
		if(!err_str.isEmpty())
		{
			SSignalClass::Instance().toProtocol(err_str);
			return false;
		}
		return true;
	}
	void setDevice(MKPRMModuleDevice* dev)
	{
		mkprm_dev = dev;
	}
	void setMaxReceiveFrames(const int& N)
	{
		need_frames = (N == 0) ? INFINITE : N;
	}
	void kpiSend();
	void stopSendFrameInf();
	//void receiveFrame(QByteArray& ba);
	void stopReceiveFrames();
	bool setFramesPath(const QString& new_path);
	QString getFrameStrs(int frameNum, int startStrNum, int endStrNum, 
		QList<QByteArray> & ret_list);
	ProcessFrameInf& getCBKInfDescriptor()
	{
		return pfi;
	}
	bool setDefaultPath(const QString& path)
	{
		if(!checkPath(path))
			return false;
	
		default_frames_path = path;
		return true;
	}
protected:
	void run();
private:
	bool checkPath(QString path);
	quint32 need_frames;
	QString default_frames_path;
	MKPRMModuleDevice* mkprm_dev;
	QString frame_name_templ;
	QString frames_path;
	ProcessFrameInf pfi;
	quint32 frame_num;
	quint32 frame_for_sync_num;
	QString cur_mode;
	bool imit_inf;
	bool working;
signals:
	void finishReceive(int frames_count);
	void frameInfToFile(QString str);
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
class MKPRMModuleDevice : public HWMezonine
{
public:
	enum inf_receive_type {DIRECT = 0, THREAD = 1};
	/**
	*	\brief Конструктор класса MKPRMModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MKPRMModuleDevice(ViRsrc _addr);
	///Деструктор класса MKPRMModuleDevice
	~MKPRMModuleDevice()
	{
		//deinit();
	}
	///Определение типа массива кадров
	typedef QList< QList<QByteArray> > vectx3;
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
	/**
	*	\brief Выставление порогов
	*	\param sync_lvl - порог синхронизации
	*	\param adjust_lvl_start - порог подстройки начальный
	*	\param adjust_lvl_str - порог подстройки строковый
	*/
	void configLevels(int sync_lvl, int adjust_lvl_start, int adjust_lvl_str);
	/**
	*	\brief Запуск приема данных
	*/
	void start();
	/**
	*	\brief Останов приема данных
	*/
	void stop();
	///Режимы чтения данных
	enum modes {BLOCK = 0, CYCLE};
	/**
	*	\brief Задание режима чтения данных
	*	\param mode - режим
	*	\param size - размер блока(для блочного / пакета (для непрерывного) режима) в байтах
	*/
	void setWorkMode(int _mode, int size);
	/**
	*	\brief Сброс в состояние по умолчанию
	*/
	void reset();
	/**
	*	\brief Запрос готовности данных
	*	\param need_data - требуемое количество принятых данных
	*/	
	bool readyData(int need_data);
	/**
	*	\brief Чтение данных принятых в блочном режиме
	*	\param size - размер приемного буфера
	*	\param start_str - индекс первой строки
	*	\param str_count - количество строк
	*	\param data - массив данных
	*	\param mask - массив маски
	*/	
	void readStrBlock(const int& size, int start_str, int str_count, BYTE* data, BYTE* mask);
	/**
	*	\brief Чтение очередного принятого пакета данных
	*	\param need_str - запрашиваемое количество строк
	*	\param bytes_in_str - количество байт в строке
	*	\param data - массив данных
	*	\param str_read - количество принятых строк
	*/	
	bool readStrPacket(long need_str, long bytes_in_str, char* data, long& str_read);
	/**
	*	\brief Выделение памяти
	*	\param bytes - размер памяти в байтах
	*/	
	void allocMemory(long bytes);
	/**
	*	\brief Преобразование последовательности принятых данных в упорядоченный массив кадров
	*	Формат массива массив[номер кадра][номер строки][номер байта] = значение байта
	*	\param size - размер приемного буфера
	*	\param N - количество принятых кадров
	*	\param str_count - количество строк в кадре
	*	\param bytes_in_str - количество байт в строке
	*	\param data - массив данных
	*	\param msg - список ообщений об ошибках
	*/
	void convertDataToFrames(unsigned int size, int N, int str_count, int bytes_in_str, 
		BYTE* data, QStringList& msg);
	/**
	*	\brief Возвращает количество принятых кадров
	*	\return Количество принятых кадров
	*/	
	int getReceiveFramesCount();
	/**
	*	\brief Выставляет флаг успешности преобразования принятой последовательности 
	* данных в массив кадров
	*/	
	void read_is_successful()
	{
		success_convert = true;
	}
	/**
	*	\brief Возвращает массив принятых кадров
	*	\return Массив принятых кадров
	*/	
	vectx3& getReceiveFrames();
	/**
	*	\brief Формирование массива для контроля кадровых квитанций КПИ и СЧЗК
	*	\param frame - номер кадра
	*	\param str - номер строки
	*	\param par_rez_num - номер параметра режима, по которому осуществляется проверка
	*	\param cur_fill_bits - количество бит последнего сформированного слова
	*	\param words - количество сформированных слов
	*	\param local_array - массив формируемых слов
	*/	
	static void checkForZeroBits(const BYTE& val, int par_rez_num, int& cur_fill_bits, 
		int& words, QList<unsigned short>& local_array);
	/**
	*	\brief Чтение эталонов для ШИ
	*	\param file_sub_name - флаг выбора начала имени файла
	* (false - соответствует файлу "12_" , true - "14_")
	*	\param file_index - последний индекс в имени файла
	*/
	static QList<BYTE> readShiEtalons(bool file_sub_name, QString file_index);
	/**
	*	\brief Возвращает параметры текущего режима работы
	*	\return Параметры текущего режима работы
	*/	
	const QList<int>& Get_PAR_REZH();
	/**
	*	\brief Устанавливает режим работы
	*	\param _mode - режим работы
	*/	
    bool set_mode(QString _mode);
	/**
	*	\brief Возвращает текущий режим работы
	*	\return Режим работы
	*/	
    static QString get_mode()
    {
        return mode;
    }
	/**
	*	\brief Возвращает список данных записанных в регистры(тип входов, 
	* параметры конфигурации ПСП и значения порогов)
	*	\return Список данных записанных в регистры
	*/	
	ParamStruct getKPRMParams();
	/**
	*	\brief Установка времени ожидания кадра при чтении
	*	\param frameTime - максимальное время ожидания данных кадра при чтении
	*/	
	void setFrameWaitTime(int frameTime);
	void startReceiveFrames(quint32 N);
	bool stopReceiveFrames();
	QVariantList getFrameData();
	void setCurReceiveType(inf_receive_type type)
	{
		cur_type = type;
	}
	void getReceiveFramesByTh(QList<FrameInf>& list);
	bool readFrameData(QByteArray& data, long& str_read);
	QString receiveFrame(QByteArray& ba);
	QList<QByteArray> getFrameStrs(int frameNum, int startStrNum, int endStrNum, QString& res);
	void kpiSend()
	{
		mkprm_receiver.kpiSend();
	}
	ProcessFrameInf& getCBKInfDescriptor();
	bool setFramesPath(const QString& new_path)
	{
		return mkprm_receiver.setFramesPath(new_path);
	}
	MKPRMReceiver& getFrameReceiver();
private:
	inf_receive_type cur_type;
	QMutex mutex;
	MKPRMReceiver mkprm_receiver;
	FrameParams fp;
	bool updateDefaultMkprmParamsSettings(QString fileName);
	///Текущий номер строки
	unsigned short cur_str_num;
	///Флаг прекращения операции чтения данных
	bool read_interrupt;
	///Время ожидания даннных кадра
	int frame_time;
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
	/**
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
	void readFrames(unsigned int size, int N, int str_count, int bytes_in_str, 
		int frame_start, const BYTE* data, QStringList& msg);
	///Массив принятых кадров
	vectx3 receive_frames;
	///Флаг успешности преобразования принятой последовательности данных в массив кадров
	bool success_convert;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Текущий режим работы
    static QString mode;
	///Список данных записанных в регистры(тип входов, параметры конфигурации ПСП
	/// и значения порогов)
    MAP_KPRM_PARAMS register_data;
	///Список параметров режима
	FrameParams::frameParmsMap params_mode_map;
	///Количество принятых кадров
	static int receive_frames_count;
	friend class MKPRMModule;
#ifdef TEST_ENV
public:
	enum read_err {NO_FRAME_ERROR = 100, NO_START_FRAME, NO_NEXT_FRAME, UNXPECTED_FRAME_START, 
		UNXPECTED_ARRAY_END};
	enum control_name {NO_FRAMES = 0, SHOW, KFK, DTK, SPEC_INF, SCHBI, SCHZK, EMPTY, 
		SCHBK_NO_PI15, SCHBK_PI15, CBK, FULL, CBK_VTF, SHI};
	enum special_err {NO_SPECIAL_ERROR = 200, LOST_SYMBOL, SYMBOL_ERR, SHORT_LENGTH, 
		OVERLENGTH, NO_STR_WITH_SCHBK,NO_START_SYMBOL};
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

public:
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Возвращает строковое имя модуля
	*	\return Строковое имя модуля
	*/
	static QString getNamePrefix()
	{
		return QString("МКПРМ");
	}
	/**
	*	\brief Самоконтроль
	*	\param device - имя устройства
	*	\return Флаг успешности самоконтроля
	*/
	bool selfTest(const QString& device);
	/**
	*	\brief Код модели из драйвера
	*	\return Код модели
	*/
	static int getModelCode();

	static MKPRMModule& Instance()
	{
		static MKPRMModule inst;
		return inst;
	}
	MKPRMModule(MKPRMModule const&) = delete;
	MKPRMModule& operator= (MKPRMModule const&) = delete;

private:
	friend class MBASEModule;
};
