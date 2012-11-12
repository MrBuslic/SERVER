#include <string>
#include <vector>
#include <Pko_LKA2.h>

#include <boost/property_tree/ptree.hpp>
namespace bpt = boost::property_tree;

class RomTask
{
	struct BlockInfo
	{
		std::string descr, filename;
		size_t fileOffset, size, memAddr, memDest;

		BlockInfo(const bpt::ptree& node);
	};

	struct SectorInfo
	{
		std::string descr;
		size_t memAddr;

		SectorInfo(const bpt::ptree& node);
	};

public:
	enum LkaVM
	{
		LKA_VM_0 = (1 << 0),
		LKA_VM_1 = (1 << 1),
		LKA_VM_2 = (1 << 2),
		LKA_VM_3 = (1 << 3),
		LKA_VM_ALL = LKA_VM_0 | LKA_VM_1 | LKA_VM_2 | LKA_VM_3,
	};

	RomTask(CPkoLKA2* pLka, const std::string& fname);

	void Perform(LkaVM vm); // битовая маска с машинами

protected:
	void _Perform(int vmid); // id - номер одной машины
	CPkoLKA2* lka;

	std::vector<SectorInfo> sectors;
	std::vector<BlockInfo>  blocks;

	void RegInit();
};