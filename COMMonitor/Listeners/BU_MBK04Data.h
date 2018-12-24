#ifndef BU_OKCOLLECTOR_HPP
#define BU_OKCOLLECTOR_HPP

#include "BaseListener.h"
#include "../BU_DataStructs.h"

#include <tuple>

class BU_MBK04Data_Exception : public std::runtime_error
{
public:
	explicit BU_MBK04Data_Exception(const char* descr) 
		: std::runtime_error(descr) {};
};

class BU_MBK04Data_Listener : public MonitorListenerInterface, 
	public MonitorServicesConsumer
{
public:
	BU_MBK04Data_Listener(BU_Data::MBK04ArraysHolder* _ptr,
		MonitorServicesInterface* _pService, MArrayReader* _pReader);

	// инициализация форматов массивов из файла конфигурации
	void loadConfig(const std::string& path);
	// инициализация форматов массивов из ресурсов
	void loadConfig();

	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }

private:
	static const int MBK04_Addr = 4;
	enum SubAddr
	{
		ADDR_NONE = 0,
		DATA_3 = 3, 
		DATA_4 = 4,
		CONTROL = 8
	};
	enum SubAddrFlags
	{
		FLAG_NONE = 0,
		FLAG_DATA_3 = 0x0001,
		FLAG_DATA_4 = 0x0080
	};

	static const unsigned short  M1_TimeStamp_ArrayId;
	// Обработка собранного фрагмента данных
	void ProcessDataBlock(const QVariantList& TxData);
	// выделяем из первого фрагмента сообщения М1 ТБВ для дальшейшей привязки массивов к нему
	void extractTimestamp(const QVariantList& fullBlock);

	MArrayReader* m_arrayDataHolder;
	BU_Data::MBK04ArraysHolder* m_mbk04Data;
	SubAddr LatestTx;
	// метка времени из последнего зафиксированного массива М1
	int timeAnchor;
};

#endif //TMPLLISTENER_HPP
