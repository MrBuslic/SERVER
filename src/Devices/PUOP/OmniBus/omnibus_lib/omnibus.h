#ifndef OMNIBUSH
#define OMNIBUSH

#pragma warning (push, 0)
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>

#include <algorithm>
#include <functional>
#include <QtCore>
#pragma warning (pop)

#include "OMNI_controller.h"
#include "OMNI_abonent.h"
#include "OMNI_monitor.h"

#include "defines.h"

class OMNI_CORE_Error : public std::exception
{
public:
	OMNI_CORE_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	int code;
};

class OMNIBUS_INTERFACE
{
private:
	static const int LOG_SIZE = 1024;
private:
	///сеанс связи с утройством
	HCARD hCard;
	HCORE* cores;
	HCORE cur_core;

	typedef std::map<int, boost::shared_ptr<OMNI_Abonent> > ADDR_MAP;
	typedef std::map<int, ADDR_MAP> ABONENTS;
	typedef std::map<int, boost::shared_ptr<OMNI_Controller> > CONTROLLERS;
	typedef std::map<int, boost::shared_ptr<OMNI_Monitor> > MONITORS;

	ABONENTS abonents;
	CONTROLLERS controllers;
	MONITORS monitors;

	class CardReseter
	{
		public:
			CardReseter(OMNIBUS_INTERFACE* host) : host_(host)
			{
				host_->stopCore();
			}
			~CardReseter()
			{
				host_->startCore();
			}
		private:
			OMNIBUS_INTERFACE* host_;
	};

public:
	static int FormCmdWord(int adr, int sub_adr, int count_words, bool read_flag)
	{
		return BTI1553_ValPackCWD(adr, read_flag, sub_adr, count_words);//term t/r subadr word_count
	}
	/*!
	 * \brief Инициализация устройства.
	 *
	 * Попытка инициализации устройства с получением номера сеанса #hCard
	 * Инициализация ядра по его номеру
	 *	\example init_device(1, &core);
	 */
	OMNIBUS_INTERFACE(CARD_NUM card, CORE_NUM core);
	~OMNIBUS_INTERFACE();

	bool self_test();

	HCORE getCurCore()
	{
		return cur_core;
	}

	HCARD getCardDescriptor()
	{
		return hCard;
	}
	void setLine(bool base)
	{
		base_bus = base;
	}
	void setDeviation(bool with_deformation)
	{
		has_deformation = with_deformation;
	}

	void clear_objects()
	{
		abonents.clear();
		controllers.clear();
		monitors.clear();
	}
	std::string getErrMsg(int errval) const;

	OMNI_Abonent* addAbonent(CHANNELS channel, int addr, bool refresh_state = true);
	void removeAbonent(CHANNELS channel, int address, bool refresh_state = true);
	OMNI_Abonent* getAbonent(CHANNELS channel, int address) const;
	
	OMNI_Controller* addController(CHANNELS channel, bool refresh_state = true);
	void removeController(CHANNELS channel, bool refresh_state = true);
	OMNI_Controller* getController(CHANNELS channel) const;

	OMNI_Monitor* addMonitor(CHANNELS channel, bool refresh_state = true);
	void removeMonitor(CHANNELS channel, bool refresh_state = true);
	OMNI_Monitor* getMonitor(CHANNELS channel) const;
protected:	
	/*!
	 * \brief Запуск обработки ядра в текущей конфигурации
	 * Вызывается после конфигурирования каналов ядр как
	 * контроллеров шины или терминалов перед собственно
	 * обменом данными
	 * \param core_n - номер ядра
	 */
	void startCore();
	void stopCore();

	template <class T, class P>
	boost::shared_ptr<T>& insert_objects(const P& params);
	
	template <class T, class P>
	T* add(const P& params, bool refresh_state);

	template <class T, class P, class TMP>
	T* get(const P& params) const;

	template <class T, class P>
	T* get(const P& params) const;

private:
	bool base_bus;
	bool has_deformation;
	CHANNELS out_chan;
};

#endif
