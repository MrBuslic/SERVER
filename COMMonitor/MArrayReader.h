#ifndef MARRAYREADER_H
#define MARRAYREADER_H

#include <map>
#include <tuple>
#include <string>
#include <deque>
#include <iostream>
#include <boost/property_tree/ptree.hpp>

//  ласс, содержащий описание форматов массивов
class MArrayReader
{
public:
	typedef std::tuple<int /*arrayID*/, int /*msgNum*/, int /*validWords*/> MessageInfo;
	typedef std::deque<const MessageInfo*> MessageInfoPtrDeque;

	void load(const std::string& xmlPath);
	void load(std::istream& stream);
	bool isLoaded() const;

	const MessageInfo& getInfo(const unsigned short id) const;
	MessageInfoPtrDeque getMessagesForArray(const int arrayId) const;

	static unsigned short BuildMessageId(const unsigned char addr, 
		const unsigned char saddr, const unsigned char nRead);
	static std::string GetMessageName(const unsigned short id);

private:
	void parse_ptree(boost::property_tree::ptree& data);
	typedef std::map<unsigned short /*msg id*/, MessageInfo> MessageMap;
	MessageMap ID;

	unsigned short ID_nameToCode(const std::string& src);
	unsigned short IDP_nameToCode(const std::string& src);
};

#endif // MARRAYREADER_H
