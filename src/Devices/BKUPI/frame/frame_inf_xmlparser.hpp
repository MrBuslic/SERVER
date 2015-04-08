#ifndef FRAME_INF_PARSER_HPP
#define FRAME_INF_PARSER_HPP

#include <atlbase.h> // Includes CComVariant and CComBSTR.
#include <bitset>
#include <tuple>
#include <ResManager.h>

#pragma warning (push, 0)
#include <QVariant>
#include <QString>
#include <QMap>
#include <QXmlStreamReader>
#include "qstringlist.h"
#include <qdatetime.h>
#include "mchi_descriptor.hpp"
#pragma warning (pop)

class BitsInf
{
public:
	BitsInf(BYTE startBit=0, BYTE endBit=0, QString _desc="", double _dim = 0, QString _abbr ="")  
		: start_bit(startBit), end_bit(endBit), desc(_desc), dim(_dim), abbr(_abbr)
	{
	}
	QString getDesc() const
	{
		if(desc.isEmpty())
			return (start_bit - end_bit) ? QString("биты с %1 по %2").arg(start_bit).arg(end_bit) : QString("бит №").arg(start_bit);

		return  desc;
	}
	template<typename T>
	QString getValDesc(T value) const
	{
		const BYTE size = sizeof(T) * 8;
		BYTE left_shift =  (size - end_bit - 1);
		value = (value <<  left_shift);
		value = (value >> (start_bit + left_shift));

		QMap<QString, int> time_map;
		time_map.insert("с", 1);
		time_map.insert("мин", 60);
		time_map.insert("ч", 1440);
		/*for(auto itr(masks.begin()), end(masks.end()); itr!=end; ++itr)
			if(!(itr.key() ^ value))
				return itr.value();*/

		if(is_time && time_map.contains(abbr))
			return QTime(0,0,0,0).addSecs(int(value* time_map[abbr] * dim)).toString("hh:mm:ss");

		if(def_vals.contains(value))
			return def_vals.value(value);
		
		if(dim)
			return QString("%1 %2").arg(value * dim).arg(abbr);

		return QString("0x%1").arg(value, sizeof(T), 16, QChar('0'));
	}
	void addDefVal(WORD val, QString description)
	{
		def_vals.insert(val, description);
	}
	void addBitMask(WORD mask_val, QString description) 
	{
		masks.insert(mask_val, description);
	}
	BYTE getEndBit() const
	{
		return end_bit;
	}
	BYTE getStartBit() const
	{
		return start_bit;
	}
	void setTimeFlag(bool flag)
	{
		is_time = flag;
	}
private:
	bool is_time;
	QMap<WORD, QString> masks;
	BYTE start_bit;
	BYTE end_bit;
	double dim;
	QString abbr;
	QString desc;
	QMap<DWORD, QString> def_vals;
};

