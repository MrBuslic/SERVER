#pragma once
#include "hwmodule.h"
#include <QApplication>
#include <QThread>
#include "kiak_table.h"
#include "ADSModuleDevice.h"

/**
*	\class ADSModule
*	\brief Класс модуля устройств АДС
*/
class ADSModule : public QObject,  public Dereferencer<ADSModuleDevice>
{
	Q_OBJECT
protected:
	///Конструктор класса ADSModule
	ADSModule();
private:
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
	///Список зависимых устройств
	QMap<int,boost::shared_ptr<ADSModuleDevice> > dev_map;
	///Маска плюсовых каналов АДС1
	static const unsigned int ads1_plus_mask = 0xD3;//1,2,5(7,8) каналы
	///Маска минусовых каналов АДС1
	static const unsigned int ads1_minus_mask = 0x2C;//3,4,6 каналы
	///Маска плюсовых каналов АДС2
	static const unsigned int ads2_plus_mask = 0x00;
	///Маска минусовых каналов АДС2
	static const unsigned int ads2_minus_mask = 0x3F;//1,3,4,5,6(2) каналы
	static const unsigned int ads2_pyro_mask = 0xC0;//7,8 каналы
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices();
	///Установка связи между именем устройства и его номером
	void set_dev_num(int i, boost::shared_ptr<HWDevice> _dev);
	bool check_data_detail(INT_INT_VECT chans, int _ads_num);
	///Переключение на устройство с соответствующим номером
	boost::shared_ptr<ADSModuleDevice> switch_to_device(int num);
	///Установка логических уровней
	bool set_levels(double u0_plus, double u1_plus, double u0_minus, double u1_minus);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "АДС128";
	}
	void emitAIchanged()
	{
		emit AIchanged();
	}
	static ADSModule& Instance()
	{
		static ADSModule inst;
		return inst;
	}
	ADSModule(ADSModule const&) = delete;
	ADSModule& operator= (ADSModule const&) = delete;
signals:
	void AIchanged();
};
