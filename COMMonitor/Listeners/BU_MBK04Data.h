#ifndef BU_OKCOLLECTOR_HPP
#define BU_OKCOLLECTOR_HPP

#include "BaseListener.h"
#include "../OKMonitor.h"

class BU_MBK04Data_Listener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
public:
	explicit BU_MBK04Data_Listener(BU_Data::MkoStateStorage* _ptr)
		: cbkData(_ptr), LatestTx(ADDR_NONE)
	{ }

	void Commit(const OMNI_msg& mko_msg) override;

signals:
	void getTime(double& time);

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

	void ProcessDataBlock();
	BU_Data::MkoStateStorage* cbkData;
	SubAddr LatestTx;
	QVariantList TxData;
};

#endif //TMPLLISTENER_HPP