class WordInf
{
public:
	WordInf(BYTE _num = 0, QString _desc="", int word_flags = 0) 
	: num(_num), desc(_desc), flags(word_flags), type(WordInf::WORD_TYPE) 
	{
	}
	enum FLAGS {DOUBLE_WORD = 1, SHIFT_WORDS= 2};
	enum TYPES {DOUBLE_TYPE = 0, FLOAT_TYPE, WORD_TYPE, UTC_TYPE, BV_TYPE};
	typedef QMap<BYTE, std::tuple<BYTE, BYTE, BYTE> > FriendInfo;
	void addBitsInf(BYTE start_bit, BitsInf bits_inf)
	{
		bits_map.insert(start_bit, bits_inf);
	}
	QMap<BYTE, BitsInf> getBitsMap() const
	{
		return bits_map;
	}
	template <typename T>
	union convert_ints
	{
		static const int DATA_LEN = sizeof(T) / 2;
		explicit convert_ints(QVariantList int_vals)
		{
			if(int_vals.count() != DATA_LEN)
				throw std::runtime_error("Неправильный формат входных данных");

			std::transform(int_vals.begin(), int_vals.end(), s, [](const QVariant& val){return val.toUInt();});
		}
		explicit convert_ints(T f_val)
		{
			f = f_val;
		}
		unsigned short s[DATA_LEN];
		quint32 b32;
		quint64 b64;
		T f;
	};
	template <typename T>
	QString compare(const T& left, const T& right, WORD mask = 0x0000) const
	{
		if((sizeof(T) == sizeof(WORD)) && mask && (left & mask) == (right & mask))
			return "";

		if(left == right)
			return "";

		if(bits_map.isEmpty())
			return QString("Нет описания битов слова(действ. знач. - 0x%1, эталон - 0x%2); ").arg(left, 4, 16, QChar('0')).arg(right, 4, 16, QChar('0'));

		QString ret_str = "";
		const BYTE size = sizeof(T) * 8;
		std::bitset<size> word_bs = std::bitset<size>(left);
		std::bitset<size> etalon_bs = std::bitset<size>(right);

		for(int i = 0; i < size; ++i)
			if(word_bs[i] != etalon_bs[i])
			{
				QString tmp_str = "";
				auto bits_inf = std::find_if(bits_map.begin(), bits_map.end(), [i](const BitsInf& bits_inf){return (i >= bits_inf.getStartBit()) && (i <= bits_inf.getEndBit());});
				if(bits_inf != bits_map.end())
				{
					if(size == 32)
						ret_str += QString("%1(действ. знач. - %2, эталон - %3); ").arg(bits_inf->getDesc()).arg(bits_inf->getValDesc<DWORD>(DWORD(left))).arg(bits_inf->getValDesc<DWORD>(DWORD(right)));
					else
						ret_str += QString("%1(действ. знач. - %2, эталон - %3); ").arg(bits_inf->getDesc()).arg(bits_inf->getValDesc(left)).arg(bits_inf->getValDesc(right));

					i = bits_inf->getEndBit();
				}
				else
				{
					ret_str += QString("Нет описания бита %1(действ. знач. - 0x%2, эталон - 0x%3); ")
							.arg(i)
							.arg(word_bs[i], 4, 16, QChar('0'))
							.arg(etalon_bs[i], 4, 16, QChar('0'));
				}
					
			}
		
		if(!ret_str.isEmpty())
		{
			if(flags & DOUBLE_WORD)
				ret_str = QString("(действ. знач. - 0x%1, эталон - 0x%2): ").arg(DWORD(left), 8, 16, QChar('0')).arg(DWORD(right), 8, 16, QChar('0')) + ret_str;
			else
				ret_str = QString("(действ. знач. - 0x%1, эталон - 0x%2): ").arg(WORD(left), 4, 16, QChar('0')).arg(WORD(right), 4, 16, QChar('0')) + ret_str;
		}
		return ret_str;
	}
	void setDesc(QString _desc)
	{
		desc = _desc;
	}
	void setNum(BYTE _num)
	{
		num = _num;
	}
	QString getDesc() const
	{
		return desc;
	}
	int getFlags() const
	{
		return flags;
	}
	void setType(WordInf::TYPES par_type)
	{
		type = par_type;
	}
	WordInf::TYPES getType() const 
	{
		return type;
	}
private:
	int flags;
	BYTE num;
	QString desc;
	QMap<BYTE, BitsInf> bits_map;
	TYPES type;
};

