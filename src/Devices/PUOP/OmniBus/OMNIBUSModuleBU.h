#pragma once

#include "OMNIBUSModuleDevice.h"

#pragma warning (push, 0)
#include "../../COMMonitor/monitor_rpc.h"
#include <QApplication>

#pragma warning (pop)

class HWModule;
class MApplication;

enum BU_CODES
{
	BU_SK = 0x40,
	BU_EMER = 0x03,
	BU_STOP = 0x80,
	BU_START = 0xA0
};

enum BU_PREFIXES
{
	PREFIX_VK_ZAP	= 0,
	PREFIX_VKO_ZAP	= 1,
	PREFIX_VK_STIR	= 2,
	PREFIX_SK		= 3
};

///Перечисление кодов СК СПО_БУ
enum SK_CODES
{
	SK_MCHT_AB			= 0x01,
	SK_MZAP_AB			= 0x02,
	SK_UST_BV			= 0x03,
	SK_ISHVVS			= 0x04,
	SK_ZAP_M			= 0x06,
	SK_UE_M				= 0x07,
	SK_UN_M				= 0x08, 

	SK_CHT_PZU			= 0x0F,
	SK_CHT_OZU			= 0x10,
	SK_CHT_M			= 0x11,
	SK_KU_F4			= 0x12,
	SK_VS_MCA			= 0x13,
	SK_REAL_MIP			= 0x14,
	SK_CHT_AB			= 0x15,
	SK_ZAP_CHKU			= 0x16,
	SK_UE_CHKU			= 0x17,
	SK_UN_CHKU			= 0x18,
	SK_ZAP_ABN			= 0x19,
	SK_ZAP_CHMBR		= 0x1A,
	SK_ZAP_CHMBO		= 0x1B,
	SK_ZAP_CHIS			= 0x1C,
	SK_RAZRESH_MIP		= 0x1D,
	SK_ZAPRET_MIP		= 0x1E,
	SK_OTKL_VM_CBK		= 0x1F,

	SK_ZAP_CHKO			= 0x3B,
	SK_ZAP_CHKD			= 0x3C,
	SK_ZAP_AB			= 0x3D,
	SK_MIP				= 0x3E,
	SK_ZAP_CHMP			= 0x3F,
	SK_UST_0_BV			= 0x40,
	SK_UST_UTC			= 0x41,

	SK_ZAP_CHMP_NEW		= 0x38,
	SK_UST_0_BV_NEW		= 0x39,
	SK_UST_UTC_NEW		= 0x3A
};

enum DON_CODES
{
	SK_KS   = 0x04,
	SK_IS   = 0x0F
};

struct AWAITED_MSG
{
	AWAITED_MSG() : flag(0), chan(-1), data() {}
	AWAITED_MSG(int _chan) : flag(0), chan(_chan), data() {}
	AWAITED_MSG(const AWAITED_MSG& _other) : flag(_other.flag), data(_other.data), chan(_other.chan) {}
	AWAITED_MSG& operator =(const AWAITED_MSG& _other)
	{
		flag = _other.flag;
		data = _other.data;
		chan = _other.chan;
		return *this;
	}
	int flag;
	int chan;
	QVariantList os;
	QVariantList data;
};

/** 
 * \class OMNIBUSModuleBU
 * \brief Класс управления взаимодействия с СПО-БУ
 */
class OMNIBUSModuleDeviceBU: public HWDevice
{
public:
	OMNIBUSModuleDeviceBU(ViRsrc _addr) : HWDevice(_addr) {}
	~OMNIBUSModuleDeviceBU(){}
	void init(){}
	void deinit(){}
	friend class OMNIBUSModuleBU;
};

