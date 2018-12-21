#include "BU_TimeStamp.h"
#include "BU_DataTypes.hpp"

void BU_TimeStamp_Listener::Commit(const OMNI_msg::SPtr& mko_msg) 
{
	static_assert(BU_TIMESTAMP_WORD_COUNT >= 3, "Неверное число слов в метке времени СПО-БУ");

	if ((!mko_msg->receive) &&
		(mko_msg->addr == BU_TIMESTAMP_ADDR) && 
		(mko_msg->saddr == BU_TIMESTAMP_SADDR) && 
		(mko_msg->nWords == BU_TIMESTAMP_WORD_COUNT) &&
		(mko_msg->words.length() == BU_TIMESTAMP_WORD_COUNT))
	{
		pService->SetTimeStamp(mko_msg->words[0].toInt(),
			BU_Data::BUDate(mko_msg->words[2].toInt(), mko_msg->words[1].toInt()).toQDateTime());
		pService->SetBVData(mko_msg->raw_time_stamp, mko_msg->words[0].toInt(),
			BU_Data::BUDate(mko_msg->words[2].toInt(), mko_msg->words[1].toInt()).toQDateTime());
		QVariantList cbk_conf;
		cbk_conf.reserve(BU_TIMESTAMP_WORD_COUNT);
		std::copy(mko_msg->words.begin() + 3, mko_msg->words.end(), std::back_inserter(cbk_conf));
		pService->SetCBKConfig(cbk_conf);
	}
}