class MArray
{
public:
	enum ERR_TYPE {SUC = 0, ABSENT_ARRAY, ABSENT_MSG, NOT_EQUAL};
	MArray(QString _name = "", QString _desc="") : name(_name), desc(_desc)
	{
	}
	/*void addMsgInf(WORD num, MCAMsg mca_msg)//Номер слова
	{
			msg_map.insert(num, mca_msg);
	}
	QMap<int, MCAMsg> getMsgMap() const
	{
		return msg_map;
	}*/
	void addWordInf(WORD num, WordInf word_inf)//Номер слова
	{
		words_map.insert(num, word_inf);
	}
	QString getName() const
	{
		return name;
	}
	QString getDesc() const
	{
		return desc;
	}
	WordInf::TYPES getWordType(int num) const
	{
		if(!words_map.contains(num))
			return WordInf::WORD_TYPE;

		return words_map.value(num).getType();
	}
	int getWordFlags(int num) const
	{
		if(!words_map.contains(num))
			return 0;

		return words_map.value(num).getFlags();
	}
	QString compareWithMask(const WordInf& word_inf, WORD word, QVariant et) const
	{
		WORD mask = 0, etalon = et.toUInt();
		QVariantList tmp_list;
		if(et.canConvert<QVariantList>())
		{
			tmp_list = et.toList();
			etalon = tmp_list.at(0).toUInt();
			mask = tmp_list.at(1).toUInt();
		}
		QString comp_str = word_inf.compare<WORD>(word, etalon, mask);
		if(!comp_str.isEmpty())
			return QString("%1; %2")
							.arg(word_inf.getDesc().isEmpty() ? "" : "(" + word_inf.getDesc()+ ")")
							.arg(comp_str);
		return "";
	}
	QString compare(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, ERR_TYPE& err_type, bool only_words = false) const
	{
		err_type = SUC;
		QString ret_str = "";
		int err_msg_num = 0, msg_num = -1;

		for(auto itr(et_map.begin()), end(et_map.end()); itr != end; ++itr)
		{
			int key = itr.key();

			msg_num = key/32 + 1;
			QString msg_str = QString("\n\tСообщение №%1 ").arg(msg_num);
			if(err_msg_num == msg_num)
				msg_str.clear();

			if(!m_map.contains(key))
			{
				ret_str += QString("\nОшибка нет данных сообщения №%1 слова %2").arg(msg_num).arg(key + 1);
				err_type = ABSENT_MSG;
				continue;
			}

			WORD word = m_map.value(key);
			if(words_map.contains(key))
			{		
				QString comp_str = "";
				WordInf word_inf = words_map.value(key);
	
				if((word_inf.getType() == WordInf::WORD_TYPE) || only_words)
				{
					int flags = word_inf.getFlags();
					if((flags & WordInf::DOUBLE_WORD) && (m_map.contains(key+1)))
					{
						WORD etalon = itr.value().toUInt();
						long d_word = (word << 16) | m_map.value(key+1);
						long prev_et_word = itr.value().toUInt();
						long d_et = (long((++itr).value().toUInt()) << 16) | prev_et_word;
						if((flags & WordInf::SHIFT_WORDS))
						{
							d_word = (m_map.value(key+1) << 16) | word;
							d_et = long(et_map.value(key).toUInt());
						}
						comp_str = word_inf.compare<long>(d_word, d_et);
						if(!comp_str.isEmpty())
						{
							err_msg_num = msg_num;
							ret_str += QString("%1\n\t\tДвойное слово №%2-%3%4; %5").arg(msg_str).arg(key%32+ 1).arg(key%32+ 2).arg(word_inf.getDesc().isEmpty() ? "" : "(" + word_inf.getDesc()+ ")").arg(comp_str);
						}
					}
					else
					{
						comp_str = compareWithMask(word_inf, word, itr.value());
						if(!comp_str.isEmpty())
						{
							err_msg_num = msg_num;
							ret_str += QString("%1\n\t\tСлово №%2%3").arg(msg_str).arg(key%32+ 1).arg(comp_str);
						}
					}
				}
				else
				{

					if(word_inf.getType() == WordInf::UTC_TYPE)
					{
						if(!m_map.contains(key+1))
						{
							comp_str = compareWithMask(word_inf, word, et_map[key]);
							if(!comp_str.isEmpty())
							{
								err_msg_num = msg_num;
								ret_str += QString("%1\n\t\tСлово №%2%3").arg(msg_str).arg(key%32+ 1).arg(comp_str);
							}
						}
						else
						{
							QVariantList real_words;
							for(int i = 0; i < 2; ++i)
								real_words << m_map.value(key + i);

							quint32 real_val = m_map[key] | (quint32(m_map[key + 1]) << 16);//WordInf::convert_ints<float>(real_words).b32;
							QString str = Mchi_Descriptor::compareUTC(real_val, itr.value().toString(), "UTC", word_inf.getDesc());
							if(!str.isEmpty())
							{
								err_msg_num = msg_num;
								ret_str += str;
							}
						}
					}
					else if((word_inf.getType() == WordInf::FLOAT_TYPE) || (word_inf.getType() == WordInf::DOUBLE_TYPE))
					{
						bool is_f = (word_inf.getType() == WordInf::FLOAT_TYPE);
						quint64 et_val = is_f ? WordInf::convert_ints<float>(itr.value().toFloat()).b32
							: WordInf::convert_ints<double>(itr.value().toDouble()).b64;

						QVariantList real_words;
						const int word_count = is_f ? 2 : 4;
						for(int i = 0; i < word_count; ++i)
							real_words << m_map.value(key + i);

						quint64 real_val = is_f ? WordInf::convert_ints<float>(real_words).b32
							: WordInf::convert_ints<double>(real_words).b64;
						if(et_val != real_val)
						{

							err_msg_num = msg_num;
							ret_str += QString("%1\n\t\t %2 действ знач. %3(0x%4), эталон %5(0x%6)(слова №%7-№%8)")
								.arg(msg_str)
								.arg(word_inf.getDesc().isEmpty() ? "" : word_inf.getDesc())
								.arg(is_f ? double(WordInf::convert_ints<float>(real_words).f)
								: WordInf::convert_ints<double>(real_words).f
								)
								.arg(real_val, word_count * 2, 16, QChar('0'))
								.arg(is_f ? itr.value().toFloat() : itr.value().toDouble())					
								.arg(et_val, word_count * 2, 16, QChar('0'))
								.arg(key%32+ 1)
								.arg(key%32+ word_count);
						}
					}
					else if(word_inf.getType() == WordInf::BV_TYPE)
					{
						unsigned short bv = QTime(0,0,0,0).secsTo(QTime::fromString(itr.value().toString(), "hh:mm:ss")) / 4;
						if(bv != word)
						{
							err_msg_num = msg_num;
							ret_str += QString("%1\n\t\t %2 действ знач. %3(0x%4), эталон %5(0x%6)")
											.arg(msg_str)
											.arg(word_inf.getDesc().isEmpty() ? "" : word_inf.getDesc())
											.arg(word * 4)
											.arg(QTime(0,0,0,0).addSecs(word * 4).toString("hh:mm:ss"))
											.arg(itr.value().toString())
											.arg(bv);
						}
					}
				}
			}
			else if(word != WORD(itr.value().toUInt()))
			{
				err_msg_num = msg_num;
				ret_str += QString("%1\n\t\tНет описания слова №%2(действ. знач. - 0x%3, эталон - 0x%4); ").arg(msg_str).arg(key%32+ 1).arg(word, 4, 16, QChar('0')).arg(itr.value().toUInt(), 4, 16, QChar('0'));
			}
		}
		if((err_type == SUC) && !ret_str.isEmpty())
			err_type = NOT_EQUAL;
		
		return ret_str;
	}
private:
	QString name;
	QString desc;
	QMap<WORD, WordInf> words_map;
	//QMap<int, MCAMsg> msg_map;
};

