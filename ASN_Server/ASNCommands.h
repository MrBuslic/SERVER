#ifndef ASNCOMMANDS_H
#define ASNCOMMANDS_H

#include <vector>

#include <boost/shared_ptr.hpp>
#include <boost/scoped_array.hpp>

#include <loki/TypeList.h>
#include <loki/HierarchyGenerators.h>


template<class ByteStaffer>
struct command
{
	explicit command(const unsigned char* cmd_start, unsigned int length) : data(new unsigned char[length])
	{
		memcpy(data.get(), cmd_start, 6);//копируем до данных

		int len = length - 6;

		ByteStaffer bs;
		for(int i = 6, j = 6; i < len + 6; ++i, ++j)
		{
			if((i + 1) < len && bs(cmd_start[j], cmd_start[j + 1]))
			{
				--len;
				data[i] = cmd_start[j++];
				continue;
			}
			
			data[i] = cmd_start[j];
		}
	}

	int get_ID() const
	{
		return data[1];
	}

	int get_Date() const
	{
		int res = get_hour() | get_min() << 8 | get_sec() << 16;
		return res;
	}
	int get_len() const
	{
		return data[2];
	}
	unsigned char get_hour() const
	{
		return data[3];
	}
	unsigned char get_min() const
	{
		return data[4];
	}
	unsigned char get_sec() const
	{
		return data[5];
	}
private:
	friend class InfoHolder;
	friend class PowerDirectiveHolder;
	friend class MKODataHolder;
//////
public:
	unsigned char* get_data() const
	{
		return &data[6];
	}
//////
//private:
	boost::scoped_array<unsigned char> data;
};

template <class ComparisionValue>
class Staffer
{
public:
	bool operator () (const ComparisionValue& v1, const ComparisionValue& v2)
	{
		return v1 == 0xA0 && v2 != 0x00;
	}
};

typedef Staffer<unsigned char> ASNStaffer;
typedef command<ASNStaffer> ASNCommand;

struct MakeFakeCommand
{
	MakeFakeCommand()
	{
		data[0] = 0xA0;
		std::fill(data + 1, data + 6, 0x00);
	}
	ASNCommand* operator() ()
	{
		return new ASNCommand(data, 6);
	}
private:
	unsigned char data[6];
};


class InfoHolder
{
public:
	InfoHolder(const ASNCommand& cmd) : command(cmd){}
	QString getTimeString() const
	{
		QString res("%1:%2:%3");
		return res.arg(command.get_hour(), 2, 10, QChar('0')).arg(command.get_min(), 2, 10, QChar('0')).arg(command.get_sec(), 2, 10, QChar('0'));
	}
	QString getStateString() const
	{
		QString res("%1/%2/%3");
		return res. arg(status    [(*command.get_data())        & 0x07].c_str()).
					arg(results   [((*command.get_data()) >> 3) & 0x03].c_str()).
					arg(conditions[((*command.get_data()) >> 5) & 0x03].c_str());
	}
private:
	const ASNCommand& command;
	static const std::string status[5];
	static const std::string results[3];
	static const std::string conditions[3];
};

class PowerDirectiveHolder
{
public:
	PowerDirectiveHolder(const ASNCommand& cmd) : command(cmd){}
	unsigned char getHalfComplect() const
	{
		return *command.get_data();
	}
private:
	const ASNCommand& command;
};

class MKODataHolder
{
public:
	MKODataHolder(const ASNCommand& cmd) : command(cmd){}
	unsigned char* begin() const
	{
		return command.get_data();
	}
	unsigned char* end() const
	{
		return command.get_data() + command.get_len();
	}

private:
	const ASNCommand& command;
};

template <class Base>
class BaseGenerator : public Base, public boost::noncopyable
{
};

class AnswerProducer
{
public:
	void GenerateAnswer(const ASNCommand& cmd, std::vector<unsigned char>* const buf) const
	{
		buf->clear();

		buf->push_back(0xA0);
		buf->push_back(cmd.get_ID());
		
		buf->push_back(3);

		int date = cmd.get_Date();
		unsigned char* ptr = (unsigned char*)&date;
		std::copy(ptr, ptr + 3, std::back_inserter(*buf));
	}
protected:
	~AnswerProducer(){};
};

void AddByte(std::vector<unsigned char>* const buf, unsigned char val);

class TimeMeasureProducer
{
public:
	void addTimeMeasurement(const LARGE_INTEGER& debug_start, std::vector<unsigned char>* const buf) const
	{
		LARGE_INTEGER tv,fr;
		QueryPerformanceCounter(&tv);
		QueryPerformanceFrequency(&fr);

		int s = static_cast<int>((tv.QuadPart - debug_start.QuadPart)/(double)fr.QuadPart * 1000);
		AddByte(buf, s >> 24);
		AddByte(buf, s >> 16);
		AddByte(buf, s >> 8);
		AddByte(buf, s >> 0);
	}
protected:
	~TimeMeasureProducer(){};
};

class DataProducer
{
public:
	void addData(unsigned char* data, int len, std::vector<unsigned char>* const buf) const
	{
		std::for_each(data, data + len, bl::bind(&AddByte, buf, bl::_1));
	}
protected:
	~DataProducer(){}
};

typedef Loki::GenScatterHierarchy<Loki::TL::MakeTypelist<AnswerProducer>::Result,										BaseGenerator>	SimpleAnswerGenerator;
typedef Loki::GenScatterHierarchy<Loki::TL::MakeTypelist<AnswerProducer , DataProducer>::Result,						BaseGenerator>	DataGenerator;
typedef Loki::GenScatterHierarchy<Loki::TL::MakeTypelist<AnswerProducer , TimeMeasureProducer>::Result,					BaseGenerator>	TimeGenerator;
typedef Loki::GenScatterHierarchy<Loki::TL::MakeTypelist<AnswerProducer , DataProducer, TimeMeasureProducer>::Result,	BaseGenerator>	DataAndTimeGenerator;

#endif