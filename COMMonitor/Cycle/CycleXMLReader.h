#ifndef CYCLEXMLREADER_H
#define CYCLEXMLREADER_H

#include <string>

namespace BUCycle
{
	class Cyclogram;
	// Загрузка циклограммы из описания в XML-файле
	// При ошибке загрузки возвращает nullptr
	Cyclogram* Cyclogram_LoadFromFile(const std::string& fname);
}

#endif // CYCLEXMLREADER_H
