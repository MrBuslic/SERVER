#ifndef BU_OKCOLLECTOR_HPP
#define BU_OKCOLLECTOR_HPP

#include "BaseListener.h"
#include "../DataSnapshot.h"
#include "../MArrayReader.h"

#include <tuple>

class BU_MBK04Data_Listener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
public:
	explicit BU_MBK04Data_Listener(BU_Data::MkoStateStorage* _ptr);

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

	typedef std::tuple<
		BU_Data::DataArrayId /*»ƒ массива*/, 
		int /*число полных сообщений*/, 
		int /*число слов в полном сообщении*/,
		int /*длина "хвоста"*/
	> BlockDescr;

	MArrayReader m_arrayDataHolder;

};

#endif //TMPLLISTENER_HPP
