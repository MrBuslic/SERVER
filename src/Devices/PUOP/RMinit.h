#pragma once
#pragma warning (push, 0) 

#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/format.hpp>
#include <Visa.h>
#include <QMap>
#include <QList>

#define NOT_VXI_SLOT 0xFF

#pragma warning (pop)

#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;


class VISA_Err : public std::exception
{
public:

	VISA_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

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
	typedef std::list<std::pair<std::string, int> > DEVS;
	typedef std::map<int, DEVS > DEVICE_MAP;

	bool Empty(int model_num) const
	{
		return dev_map.find(model_num) == dev_map.end();
	}

	const DEVS& GetDeviceDesc(int model_num) const
	{
		DEVICE_MAP::const_iterator itr = dev_map.find(model_num);
		if(itr == dev_map.end())
			throw std::exception((boost::format("Устройств с идентификатором 0x%X не найдено") % model_num).str().c_str());

		return itr->second;
	}
	///Заполнение списка устройств
	void fill_map();
private:
	DEVICE_MAP dev_map;

	friend struct Loki::CreateUsingNew<RMinit>;
};

SINGLETON_DEF(RMinit);
