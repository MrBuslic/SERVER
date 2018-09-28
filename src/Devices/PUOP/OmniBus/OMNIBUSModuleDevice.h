#ifndef OMNIBUSMODDEV_H
#define OMNIBUSMODDEV_H



#include "CRC/CrcUnit.h"

#include "omnibus_lib\omnibus.h"
#include "foimodule.h"

#pragma warning (push, 0)
#include <boost/format.hpp>
#include <boost/smart_ptr.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

#include <boost/assign.hpp>
#include <boost/assign/list_of.hpp>

#include <map>
#pragma warning (pop)

namespace bl = boost::lambda;

using std::make_pair;

class Waiter;

/**
 * \class OMNIBUSModuleDevice
 * \brief Класс управления непосредственным взаимодействием с устройствами по шине МКО
 */
class OMNIBUSModuleDevice : public HWDevice, public OMNIBUS_INTERFACE
{
	
	friend class OMNIBUSModule;
	friend class OMNIBUSModuleBU;

public:
	static const int MKPA_ADDRESS = 1;
	/**
	 * \brief Иниициализация объекта управления непосредственным взаимодействием с устройствами по шине МКО
	 * \param _corenum - номер используемого ядра OMNIBusBox
	 */
	OMNIBUSModuleDevice(char* _corenum);
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	///Процедура самотестирования
	bool self_test();
	/**
	 * \brief Непосредственная запись в абонент
	 * \param chan - канал МКО, по которому происходит обмен
	 * \param adr - адрес устройства, которому передаются данные
	 * \param sub_adr - подадрес устройства, которому передаются данные
	 * \param SDN - данные для передачи
	 * \return true - если не было ошибок.
	 * \remark В случае ошибок формируются соответствующие исключительные ситуации.
	 */ 
	bool WriteToAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN);

	bool WriteToAbonentBigData(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN, int mcsecs_timeout);
	bool WriteToAbonentCycle(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN, int mcsecs_timeout);
	
	/**
	 * \brief Непосредственное чтение из абонента
	 * \param chan - канал МКО, по которому происходит обмен
	 * \param adr - адрес устройства, с которого читаются данные
	 * \param sub_adr - подадрес устройства, с которого читаются данные
	 * \param SDN - размер принимаемых данных
	 * \return true - если не было ошибок.
	 * \remark В случае ошибок формируются соответствующие исключительные ситуации.
	 */ 
	bool ReadFromAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN_);
	/**
	 * \brief Непосредственная выдача команды Ф4
	 * \param chan - канал МКО, по которому происходит обмен
	 * \param adr - адрес устройства, которому передается команда
	 * \param sub_adr - подадрес устройства, которому передается команда
	 * \param SDN - параметры команды
	 * \return true - если не было ошибок.
	 * \remark В случае ошибок формируются соответствующие исключительные ситуации.
	 */ 
	bool F4Command(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);
	
	/**
	 * \brief Непосредственная выдача сформированной команды
	 * \param chan - канал МКО, по которому происходит обмен
	 * \param KS - сформированное КС команды МКО
	 * \param SDN_ - параметры команды
	 */
	bool SendKsSd(CHANNELS chan, int KS, int stub, const QList<QVariant>& SDN_);

	/**
	 * \brief Поиск команды в списке команд формата Ф4
	 * \param cmd - строка скомой команды
	 * \param f4_code - возвращаемый код найденной команды
	 * \return true - если команда была найдена в списке
	 */
	bool f4_flag(const QString& cmd, F4_COMMAND& f4_code);
	///Получение признака достоверности обмена
	bool get_exchange_flag();
	///Получение принятых данных
	const QVariantList& Data_Received() const;

	void set_auto_bus(bool _auto_bus)
	{
		auto_bus = _auto_bus;
	}

	/**
	 * \brief Установка целевого канала.
	 * \param chan - новый целевой канал МКО
	 */
	void setTargetChannel(CHANNELS _chan);
	 ///brief Очистить список базовых обработчиков сообщений
	void clear_default_listeners();
	/**
	 * \brief Установка канала обмена с контроллером МКО
	 * \param chan - новый канал обмена с контроллером МКО
	 */
	void setSelectedChannel(CHANNELS _chan);
	/**
	 * \brief Установить ОС обмена
	 * \param _os - последнее пришедшее ОС
	 */
	void set_os(int _os);
	/**
	 * \brief Установить признак достоверности обмена
	 * \param _flag - новое значение признака достоверности
	 */
	void set_exchange_flag(bool _flag);
	/**
	 * \brief Установить текущую основную линию передачи
	 * \param _line - линия передачи (true - основная, false - резервная)
	 */
	void setLineC(bool _line);
	/**
	 * \brief Установка режима обмена с программными ошибками
	 * \param _dev - режим обмена (true - с ошибками, false - без ошибок)
	 */
	void setErrorOn(bool _dev);
	/**
	 * \brief Установка вида программных ошибок обмена
	 * \param название программной ошибки.может принимать следующие значения:
			- ЧЕТНОСТЬ
			- ЧИСЛО_СЛОВ_АБС
			- ЧИСЛО_СЛОВ_ОТН
			- ЧИСЛО_БИТ
			- МАНЧЕСТЕР_1
			- МАНЧЕСТЕР_2
			- ИНВ_СИНХР
			- ПАУЗА
			- ПЕРЕСЕЧЕНИЕ_1
			- ПЕРЕСЕЧЕНИЕ_2
	 * \param value - параметр команды
	 * \param count - количство ошибок
	 * \param wordpos - номер слова с ошибкой
	 * \param bitpos - номер бита с ошибкой
	 */
	void setErrorType(std::string _name, int value, int count, int wordpos, int bitpos);
	/**
	 * \brief Принудительно перевести OMNIBusBox в режим контроллера
	 * \param chan - канал обмена на котором будет работать контроллер
	 */
	void ForceController(CHANNELS chan);
	/**
	 * \brief Определение работы по резервной линии МКО
	 * \return true - если текущая линия - резервная
	 */
	bool isOnReserveLine() const
	{
		return reserve_chan;
	}
	///Получить канал обмена с контроллером
	CHANNELS getSourceChannel();
	///Получить канал обмена с абонентом
	CHANNELS getSelectedChannel();
	///Получить канал обмена с абонентом
	CHANNELS getTargetChannel();

	///Получить канал обмена с абонентом
	CHANNELS getSelectedChannelAb(int addr);
	int getReserveChan()
	{
		return reserve_chan;
	}
	///Данные полученные по МКО
	QVariantList val;
	///Получить ОС последнего взаимодействия
	int get_os();
	///Получить КС последней передачи
	int get_cwd();

	template <class T>
	/**
	 * \brief Получить базовый обработчик сообщений на указанном подадресе.
	 * \param sub_adr - подадрес, на котором производится поиск обработчика сообщений
	 * \return умный указатель на объект-обработчик
	 * \remark В случае если обработчика на данном подадресе нет формируется исключительная ситуация.
	 */
	boost::shared_ptr<T> getDefaultListener(int sub_adr) const
	{
		DLIST::const_iterator itr = default_listeners.find(sub_adr);
		if(itr == default_listeners.end())
			throw std::exception("На данном подадресе данные не ожидаются");
		boost::shared_ptr<T> t_obj = boost::dynamic_pointer_cast<T,Listener>(itr->second);
		if (t_obj == boost::shared_ptr<T>())
			throw std::exception("Обработчик не задан");
		return t_obj;
	}

	template <class T>
	/**
	 * \brief Добавление базового обработчика сообщений
	 * \param chan - канал обмена
	 * \param sub_addr - подадрес, на котором регистрируется обработчик
	 * \param timeout - время ожидания сообщений
	 */
	boost::shared_ptr<T> addDefaultListener(CHANNELS chan, int sub_addr, int timeout)
	{
		return addDefaultListener(chan, sub_addr, boost::shared_ptr<T>(new T(timeout)));
	}
	template <class T>
	/**
	 * \brief Добавление базового обработчика сообщений
	 * \param chan - канал обмена
	 * \param sub_addr - подадрес, на котором регистрируется обработчик
	 * \param listener - обработчик сообщений
	 */
	boost::shared_ptr<T> addDefaultListener(CHANNELS chan, int sub_addr, boost::shared_ptr<T> listener)
	{
		OMNI_Abonent* abonent = getAbonent(chan, MKPA_ADDRESS);
		if(!abonent)
			throw std::exception((boost::format("Не найден абонент на канале %1% подадресе %2%") % chan % sub_addr).str().c_str());

		if(default_listeners.find(sub_addr) == default_listeners.end())
		{
			default_listeners[sub_addr] = listener;
			abonent->add_listener(sub_addr, default_listeners[sub_addr]);
		}
		else
			throw std::exception((boost::format("Данный подадрес %1% уже занят блокирующим слушателем") % sub_addr).str().c_str());

		return listener;
	}

