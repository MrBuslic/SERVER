#ifndef KPRD_DEV
#define KPRD_DEV

#include "OLSModule.h"
typedef QList<int> CHAN_LIST;

enum KPI_SYNC_CODE
{
	NIS = 5,
	NKR = 6,
	NKP = 7,
	NKL = 8,
	NVS = 9,
	OTS = 0,
	KS_KL = 17
};
enum KPI_KPI_CODE
{
	NIS_K         = 0x10,
	NK_K          = 0x0A,
	NPR_K         = 0x0B,
	KPI_B_SP    = 0x0C,
	KPI2_B_KPI1 = 0x0D,
	NKR_K         = 0x0E
};

enum OLS2_SPEED
{
	VERY_LOW  = 1500,
	LOW       = 1290,
	MID       = 1000,
	FAST      = 710,
	VERY_FAST = 500,
	LIT       = 50
};

enum OLS2_CHANNELS
{
	FREQ_P_CLOCK    = 0,
	FREQ_P_DATA     = 1,
	FREQ_P_ENABLE   = 2,


	FREQ_0_CLOCK    = 8,
	FREQ_0_DATA     = 9,
	FREQ_0_ENABLE   = 10,

	FREQ_1_CLOCK    = 16,
	FREQ_1_DATA     = 17,
	FREQ_1_ENABLE   = 18,

	KPI_P           = 24,
	KPI_0           = 25,
	KPI_1           = 26,
	KPI_R           = 27,

	ATTEN_1_1       = 32,
	ATTEN_1_2       = 33,
	ATTEN_1_4       = 34,
	ATTEN_1_8       = 35,
	ATTEN_1_16      = 36,
	ATTEN_1_32      = 37,

	ATTEN_2_1       = 38,
	ATTEN_2_2       = 39,
	ATTEN_2_4       = 40,
	ATTEN_2_8       = 41,
	ATTEN_2_16      = 42,
	ATTEN_2_32      = 43,

	MNA2_PLUS_U     = 48,
	MNA1_MINUS_U    = 49,
	MNA1_PLUS_U     = 50,
	MNA2_MINUS_U    = 51
};

struct KPI_STRUCT
{
	///номер искажаемого разряда
	unsigned char nr;
	///значение поля 4 синхропосылки для пк1 пк2
	unsigned char nkl;
	///значение поля 3 синхропосылки
	unsigned char nkp;
	unsigned int nvs;
	unsigned char schzk[10];
	unsigned int nk;
	unsigned char pr;
	unsigned char sync[16];
	int pause_cycles;
	int duty;
	QString speed;
	QString len;
};

