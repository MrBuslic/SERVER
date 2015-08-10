#ifndef MARRAYREADER_H
#define MARRAYREADER_H

#include <map>
#include <tuple>
#include <string>
#include <deque>
#include <iostream>
#include <boost/property_tree/ptree.hpp>

// Класс, содержащий описание форматов массивов
class MArrayReader
{
	static const int MAX_ARRAY_ID = 38;
	static const int MAX_ARRAY_MSG_LEN = 31;
	static const int MAX_ARRAY_MSGS = 136;
	static const int MAX_IDP_TYPE = 4;
	static const int MAX_IDP_NUM  = 0xFF;

public:
	// arrayID, msgNum, validWords
	typedef std::tuple<int, int, int> MessageInfo;
	typedef std::deque<const MessageInfo*> MessageInfoPtrDeque;

	// Загрузка описаний 
	template <class T>
	void load(T& origin);

	bool isLoaded() const;

	// Возвращает описание сообщения по его идентификатору. 
	// Если идентификатор не найден, кидает std::out_of_range
	const MessageInfo& getInfo(const unsigned short id) const;

	// Возвращает деку с описаниями всех сообщений, принадлежащих массиву
	// Результат отсортирован по номеру сообщения в массиве
	MessageInfoPtrDeque getMessagesForArray(const int arrayId) const;

	static unsigned short BuildMessageId(const unsigned char arrNum, 
		const unsigned char arrMsgNum);

	// Формирует название сообщения по его идентификатору.
	// Распознаёт форматы ИД и ИДП
	static std::string GetMessageName(const unsigned short id);

private:
	void parse_ptree(boost::property_tree::ptree& data);
	typedef std::map<unsigned short /*msg id*/, MessageInfo> MessageMap;
	MessageMap ID;

	unsigned short ID_nameToCode(const std::string& src);
	unsigned short IDP_nameToCode(const std::string& src);
};

#endif // MARRAYREADER_H
