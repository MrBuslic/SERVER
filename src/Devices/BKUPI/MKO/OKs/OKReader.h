#ifndef OKREADER_H
#define OKREADER_H

#include <QVariantList>

#include <string>
#include <map>
#include <vector>

#include <boost/tuple/tuple.hpp>
#include <boost/format.hpp>

#include <boost/bimap.hpp>

class AB_BUSY : public std::exception
{
public:
	AB_BUSY(const char* msg) : std::exception(msg){}
};

struct OK_CONSTANT
{
	OK_CONSTANT(unsigned int constant, const std::string& const_name)
	{
		m_const = constant;
		name = const_name;
	}
	unsigned int m_const;//Константа для сверки
	std::string name;//Соответствующее свойство
};
struct OKDATA
{
	OKDATA() {};
	OKDATA(unsigned short low_bit, unsigned short hi_bit, const std::string& comment, const std::vector<OK_CONSTANT>& data)
	{
		bits.first = low_bit;
		bits.second = hi_bit;
		full_comment = comment;
		conts = data;
	}
	std::pair<unsigned short, unsigned short> bits;//левая и правая граница разрядов
	std::string full_comment;//Общий комментарий на группу разрядов
	std::vector<OK_CONSTANT> conts;//Возможные значения группы разрядов
};
typedef boost::tuple<
		int/*0 - адрес*/, int/*1 - подадрес*/, int/*2 - слово данных*/, 
		OKDATA /*3*/, 
		int /*4 - сообщение ЦБК*/, int /*5 - СД в сообщении ЦБК*/
	> OKDesc;

typedef std::map<int/*номер*/, OKDesc> OKS;
typedef std::map<int/*номер*/, int/*устройство*/> OK_Devs;
typedef std::map<QString, int> DEV_NAMES;
typedef QVector<const OKDesc *> OKS_TABLE;
typedef boost::bimap<int, QString> OK_NAME_MAPPING;

class OKController
{
public:
	const OKDesc* getDescByNom(int num) const
	{
		OKS::const_iterator itr = oks.find(num);
		if(itr == oks.end())
			throw std::exception(QString("Обращение к несуществующему ОК %1").arg(num).toLocal8Bit());

		return &itr->second;
	}
	
	void checkOKNumsValid(const QVariantList& OKS) const
	{
		QString msg = "";
		QVariantList::const_iterator nums_itr = OKS.constBegin();
		for(; nums_itr != OKS.constEnd(); ++nums_itr)
		{
			OKS::const_iterator itr = oks.find(nums_itr->toInt() & 0xFBFF/*Для очистки 10го бита ОКК*/);
			if(itr == oks.end())
				msg += QString("Недействительный номер ОК %1\r\n").arg(nums_itr->toInt());
		}
		if(msg != "")
			throw std::exception(msg.toLocal8Bit());
	}

	QString getOKName(int okNumber) const
	{
		auto it = ok2name.left.find(okNumber);
		if (it == ok2name.left.end())
			throw std::exception(QString("Недействительный номер ОК %1").arg(okNumber).toLocal8Bit());
		else if (it->second.startsWith("__"))
			throw std::exception(QString("Для ОК с номером %1 имя не предусмотрено").arg(okNumber).toLocal8Bit());

		return it->second;	
	}

	int getOKNumber(const QString& name) const
	{
		auto it = ok2name.right.find(name);
		if (it == ok2name.right.end())
			throw std::exception(QString("Имя %1 отсутствует в таблице ОК").arg(name).toLocal8Bit());

		return it->second;
	}

	static OK_Devs ok_devs;
	static DEV_NAMES dev_names;
private:
	static OKS oks;
	static OK_NAME_MAPPING ok2name;
};

#endif