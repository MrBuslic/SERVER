#pragma once

#include "OMNIBUSModuleDevice.h"

#pragma warning (push, 0)
#include "../../COMMonitor/monitor_rpc.h"
#include <QApplication>

#pragma warning (pop)

class HWModule;
class MApplication;
class BaseSender;
class FOIInterface;

///Перечисление кодов директив ТТПО
enum DIRECTIVE_CODES
{
	PRERYV			= 0x01,
	WRITE_AB		= 0x03,
	READ_AB			= 0x04,
	VKL_MBK02		= 0x07,
	VKL_14P732		= 0x08,
	VKL_MBK04		= 0x09,
	VKL_BECH		= 0x0A,
	VKL_14P733		= 0x0B,
	VKL_MBK07		= 0x0C,
	VKL_LKA05		= 0x0D,
	VKL_ASN			= 0x0F,
	VKL_AFS			= 0x10,
	BTPO_TEST		= 0x17,
	SEND_MKO		= 0x2D,
	VKL_VM1			= 0x23,
	VKL_VM2			= 0x24,
	VKL_VM3			= 0x25,
	VKL_VM4			= 0x26,
	VYKL_VM1		= 0x27,
	VYKL_VM2		= 0x28,
	VYKL_VM3		= 0x29,
	VYKL_VM4		= 0x2A,
	MKO_VED_0		= 0x2B,
	MKO_VED_1		= 0x2C,
	READ_OK			= 0x30,
	ZAPROS_0		= 0x38,
	CBK_RECONFIG	= 0xFE
};
/** 
 * \class OMNIBUSModule
 * \brief Класс управления взаимодействия с ТТПО
 */
class OMNIBUSModule : public QObject, public Dereferencer<OMNIBUSModuleDevice>
{
	Q_OBJECT
	///Тип функции выполнения обмена с помощью директив ТТПО
	typedef bool (OMNIBUSModuleDevice::*CMD_EXECUTOR)(CHANNELS, int, int, const QList<QVariant>&);
	///Тип функции выполнения обмена с помощью стандартных команд МКО
	typedef bool (OMNIBUSModule::*SELF_EXECUTOR)(CHANNELS, int, int, const QList<QVariant>&);
	///Тип списка функций выполнения обмена с помощью директив ТТПО
	typedef QMap<QString, CMD_EXECUTOR> OMNI_COMMAND;
	///Тип списка функций выполнения обмена с помощью стандартных команд МКО
	typedef QMap<QString, SELF_EXECUTOR> TPO_COMMAND;
	///Тип значения списка директив ТТПО (код директивы - время ожидания)
	typedef std::pair<DIRECTIVE_CODES, int> DIRECTIVE_PAIR;
	///Тип списка директив ТТПО (имя директивы - параметры)
	typedef QMap<QString, DIRECTIVE_PAIR> CBK_DIRECTIVE;

public:
	class RemoveMKOControl
	{
	public:
		RemoveMKOControl(OMNIBUSModule& omni) : _omni(omni)
		{
			_omni.stop_command_control();
		}
		~RemoveMKOControl()
		{
			_omni.start_command_control();
		}
	private:
		OMNIBUSModule& _omni;
	};
protected:
	int getAwaitedOS();
	///Инициализация объекта
	OMNIBUSModule();
	virtual ~OMNIBUSModule(){}