class OMNIBUSModuleBU : public QObject, public Dereferencer<OMNIBUSModuleDeviceBU>
{
	Q_OBJECT

private:
	static const int OWN_ADDRESS = 1; // адрес МКПА на МКО
	///Инициализация объекта
	OMNIBUSModuleBU();
	///Монитор МКО
	std::shared_ptr<RPC_monitor_SLOT_Object> monitor;
	//HANDLE dataReceivedMutex;
	FOI_Interface* foi_handler;
	void send_word(unsigned int _data, DON_CODES don_code, int receive_words = 0, int wait_time = 5000);

	int type_ks;
	int code_ks;
	int data_ks;
	QMap<int, AWAITED_MSG> awaited_msgs;
	OMNIBUSModuleDevice* cur_dev;
	QMutex KS_found_mut;
public:
	static OMNIBUSModuleBU& Instance()
	{
		static OMNIBUSModuleBU inst;
		return inst;
	}
	OMNIBUSModuleBU(OMNIBUSModuleBU const&) = delete;
	OMNIBUSModuleBU& operator= (OMNIBUSModuleBU const&) = delete;
	///Перечисление подадресов используемых для взаимодействия с СПО БУ
	enum PORTS
	{
		TYPE_OUT = 1,///Выдача кода запроса в СПО
		TYPE_IN = 5,///Квитанция на код запроса от СПО
		CODE_OUT = 17,///Выдача кода донесения в СПО
		RESP_IN = 7,///Квитанция на код донесения от СПО
		DATA_OUT = 21,///Выдача данных команды в СПО
		DATA_IN = 4,///Прием данных от СПО
	};
	///Канал МКО по-умолчанию
	static const CHANNELS def_channel = CHANNEL_2;
	void set_awaited_ks(int KS, int chan = -1);
	void clear_awaited_ks(int KS);
	int get_awaited_msg(int KS, QVariantList& _data, int& _os);
public slots:
	void KSFound(int KS, int chan, QVariantList data, int os);
public:
	int getLine(int adr)
	{
		return cur_dev->auto_bus ? cur_dev->mko_addresses[adr] : cur_dev->getSelectedChannel();
	}
	void send_SK(unsigned int KS, QList<unsigned int> IS, int receive_words = 0, int wait_time = 5000);
	void send_command(BU_CODES code, int wait_time = 5000);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "OmniBusBoxBU";
	}
	/**
	 * \brief Установить формирователь запросов прерывания
	 * \param _foi_handler - объект - формирователь прерыванию для контроллера
	 */
	void setInterrupter(FOI_Interface* _foi_handler)
	{
		foi_handler = _foi_handler;
	}
	/**
	 * Получить указатель на монитор
	 */
	//const commonLib::MonAppl* get_Monitor() const
	//{
	//	return monitor;
	//}
	/**
	 * Обновить информацию менеджера VISA об устройстве.
	 */
	void RenewDevices();
	/**
	 * \brief Получить базового абонента
	 * \param chan канал МКО, на котором располагается базовый клиент
	 */
	OMNI_Abonent* getDefaultAbonent(CHANNELS chan) const;
	/**
	 * \brief Процедура самотестирования
	 * \param device - символьное обозначение устройства
	 */
	bool selfTest(const QString& device);
	bool setMonitor(std::shared_ptr<RPC_monitor_SLOT_Object> _monitor)
	{
		monitor = _monitor;
		return _monitor->is_connected();
	}
	void setDevice(OMNIBUSModuleDevice* _dev)
	{
		cur_dev = _dev;
	}
	/*!
	 * \brief Выполнение команды из списка команд (см. Прил 4)
	 * \param IMYA - имя команды
	 * \param SDN_ZNACHENIEN_ - параметры команды
	 * \param tpo - флаг, true значение которого определяет способ выполнения команды через ТТПО
	 */
//	void ExecuteFromList(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool tpo);

#ifdef TEST_ENV
	static bool selfTest_res;
	static bool send_command_res;
	static bool send_command_res_SD;
	static bool Apply_command_res;
	static bool hasTPOConnected_res;
#endif

};
typedef OMNIBUSModuleBU SOMNIBUSModuleBU;
