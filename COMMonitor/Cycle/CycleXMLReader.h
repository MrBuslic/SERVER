#ifndef CYCLEXMLREADER_H
#define CYCLEXMLREADER_H

#include <string>
#include <qthread>
#include <memory>

namespace BUCycle
{
	class Cyclogram;
	// Загрузка циклограммы из описания в XML-файле
	// При ошибке загрузки возвращает nullptr
	std::unique_ptr<Cyclogram> Cyclogram_LoadFromFile(const std::string& fname, QThread* targetThread);
}

#endif // CYCLEXMLREADER_H
