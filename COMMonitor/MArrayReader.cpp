#include "MArrayReader.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/foreach.hpp>
#include <boost/algorithm/string.hpp>

using boost::property_tree::ptree;

static const ptree& empty_ptree()
{
	static ptree t;
	return t;
}

void MArrayReader::load(const std::string& xmlPath)
{
	ID.clear();

	ptree T;
	read_xml(xmlPath, T);

	auto pi15descr = T.get_child("document.MODE"); // 1st node

	BOOST_FOREACH(const ptree::value_type & arrayNode, pi15descr)
	{
		const ptree & attributes = arrayNode.second.get_child("<xmlattr>", empty_ptree());
		if (attributes.size() == 0)
			continue;
		int arrayId = attributes.get_child("num").get_value<int>();
		//std::cout << f.first << ":" << arrayId << "\n";

		BOOST_FOREACH(const ptree::value_type &messageNode, arrayNode.second)
		{
			if (messageNode.first.compare("MSG"))
				continue;

			std::string msgType = messageNode.second.get_child("<xmlattr>.type").data();
			std::string msgID = messageNode.second.get_child("<xmlattr>.ind").data();
			int msgIdx = messageNode.second.get_child("<xmlattr>.num").get_value<int>();
			int msgMaxIdx = messageNode.second.get_child("<xmlattr>.end_num", empty_ptree()).get_value<int>(msgIdx);

			if (!msgType.compare("IDP"))
			{
				msgID = std::string("0.") + msgID;
			}
			else if (msgType.compare("ID")) // neither ID, nor IDP -> error
				throw std::invalid_argument("Invalid XML data: unknown message type");

			unsigned short startId = msgIdToCode(msgID);
			//if (msgIdx != msgMaxIdx)
			//	std::cout << "Ranged @ " << msgID << " - " << msgMaxIdx << std::endl;
			//else
			//	std::cout << "Single @ " << msgID << std::endl;
			for (int i = msgIdx; i <= msgMaxIdx; ++i)
			{
				ID[startId + (i-msgIdx)] = std::make_tuple(arrayId, msgIdx);
			}
		}
	};
}

unsigned short MArrayReader::msgIdToCode( const std::string& src )
{
	unsigned int addr, saddr, num;
	std::vector<std::string> parts;
	parts.reserve(3);
	boost::split(parts, src, boost::is_any_of("."));
	if (parts.size() != 3)
		throw std::invalid_argument("Invalid XML data: malformed message ID");

	addr = boost::lexical_cast<unsigned int>(parts[0]);
	saddr = boost::lexical_cast<unsigned int>(parts[1]);
	num = boost::lexical_cast<unsigned int>(parts[2]);
	if ((addr > 31) || (saddr > 31) || (num > 63))
		throw std::invalid_argument("Invalid XML data: message ID out of range");

	return (addr << 11) | (saddr << 8) | num;
}

const MArrayReader::MessageInfo& MArrayReader::getInfo( const unsigned short id )
{
	MessageMap::const_iterator it = ID.find(id);
	if (it == ID.end())
		throw std::out_of_range("Invalid MessageID");

	return it->second;
}