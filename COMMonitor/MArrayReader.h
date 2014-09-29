#ifndef MARRAYREADER_H
#define MARRAYREADER_H

#include <map>
#include <tuple>
#include <string>
#include <deque>

//  ласс, содержащий описание форматов массивов
class MArrayReader
{
public:
	typedef std::tuple<int /*arrayID*/, int /*msgNum*/, int /*validWords*/> MessageInfo;
	typedef std::deque<const MessageInfo*> MessageInfoPtrDeque;

	void load(const std::string& xmlPath);
	bool isLoaded() const;

	const MessageInfo& getInfo(const unsigned short id) const;
	MessageInfoPtrDeque getMessagesForArray(const int arrayId) const;

private:
	typedef std::map<unsigned short /*msg id*/, MessageInfo> MessageMap;
	MessageMap ID;

	unsigned short msgIdToCode(const std::string& src);
};

#endif // MARRAYREADER_H
