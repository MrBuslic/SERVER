#ifndef BUDATALISTENER_HPP
#define BUDATALISTENER_HPP

#include "BaseListener.h"
#include "../BU_DataStructs.h"

#include <tuple>

class BU_MkoData_Listener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
public:
	explicit BU_MkoData_Listener(BU_Data::MkoArraysHolder* dataSrc);
	void Commit(const OMNI_msg& mko_msg);

	typedef std::tuple<
		BU_Data::DataArrayId /*ИД массива*/, 
		bool /*true - чтение, false - запись*/,
		int /*число полных сообщений*/, 
		int /*число слов в полном сообщении*/,
		int /*длина "хвоста"*/
	> BlockDescr;
	typedef std::map<int /*А + ПА*/, BlockDescr> BlocksDescrMap;

public:
	static BlocksDescrMap s_msgMap;

signals:
	void getTime(double* time);

private:
	QString ProcessCollectedBlock();

	QVariantList currentData;
	BU_Data::DataArrayId currentBlockType;
	int currentBlockPartIdx;

	BU_Data::MkoArraysHolder* pDataSrc;
};

#endif //BUDATALISTENER_HPP
