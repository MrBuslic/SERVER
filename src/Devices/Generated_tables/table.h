#pragma warning (push, 0)
#include <string>
#include <vector>
#include <map>
#include <boost/tuple/tuple.hpp>
#include <boost/assign/list_of.hpp>
#pragma warning (pop)

///Тип списка слов для передачи с командой
typedef std::vector<std::string> DATA_WORDS;

///Тип записи таблицы команд
typedef boost::tuple<std::string, bool/*РКН*/, int/*АДР*/, int/*ПАДР*/, DATA_WORDS > TABLE_COMMAND_PARAMS;
///Тип таблицы команд
typedef std::map<std::string,  TABLE_COMMAND_PARAMS> KPI_COMMANDS;

extern KPI_COMMANDS kpi_commands;