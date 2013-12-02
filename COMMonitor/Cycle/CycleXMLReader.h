#ifndef CYCLEXMLREADER_H
#define CYCLEXMLREADER_H

#include <string>

namespace BUCycle
{
	class Cyclogram;
	Cyclogram* Cyclogram_LoadFromFile(const std::string& fname);
}

#endif // CYCLEXMLREADER_H
