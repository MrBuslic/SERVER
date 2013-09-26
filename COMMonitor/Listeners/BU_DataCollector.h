#ifndef BUDATALISTENER_HPP
#define BUDATALISTENER_HPP

#include "BaseListener.h"
#include <tuple>

class BU_DataCollector_Listener : public MonitorListenerInterface
{
public:
	enum DataArrayId
	{
		DATA_DUMMY,
		M1 = 1,
		M2, M3, M4, M5, M6, M7, M8, M9, M10, 
		M11, M12, M13, M14, M15, M16, M17, M18, M19, M20, 
		M21, M22, M23, M24, M25, M26, M27, M28,
		/*УКП*/
		UKP_VREMYA,
		UKP_NAVIG,
		UKP_ORIENT,
		UKP_KORR,
		UKP_MCI,
		UKP_UPR_INF,

		DATA_MAX
	};

	void Commit(const OMNI_msg& mko_msg);

	typedef std::tuple<
		//int /*адрес*/, 
		//int /*подадрес*/, 
		DataArrayId /*ИД массива*/, 
		bool /*true - чтение, false - запись*/,
		int /*число полных сообщений*/, 
		int /*число слов в полном сообщении*/,
		int /*длина "хвоста"*/
	> BlockDescr;
	typedef std::map<int /*А + ПА*/, BlockDescr> BlocksDescrMap;

	BU_DataCollector_Listener();

public:
	static BlocksDescrMap s_msgMap;

private:
	void ProcessCollectedBlock();

	QVariantList currentData;
	DataArrayId currentBlockType;
	int currentBlockPartIdx;
};

#endif //BUDATALISTENER_HPP