private:
	
	/**
	 * \brief Установка канала для выдачи информации.
	 * \param _chan - новый канал обмена с контроллером
	 */ 
	void setSourceChannel(CHANNELS _chan);

private:
	bool auto_bus;
	QMap<int, int> mko_addresses;

	///Признак достоверности обмена
	bool exchange_flag;
	///Признак  работы по резервной линии
	bool reserve_chan;
	///ОС последнего обмена
	int exchange_OS;
	///КС последней передачи
	int omniMD_last_cwd;
	///целевой канал
	CHANNELS target_chan;
	///канал со связью с ЦБК
	CHANNELS source_chan;
	///выбраный оператором канал
	CHANNELS selected_chan;

	///Тип списка команд формата Ф4
	typedef std::map<QString, F4_COMMAND> FCOMMNADS;
	///Список команд Ф4
	FCOMMNADS f4_commands;
	///Тип списка обработчиков сообщений
	typedef std::map<int, boost::shared_ptr<Listener> > DLIST;
	///Список обработчиков сообщений
	DLIST default_listeners;

#ifdef TEST_ENV
public:
	///Непосредственная запись в абонент
	static bool WriteToAbonent_res;
	///Непосредственное чтение из абонента
	static bool ReadFromAbonent_res;
	///Непосредственная выдача команды Ф4
	static bool Execute_Command_res;
	///Запись в абонент через ТПО
	static bool WriteToAbonentAsAbonent_res;
	///Чтение из абонента через ТПО
	static bool ReadFromAbonentAsAbonent_res;
	///Выдача команды Ф4 через ТПО
	static bool Execute_CommandAsAbonent_res;
	///Тестирование ЦБК с помощью БТПО
	static bool BTPOTest_res;
	///Выдача директивы для ЦБК
	static bool sendTPODirective_res;
	///Выдача директивы с указанием готовых слов для 1-го и 2-го подадресов МКПА
	static bool SendDir_res;
	///Непосредственная выдача команды KS с данными SDN_
	static bool SendNep_res;
	///Анализ на признак Ф4
	static bool has_command_res;
	///Ожидание запуска СПО ЦБК
	static bool waitSPO_res;
	///Выдача команды с указанием КС и СД
	static bool TransCommand_res;
	static bool hasTPOConnected_res;
	static QVariantList test_val;
	static int last_cwd_res;
	static int test_exchange_os = 0xFF;
	class error
	{
	public:
		error(){}
		virtual void run() = 0;
	};
	static error* err;
	class noError : public OMNIBUSModuleDevice::error
	{
	public:
		noError(){}
		void run(){}
	};
	class throwError : public OMNIBUSModuleDevice::error
	{
	public:
		throwError(){}
		void run()
		{
			throw std::exception("тест");
		}
	};
#endif
};


#endif