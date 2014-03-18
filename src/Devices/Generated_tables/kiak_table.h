#pragma warning (push, 0)
#include <string>
#include <vector>
#include <map>
#include <boost/tuple/tuple.hpp>
#include <boost/assign/list_of.hpp>
#pragma warning (pop)

typedef std::vector<int> INT_VECT;

typedef std::vector<INT_VECT> INT_INT_VECT;

typedef boost::tuple<std::string, int/*АДР*/, int/*ПАДР*/, INT_VECT/*СД*/, 
		INT_VECT/*АДС_осн*/, INT_VECT/*МН8_осн*/, INT_VECT/*СД*/, INT_VECT/*МН8_осн*/, 
		int/*РКН, АИ, внутр*/> KIAK_COMMAND_PARAMS;
typedef std::map<int,  KIAK_COMMAND_PARAMS> KIAK_COMMANDS;

extern KIAK_COMMANDS kiak_commands;