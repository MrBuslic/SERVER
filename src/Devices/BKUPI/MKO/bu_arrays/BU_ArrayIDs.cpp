#include "BU_ArrayIDs.h"

#include "BU_DataTypes.hpp"

#include "ResManager.h"

#include <bitset>

#include <boost/assign.hpp>

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>
#include <boost/bimap.hpp>

using boost::property_tree::wptree;

namespace BU_Data
{

#pragma region IdMap
	typedef boost::bimap<QString, DataArrayId> ARRAY_NAME_MAPPING;
#include "generated/BUArray_names.hpp"

	QString NameResolver::GetName(const DataArrayId& id)
	{
		auto it = IdMap.right.find(id);
		if (it == IdMap.right.end())
			throw std::runtime_error("Неподдерживаемый тип массива");

		return it->second;
	}

	BU_Data::DataArrayId NameResolver::GetId(const QString& src)
	{
		auto it = IdMap.left.find(src);
		if (it == IdMap.left.end())
			throw std::runtime_error("Неподдерживаемый тип массива");

		return it->second;
	}

#pragma endregion

#pragma region DescrMap
ArrayDescriptionsHolder::ArrayDescriptions ArrayDescriptionsHolder::ARRAYS =
	ArrayDescriptionsHolder::MakeArrays();

ArrayDescriptionsHolder::ArrayDescriptions ArrayDescriptionsHolder::MakeArrays()
{
	ArrayDescriptionsHolder::ArrayDescriptions tmp;

	auto rl = ResourceLoader();

	const wchar_t* pDataRes = static_cast<const wchar_t*>\
		(rl.GetResourcePtr(L"IDR_BU_ARRAYS", L"BU_ARRAYS"));
	if (!pDataRes)
		throw std::runtime_error("BU_ARRAYS are missing!");

	int size = rl.GetResourceSize(L"IDR_BU_ARRAYS", L"BU_ARRAYS") / sizeof(wchar_t);

	std::wstringstream dataStream;
	dataStream.write(pDataRes, size);

	wptree T;
	try
	{
		read_xml(dataStream, T);

		auto root = T.get_child(L"document"); // 1st node

		BOOST_FOREACH(const wptree::value_type& arrayNode, root)
		{
			if (arrayNode.first.compare(L"array"))
				continue;

			auto& arrayDescr = arrayNode.second;
			std::wstring arrayName = arrayDescr.get_child(L"<xmlattr>.name").data();

			if (auto opt = arrayDescr.get_child_optional(L"<xmlattr>.elements"))
			{
				int n_elements = opt.get().get_value<int>();
				tmp[NameResolver::GetId(QString::fromStdWString(arrayName))]	= \
					MakeDummyArrayStructure(n_elements);
			}
			else
			{
				ArrayStructure tmpStruct;

				BOOST_FOREACH(const wptree::value_type& elementNode, arrayDescr)
				{
					if (elementNode.first.compare(L"element"))
						continue;

					QString name, descr, unit;

					auto& elemDescr = elementNode.second;
					int elemId = elemDescr.get_child(L"<xmlattr>.id").get_value<int>();
					int elemWord = elemDescr.get_child(L"<xmlattr>.startWord").get_value<int>();

					if (auto opt = elemDescr.get_child_optional(L"<xmlattr>.name"))
					{
						name = QString::fromStdWString(opt.get().data().c_str());
					}
					if (auto opt = elemDescr.get_child_optional(L"<xmlattr>.descr"))
					{
						descr = QString::fromStdWString(opt.get().data().c_str());
					}
					if (auto opt = elemDescr.get_child_optional(L"<xmlattr>.unit"))
					{
						unit = QString::fromStdWString(opt.get().data().c_str());
					}

					std::wstring elemTypeStr = elemDescr.get_child(L"<xmlattr>.type").data();
					QVariant elemParm;

					ArrayElementType elemType;
					if (!elemTypeStr.compare(L"Float"))
					{
						elemType = et_Float;
						elemParm = elemDescr.get_child(L"<xmlattr>.deviation").get_value<float>();
					}	
					else if (!elemTypeStr.compare(L"Double"))
					{
						elemType = et_Double;
						elemParm = elemDescr.get_child(L"<xmlattr>.deviation").get_value<double>();
					}
					else if (!elemTypeStr.compare(L"UTCTime"))
						elemType = et_UTCTime;
					else if (!elemTypeStr.compare(L"ShortValue"))
						elemType = et_ShortValue;
					else if (!elemTypeStr.compare(L"BitValue"))
					{
						elemType = et_BitValue;

						unsigned int startBit = elemDescr.get_child(L"<xmlattr>.startBit").get_value<unsigned int>();
						unsigned int endBit = elemDescr.get_child(L"<xmlattr>.endBit").get_value<unsigned int>();
						if ((startBit > 16) || (endBit > 16))
							throw std::invalid_argument("Bit number > 16!");

						elemParm = startBit | (endBit << 8);
					}
					else
						throw std::runtime_error("Unknown element type!");

					tmpStruct[elemId] = ArrayElementDescription(elemType, elemWord, elemParm,
						name, unit, descr);
				}

				tmp[NameResolver::GetId(QString::fromStdWString(arrayName))]	= tmpStruct;
			}
		}
	}
	catch (const std::exception& )
	{
		//throw; //rethow
	}

	return tmp;
}

#pragma endregion

static QString DumpShort(const QVariantList& vals, const int wordNum)
{
	if (wordNum > vals.length() - 1)
		throw std::invalid_argument("Ошибка: короткий массив");

	return QString("0x%1 ").arg(
		vals.at(wordNum).toUInt(), 4, 16, QChar('0')
		);
}

static QString DumpFloat(const QVariantList& vals, const int wordNum)
{
	if (wordNum > vals.length() - 2)
		throw std::invalid_argument("Ошибка: короткий массив");

	return QString("%1 ").arg(
		static_cast<double>(
			BU_Data::BUFloat(vals.at(wordNum).toUInt(), 
				vals.at(wordNum+1).toUInt()).value()),
			0, 'e', 16
		);
}

static QString DumpDouble(const QVariantList& vals, const int wordNum)
{
	if (wordNum > vals.length() - 4)
		throw std::invalid_argument("Ошибка: короткий массив");

	return QString("%1 ").arg(
			BU_Data::BUDouble(vals.at(wordNum).toUInt(), 
				vals.at(wordNum+1).toUInt(),
				vals.at(wordNum+2).toUInt(),
				vals.at(wordNum+3).toUInt()).value(),
			0, 'e', 16
		);
}

static QString DumpUTC(const QVariantList& vals, const int wordNum)
{
	if (wordNum > vals.length() - 2)
		throw std::invalid_argument("Ошибка: короткий массив");

	return QString("%1 ").arg(
		BU_Data::BUDate(vals.at(wordNum).toUInt(), vals.at(wordNum+1).toUInt())\
			.toQDateTime().toString("yyyy.MM.dd hh:mm:ss")
		);
}

static int ExtractBitValue(const QVariantList& vals, const int wordNum, 
	const unsigned int startEndBits)
{
	if (wordNum > vals.length() - 1)
		throw std::invalid_argument("Ошибка: короткий массив");

	std::bitset<16> valMask;
	int bitOffsStart = startEndBits & 0xFF;
	int bitOffsEnd = (startEndBits >> 8) & 0xFF;

	for (int i = bitOffsStart; i <= bitOffsEnd; ++i)
	{
		valMask.set(i);
	}

	return ((vals.at(wordNum).toUInt() & static_cast<unsigned short>(valMask.to_ulong())) \
		>> bitOffsStart);
}

static QString DumpBitValue(const QVariantList& vals, const int wordNum, 
	const unsigned int startEndBits)
{
	return QString("%1 ").arg(ExtractBitValue(vals, wordNum, startEndBits));
}

QString ArrayDescriptionsHolder::DumpElement(const ArrayElementDescription& descr, 
	const QVariantList& vals)
{
	int wordNum = std::get<1>(descr);

	QString detailedDescr;

	QString name = std::get<3>(descr);
	QString valDescr = std::get<4>(descr);
	QString unit = std::get<5>(descr);
	if (!name.isEmpty() || !valDescr.isEmpty() || !unit.isEmpty())
	{
		detailedDescr = QString(" (%1, %2, %3)").arg(name).arg(valDescr).arg(unit);
	}
	
	switch(std::get<0>(descr))
	{
	case et_ShortValue:
		return DumpShort(vals, wordNum) + detailedDescr;
	case et_Float:
		return DumpFloat(vals, wordNum) + detailedDescr;
	case et_Double:
		return DumpDouble(vals, wordNum) + detailedDescr;
	case et_UTCTime:
		return DumpUTC(vals, wordNum) + detailedDescr;
	case et_BitValue:
		return DumpBitValue(vals, wordNum, std::get<2>(descr).toUInt()) + detailedDescr;
	default:
		throw std::invalid_argument("Неизвестный тип параметра!");
	}
}

bool ArrayDescriptionsHolder::CheckElement(const QString& refVal, 
	const ArrayElementDescription& descr, const QVariantList& vals, QString& message)
{
	int wordNum = std::get<1>(descr);
	if (wordNum > vals.length() - 1)
	{
		message = QString("выход за границы полученного массива");
		return false;
	}

	auto valueType = std::get<0>(descr);
	switch (valueType)
	{
		case et_ShortValue:
			return CheckShort(refVal, message, vals, wordNum);
		case et_Float:
			return CheckFloat(refVal, message, vals, wordNum, descr);
		case et_Double:
			return CheckDouble(refVal, message, vals, wordNum, descr);
		case et_UTCTime:
			return CheckUTC(refVal, message, vals, wordNum);
		case et_BitValue:
			return CheckBitValue(refVal, message, vals, wordNum, descr);
		default:
			throw std::invalid_argument("Неизвестный тип параметра!");
	}

	return false;
}

QVariantList ArrayDescriptionsHolder::DumpArrayValues(const DataArrayId arrId, const QVariantList& vals)
{
	auto arrayDescr = BU_Data::ArrayDescriptionsHolder::ARRAYS.find(arrId);
	if (arrayDescr == BU_Data::ArrayDescriptionsHolder::ARRAYS.end())
		throw BuDataException("Формат массива не описан!");

	QVariantList ret;
	for (auto it = arrayDescr->second.cbegin(); it != arrayDescr->second.cend(); ++it)
	{
		auto varDescr = it->second;
		int wordNum = std::get<1>(varDescr);

		ret.append(DumpElement(varDescr, vals));
	}	

	return ret;
}

QString ArrayDescriptionsHolder::DumpArray(const DataArrayId arrId, const QVariantList& vals)
{
	auto arrayDescr = BU_Data::ArrayDescriptionsHolder::ARRAYS.find(arrId);
	if (arrayDescr == BU_Data::ArrayDescriptionsHolder::ARRAYS.end())
		throw BuDataException("Формат массива не описан!");

	QString strvals;
	for (auto it = arrayDescr->second.cbegin(); it != arrayDescr->second.cend(); ++it)
	{
		auto varDescr = it->second;
		int wordNum = std::get<1>(varDescr);

		strvals += QString("Элемент %1: %2\n").arg(it->first).arg(DumpElement(varDescr, vals));
	}	
	
	return strvals;
}
	
bool ArrayDescriptionsHolder::VerifyValues(const DataArrayId arrId, const QVariantList& vals, 
	const QVariantList& refVals, QString& messages)
{
	auto arrayDescr = BU_Data::ArrayDescriptionsHolder::ARRAYS.find(arrId);
	if (arrayDescr == BU_Data::ArrayDescriptionsHolder::ARRAYS.end())
		throw BuDataException("Формат массива не описан!");

	bool retFlag = true;
	for (auto it = refVals.constBegin(); it != refVals.constEnd(); ++it)
	{
		QVariantList tmp = it->toList();
		int idx = tmp.at(0).toInt();
		QString refVal = tmp.at(1).toString();

		auto varDescrIt = arrayDescr->second.find(idx);
		if (varDescrIt == arrayDescr->second.end())
		{
			messages += QString("Ошибка: элемент %1 отсутствует в определении массива\n").arg(idx);
			retFlag = false;
			continue;
		}

		QString msg;
		if (!CheckElement(refVal, varDescrIt->second, vals, msg))
		{
			messages += QString("Элемент №%1: %2\n").arg(idx).arg(msg);
			retFlag = false;
		}
	}

	return retFlag;
}

BU_Data::ArrayDescriptionsHolder::ArrayStructure ArrayDescriptionsHolder::MakeDummyArrayStructure(int elemCount)
{
	ArrayStructure ret;
	for (int i = 1; i <= elemCount; ++i)
		ret[i] = ArrayElementDescription(et_ShortValue, i - 1, 
			QVariant(), QString(), QString(), QString()); // 1 элементу соответствует 0 слово в буфере
	return ret;
}

bool ArrayDescriptionsHolder::CheckShort(const QString &refVal, QString &message, const QVariantList &vals, int wordNum)
{
	bool transformOk;
	unsigned int refIntVal = refVal.toUInt(&transformOk, 16);
	if (!transformOk)
	{
		message = QString("входные данные не являются 16-ричным значением");
		return false;
	}

	unsigned int actualVal = vals.at(wordNum).toUInt();
	if (refIntVal != actualVal)
	{
		message =  QString("несравнение, эталон = 0x%1, значение = 0x%2")\
			.arg(refIntVal, 4, 16, QChar('0')).arg(actualVal, 4, 16, QChar('0'));
		return false;
	}

	return true;
}

bool ArrayDescriptionsHolder::CheckFloat(const QString &refVal, QString &message,
	const QVariantList &vals, int wordNum, const ArrayElementDescription& descr)
{
	bool transformOk;
	float refFltVal = refVal.toFloat(&transformOk);
	if (!transformOk)
	{
		message = QString("входные данные не являются float");
		return false;
	}

	BU_Data::BUFloat buFlt(vals.at(wordNum).toUInt(), vals.at(wordNum + 1).toUInt());
	double actualVal = static_cast<double>(buFlt.value());

	double errVal = std::get<2>(descr).toDouble();
	if (fabs(actualVal - refFltVal) >= errVal)
	{
		message = QString("выход за пределы допуска: эталон = %1, допуск = %2, значение = %3")\
			.arg(refFltVal, 0, 'e', 9).arg(errVal, 0, 'e', 9).arg(actualVal);
		return false;
	}

	return true;
}

bool ArrayDescriptionsHolder::CheckDouble(const QString &refVal, QString &message, 
	const QVariantList &vals, int wordNum, const ArrayElementDescription& descr)
{
	bool transformOk;
	double reDblVal = refVal.toDouble(&transformOk);
	if (!transformOk)
	{
		message = QString("входные данные не являются double");
		return false;
	}

	BU_Data::BUDouble buDbl(vals.at(wordNum).toUInt(), vals.at(wordNum + 1).toUInt(),
		vals.at(wordNum + 2).toUInt(), vals.at(wordNum + 3).toUInt());
	double actualVal = buDbl.value();

	double errVal = std::get<2>(descr).toDouble();
	if (fabs(actualVal - reDblVal) > errVal) 
	{
		message = QString("выход за пределы допуска: эталон = %1, допуск = %2, значение = %3")\
			.arg(reDblVal, 0, 'e', 9).arg(errVal, 0, 'e', 9).arg(actualVal);
		return false;
	}

	return true;
}

bool ArrayDescriptionsHolder::CheckUTC(const QString& refVal, QString &message, const QVariantList &vals, int wordNum)
{
	QDateTime refDateVal = QDateTime::fromString(refVal, "yyyy.MM.dd hh:mm:ss");
	if (!refDateVal.isValid())
	{
		message = QString("входные данные не являются временем в формате yyyy.MM.dd hh:mm:ss");
		return false;
	}
	unsigned int actVal0 = vals.at(wordNum).toUInt();
	unsigned int actVal1 = vals.at(wordNum+1).toUInt();
	QDateTime actualDate = BU_Data::BUDate(actVal0, actVal1).toQDateTime();
	if (actualDate != refDateVal)
	{
		message = QString("несовпадение элемента \"время\": эталон = %1, значение = %2")\
			.arg(refDateVal.toString("yyyy.MM.dd hh:mm:ss")).arg(actualDate.toString("yyyy.MM.dd hh:mm:ss"));
		return false;
	}

	return true;
}

bool ArrayDescriptionsHolder::CheckBitValue(const QString &refVal, QString &message, const QVariantList& vals, int wordNum, const ArrayElementDescription& descr)
{
	bool transformOk;
	unsigned int refIntVal = refVal.toUInt(&transformOk, 16);
	if (!transformOk)
	{
		message = QString("входные данные не являются 16-ричным значением");
		return false;
	}

	unsigned int actualVal = ExtractBitValue(vals, 
		wordNum, std::get<2>(descr).toUInt());

	if (refIntVal != actualVal)
	{
		message =  QString("несравнение, эталон = %1, значение = %2")\
			.arg(refIntVal).arg(actualVal);
		return false;
	}

	return true;
}

}