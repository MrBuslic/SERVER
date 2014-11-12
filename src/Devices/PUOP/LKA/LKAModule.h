#pragma once

#include "OMNIBUSModule.h" //application.h
#include "MFSKModule.h"
#include "MDSModule.h"

enum LKA_MKO_SubAddr  // стр. 26 ч.2 РЭ ЛКА-6
{
	LKA_MU        = 0x11,
	LKA_MVKU      = 0x1D,
	LKA_MVMK      = 0x1C,
	LKA_MPVN      = 0x1A,
	LKA_VCHM_0    = 0x19,
	LKA_VCHM_1    = 0x18,
	LKA_VCHM_2    = 0x17,
	LKA_VCHM_3    = 0x16,
	LKA_VCHM_COMM = 0x15,

	LKA_LOOP      = 0x1E,
	LKA_AB_BASE   = 0x01,
};

enum e732TelemetryChan  // каналы МДС для снятия телеметрии
{
	telePP  = 17,
	teleGO  = 18,
	teleVPO = 19,
	teleVPR = 20,
	teleGR  = 21
};

enum eChan	// каналы МФСК для подачи управляющих воздействий на ЛКА
{
	On732M = 1,
	On732R = 2,

	Off732 = 3,

	Com732 = 6,

	Powp732 = 4,
	Powm732 = 5,

	On733M = 9,
	On733R = 10,

	Off733 = 11,

	Powp733 = 12,
	Powm733 = 13,

	Com733 = 14,
};

/**
*	\class LKA_Err
*	\brief Класс обработки ошибок ЛКА
*/
class LKA_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса LKA_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	LKA_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class LKAModuleDevice
*	\brief Класс устройства ЛКА
*/
class LKAModuleDevice : public QObject, public HWDevice
{
	Q_OBJECT
protected:
	unsigned char m_iAddr;
	static const int s_iLKA6NumModules = 6 + 3; // стр. 30 ч.2 РЭ ЛКА-6
	static const int s_iLKA5NumModules = 6; // TODO: check
	static const int tele_mask = 0x1F0000;
	boost::shared_ptr<MFSKModuleDevice> mfsk();
	
public:
	boost::shared_ptr<MDSModuleDevice> mds();
	QMap<QString, e732TelemetryChan> tele_chan_map;
	LKAModuleDevice(char* mko_addr) : m_iAddr (mko_addr[0]) 
	{
		wanted_list.insert("МДС32", boost::shared_ptr<HWDevice>());
		wanted_list.insert("МФСК24", boost::shared_ptr<HWDevice>());

		tele_chan_map["ПП"] = telePP;
		tele_chan_map["Г_О"] = teleGO;
		tele_chan_map["ВП_О"] = teleVPO;
		tele_chan_map["ВП_Р"] = teleVPR;
		tele_chan_map["Г_Р"] = teleGR;
	}
	bool switch_on(QString chan);
	bool switch_off();
	bool power_on();
	bool power_off();
	bool selfTest(QString msg);
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	unsigned int getTele();
	unsigned int get_Chan(const QString& chan) const
	{
		QMap<QString, e732TelemetryChan>::const_iterator itr = tele_chan_map.constFind(chan);
		if(itr == tele_chan_map.constEnd())
			throw std::exception(QString("Обращение к неизвестному индексу %1 в массиве tele_chan_map").arg(chan).toLocal8Bit());
		
		return *itr;
	}
	eChan chan1;
	eChan chan2;
	eChan comchan;
	eChan offchan;
	eChan powp;
	eChan powm;
};


/**
*	\class LKAModule
*	\brief Класс модуля ЛКА
*/
class LKAModule : public QObject, public Dereferencer<LKAModuleDevice>
{
	Q_OBJECT
private:
	///Конструктор класса LKAModule
	LKAModule();
	friend struct Loki::CreateUsingNew<LKAModule>;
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
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static	QString getNamePrefix()
	{
		return "ЛКА";
	}
};


SINGLETON_DEF(LKAModule);
