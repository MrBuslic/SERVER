#ifndef CYCLEXMLREADER_H
#define CYCLEXMLREADER_H

#include <string>
#include <qthread>

namespace BUCycle
{
	class Cyclogram;
	// Загрузка циклограммы из описания в XML-файле
	// При ошибке загрузки возвращает nullptr
	Cyclogram* Cyclogram_LoadFromFile(const std::string& fname, QThread* targetThread);
}

#endif // CYCLEXMLREADER_H
