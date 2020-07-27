#pragma once
#pragma warning (push, 0) 

#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/format.hpp>
#include <Visa.h>
#include <QMap>
#include <QList>

#define NOT_VXI_SLOT 0xFF

#pragma warning (pop)

/**
 * \class VISA_Err
 * \brief Класс описатель ошибок VXI_Visa устройств
 */
class VISA_Err : public std::exception
{
public:

	VISA_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

/**
 * \class RMinit
 * \brief Класс взаимодействия с менеджером ресурсов VXI устройств
 *
 * Позволяет опрашивать шину VXI  и получать список подлюченных устройств.
 */
class RMinit : public boost::noncopyable
{
private:
	///Открытие сеанса связи с менеджером ресурсов
	RMinit()
	{
		//RMOpener op(&man_handler);
		fill_map();
	}
public:
	static RMinit& Instance()
	{
		static RMinit inst;
		return inst;
	}
	RMinit(RMinit const&) = delete;
	RMinit& operator= (RMinit const&) = delete;
	///Тип описания устройства
	typedef std::list<std::pair<std::string, int> > DEVS;
	///Тип таблицы устройств
	typedef std::map<int, DEVS > DEVICE_MAP;

	/** 
	 * \brief Функция поиска идентификатора устройства в таблице устройств 
	 * \param model_num - идентификатор устройства
	 * \return true - если идентификатор устройства не найден
	 */
	bool Empty(int model_num) const
	{
		return dev_map.find(model_num) == dev_map.end();
	}

	/**
	 * \brief Функция получения описателя устройства
	 * \param model_num - идентификатор устройства
	 * \return Описатель устройства с заданным идентификатором. Если Описатель не найден будет возникнет исключительная ситуация.
	 */
	const DEVS& GetDeviceDesc(int model_num) const
	{
		DEVICE_MAP::const_iterator itr = dev_map.find(model_num);
		if(itr == dev_map.end())
			throw std::exception((boost::format("Устройств с идентификатором 0x%X не найдено") % model_num).str().c_str());

		return itr->second;
	}
	///Функция опроса менеждера шиеы VXI и заполнение списка устройств
	void fill_map();
private:
	///Таблица опсиателей устройств шины VXI
	DEVICE_MAP dev_map;

	static RMinit& Instance()
	{
		static RMinit inst;
		return inst;
	}
	RMinit(RMinit const&) = delete;
	RMinit& operator= (RMinit const&) = delete;
};