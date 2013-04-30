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
	///Конструктор класса KPRDModule
	KPRDModule()
	{
		AddDevice<KPRDModuleDevice>("КПРД", "0");
		mbk2_ant["МНА1_минус_У"] = MNA1_MINUS_U;
		mbk2_ant["МНА1_плюс_У"] = MNA1_PLUS_U;
		mbk2_ant["МНА2_минус_У"] = MNA2_MINUS_U;
		mbk2_ant["МНА2_плюс_У"] = MNA2_PLUS_U;
		
		kpi_freq["ОМ"] = VERY_LOW;
		kpi_freq["М"] = LOW;
		kpi_freq["Н"] = MID;
		kpi_freq["Б"] = FAST;
		kpi_freq["ОБ"] = VERY_FAST;

		kpi_length["Н"] = 256;
		kpi_length["У"] = 192;
		kpi_length["К"] = 64;

		kpi_sync_code["НИС"] = NIS;
		kpi_sync_code["НКР"] = NKR;
		kpi_sync_code["НКП"] = NKP;
		kpi_sync_code["НКЛ"] = NKL;
		kpi_sync_code["НВС"] = NVS;
		kpi_sync_code["ОТС"] = OTS;
		kpi_sync_code["ОШ_КС_КЛ"] = KS_KL;

		kpi_kpi_code["НИС"] = NIS_K;
		kpi_kpi_code["НК"] = NK_K;
		kpi_kpi_code["НПР"] = NPR_K;
		kpi_kpi_code["КПИ_ДО_СП"] = KPI_B_SP;
		kpi_kpi_code["КПИ2_ДО_КПИ1"] = KPI2_B_KPI1;
		kpi_kpi_code["НКР"] = NKR_K;

	}
	bool KPRDModule::make_schbk(const QString& com_chan_mnem);
	friend struct Loki::CreateUsingNew<KPRDModule>;
	///Соответствия названий антенн номерам каналов ОЛС
	QMap<QString, OLS2_CHANNELS> mbk2_ant;
	///Соответствия названий частот выдачи сигналов их значениям
	QMap<QString, OLS2_SPEED> kpi_freq;
	///Соответствие названий длин КПИ их значениям
	QMap<QString, int> kpi_length;
	///Соответствие названий кодов синхронизации их значениям
	QMap<QString, KPI_SYNC_CODE> kpi_sync_code;
	///Соответствие кодов КПИ их значениям
	QMap<QString, KPI_KPI_CODE> kpi_kpi_code;

	///Обработчик КПИ и ПУПСОВ через МКО
	boost::shared_ptr<OmnibusKPI> omnibusKPI;
	///СЧБК
	unsigned int schbk;