	template<typename F>
	/**
	 * \brief Функция выполнения обмена с ТТПО
	 *
	 * Оборачивает вызовы друших функций. Основное назначение - сконцентрировать изменение состояния обмена (признаки достоверности, ОС и КС)
	 * \param func - выполняемая функция обмена
	 * \param tpo - признак взаимодействия с абонентами через ТТПО. true - обмен через ТТПО, falsнепосредственно.
	 */
	void ExecuteCmd(F func, bool tpo, bool test_trans = true);
	/**
	 * \brief Выполнение команды из списка команд.
	 *
	 * Команда может быть как командой ТТПО так и непосредственной. 
	 * Список поддерживаемых команд:
	 * - ЗАПАБ - запись в абонента
	 * - ЧТАБ - чтение абонента
	 * - Ф4 - команда формата Ф4
	 * - АБЗАПАБ - запись в абонента через ТТПО
	 * - АБЧТАБ - чтение абонента через ТТПО
	 * - Ф4 - команда формата Ф4 через ТТПО
	 * \param IMYA - название команды
	 * \param A - адрес целевого абонента
	 * \param P_A - подадрес целевого абонента
	 * \param SDN_ - слова для передачи/размер буфера приема
	 */
	void Apply_commandImpl(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_);
	/**
	 * \brief Выполнение директивы ТТПО
	 * \param SKN_ - массив командных слов
	 * \param SDN_ - амссив слов данных
	 * \param _timeout - время ожидания ответа от ТТПО
	 */
	void SendDirImpl(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout);
	void SendBigDataImpl(int cmd_word, const QList<QVariant>& SDN_, int _timeout);
	/**
	 * \brief Процедура обмена с ТТПО.
	 * \param sender - объект отправки данных ЦБК
	 * \param rec - объект записи принятых от ЦБК данных
	 * \param chan - канал обмена МКО
	 * \param SDN - слова данных
	 * \param command - коммандные слова
	 * \return true - если не было ошибок
	 * \remark В случае ошибок формируются соответствующие исключительные ситуации.
	 */
	bool TransferCommand(boost::shared_ptr<BaseSender> sender, boost::shared_ptr<BaseSaver> rec, CHANNELS chan, const QList<QVariant>* SDN, unsigned short command[]);
	/**
	 * \brief Процедура формирования команды для ТТПО
	 * \param cmd - код директивы ТТПО
	 * \param adr - адрес целевого абонента
	 * \param sub_adr - подадрес целевого абонента
	 *\ param param - параметр команды
	 * \param res - сформированная команда ТТПО
	 */
	int FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, unsigned short param, unsigned short res[]);
	
private:
	///Список команд непосредственного взаимодействия с обонентами 
	OMNI_COMMAND commands;
	///Список команд взаимодействия с абонентами через ТТПО
	TPO_COMMAND tpo_commands;
	///Последнее отправленное командное слово
	int tmp_cwd;
	int caught_os;
	///Директивы ТТПО
	CBK_DIRECTIVE directives;
	///Монитор МКО
	std::shared_ptr<RPC_monitor_SLOT_Object> monitor;
	//HANDLE dataReceivedMutex;
	FOI_Interface* foi_handler;
	bool under_control;
	int restr_counter;
	/// Состояния БУП-Е; 0 - неопр., 1 - вкл1, 2 - вкл2, 3 - выкл.
	int BUP_E_9;
	int BUP_E_19;
	int BUP_E_20;
	///
public:
	///Перечисление подадресов используемых для взаимодействия с ТТПО
	enum PORTS
	{
		COMMAND_OUT = 1,///Выдача команды ТТПО
		COMMAND_PARAMS = 2,///Параметры команды ТТПО
		DYN_STOP = 4,///Прием сообщений из ПДО ТТПО
		DYN_DATA = 5,///Параметры сообщений ПДО ТТПО
		R732_RESP = 6,///Сообщения о взаимодействии с 14Р732
		R732_RESP_DATA = 7,///Параметры Сообщений о взаимодействии с 14Р732
		SCHBK = 8,///Сформированное СЧБК
		RESPONSE = 16,///Прием сообщений от обработчиков прерываний ТТПО
		RESPONSE_DATA = 17///Параметры сообщений от обработчиков прерываний ТТПО
	};
	///Канал МКО по-умолчанию
	static const CHANNELS def_channel = CHANNEL_2;
	static const int SUBADDR_MAX = 31;
	static const int SUBADDR_DATA_SIZE = 32; // максимальный размер данных в п/а, в словах
	static const int BIGDATA_SUBADDR_COUNT = 28; // данные начиая с 2 адреса, 30 па - исключения ЦБК
	static const int BIGDATA_BLOCK_SIZE = BIGDATA_SUBADDR_COUNT * SUBADDR_DATA_SIZE;
	static OMNIBUSModule& Instance()
	{
		static OMNIBUSModule inst;
		return inst;
	}
	OMNIBUSModule(OMNIBUSModule const&) = delete;
	OMNIBUSModule& operator= (OMNIBUSModule const&) = delete;
