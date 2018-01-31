#ifndef OKREADER_H
#define OKREADER_H

#include <QVariantList>

#include <string>
#include <map>
#include <vector>

#include <boost/tuple/tuple.hpp>
#include <boost/format.hpp>

#include <boost/bimap.hpp>
#include <boost/bimap/multiset_of.hpp>

struct OK_CONSTANT
{
	OK_CONSTANT(unsigned int constant, const QString& const_name);
	unsigned int m_const;//Константа для сверки
	QString name;//Соответствующее свойство
};

struct OKDATA
{
	OKDATA() {};
	OKDATA(unsigned short low_bit, unsigned short hi_bit, const QString& comment, 
		const std::vector<OK_CONSTANT>& data);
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
typedef boost::bimap<int, boost::bimaps::multiset_of<QString> > OK_NAME_MAPPING;
typedef std::map<int /*А + ПА*/, int /*макс номер слова*/> ADDR_WORDS_MAPPING;
typedef std::map<int /*сообщение + номер СД*/, 
	int /*хэш назначения - чтение/а/па/сд*/> M4_WORD_MAPPING;

class OKController
{
	// максимальное число бит, на которое выполняется поиск 
	// существующего сигнала ОК в обратном направлении
	static const int MAX_OK_UNWIND = 16; 
public:
	static const int MAX_SADDR_WORDS = 32; // максимальное число СД в подадресе

	const OKDesc* getDescByNom(int num);
	const OKDesc* getDescByNomStrict(int num) const;
	const OKDesc* guessDescByNom(int num);

	void checkOKNumsValid(const QVariantList& OKS) const;
	QString getOKName(int okNumber) const;
	int getOKNumber(const QString& name) const;
	int getMaxWordNumber(const unsigned char addr, const unsigned char saddr) const;
	int getDeviceID(const QString& devName) const;
	int getOkDevice(const int ok_num) const;

	// кодирует данные о положении ОКа в хэш. Номер СД <= 32, тж. принимает номер прохода
	static int encodeAddrPassData(const unsigned char pass, const unsigned char addr, 
		const unsigned char sAddr, const unsigned char wordNum);
	// аналогично, но принимает номер сд, который может быть больше 32, и вычисляет номер прохода
	static int encodeAddrData(const unsigned char addr, 
		const unsigned char sAddr, const unsigned short wordNum);
	static inline int encodeCbkMsgHash(const unsigned char msg, 
		const unsigned char wordNum)
	{
		return (msg << 8) | (wordNum);
	}
	int getHashForDescr(const OKDesc* descr);
	
	int getM4MessagePartInfo(int msgNum, int wordNum);

	bool checkOkNumValid(const int okId) const
	{
		return (oks.find(okId) != oks.end());
	}

protected:
	static OK_DEVS ok_devs;
	static DEV_NAMES dev_names;
	static OKS oks;
	static OKS dynamic_oks; // для ОКов, вычисляемых в рантайме в серединах векторов
	static OK_NAME_MAPPING ok2name;
	static ADDR_WORDS_MAPPING addr_words;
	static M4_WORD_MAPPING m4_words;
};

#endif