typedef QMap<int, MArray> MCA_DESC_MAP;


class CBK_INF_XMLParser
{
public:
	CBK_INF_XMLParser()
	{
		mca_data_types.insert("float", WordInf::FLOAT_TYPE);
		mca_data_types.insert("double", WordInf::DOUBLE_TYPE);
		mca_data_types.insert("utc", WordInf::UTC_TYPE);
		mca_data_types.insert("bv", WordInf::BV_TYPE);
	}
	MCA_DESC_MAP getFrameDescription(QString mode, QString& err_str)
	{
		cur_frames_mode = mode;

		ResourceLoader res_loader;
		//QTextCodec::setCodecForLocale(QTextCodec::codecForName("cp1251"));
		QString res_data_str = QString(/*).fromAscii(*/static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_M_ARRAYS", L"M_ARRAYS")));
		if (res_data_str.isEmpty())
			err_str = "Ошибка чтения данных файла с описаниями массивов(mca_desc.xml) - нет данных";
		else
		{
			err_str = "";
			processXmlStr(res_data_str, "Файл с описаниями массивов.", err_str);
		}
		return desc_map;
	}

	//
	QMap<int, QPair<int, int> > getIDMap()
	{
		return id_MArr_map;
	}
	QMap<int , int> getMsgsCountMap()
	{
		return m_msg_count;
	}
		/**
	*	\brief Проверка XML - файла на синтаксические ошибки
	*	\param fileName - имя файла
	*	\param err_str - строка ошибок
	*	\return Таблицу соотвествия имен команд и их заголовков
	*/
	static bool xmlValidate(QString xml_str, const QString msg, QString& err_str)
	{
		try
		{
			err_str = "";
			::CoInitialize(NULL);

			CComPtr<IXMLDOMDocument> spXMLDom;
			IXMLDOMParseError *spXMLErr = NULL;

			HRESULT hr = spXMLDom.CoCreateInstance(__uuidof(DOMDocument));

			if ( FAILED(hr) || spXMLDom.p == NULL)
				throw std::exception("Ошибка запуска процесса проверки XML");

			VARIANT_BOOL bSuccess = false;
			BSTR bstr = SysAllocString(xml_str.utf16());
			spXMLDom->loadXML(bstr, &bSuccess);
			SysFreeString(bstr);

			if (FAILED(hr) || bSuccess != VARIANT_TRUE)
			{
				spXMLDom->get_parseError(&spXMLErr);

				long line = 0, line_pos = 0;
				spXMLErr->get_line(&line);
				spXMLErr->get_linepos(&line_pos);

				BSTR bstrErr = L"", bstrSrcText = L"";
				spXMLErr->get_srcText(&bstrSrcText);
				spXMLErr->get_reason(&bstrErr);

				QString tmp_str = QString("Ошибка синтаксического анализа XML:\n%1Адрес: %2\nСтрока: %3, символ: %4\n%5")
										.arg(QString((QChar*)bstrErr, ::SysStringLen(bstrErr)))
										.arg(msg)
										.arg(line)
										.arg(line_pos)
										.arg(QString((QChar*)bstrSrcText, ::SysStringLen(bstrSrcText)));
				throw std::exception(tmp_str.toStdString().c_str());
			}
			//::CoUninitialize();
			return true;
		}
		catch(std::exception exp) 
		{
			err_str = exp.what();
		}

		return false;
	}
private:
	bool processXmlStr(QString xml_str, const QString& msg, QString& err_str)
	{
		try
		{
			
			err_str="";
			if(!xmlValidate(xml_str, msg, err_str))
				throw std::exception(err_str.toStdString().c_str());
		
			::CoUninitialize();

			if (!read(xml_str))
				 throw std::exception(QString("Ошибка обработки строки XML %1:\n\n%2")
										.arg(msg).arg(errorString()).toStdString().c_str()
									 );
			return true;
		}
		catch(std::exception exp) 
		{
			err_str = exp.what();
		}
		return false;
	}
	/**
	*	\brief Функция чтения документа
	*	\param device - указатель на устройство ввода-вывода(файл)
	*	\return Реультат успешности чтения документа
	*/
	bool read(const QString& str)
	{
		try
		{
			xml.clear();
			xml.addData(str);//.setDevice(device);
			if (xml.readNextStartElement())
				readXML(cur_frames_mode);
			else
				xml.raiseError("Ошибка при чтении элемента!");
			return !xml.error();
		}
		catch(std::exception exp) 
		{
			exp.what();
		}
		return false;
	}
	/**
	*	\brief Функция формирования сообщения об ошибках
	*	\return Строку с информацией об ошибках
	*/
    QString errorString() const
	{
		return QString("%1\nLine %2, column %3")
				.arg(xml.errorString())
				.arg(xml.lineNumber())
				.arg(xml.columnNumber());
	}
	/**
	*	\brief Чтение данных документа
	*/
    void readXML(QString mode)
	{
		try
		{
			desc_map.clear();
			Q_ASSERT(xml.isStartElement());
			while(!xml.atEnd())
			{
				xml.readNext();
				if ((xml.name() =="MODE") && (xml.attributes().value("type") == mode) && xml.isStartElement())
					while(!(xml.name()=="MODE" && xml.isEndElement()))
					{
						xml.readNext();
						if(xml.name() == "M" && xml.isStartElement())
						{
							int num = xml.attributes().value("num").toString().toInt() - 1;
							QString desc = xml.attributes().value("desc").toString();
							MArray m_array(QString("M%1").arg(num + 1), desc);
						
							readMsgs(m_array, num);
							desc_map.insert(num, m_array);
						}
					}
			}
		}
		catch(std::exception exp) 
		{
			exp.what();
		}
	}
	void readDefVals(BitsInf& bits_inf)
	{
		while(!(xml.name()=="BIT" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "DEF" && xml.isStartElement())
			{
				QString str_val = xml.attributes().value("val").toString();
				if(str_val.contains("*"))
				{
					str_val.replace("*", "0");
					WORD val = str_val.toInt();
					QString desc = xml.readElementText();
					bits_inf.addBitMask(val, desc);
				}
				else
				{
					QString desc = xml.readElementText();
					bits_inf.addDefVal(str_val.toInt(), desc);
				}
			}
		}
	}
	void readBits(WordInf& word_inf)
	{
		while(!(xml.name()=="WORD" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "BIT" && xml.isStartElement())
			{
				int	st_bit = xml.attributes().value("lsb").toString().toInt();
				int	end_bit = xml.attributes().value("msb").toString().toInt();
				QString desc = xml.attributes().value("desc").toString();
				double dim = xml.attributes().hasAttribute("dim") ? xml.attributes().value("dim").toString().toFloat() : 0.0;
				QString abbr = xml.attributes().hasAttribute("abbr") ? xml.attributes().value("abbr").toString() : "";
				BitsInf bits_inf(st_bit, end_bit, desc, dim, abbr);
				bits_inf.setTimeFlag(xml.attributes().hasAttribute("time"));
				readDefVals(bits_inf);
				word_inf.addBitsInf(st_bit, bits_inf);
			}
		
		}
	}
	void readWords(MArray& m_array, QVector<WordInf>& read_words, int msg_num)
	{
		while(!(xml.name()=="MSG" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "WORD" && xml.isStartElement())
			{
				int num = xml.attributes().value("num").toString().toInt();
				int m_arr_word_ind = num - 1 + 32 * (msg_num - 1);

				WordInf::TYPES type = WordInf::WORD_TYPE;
				if(xml.attributes().hasAttribute("type"))
				{
					QString str_type = xml.attributes().value("type").toString().toLower();
					type = mca_data_types.value(str_type);
				}
					
				QString desc = xml.attributes().value("desc").toString();
				if(xml.attributes().hasAttribute("ok"))
				{
					WordInf word_inf(num, desc);
					int ok_num = xml.attributes().value("ok").toString().toInt();
					for(int i = 0; i < 16; ++i)
					{
						BitsInf bits_inf(i, i, QString("ОК №%1").arg(ok_num + i));
						word_inf.addBitsInf(i, bits_inf);
					}
					m_array.addWordInf(m_arr_word_ind, word_inf);
					read_words.push_back(word_inf);
					continue;
				}

				if(xml.attributes().hasAttribute("last_bits_build"))
				{
					last_word_inf.setNum(num);
					last_word_inf.setDesc(desc);
					last_word_inf.setType(type);
					m_array.addWordInf(m_arr_word_ind, last_word_inf);
					read_words.push_back(last_word_inf);
					continue;
				}
		
				int flags = 0;
				if(xml.attributes().hasAttribute("dbl"))
					flags |= WordInf::DOUBLE_WORD;
				if(xml.attributes().hasAttribute("shift"))
					flags |= WordInf::SHIFT_WORDS;
					
				int	end_num = xml.attributes().value("end_num").toString().toInt() + 32 * (msg_num - 1);
				WordInf word_inf(num, desc, flags);
				word_inf.setType(type);
				if(type == WordInf::WORD_TYPE)
				readBits(word_inf);
	
				m_array.addWordInf(m_arr_word_ind, word_inf);
				read_words.push_back(word_inf);
				last_word_inf = word_inf;

				for(int i = m_arr_word_ind + 1; i <= end_num - 1; ++i)
				{
					word_inf.setNum(i);
					m_array.addWordInf(i, word_inf);
					if(flags & WordInf::SHIFT_WORDS)
						++i;
						
					read_words.push_back(word_inf);
				}
			}
		}
	}
	void readMsgs(MArray& m_array, int cur_arr_num)
	{
		while(!(xml.name()=="M" && xml.isEndElement()))
		{
			xml.readNext();
			if(xml.name() == "MSG" && xml.isStartElement())
			{
				QString ind_str = xml.attributes().value("ind").toString();
				int msg_num = xml.attributes().value("num").toString().toInt();
				bool is_idp = (xml.attributes().value("type").toString() == "IDP");
				int fix_num = xml.attributes().hasAttribute("fix_num") ? xml.attributes().value("fix_num").toString().toInt() : -1;
				int	end_num =  xml.attributes().hasAttribute("end_num") ? xml.attributes().value("end_num").toString().toInt() : 1;

				WORD id = strToId(ind_str, is_idp);
				id_MArr_map.insert(id, QPair<int, int>(cur_arr_num, msg_num));
				m_msg_count.insert(cur_arr_num, ((fix_num != -1) ? fix_num : m_msg_count.value(cur_arr_num, 0) + 1));
				QVector<WordInf> read_words;
				readWords(m_array, read_words, msg_num);

				for(int i = msg_num + 1; i <= end_num; ++i)
				{
					int msg_pos = 32 * (((fix_num != -1) ? fix_num : i) - 1);
					id_MArr_map.insert(++id, QPair<int, int>(cur_arr_num, (fix_num != -1) ? fix_num : i));
					m_msg_count.insert(cur_arr_num, ((fix_num != -1) ? fix_num : m_msg_count.value(cur_arr_num, 0) + 1) );
					for(auto itr(read_words.begin()), end(read_words.end()); itr != end; ++itr)
						m_array.addWordInf(msg_pos++, *itr);
				}
			}
		}
	}
	WORD strToId(QString id, bool idp, int* msg_num = 0)
	{
		QStringList tmp_list = id.split(".");
		//if(idp && (tmp_list.count() > 1))
		//{
			unsigned short i = unsigned short(tmp_list[0].toInt());
			unsigned short sd = unsigned short(tmp_list[1].toInt());
		
			if(msg_num)
				*msg_num = sd;

			return ((i << 8) | sd);//((i > 2) && (i < 8)) ? ((i << 8) | sd) & 0x7FF : (i << 8) & 0x7FF;
		//}
		/*else if(tmp_list.count() > 2)
		{
			unsigned short a = unsigned short(tmp_list[0].toInt());
			unsigned short sa = unsigned short(tmp_list[1].toInt());
			unsigned short wn = unsigned short(tmp_list[2].toInt());

			if(msg_num)
				*msg_num = wn;

			return (a << 11) | (sa << 6) | wn;
		}
		return 0;	*/
	}
	///Синтаксический анализатор
	QXmlStreamReader xml;
	QString cur_frames_mode;
	MCA_DESC_MAP desc_map;
	QMap<int, QPair<int, int> > id_MArr_map;
	QMap<int, int> m_msg_count;
	WordInf last_word_inf;
	QMap<QString, WordInf::TYPES> mca_data_types;
};

#endif