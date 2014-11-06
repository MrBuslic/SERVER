#pragma once
#include "hwmodule.h"
#include "frameReceiver.h"
#include "frameSettings.hpp"
#include <boost/thread.hpp>

class MKI_Err : public std::exception
{
public:

	MKI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

/**
*	\class FRAMEModuleDevice
*	\brief Класс для имитации кадра
*/
class MKIModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса FRAMEModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	MKIModuleDevice(ViRsrc _addr);
	~MKIModuleDevice(){}
	///Инициализация модуля кадра
	void init(){};
	void deinit(){};
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code)
	{
		char tmp[max_buf_size];
		throw MKI_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
	}
	int getFrameMKIHat()
	{
		return fp.getFrameMKIHat();
	}
	void startMKIListen();
	void startMKIReceiveFrames(const int& N, const QString& dirName);
	void stopMKIreceiveFrames();
	const QList<FrameInf>& getMKIReceiveFrames();
	void stopMKI();
	const ProcessFrameInf& getCBKInfDescriptor();
	QStringList getFrameFileNames();
	FrameTcpReceiver& getFrameReceiver();
	FrameTcpSender& getFrameSender();
	void setMode(const QString& mode);
	int getReceiveFramesCount();
	QString get_mode()
	{
		return frame_mode;
	}
	QList<int> Get_PAR_REZH();
	QVariantList getFrameData();
	void kpiSend();
	bool setFramesPath(const QString& new_path)
	{
		return ftr.setFramesPath(new_path);
	}
	QMutex mutex;
private:
	//boost::shared_ptr<boost::thread> exec_th;
	FrameParams fp;
	FrameParams::frameParmsMap fpm;
	FrameTcpReceiver ftr;
	FrameTcpSender fts;
	int frame_source;
	///Связь с модулем
	friend class MKIModule;
	static const int max_buf_size = 256;
	QString frame_mode;
};

/**
*	\class FRAMEModule
*	\brief Класс модуля кадра
*/
class MKIModule : public Dereferencer<MKIModuleDevice>
{
private:
	///Конструктор класса FRAMEModule
	MKIModule();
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
	friend struct Loki::CreateUsingNew<MKIModule>;
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices(){}
	/**
	*	\brief Создание зависимости
	*	\param dep_name - имя зависимого модуля
	*	\param dev_name - имя устройства в модуле для проставления зависимости
	*	\param _dev - указатель на зависимое устройство
	*
	*	\return Ссылка на текущий модуль
	*/
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "МКИ";
	}
	void setMode(QString _mode);
	void setModeParams(QList<int> _params);
};
SINGLETON_DEF(MKIModule);

