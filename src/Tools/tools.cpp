#include <QDateTime>
#include "BU_DataTypes.hpp"
#include <map>
#include <boost/assign.hpp>

int decode_utc(QDateTime _utc)
{
	BU_Data::BUDate tmp(_utc);
	return ((tmp.word0() << 16) | (tmp.word1()));
}

int ResolveCommand(QString name)
{
	static const std::map<QString, int> nameMap = boost::assign::map_list_of
		("ДА_СЧЗК",	0x3)
		("НЕТ_СЧЗК", 0x2)
		("ДА_КПИ",	 0x1)
		("НЕТ_КПИ",	0x0);
	
	auto res = nameMap.find(name);
	if (res == nameMap.end())
		throw std::invalid_argument("Не найдено имя квитанции");
	
	return res->second;
};