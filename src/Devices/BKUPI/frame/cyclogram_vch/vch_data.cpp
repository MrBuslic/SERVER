#include "vch_data.h"
#include "qstringlist.h"
#include <bitset>

QRegExp MDataChecker::include_val_rx("[\\[\\]]");

int MDataChecker::first_col_size = 15;
int MDataChecker::data_col_size = 30;

QString BitsInf::getDesc() const
{
	if(desc.isEmpty())
		return (start_bit - end_bit) ? QString("биты с %1 по %2").arg(start_bit).arg(end_bit) : QString("бит №").arg(start_bit);

	return  desc;
}
	
void BitsInf::addDefVal(WORD val, QString description)
{
	def_vals.insert(val, description);
}

void BitsInf::addBitMask(WORD mask_val, QString description) 
{
	masks.insert(mask_val, description);
}

BYTE BitsInf::getEndBit() const
{
	return end_bit;
}

BYTE BitsInf::getStartBit() const
{
	return start_bit;
}

void BitsInf::setTimeFlag(bool flag)
{
	is_time = flag;
}

void WordInf::addBitsInf(BYTE start_bit, BitsInf bits_inf)
{
	bits_map.insert(start_bit, bits_inf);
}

QMap<BYTE, BitsInf> WordInf::getBitsMap() const
{
	return bits_map;
}
	
void WordInf::setDesc(QString _desc)
{
	desc = _desc;
}

void WordInf::setNum(BYTE _num)
{
	num = _num;
}

QString WordInf::getDesc() const
{
	return desc;
}

int WordInf::getFlags() const
{
	return flags;
}

void WordInf::setType(WordInf::TYPES par_type)
{
	type = par_type;
}

WordInf::TYPES WordInf::getType() const 
{
	return type;
}


void MArray::addWordInf(WORD num, WordInf word_inf)//Номер слова
{
	words_map.insert(num, word_inf);
}

QString MArray::getName() const
{
	return name;
}

QString MArray::getDesc() const
{
	return desc;
}

WordInf::TYPES MArray::getWordType(int num) const
{
	if(!words_map.contains(num))
		return WordInf::WORD_TYPE;

	return words_map.value(num).getType();
}

int MArray::getWordFlags(int num) const
{
	if(!words_map.contains(num))
		return 0;

	return words_map.value(num).getFlags();
}

QString MArray::compare(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, 
				ERR_TYPE& err_type, bool only_words) const
{
	typedef MDataChecker MDC;
	err_type = SUC;
	QString ret_str = "";

	for(auto itr(et_map.begin()), end(et_map.end()); itr != end; ++itr)
	{
		int key = itr.key();

		if(!m_map.contains(key))
		{
			ret_str += QString("\n\tОшибка нет данных слова %1").arg(key + 1);
			err_type = ABSENT_MSG;
			continue;
		}

		WORD word = m_map.value(key);
		QString str = "";
		if(!only_words && words_map.contains(key))
		{
			WordInf word_inf = words_map.value(key);

			auto cur_type = word_inf.getType();

			switch(word_inf.getType())
			{
				case WordInf::UTC_TYPE :
					str = MDC::checkUTC(m_map, itr.value(), key, word_inf);
				break;
				case WordInf::BV_TYPE :
					str = MDC::checkBV(m_map, itr.value(), key, word_inf);
				break;
				case WordInf::FLOAT_TYPE :
					str = MDC::checkRealVal<float>(m_map, itr.value(), cur_type, key, word_inf.getDesc());
				break;
				case WordInf::DOUBLE_TYPE :
					str = MDC::checkRealVal<double>(m_map, itr.value(), cur_type, key, word_inf.getDesc());
				break;
				case WordInf::WORD_TYPE :
				default :
				{
					int flags = word_inf.getFlags();
					if(flags & WordInf::DOUBLE_WORD)
					{
						MDC::WORD_ORDER order = (flags & WordInf::SHIFT_WORDS) ?  MDC::REVERSE : MDC::DIRECT;
						str = MDC::checkWord<int>(m_map, itr.value(), key, word_inf, order);
					}
					else
						str = MDC::checkWord<WORD>(m_map, itr.value(), key, word_inf);
				}
			};
		}
		else
		{
			WordInf word_inf;
			if(words_map.contains(key))
				word_inf = words_map.value(key); 
			else
				word_inf.setDesc("Нет описания слова");

			str = MDC::checkWord<WORD>(m_map, itr.value(), key, word_inf);
		}
		if(!str.isEmpty())
			ret_str += str;
	}
	if((err_type == SUC) && !ret_str.isEmpty())
		err_type = NOT_EQUAL;

	if(!ret_str.isEmpty())
		MDataChecker::addSepTableStr(ret_str, '_');

	return ret_str;
}

void MDataChecker::addSepTableStr(QString& str, QChar h_sep, QChar v_sep)
{
	str += QString("\n\t%1%2").arg(v_sep).arg(QString().fill(h_sep, first_col_size));
	str +=	v_sep + QString().fill(h_sep, data_col_size);
	str +=	v_sep + QString().fill(h_sep, data_col_size);
	str +=	v_sep + QString().fill(h_sep, data_col_size * 2);
}

void MDataChecker::addTableStrData(QString& str, QString& num_str, QString& val, 
										QString& et, const QString& desc)
{
	num_str += QString().fill(' ', first_col_size - num_str.count());
	val += QString().fill(' ', data_col_size - val.count());
	et += QString().fill(' ', data_col_size - et.count());

	str += QString("\n\t|%1|%2|%3|%4").arg(num_str).arg(val).arg(et).arg(desc);
}

void MDataChecker::createTableHeader(QString& str)
{
	QString num_str = "№", val = "Действ. знач.", et = "Эталон";
	num_str += QString().fill(' ', first_col_size - num_str.count());
	val += QString().fill(' ', data_col_size - val.count());
	et += QString().fill(' ', data_col_size - et.count());
	str += QString("\n\t|%1|%2|%3|Описание\n\t").arg(num_str).arg(val).arg(et);
}

