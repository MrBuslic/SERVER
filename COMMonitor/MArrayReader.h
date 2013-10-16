#ifndef MARRAYREADER_H
#define MARRAYREADER_H

#include <map>
#include <tuple>
#include <string>

class MArrayReader
{
public:
	typedef std::tuple<int /*arrayID*/, int /*wordNum*/ > MessageInfo;

	void load(const std::string& xmlPath);
	const MessageInfo& getInfo(const unsigned short id);

private:
	typedef std::map<unsigned short /*msg id*/, MessageInfo> MessageMap;
	MessageMap ID;

	unsigned short msgIdToCode(const std::string& src);
};

#endif // MARRAYREADER_H