/**
*	\class KPRD_Err
*	\brief Класс обработки ошибок КПРД
*/
class KPRD_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса KPRD_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	KPRD_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class KPRDModuleDevice
*	\brief Класс устройства КПРД
*/
class KPRDModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса KPRDModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	KPRDModuleDevice(ViRsrc _addr);
	/**
	*	\brief Установка длины КПИ
	*	\param _length - длина КПИ
	*	\return Признак успешности операции
	*/
	bool set_kpi_length(QString _length);
	/**
	*	\brief Выдача циклограммы каналов через ОЛС
	*	\param chan_group - циклограмма каналов
	*/
	void set_channels(const Chan_group& chan_group, int _cycles = 1);
	///Инициализация
	void init();
	void deinit();
	/**
	*	\brief Установка частоты управляющего ОЛС
	*	\param _freq - частота для установки
	*/
	bool set_input_freq(float _freq);
	/**
	*	\brief Получение частоты управляющего ОЛС
	*	\return Частота управляющего ОЛС
	**/
	float get_input_freq();

	/**
	*	\brief Формирование циклограммы для КПИ посылки
	*	\param kpi_arr - данные посылки
	*/
	void form_kpi_channels(unsigned char kpi_arr[16]);
	/**
	*	\brief Формирование циклограммы для КПИ посылки при изменении мощности
	*	\param kpi_arr - данные посылки
	*	\param start_power - начальная мощность
	*	\param incr - направление изменения
	*/
	void form_kpi_din_channels(unsigned char kpi_arr[16], int start_power, bool incr);
	/**
	*	\brief Формирование циклограммы для задания частоты КПРД
	*	\param code_0 - частота кода "0"
	*	\param code_1 - частота кода "1"
	*	\param code_p - частота кода "П"
	*/
	void form_freq_chan_groups(int code_0, int code_1, int code_p);

	/**
	*	\brief Формирование циклограммы для одиночного такта
	*	\param num - число для преобразования
	*	\param start_chan - номер перого канала
	*	\param stop_chan - номер последнего канала
	*	\param chan_list - выходной массив каналов
	*/
	void form_list_one_num(int num, int start_chan, int stop_chan, CHAN_LIST& chan_list)
	{
		int st_chan = start_chan; 
		for (int i = 0; i <= stop_chan - st_chan; i++)
		{
			if(num & (1 << i))
				chan_list.push_back(OLS2_CHANNELS(i+st_chan));
		}
	}

	///Список зависимых устройств
	QMap<QString, QString> addr_map;
	
	/*!
	*	\brief Переключение антенны КПРД
	*	\param channels - список каналов
	*/
	bool toggle_ant(const CHAN_LIST& channels);

	/**
	*	\brief Установка частоты КПРД
	*	\param code_0 - частота кода "0"
	*	\param code_1 - частота кода "1"
	*	\param code_p - частота кода "П"
	*/
	void set_kprd_freq(int code_0, int code_1, int code_p);

	/**
	*	\brief Установка мощности КПРД
	*	\param _power - мощность
	*/
	void set_kprd_power(int _power);
	
	/**
	*	\brief Выдача синхропосылки
	*	\param com_chan_mnem - режим синхронизации
	*/
	void vch_sync(QString com_chan_mnem);

	/**
	*	\brief Выдача синхропосылки
	*	\param com_chan_mnem - режим синхронизации
	*/
	void vch_sync_new(QString com_chan_mnem);

	/**
	*	\brief Автосинхронизация
	*	\param com_chan_mnem - режим синхронизации
	*	\param k - признак обработки сообщений от ТПО
	*/
	void vch_autosync(QString com_chan_mnem, int k);
	/**
	*	\brief Выдача закодированного сообщения. Используется всеми функциями, передающими посылки через КПРД
	*	\param msg - сообщение
	*/
	void vch_message(unsigned char* msg);

	/**
	*	\brief Выдача сообщения непрерывно в течение времени timeout.
	*	\param msg - сообщение
	*	\param timeout - время передачи сообщения
	*/
	void vch_message_timer(unsigned char* msg, int timeout);

	/**
	*	\brief Выдача технологического сообщения
	*	\param CHISLO - число тактов закрытых каналов перед символом
	*	\param Tz - время паузы
	*	\param SIMV - символы для выдачи
	*	\param Tv - время передачи сообщения
	*/
	void vch_message_tech(int CHISLO, int Tz, QString SIMV, int Tv);

	/**
	*	\brief Выдача КПИ1
	*	\param _word - сообщение
	*	\param _si - признак специалного искажения
	*/
	void vch_kpi1(unsigned int _word, bool _si);
	/**
	*	\brief Выдача КПИ2
	*	\param _word - сообщение
	*	\param mkpi2 - вид слова КС/ИС
	*	\param _si - признак специалного искажения
	*/
	void vch_kpi2(unsigned int _word, int mkpi2, bool _si = false);
	/**
	*	\brief Выдача РКН
	*	\param _word - команда
	*/
	void vch_rkn(unsigned int _word);
	/**
	*	\brief Выдача КПИ2 при изменениии мощности
	*	\param _incr - направление изменения
	*	\param _word - сообщение
	*	\param mkpi2 - вид слова КС/ИС
	*/
	void vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2);



	/**
	*	\brief Выдача КПИ1
	*	\param _word - сообщение
	*	\param _si - признак специалного искажения
	*/
	void vch_kpi1_new(unsigned int _word, QString vid);
	/**
	*	\brief Выдача КПИ2
	*	\param _word - сообщение
	*	\param mkpi2 - вид слова КС/ИС
	*	\param _si - признак специалного искажения
	*/
	void vch_kpi2_new(unsigned int _word, int mkpi2, bool _si = false);
	/**
	*	\brief Выдача РКН
	*	\param _word - команда
	*/
	void vch_rkn_new(unsigned int _word, int rkn_type);
	/**
	*	\brief Выдача КПИ2 при изменениии мощности
	*	\param _incr - направление изменения
	*	\param _word - сообщение
	*	\param mkpi2 - вид слова КС/ИС
	*/
	void vch_kpi2_din_new(bool _incr, unsigned int _word, int mkpi2);

	
	/**
	*	\brief Добавление остальных групп каналов к заданной. (Для сохранения выставленных значений)
	*	\param _group - заданная группа
	*	\param n - номер такта
	*/
	void add_channels(Chan_group& _group, int n = 0);
	/**
	*	\brief Установка единичного сигнала на ОЛС
	*	\param chan - номер канала
	*/
	void vydat_kprd(OLS2_CHANNELS chan);
	/**
	*	\brief Получение указателя на связанный ОЛС
	*	\return указатель на связанный ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}

	///Соответствия названий антенн номерам каналов ОЛС
	QMap<QString, OLS2_CHANNELS> mbk2_ant;
	///Соответствия названий частот выдачи сигналов их значениям
	QMap<QString, OLS2_SPEED> kpi_freq;
	///Соответствие названий длин КПИ их значениям
	QMap<QString, int> kpi_length;
	///Соответствие названий кодов синхронизации их значениям
	QMap<QString, KPI_SYNC_CODE> kpi_sync_code;
	///Соответствие кодов КПИ их значениям
	QMap<QString, KPI_KPI_CODE> kpi_kpi_code;
	///Соответствие названий типа информации кодам
	QMap<QString, int> kpi_type_code;
	void set_kpi_device_kprd(bool _kprd)
	{
		kpi_device_kprd = _kprd;
	}
	bool get_kpi_device_kprd()
	{
		return kpi_device_kprd;
	}
private:
	/**
	*	\brief Обработка ошибок. Получает внутренний текст ошибки по коду
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	void format_message(const char* msg, int err_code) const;
	/**
	*	\brief Обработка ошибок. По коду выполнения определяет дальнейшие действия
	*/
	void throw_error(int stat);
	/**
	*	\brief Перевод бит числа в каналы ОЛС
	*	\param val - бит числа
	*	\byte_num - номер байта
	*	\bit_num - номер бита
	*/
	OLS2_CHANNELS make_isk(bool val, int byte_num, int bit_num) const
	{
		return (val ^ ((byte_num*8 + bit_num) == kpi.nr)) ? KPI_1 : KPI_0;
	}
	bool kpi_device_kprd;

private:
	///структура настроек КПИ
	KPI_STRUCT kpi;

	///Группа каналов антенн
	Chan_group ant_group;
	///Группа каналов мощности
	Chan_group power_group;
	///Группа каналов частоты
	Chan_group freq_group;
	///Группа каналов КПИ
	Chan_group kpi_group;
	///Группа каналов КПИ+мощность
	Chan_group kpi_din_group;
	///Группа каналов для технологической выдачи
	Chan_group kpi_tech_group;

	friend class KPRDModule;
	///Размер буфера для сообщения о результатах теста
	static const int max_buf_size = 256;
	///Текущая частота связанного ОЛС
	float cur_ols_freq;
	///Текущая мощность КПРД
	int cur_kprd_power;

};

#endif