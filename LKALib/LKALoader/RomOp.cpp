#include "stdafx.h"

#include "RomOp.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>
#include <boost/assign.hpp>
#include <boost/lexical_cast.hpp>

#include "LKA_Defs.h"

template <typename ElemT>
struct HexTo {
	ElemT value;
	operator ElemT() const {return value;}
	friend std::istream& operator>>(std::istream& in, HexTo& out) {
		in >> std::hex >> out.value;
		return in;
	}
};

RomTask::BlockInfo::BlockInfo(const bpt::ptree& node)
{
	descr      = node.get("Description", "");
	filename   = node.get("Image", "");
	fileOffset = node.get<HexTo<size_t> >("FileOffset");
	size       = node.get<HexTo<size_t> >("Size");
	memAddr    = node.get<HexTo<size_t> >("MemAddress");
	memDest    = node.get<HexTo<size_t> >("Destination");
	printf("BlockInfo: %s, %s; %x, %x, %x, %x\n",
		descr.c_str(), filename.c_str(), fileOffset, size, memDest, memAddr);
}

RomTask::SectorInfo::SectorInfo(const bpt::ptree& node)
{
	descr   = node.get("Description", "");
	memAddr = node.get<HexTo<size_t> >("Address");
	printf("SectorInfo: %s, %x\n", descr.c_str(), memAddr);
}

RomTask::RomTask(CPkoLKA2* pLka, const std::string& fname) : lka(pLka)
{
	bpt::ptree pt;
	bpt::read_xml(fname.c_str(), pt); // can throw
	int version = pt.get("LKARomLayout.Version", 0);
	printf("Version: %i\n", version);

	BOOST_FOREACH(const bpt::ptree::value_type &v,
		pt.get_child("LKARomLayout.SectorsToErase"))
	{
		sectors.push_back(SectorInfo(v.second));
	}

	BOOST_FOREACH(const bpt::ptree::value_type &v,
		pt.get_child("LKARomLayout.BlocksToWrite"))
	{
		blocks.push_back(BlockInfo(v.second));
	}
}

void RomTask::Perform(LkaVM vm)
{
	std::vector<int> vmIds;
	if (vm & LKA_VM_0)
		vmIds.push_back(0);
	if (vm & LKA_VM_1)
		vmIds.push_back(1);
	if (vm & LKA_VM_2)
		vmIds.push_back(2);
	if (vm & LKA_VM_3)
		vmIds.push_back(3);
	BOOST_FOREACH(int id, vmIds)
	{
		_Perform(id);
	}
}

void RomTask::_Perform(int vmid)
{
	lka->switchVM(vmid);
	lka->pkoONCE(true);
	lka->pkoWatchDog(false);

	printf("TASK: %i sectors to erase; %i blocks to write\n", sectors.size(), blocks.size());
	if (!sectors.empty())
	{
		RegInit();
		if (sectors[0].memAddr == 0)
		{
			lka->WriteA32("WMF128K8ChipErase.a32");
			lka->pkoWriteWord(lka->s2f(_Contact), 0x0);
			lka->pkoONCE(false);
			lka->WaitLoop(false);
			lka->pkoONCE(true);
		}
		else
		{
			lka->WriteA32("WMF128K8SectorErase.a32");
			lka->pkoWriteWord(lka->s2f(_Contact), 0x0);
			lka->pkoONCE(false);

			BOOST_FOREACH(const SectorInfo &sect, sectors)
			{
				printf("Erasing sector %s @ 0x%X\n", sect.descr.c_str(), sect.memAddr);
				lka->pkoWriteDWord(lka->s2f(_From), sect.memAddr);
				lka->pkoWriteWord(lka->s2f(_Contact), TYPDIR_GOP);
				lka->WaitLoop(false);
				Sleep(2000);
			}
			lka->pkoONCE(true);
		}
	}

	if (!blocks.empty())
	{
		printf("Loading image blocks to memory\n");
		BOOST_FOREACH(const BlockInfo &block, blocks)
		{
			printf("Loading block %s\n", block.descr.c_str());
			lka->WriteFileRange(block.filename.c_str(), 
				lka->s2f(block.memDest), block.fileOffset, block.size);
			Sleep(2000);
		}

		RegInit();
		lka->WriteA32("WMF128K8Write.a32");
		//lka->pkoWriteWord(lka->s2f(_Contact), 0x0);
		lka->pkoONCE(false);
		lka->pkoWriteWord(lka->s2f(_Contact), 0x0);

		printf("Writing image blocks to ROM\n");
		BOOST_FOREACH(const BlockInfo &block, blocks)
		{
			lka->pkoWriteDWord(lka->s2f(_From), block.memAddr);
			lka->pkoWriteDWord(lka->s2f(_To), block.memDest);
			lka->pkoWriteWord(lka->s2f(_Size), block.size);
			lka->pkoWriteWord(lka->s2f(_Contact), TYPDIR_GOP);
			lka->WaitLoop(true);
			Sleep(2000);
		}
	}
}

void RomTask::RegInit()
{
	lka->pkoWriteByte(lka->s2f(0x3FF0), 0x44);                  // set /1c *0x3FF0=0x44
	lka->pkoWriteByte(lka->s2f(0x3FF2), 0x40);                  // set /1c *0x3FF2=0x40
	lka->pkoWriteByte(lka->s2f(0x3FF4), 0x41);                  // set /1c *0x3FF4=0x41
	lka->pkoWriteByte(lka->s2f(0x3FF6), 0x45);                  // set /1c *0x3FF6=0x45
}
