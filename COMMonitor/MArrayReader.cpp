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

template <class T>
void MArrayReader::load(T& origin)
{
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(origin, pt);
	parse_ptree(pt);
};

template void MArrayReader::load<std::string>(std::string& );
template void MArrayReader::load<std::stringstream>(std::stringstream& );

const MArrayReader::MessageInfo& MArrayReader::getInfo( const unsigned short id ) const
{
	MessageMap::const_iterator it = ID.find(id);
	if (it == ID.end())
		throw std::out_of_range("Неизвестный код идентификатора информации");

	return it->second;
}

MArrayReader::MessageInfoPtrDeque MArrayReader::getMessagesForArray( const int arrayId ) const
{
	MessageInfoPtrDeque ret;
	
	std::for_each(ID.begin(), ID.end(), [&ret,&arrayId](const MessageMap::value_type& it)
		{
			if (std::get<0>(it.second) == arrayId)
				ret.push_back(&(it.second));
		});

	std::sort(ret.begin(), ret.end(), [](const MessageInfo* a, const MessageInfo* b)
	{
		return (std::get<1>(*a) < std::get<1>(*b));
	});
	return ret;
}

bool MArrayReader::isLoaded() const
{
	return !ID.empty();
}

unsigned short MArrayReader::BuildMessageId(const unsigned char arrNum, 
	const unsigned char arrMsgNum) 
{
	return (arrNum << 8) | arrMsgNum;
}

std::string MArrayReader::GetMessageName(const unsigned short id)
{
	std::string ret;
	unsigned short addr = (id >> 11) & 0x1F;

	if (addr == 0)
	{
		unsigned short idpType = (id >> 8) & 0x7;
		unsigned short nMsg = id & 0x7F;
		ret = "IDP-" + boost::lexical_cast<std::string>(idpType) +\
			"." + boost::lexical_cast<std::string>(nMsg);
	}
	else
	{
		unsigned short saddr = (id >> 6) & 0x1F;
		unsigned short nRead = id & 0x3F;

		ret = "ID " + boost::lexical_cast<std::string>(addr) +\
			"." + boost::lexical_cast<std::string>(saddr) +\
			"." + boost::lexical_cast<std::string>(nRead);
	}
	return ret;
}


unsigned short MArrayReader::ID_nameToCode( const std::string& src )
{
	unsigned int arrNum, msgNum;
	std::vector<std::string> parts;
	parts.reserve(2);
	boost::split(parts, src, boost::is_any_of("."));
	if (parts.size() != 2)
		throw std::invalid_argument("Invalid XML data: malformed ID message");

	arrNum = boost::lexical_cast<unsigned int>(parts[0]);
	msgNum = boost::lexical_cast<unsigned int>(parts[1]);
	if ((arrNum > MAX_ARRAY_ID) || (msgNum > MAX_ARRAY_MSGS))
		throw std::invalid_argument("Invalid XML data: ID message out of range");

	return BuildMessageId(arrNum, msgNum);
}

unsigned short MArrayReader::IDP_nameToCode(const std::string& src)
{
	unsigned short msgtype, num;
	std::vector<std::string> parts;
	parts.reserve(2);
	boost::split(parts, src, boost::is_any_of("."));
	if (parts.size() != 2)
		throw std::invalid_argument("Invalid XML data: malformed IDP message");

	msgtype = boost::lexical_cast<unsigned short>(parts[0]);
	num = boost::lexical_cast<unsigned short>(parts[1]);
	if ((msgtype > MAX_IDP_TYPE) || (num > MAX_IDP_NUM))
		throw std::invalid_argument("Invalid XML data: IDP message out of range");

	return (msgtype << 8) | num;
}

void MArrayReader::parse_ptree(ptree& data)
{
	ID.clear();
	auto pi15descr = data.get_child("document.MODE"); // 1st node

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
			// если указан макс_ид, то потом до него добьём форматы, иначе считаем равным текущему
			int msgMaxIdx = messageNode.second.get_child("<xmlattr>.end_num", 
				empty_ptree()).get_value<int>(msgIdx);
			// число значащих слов данных в массиве
			int msgValueMax = messageNode.second.get_child("<xmlattr>.maxWord", 
				empty_ptree()).get_value<int>(0);
			// если не указано, то считаем 31 слово
			if (msgValueMax == 0)
				//throw std::invalid_argument("Invalid XML data: message data length not specified");
				msgValueMax = 31;

			if (msgValueMax > 31)
				throw std::invalid_argument(">31 words in message!");

			unsigned short startId;
			if (!msgType.compare("IDP"))
			{
				startId = IDP_nameToCode(msgID);
			}
			else if (!msgType.compare("ID")) // neither ID, nor IDP -> error
			{
				startId = ID_nameToCode(msgID);
			}
			else
				throw std::invalid_argument("Invalid XML data: unknown message type");

			//std::cout << "String id = '" << msgID << "', numID =" << std::hex << startId << std::dec << std::endl;
			//if (msgIdx != msgMaxIdx)
			//	std::cout << "Ranged @ " << msgID << " - " << msgMaxIdx << std::endl;
			//else
			//	std::cout << "Single @ " << msgID << std::endl;

			// для диапазона айди (если без рейнджа - то один раз)
			for (int i = msgIdx; i <= msgMaxIdx; ++i)
			{
				//std::cout << msgType << " " << msgID << " <-> " << GetMessageName(startId + (i-msgIdx)) << std::endl;
				// сообщения в ХМЛ нумеруются с 1, а нам нужны с 0
				ID[startId + (i-msgIdx)] = MessageInfo(arrayId, i - 1, msgValueMax);
			}
		}
	};
}
