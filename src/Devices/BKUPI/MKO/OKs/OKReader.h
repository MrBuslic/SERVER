#ifndef OKREADER_H
#define OKREADER_H

#include <QVariantList>

#include <string>
#include <map>
#include <vector>

#include <boost/tuple/tuple.hpp>
#include <boost/format.hpp>

#include <boost/bimap.hpp>

struct OK_CONSTANT
{
	OK_CONSTANT(unsigned int constant, const QString& const_name)
	{
		m_const = constant;
		name = const_name;
	}
	unsigned int m_const;//Константа для сверки
	QString name;//Соответствующее свойство
};

struct OKDATA
{
	OKDATA() {};
	OKDATA(unsigned short low_bit, unsigned short hi_bit, const QString& comment, 
		const std::vector<OK_CONSTANT>& data)
	{
		bits.first = low_bit;
		bits.second = hi_bit;
		full_comment = comment;
		conts = data;
	}
	std::pair<unsigned short, unsigned short> bits;//левая и правая граница разрядов
	QString full_comment;//Общий комментарий на группу разрядов
	std::vector<OK_CONSTANT> conts;//Возможные значения группы разрядов
};

typedef boost::tuple<
	int/*0 - адрес*/, int/*1 - подадрес*/, int/*2 - слово данных*/, 
	OKDATA /*3*/, 
	int /*4 - сообщение ЦБК*/, int /*5 - СД в сообщении ЦБК*/
> OKDesc;
typedef std::map<int/*номер*/, OKDesc> OKS;
typedef std::map<int/*номер*/, int/*устройство*/> OK_DEVS;
typedef std::map<QString, int> DEV_NAMES;
typedef QVector<const OKDesc *> OKS_TABLE;
typedef boost::bimap<int, QString> OK_NAME_MAPPING;
typedef std::map<int /*А + ПА*/, int /*макс номер слова*/> ADDR_WORDS_MAPPING;

class OKController
{
	static const int MAX_OK_UNWIND = 16;
public:
	const OKDesc* getDescByNom(int num)
	{
		try
		{
			return getDescByNomStrict(num);
		}
		catch (const std::exception&)
		{
			return guessDescByNom(num);
		}
	}

	const OKDesc* getDescByNomStrict(int num) const
	{
		OKS::const_iterator itr = oks.find(num);
		if(itr == oks.end())
			throw std::exception(QString("Обращение к несуществующему ОК %1")\
			.arg(num).toLocal8Bit());

		return &itr->second;
	}

	const OKDesc* guessDescByNom(int num)
	{
		OKS::const_iterator itr = dynamic_oks.find(num);
		if(itr != dynamic_oks.end())
			return &itr->second;

		// ищем и формируем новую запись про ОК
		const OKDesc* desc = nullptr;
		int tmpId = num - 1;
		for (; tmpId > num - MAX_OK_UNWIND; --tmpId)
		{
			try
			{
				desc = getDescByNomStrict(tmpId);
				break;
			}
			catch (const std::exception&)
			{
				// pass
			}
		}

		if (desc == nullptr)
			throw std::exception(QString("Обращение к несуществующему ОК %1"
			"(попытка подобрать однобитный не удалась)").arg(num).toLocal8Bit());
		
		int okOffset = (tmpId - num);

		OKDATA newDescData = desc->get<3>();
		
		int newOkBound = newDescData.bits.first - okOffset;
		newDescData.bits = std::make_pair(newOkBound, newOkBound);

		newDescData.full_comment = QString("автосгенерирован из векторного сигнала ОК %1")\
			.arg(num);

		dynamic_oks[num] = OKDesc(desc->get<0>(), desc->get<1>(), desc->get<2>(), 
			newDescData, desc->get<4>(), desc->get<5>());

		return &dynamic_oks.find(num)->second;
	}

	bool checkOkNumValid(const int okId) const
	{
		return (oks.find(okId) != oks.end());
	}
	
	void checkOKNumsValid(const QVariantList& OKS) const
	{
		QString msg = "";
		QVariantList::const_iterator nums_itr = OKS.constBegin();
		for(; nums_itr != OKS.constEnd(); ++nums_itr)
		{
			OKS::const_iterator itr = oks.find(nums_itr->toInt() & 0xFBFF/*Для очистки 10го бита ОКК*/); // HACKHACK: hedger: зачем это нужно?
			if(itr == oks.end())
				msg += QString("Недействительный номер ОК %1\r\n")\
				.arg(nums_itr->toInt());
		}
		if(msg != "")
			throw std::exception(msg.toLocal8Bit());
	}

	QString getOKName(int okNumber) const
	{
		auto it = ok2name.left.find(okNumber);
		if (it == ok2name.left.end())
			throw std::exception(QString("Недействительный номер ОК %1")\
			.arg(okNumber).toLocal8Bit());
		else if (it->second.startsWith("__"))
			throw std::exception(QString("Для ОК с номером %1 имя не предусмотрено")\
			.arg(okNumber).toLocal8Bit());

		return it->second;
	}

	int getOKNumber(const QString& name) const
	{
		auto it = ok2name.right.find(name);
		if (it == ok2name.right.end())
			throw std::exception(QString("Имя %1 отсутствует в таблице ОК")\
			.arg(name).toLocal8Bit());

		return it->second;
	}


	int getMaxWordNumber(const unsigned char addr, const unsigned char saddr)
	{
		auto it = addr_words.find(getAddrHash(addr, saddr));
		if (it == addr_words.end())
			return -1; // FIXME
			//throw std::exception(QString("Для А/ПА %1/%2 отсутствуют сигналы ОК")\
			//.arg(addr).arg(saddr).toLocal8Bit());

		return it->second;
	}

	int getDeviceID(const QString& devName)
	{
		auto it = dev_names.find(devName);
		if(it == dev_names.end())
			throw std::exception((QString("Не найдено описание устройства %1")\
			.arg(devName)).toLocal8Bit());

		return it->second;
	}

	int getOkDevice(const int ok_num)
	{
		auto it = OKController::ok_devs.find(ok_num);
		if(it != OKController::ok_devs.end())
			throw std::exception((QString("Не найден ОК %1")\
			.arg(ok_num)).toLocal8Bit());
		return it->second;

	}

protected:
	static int getAddrHash(const unsigned char addr, const unsigned char saddr)
	{
		return (addr << 8) | (saddr);
	}

	static OK_DEVS ok_devs;
	static DEV_NAMES dev_names;
	static OKS oks;
	static OKS dynamic_oks; // для ОКов, вычисляемых в рантайме в серединах векторов
	static OK_NAME_MAPPING ok2name;
	static ADDR_WORDS_MAPPING addr_words;
};

#endif