public:
	void stop_command_control()
	{
		++restr_counter;
		under_control = false;
		SSignalClass::Instance().toLog("Контроль ОС отключен", ClientMessage::msgDebugLogging);
	}
	void start_command_control()
	{
		if(--restr_counter <= 0)
		{
			under_control = true;
			SSignalClass::Instance().toLog("Контроль ОС подключен", ClientMessage::msgDebugLogging);
		}

		if(restr_counter < 0)
			restr_counter = 0;
	}
	/**
	 * \brief Функция ожидания сообщений от ТТПО
	 * \param abonent - абонент ожидающий сообщений
	 * \param rec - объект записи полученных данных
	 * \remark В случае возникновения ошибок формируются исключительные ситуации
	 */
	void Listen(OMNI_Abonent* abonent, boost::shared_ptr<BaseSaver> rec);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "OmniBusBox";
	}
	/**
	 * \brief Ожидание прихода сообщений от монитора.
	 * \param wait_time - время ожидания сообщения
	 * \param st - время начала ожидания
	 * \return true - если время ожидания истекло.
	 */
	bool wait_event(int wait_time, const LARGE_INTEGER& st);
	/**
	 * \brief Проверка работы в режиме абонента
	 * \param chan - канал, на котором работает абонент
	 */
	bool hasTPOConnected(CHANNELS chan = def_channel) const;
	/**
	 * \brief Установить формирователь запросов прерывания
	 * \param _foi_handler - объект - формирователь прерыванию для контроллера
	 */
	void setInterrupter(FOI_Interface* _foi_handler)
	{
		foi_handler = _foi_handler;
	}
	/**
	 * Получить указатель на монитор
	 */
	//commonLib::MonAppl* get_Monitor() const
	//{
	//	return const_cast<commonLib::MonAppl*>(monitor);
	//}
	bool setMonitor(std::shared_ptr<RPC_monitor_SLOT_Object> _monitor)
	{
		monitor = _monitor;
		return _monitor->is_connected();
	}
	/**
	 * Обновить информацию менеджера VISA об устройстве.
	 */
	void RenewDevices();
	/**
	 * \brief Получить базового абонента
	 * \param chan канал МКО, на котором располагается базовый клиент
	 */
	virtual OMNI_Abonent* getDefaultAbonent(CHANNELS chan) const;
	/**
	 * \brief Добавить базового абонента на указанный канал
	 * \param chan канал МКО, на котором располагается базовый клиент
	 */
	OMNI_Abonent* addDefaultAbonent(CHANNELS chan = def_channel);
	/**
	 * \brief Процедура самотестирования
	 * \param device - символьное обозначение устройства
	 */
	bool selfTest(const QString& device);
	/*!
	 * \brief Подключение к монитору шины
	 * \param param - Строка подключения к монитору шины
	 * \return TRUE - если подключение успешно
	 */
	bool Init(const QString& param);
	/*!
	 * \brief Выполнение команды из списка команд (см. Прил 4)
	 * \param IMYA - имя команды
	 * \param SDN_ZNACHENIEN_ - параметры команды
	 * \param tpo - флаг, true значение которого определяет способ выполнения команды через ТТПО
	 */
	void ExecuteFromList(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool tpo);
	/*!
	 * \brief Выполнение одной из базовых команд протокола МКО (ЗАПАБ, ЧТАБ, команды режима Ф4)
	 * \param IMYA - имя команды
	 * \param A - адрес целевого абонента
	 * \param P_A - подадрес целевого абонента
	 * \param SDN_ - слова данных для передачи абоненту
	 * \Функция кидает исключения в случае ошибок
	 */
	void Apply_command(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_);
	/*!
	 * \brief Выдача директив ТТПО
	 * \param SKN_ - командные слова данных
	 * \param SDN_ - данные директивы
	 * \param _timeout - время ожидания ответа
	 */
	void SendDir(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout);
	void SendBigData(int cmd_word, const QList<QVariant>& SDN_, int _timeout);
	/*!
	 * \brief Выдача коротких директив ТТПО по управлению включением/выключением/конфигурацией устройств БКУПИ
	 * \param IMYA - имя директивы
	 * \param konf - параметр директивы
	 */
	void send_directive(const QString& IMYA, const QList<QVariant>& konf);
	/*!
	 * \brief Выдача запроса на начало или получение данных теста БТПО ЦБК
	 * \param type - 0 - требование запуска теста
	 * \param n_test - 1 - номер теста БТПО
	 */
	void BTPOTest(int type, int n_test);//todo Переделать параметр type в enum
	/*!
	 * \brief Выдача сформированной команды в формате протокола МКО через взаимодействие с ТТПО
	 * \param cmd - сформированное командное слово
	 * \param SDN - слова данных
	 */
	void SendKsSdTPO(int cmd, const QList<QVariant>& SDN);
	/**
	 * \brief Запись в абонент через ТПО
	 * \param chan - канал взаимодействия МКО
	 * \param adr - адрес целевого абонента
	 * \param sub_adr - подадрес целевого абонента
	 * \param SDN - данные для передачи
	 */
	bool WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN);
	/**
	 * \brief Чтение из абонента через ТПО
	 * \param chan - канал взаимодействия МКО
	 * \param adr - адрес целевого абонента
	 * \param sub_adr - подадрес целевого абонента
	 * \param SDN - количество слов данных, которые надо прочитать с целевого абонента
	 */
	bool ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN_);
	/**
	 * \brief Выдача команды Ф4 через ТПО
	 * \param chan - канал взаимодействия МКО
	 * \param adr - адрес целевого абонента
	 * \param cmd - код команды Ф4
	 * \param SDN_ - параметры команды Ф4
	 */
	bool F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);
	/**
	 * \brief Форсирование перехода в режим абонента
	 * \param chan - канал взаимодействия МКО на котором будет располагаться базовый абонент
	 */
	void ForceTPOAbonent(CHANNELS chan);
	/**
	 * \brief Процедура ожидания запуска ТТПО
	 * \param chan - канал взаимодействия МКО, на котором ожидается обмен с ТТПО
	 */
	void waitSPO(CHANNELS chan = def_channel);
	/**
	 * \brief Ожидание заданных сообщений от ТТПО
	 * \param sub_addr - подадрес на котором ожидается сообщение
	 * \param wait_time - время ожидания сообщения
	 * \param code - код ожидаемого сообщения
	 * \return true - Если истекло время ожидания
	 */
	bool wait_for_messages(int sub_addr, int wait_time, int _code);
	/**
	 * \brief Функция ожидания сообщений от ТТПО о принятых ЦБК прерываниях
	 * \param n - номер ожидаемого прерывания
	 * \param timeout - время ожидания сообщения
	 * \return true - если истекло время ожидания
	 */
	bool waitIRQ(int n, int timeout = 3000);

	virtual void WatchForOKs(const QVariantList& oks);
	void ResetOKsWatch();
	void WatchForTPO();
	void ResetTPOWatch();

public slots:
	void KSFound(int KS, int chan, QVariantList data, int os);


#ifdef TEST_ENV
	static bool selfTest_res;
	static bool send_command_res;
	static bool send_command_res_SD;
	static bool Apply_command_res;
	static bool hasTPOConnected_res;
#endif

};

typedef OMNIBUSModule SOMNIBUSModule;