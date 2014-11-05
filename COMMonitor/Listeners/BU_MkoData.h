#ifndef BUDATALISTENER_HPP
#define BUDATALISTENER_HPP

#include "BaseListener.h"
#include "../BU_DataStructs.h"
#include "../UKP/ukp_receiver.h"

#include <tuple>

class BU_MkoData_ArrayReceiver 
{
public:
	virtual ~BU_MkoData_ArrayReceiver() {};
	virtual void ProcessArray(BU_Data::DataArrayId arrType, const double& arrTime,
		const QVariantList& msgData) = 0;
};

// Листенер, собирающий массивы, проходящие по шине МКО
class BU_MkoData_Listener : public MonitorListenerInterface, public MonitorServicesConsumer
{
public:
	BU_MkoData_Listener(BU_Data::MkoArraysHolder* dataSrc,
		MonitorServicesInterface* _pService);
	void Commit(const OMNI_msg& mko_msg) override;
	bool IsFinished() const override { return false; }
	void RegisterListener(BU_MkoData_ArrayReceiver* pReceiver);

	typedef std::tuple<
		BU_Data::DataArrayId /*ИД массива*/, 
		bool /*true - чтение, false - запись*/,
		int /*число полных сообщений*/, 
		int /*число слов в полном сообщении*/,
		int /*длина "хвоста"*/
	> BlockDescr;
	typedef std::map<int /*А + ПА*/, BlockDescr> BlocksDescrMap;

	static BlocksDescrMap s_msgMap;

private:
	QList<BU_MkoData_ArrayReceiver*> receivers;
	QString ProcessCollectedBlock();

	// Хранит неоконченый фрагмент данных
	QVariantList currentData;
	// Тип массива, собираемого в настоящий момент
	BU_Data::DataArrayId currentBlockType;
	// Счётчик фрагментов массива
	int currentBlockPartIdx;

	BU_Data::MkoArraysHolder* pDataSrc;
};

#endif //BUDATALISTENER_HPP
