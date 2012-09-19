#pragma once
#include "hwmodule.h"

#pragma warning (push, 0)
#include <QTcpSocket>
#pragma warning (pop)
///Класс описывающий ошибки источника питания
class PS_Err : public std::exception
{
public:

	PS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class PSModuleDevice : public HWDevice
{
public:
	PSModuleDevice(char * _add_str, QString _addr, int _port);
	virtual void PS_ON();
	virtual void PS_OFF();
	virtual void PS_SET_VOLT(double _volt);
	virtual void PS_SET_CURR(double _curr);
	virtual double PS_GET_VOLT();
	virtual double PS_GET_CURR();
	virtual bool PS_IS_ON();
	virtual bool selfTest();
	QTcpSocket* getSocket()
	{
		return &ps_socket;
	}
#ifdef TEST_ENV
	static bool ps_is_on_res;
	static double ps_get_volt_res;
	static double ps_get_curr_res;
	static bool selftest_res;
#endif
private:
	QTcpSocket ps_socket;
	QString add_str;
	QString addr;
	int port;
};

class SorensenDevice : public PSModuleDevice
{
public:
	SorensenDevice(char * _addr);
};

class AgilentDevice : public PSModuleDevice
{
public:
	AgilentDevice(char * _addr);
};

class PSModule : public Dereferencer<PSModuleDevice>
{
private:
	PSModule();
	friend struct Loki::CreateUsingNew<PSModule>;
public:
	void PS_ON()
	{
		return (**this)->PS_ON();
	}
	void PS_OFF()
	{
		return (**this)->PS_OFF();
	}
	void PS_SET_VOLT(double _volt)
	{
		return (**this)->PS_SET_VOLT(_volt);
	}
	void PS_SET_CURR(double _curr)
	{
		return (**this)->PS_SET_CURR(_curr);
	}
	double PS_GET_VOLT()
	{
		return (**this)->PS_GET_VOLT();
	}
	double PS_GET_CURR()
	{
		return (**this)->PS_GET_CURR();
	}
	bool PS_IS_ON()
	{
		return (**this)->PS_IS_ON();
	}
	void RenewDevices();
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "ИП";
	}
	static QString ps_addr;
	static int ps_port;
	static QString ag_addr;
	static int ag_port;
};

SINGLETON_DEF(PSModule);