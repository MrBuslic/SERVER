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

class OMNIBUSModuleDevice : public QObject, public HWDevice, public OMNIBUS_INTERFACE
{
	Q_OBJECT
		friend class OMNIBUSModule;


public:
	static const int MKPA_ADDRESS = 1;

	OMNIBUSModuleDevice(char* _corenum);

	bool self_test();
	///Непосредственная запись в абонент
	bool WriteToAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN);
	///Непосредственное чтение из абонента
	bool ReadFromAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN_);
	///Непосредственная выдача команды Ф4
	bool F4Command(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);
	
	///Непосредственная выдача команды KS с данными SDN_
	bool SendKsSd(CHANNELS chan, int KS, const QList<QVariant>& SDN_);

	///Анализ на признак Ф4
	bool f4_flag(const QString& cmd, F4_COMMAND& f4_code);

	bool get_exchange_flag();
	
	const QVariantList& Data_Received() const;
	///Установка целевого канала
	void setTargetChannel(CHANNELS _chan);
	void clear_default_listeners();
	void setSelectedChannel(CHANNELS _chan);
	void set_os(int _os);
	void set_exchange_flag(bool _flag);

	void setLineC(bool _line);
	void setErrorOn(bool _dev);
	void setErrorType(std::string _name, int value, int count, int wordpos, int bitpos);
	void ForceController(CHANNELS chan);

	bool isOnReserveLine() const
	{
		return reserve_chan;
	}
	void setVoltage(int voltage, CHANNELS chan);

	CHANNELS getSourceChannel();
	CHANNELS getSelectedChannel();
	CHANNELS getTargetChannel();
	QVariantList val;

	int get_os();
	int get_cwd();

	template <class T>
	boost::shared_ptr<T> getDefaultListener(int sub_adr) const
	{
		DLIST::const_iterator itr = default_listeners.find(sub_adr);
		if(itr == default_listeners.end())
			throw std::exception("На данном подадресе данные не ожидаются");
		boost::shared_ptr<T> t_obj = boost::shared_dynamic_cast<T,Listener>(itr->second);
		if (t_obj == boost::shared_ptr<T>())
			throw std::exception("Обработчик не задан");
		return t_obj;
	}

	template <class T>
	boost::shared_ptr<T> addDefaultListener(CHANNELS chan, int sub_addr, int timeout)
	{
		return addDefaultListener(chan, sub_addr, boost::shared_ptr<T>(new T(timeout)));
	}
	template <class T>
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
	
	//в случае непосредственной выдачи эти каналы совпадают, но для выдачи через тпо могут отличаться
	///Установка канала для выдачи информации
	void setSourceChannel(CHANNELS _chan);

public slots:
	void timer_timeout()
	{
		time_ended = true;
	}
private:
	bool exchange_flag;

	bool reserve_chan;
	bool dev_flag;
	bool time_ended;

	int exchange_OS;
	int last_cwd;

	///целевой канал
	CHANNELS target_chan;
	///канал со связью с ЦБК
	CHANNELS source_chan;
	///выбраный оператором канал
	CHANNELS selected_chan;

	typedef std::map<QString, F4_COMMAND> FCOMMNADS;
	FCOMMNADS f4_commands;

	typedef std::map<int, boost::shared_ptr<Listener> > DLIST;
	DLIST default_listeners;

	QMutex time_mutex;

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
	static int test_exchange_os;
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