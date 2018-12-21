#include "PUPS_732.h"
#include "BU_DataTypes.hpp"

void PUPS_732_Listener::Commit(const OMNI_msg::SPtr& mko_msg) 
{
	if (((mko_msg->addr == PUPS_732_ADDR) && 
		(mko_msg->saddr == PUPS_732_SADDR)) && 
		(mko_msg->nWords >= PUPS_732_WORD_COUNT) &&
		(mko_msg->words.length() >= PUPS_732_WORD_COUNT) &&
		(mko_msg->receive))
	{
		pService->SetNewPUPS(mko_msg->words[PUPS_732_WORD_COUNT-1].toInt() & 0x1F);
	}
}
