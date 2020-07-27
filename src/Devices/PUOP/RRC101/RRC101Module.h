#pragma once

#include "hwmodule.h"
#include "RRC001.h"

class CSerialPort;
typedef boost::shared_ptr<CSerialPort> CSerialPortPtr;

/*!
* \brief
* Класс исключений, генерируемых модулем компаратора
* 
*/
class RRC101_Err : public std::exception
{
public:
	/*!
	 * \brief
	 * Конструктор исключения
	 * 
	 * \param msg
	 * Описание возникшей ошибки
	 * 
	 * \param err_code
	 * Код ошибки, возвращённый драйвером
	 * 
	 */
	RRC101_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class RRC101ModuleDevice : public HWDevice
{
public:
	enum RRC101AccumMode
	{
		RRC101_AccumOn  = 'M',
		RRC101_AccumOff = 'm',
		RRC101_GetAccum = 'D'
	};
	typedef unsigned char AccumMode_t;

	RRC101ModuleDevice(char* addr); //const QString& addr

	bool SelfTest(QString& err_msg);
	bool Initialize();
	bool Deinitialize();
	///Инициализация устройства
	void init() override;
	///Деинициализация устройства
	void deinit() override;
	/**
	*	\brief Запрос последнего результата измерения
	*	
	* Ожидает резульата до 2 секунд, при таймауте генерируется исключение.
	*/	
	RRC001Result GetMeasure();
	void Clear();
	/**
	*	\brief Установка режима накопления
	*	
	*/
	void SetAccumMode(AccumMode_t mode);
	/**
	*	\brief Установка частотного режима компаратора
	*	
	*/	
	void SetFreqMode(RRC001_Freq mode);

	void EnsureConnection();

protected:
	bool _ReadFromPort();
private:
	CSerialPortPtr m_pPort;

	int            m_iLastPartialRead;
	char           m_RxBuf[RRC001Result::RAWSTRING_LENGTH];
	char		   tmp[255];
};

class RRC101Module : public Dereferencer<RRC101ModuleDevice>
{
private:
	RRC101Module();

public:
	void RenewDevices(){}
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "Ч7-1014";
	}

	static RRC101Module& Instance()
	{
		static RRC101Module inst;
		return inst;
	}
	RRC101Module(RRC101Module const&) = delete;
	RRC101Module& operator= (RRC101Module const&) = delete;
};
