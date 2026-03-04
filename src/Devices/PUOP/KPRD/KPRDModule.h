#pragma once
#include "KPRDModuleDevice.h"

#include "OmnibusKPI.h"
/**
*	\class KPRDModule
*	\brief Класс модуля КПРД
*/
class KPRDModule : public Dereferencer<KPRDModuleDevice>
{
private:
	bool rezh;
	///Конструктор класса KPRDModule
	KPRDModule();
	bool KPRDModule::make_schbk(const QString& com_chan_mnem);

	///Обработчик КПИ и ПУПСОВ через МКО
	boost::shared_ptr<OmnibusKPI> omnibusKPI;
	///СЧБК
	unsigned int schbk;
public:
	static KPRDModule& Instance()
	{
		static KPRDModule inst;
		return inst;
	}
	KPRDModule(KPRDModule const&) = delete;
	KPRDModule& operator= (KPRDModule const&) = delete;
	bool getRezh();
#ifndef MBK02_SERVER
	/**
	*	\brief Передача указателя на OMNIBUSModule
	*	\param omni - указатель на OMNIBUSModule
	*/
	void setTransport(OMNIBUSModule* omni);
#endif
	/**
	*	\brief Получение кода синхронизации по имени
	*	\param SOM - имя кода синхронизации
	*	\return - значение кода синхронизации
	*/
	KPI_SYNC_CODE getKPI_SYNC_code(const QString& SOM) const;
	/**
	*	\brief Получение кода КПИ по имени
	*	\param SOM - имя кода КПИ
	*	\return - значение кода КПИ
	*/
	KPI_KPI_CODE getKPI_kpi_code(const QString& SOM) const;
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
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix();
	///Заглушка обновления списка устройств
	void RenewDevices();
	/**
	*	\brief Установка мощности
	*	\param _power - значение мощности
	*	\return Признак успешности операции
	*/
	bool set_kprd_power(int _power);
	/**
	*	\brief Переключение антенны
	*	\param ANT - имя антенны
	*	\return Признак успешности операции
	*/
	bool toggle_ant(QString ANT);
	/**
	*	\brief Установка частоты КПРД
	*	\param code_0 - частота кода "0"
	*	\param code_1 - частота кода "1"
	*	\param code_p - частота кода "П"
	*	\return Признак успешности операции
	*/
	bool set_kprd_freq(int code_0, int code_1, int code_p);
	/**
	*	\brief Установка частоты выдачи КПИ
	*	\param _freq - частота выдачи КПИ
	*	\return Признак успешности операции
	*/
	bool set_kpi_freq(QString _freq);

	/**
	*	\brief Установка НР
	*	\param _nr - НР
	*/
	void set_nr(unsigned char _nr);

	void set_mode(bool _mode);
	bool get_mode();
	/**
	*	\brief Установка НКЛ
	*	\param _nkl - НКЛ
	*/
	void set_nkl(unsigned char _nkl);
	/**
	*	\brief Установка НКП
	*	\param _nkp - НКП
	*/
	void set_nkp(unsigned char _nkp);

	void set_pause_cycles(int _pause_cycles);
	/**
	*	\brief Установка НВС
	*	\param _nvs - НВС
	*/
	void set_nvs(unsigned char _nvs);
	/**
	*	\brief Установка СЧЗК
	*	\param s1 - 1-е 2 байта СЧЗК
	*	\param s2 - 2-е 2 байта СЧЗК
	*	\param s3 - 3-и 2 байта СЧЗК
	*	\param s4 - 4-е 2 байта СЧЗК
	*	\param s5 - 5-е 2 байта СЧЗК
	*/
	void set_schzk(unsigned short s1, unsigned short s2, unsigned short s3, unsigned short s4, unsigned short s5);
	/**
	*	\brief Установка НК
	*	\param _nk - НК
	*/
	void set_nk(int _nk);
	/////////////////////////////
	/**
	*	\brief Получение НР
	*	\return НР
	*/
	unsigned char get_nr();
	/**
	*	\brief Получение НКЛ
	*	\return НКЛ
	*/
	unsigned char get_nkl();
	/**
	*	\brief Получение НКП
	*	\return НКП
	*/
	unsigned char get_nkp();
	/**
	*	\brief Получение НВС
	*	\return НВС
	*/
	unsigned char get_nvs();
	/**
	*	\brief Получение НК
	*	\return НК
	*/
	int get_nk();
	/**
	*	\brief Получение длины КПИ
	*	\return Текущая длина КПИ
	*/
	QString get_len();
	/**
	*	\brief Получение скорости передачи КПИ
	*	\return Скорость передачи КПИ
	*/
	QString get_speed();
	///////////////////////////////
	/**
	*	\brief Запуск синхронизации
	*	\param com_chan_mnem - имя режима синхронизации
	*	\return  Признак успешности операции
	*/
	bool vch_sync(QString com_chan_mnem, bool kontrol_mko = true);
	bool vch_sync_without_KPI(QString com_chan_mnem);
	/**
	*	\brief Запуск автосинхронизации
	*	\param com_chan_mnem - имя режима синхронизации
	*	\param k - признак использования ответов ТПО
	*	\return  Признак успешности операции
	*/
	bool vch_autosync(QString com_chan_mnem, int k);
	/**
	*	\brief Посылка сообщения через КПРД
	*	\param MESSAGE - данные сообщения
	*	\param Kvit - ПУПС, полученный через ТПО
	*	\param SCHBK - СЧБК
	*/
	void send_message(BYTE *MESSAGE, BYTE *Kvit, BYTE **SCHBK);
	/**
	*	\brief Передача КПИ1
	*	\param _word - данные КПИ
	*	\param _si - признак специального искажения
	*	\return  Признак успешности операции
	*/
	bool vch_kpi1(unsigned int _word, QString vid, bool _si, bool kontrol_mko = true);
	/**
	*	\brief Передача КПИ2
	*	\param _word - данные КПИ
	*	\param _si - признак специального искажения
	*	\param mkpi2 - признак слова КПИ
	*	\return  Признак успешности операции
	*/
	bool vch_kpi2(unsigned int _word, int mkpi2, bool _si = false, bool kontrol_mko = true);
	/**
	*	\brief Передача РКН
	*	\param _word - данные КПИ
	*	\return  Признак успешности операции
	*/
	bool vch_rkn(unsigned int _word, int rkn_type);
	/**
	*	\brief Передача КПИ2 при динамическом изменении мощности
	*	\param _incr - 
	*	\param _word - данные КПИ
	*	\param mkpi2 - признак слова КПИ
	*	\return  Признак успешности операции
	*/
	bool vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2);

	void vch_kpi_din(bool _incr, int _kprd);
	/**
	*	\brief Получение ПУПС
	*	\return ПУПС последней операции через КПРД
	*/
	int getPUPS();
	/**
	*	\brief Получение КПИ
	*	\return КПИ последней операции через КПРД
	*/
	QVariantList getKPI();
	/**
	*	\brief Получение СЧБК
	*	\return СЧБК последней операции через КПРД
	*/
	unsigned int getSCHBK();
	/**
	*	\brief Установка СЧБК
	*	\param _schbk - СЧБК последней операции через КПРД
	*/
	void setSCHBK(unsigned int _schbk);
	bool set_kpi_length(QString _length);
};