public:
	/**
	*	\brief Передача указателя на OMNIBUSModule
	*	\param omni - указатель на OMNIBUSModule
	*/
	void setTransport(OMNIBUSModule* omni)
	{
		omnibusKPI = boost::shared_ptr<OmnibusKPI>(new OmnibusKPI(omni));
	}
	/**
	*	\brief Получение кода синхронизации по имени
	*	\param SOM - имя кода синхронизации
	*	\return - значение кода синхронизации
	*/
	KPI_SYNC_CODE getKPI_SYNC_code(const QString& SOM) const
	{
		QMap<QString, KPI_SYNC_CODE>::const_iterator itr = kpi_sync_code.constFind(SOM);
		if(itr == kpi_sync_code.constEnd())
			throw std::exception("Неверное наименование режима");
		return *itr;
	}
	/**
	*	\brief Получение кода КПИ по имени
	*	\param SOM - имя кода КПИ
	*	\return - значение кода КПИ
	*/
	KPI_KPI_CODE getKPI_kpi_code(const QString& SOM) const
	{
		QMap<QString, KPI_KPI_CODE>::const_iterator itr = kpi_kpi_code.constFind(SOM);
		if(itr == kpi_kpi_code.constEnd())
			throw std::exception("Неверное наименование режима");
		return *itr;
	}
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
	static QString getNamePrefix()
	{
		return "КПРД";
	}
	///Заглушка обновления списка устройств
	void RenewDevices(){}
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
	*	\brief Установка длины КПИ
	*	\param _length - длина КПИ
	*	\return Признак успешности операции
	*/
	bool set_kpi_length(QString _length);
	/**
	*	\brief Установка НР
	*	\param _nr - НР
	*/
	void set_nr(unsigned char _nr)
	{
		(**this)->kpi.nr = _nr;
	}
	/**
	*	\brief Установка НКЛ
	*	\param _nkl - НКЛ
	*/
	void set_nkl(unsigned char _nkl)
	{
		(**this)->kpi.nkl = _nkl;
	}
	/**
	*	\brief Установка НКП
	*	\param _nkp - НКП
	*/
	void set_nkp(unsigned char _nkp)
	{
		(**this)->kpi.nkp = _nkp;
	}

	void set_pause_cycles(int _pause_cycles)
	{
		(**this)->kpi.pause_cycles = _pause_cycles;
	}
	/**
	*	\brief Установка НВС
	*	\param _nvs - НВС
	*/
	void set_nvs(unsigned char _nvs)
	{
		(**this)->kpi.nvs = _nvs;
	}
	/**
	*	\brief Установка СЧЗК
	*	\param s1 - 1-е 2 байта СЧЗК
	*	\param s2 - 2-е 2 байта СЧЗК
	*	\param s3 - 3-и 2 байта СЧЗК
	*	\param s4 - 4-е 2 байта СЧЗК
	*	\param s5 - 5-е 2 байта СЧЗК
	*/
	void set_schzk(unsigned short s1, unsigned short s2, unsigned short s3, unsigned short s4, unsigned short s5)
	{
		unsigned short tmp_arr[5];
		tmp_arr[0] = s1;
		tmp_arr[1] = s2;
		tmp_arr[2] = s3;
		tmp_arr[3] = s4;
		tmp_arr[4] = s5;
		memcpy((**this)->kpi.schzk, tmp_arr, 10);
	}
	/**
	*	\brief Установка НК
	*	\param _nk - НК
	*/
	void set_nk(int _nk)
	{
		(**this)->kpi.nk = _nk;
	}
	/////////////////////////////
	/**
	*	\brief Получение НР
	*	\return НР
	*/
	unsigned char get_nr()
	{
		return (**this)->kpi.nr;
	}
	/**
	*	\brief Получение НКЛ
	*	\return НКЛ
	*/
	unsigned char get_nkl()
	{
		return (**this)->kpi.nkl;
	}
	/**
	*	\brief Получение НКП
	*	\return НКП
	*/
	unsigned char get_nkp()
	{
		return (**this)->kpi.nkp;
	}
	/**
	*	\brief Получение НВС
	*	\return НВС
	*/
	unsigned char get_nvs()
	{
		return (**this)->kpi.nvs;
	}
	/**
	*	\brief Получение НК
	*	\return НК
	*/
	int get_nk()
	{
		return (**this)->kpi.nk;
	}
	/**
	*	\brief Получение длины КПИ
	*	\return Текущая длина КПИ
	*/
	char* get_len()
	{
		return (**this)->kpi.len;
	}
	/**
	*	\brief Получение скорости передачи КПИ
	*	\return Скорость передачи КПИ
	*/
	char* get_speed()
	{
		return (**this)->kpi.speed;
	}
	///////////////////////////////
	/**
	*	\brief Запуск синхронизации
	*	\param com_chan_mnem - имя режима синхронизации
	*	\return  Признак успешности операции
	*/
	bool vch_sync(QString com_chan_mnem);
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
	bool vch_kpi1(unsigned int _word, bool _si);
	/**
	*	\brief Передача КПИ2
	*	\param _word - данные КПИ
	*	\param _si - признак специального искажения
	*	\param mkpi2 - признак слова КПИ
	*	\return  Признак успешности операции
	*/
	bool vch_kpi2(unsigned int _word, int mkpi2, bool _si = false);
	/**
	*	\brief Передача РКН
	*	\param _word - данные КПИ
	*	\return  Признак успешности операции
	*/
	bool vch_rkn(unsigned int _word);
	/**
	*	\brief Передача КПИ2 при динамическом изменении мощности
	*	\param _incr - 
	*	\param _word - данные КПИ
	*	\param mkpi2 - признак слова КПИ
	*	\return  Признак успешности операции
	*/
	bool vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2);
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
};
SINGLETON_DEF(KPRDModule);