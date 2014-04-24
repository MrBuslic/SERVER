#include "BU_ArrayIDs.h"

#include "BU_DataTypes.hpp"

#include "ResManager.h"

#include <bitset>

#include <boost/assign.hpp>

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>

using boost::property_tree::ptree;

namespace BU_Data
{

#pragma region IdMap
	const std::map<QString, BU_Data::DataArrayId> NameResolver::IdMap = boost::assign::map_list_of
		("M1",  M1)
		("M2",  M2)
		("M3",  M3)
		("M4",  M4)
		("M5",  M5)
		("M6",  M6)
		("M7",  M7)
		("M8",  M8)
		("M9",  M9)
		("M10", M10)
		("M11", M11)
		("M12", M12)
		("M13", M13)
		("M14", M14)
		("M15", M15)
		("M16", M16)
		("M17", M17)
		("M18", M18)
		("M19", M19)
		("M20", M20)
		("M21", M21)
		("M22", M22)
		("M23", M23)
		("M24", M24)
		("M25", M25)
		("M26", M26)
		("M27", M27)
		("M28", M28)
		("UKP_VREMYA", UKP_VREMYA)
		("UKP_NAVIG",  UKP_NAVIG)
		("UKP_ORIENT", UKP_ORIENT)
		("UKP_KORR",   UKP_KORR)
		("UKP_MCI",    UKP_MCI)
		("UKP_UPR_INF",UKP_UPR_INF)
		("UKP_MIRPK",  UKP_MIRPK);
#pragma endregion

#pragma region DescrMap
ArrayDescriptionsHolder::ArrayDescriptions ArrayDescriptionsHolder::ARRAYS =
	ArrayDescriptionsHolder::MakeArrays();

ArrayDescriptionsHolder::ArrayDescriptions ArrayDescriptionsHolder::MakeArrays()
{
	ArrayDescriptionsHolder::ArrayDescriptions tmp;

	auto rl = ResourceLoader();

	const char* pDataRes = static_cast<const char*>\
		(rl.GetResourcePtr(L"IDR_BU_ARRAYS", L"BU_ARRAYS"));
	if (!pDataRes)
		throw std::runtime_error("BU_ARRAYS are missing!");

	int size = rl.GetResourceSize(L"IDR_BU_ARRAYS", L"BU_ARRAYS") / sizeof(char);

	std::stringstream dataStream;
	dataStream.write(pDataRes, size);

	ptree T;
	try
	{
		read_xml(dataStream, T);

		auto root = T.get_child("document"); // 1st node

		BOOST_FOREACH(const ptree::value_type& arrayNode, root)
		{
			if (arrayNode.first.compare("array"))
				continue;

			auto& arrayDescr = arrayNode.second;
			std::string arrayName = arrayDescr.get_child("<xmlattr>.name").data();

			if (auto opt = arrayDescr.get_child_optional("<xmlattr>.elements"))
			{
				int n_elements = opt.get().get_value<int>();
				tmp[NameResolver::GetId(QString::fromStdString(arrayName))]	= \
					MakeDummyArrayStructure(n_elements);
			}
			else
			{
				ArrayStructure tmpStruct;

				BOOST_FOREACH(const ptree::value_type& elementNode, arrayDescr)
				{
					if (elementNode.first.compare("element"))
						continue;

					QString name, descr, unit;

					auto& elemDescr = elementNode.second;
					int elemId = elemDescr.get_child("<xmlattr>.id").get_value<int>();
					int elemWord = elemDescr.get_child("<xmlattr>.startWord").get_value<int>();

					if (auto opt = elemDescr.get_child_optional("<xmlattr>.name"))
					{
						name = QString::fromUtf8(opt.get().data().c_str());
					}
					if (auto opt = elemDescr.get_child_optional("<xmlattr>.descr"))
					{
						descr = QString::fromUtf8(opt.get().data().c_str());
					}
					if (auto opt = elemDescr.get_child_optional("<xmlattr>.unit"))
					{
						unit = QString::fromUtf8(opt.get().data().c_str());
					}

					std::string elemTypeStr = elemDescr.get_child("<xmlattr>.type").data();
					QVariant elemParm;

					ArrayElementType elemType;
					if (!elemTypeStr.compare("Float"))
					{
						elemType = et_Float;
						elemParm = elemDescr.get_child("<xmlattr>.deviation").get_value<float>();
					}
					else if (!elemTypeStr.compare("UTCTime"))
						elemType = et_UTCTime;
					else if (!elemTypeStr.compare("ShortValue"))
						elemType = et_ShortValue;
					else if (!elemTypeStr.compare("BitValue"))
					{
						elemType = et_BitValue;

						unsigned int startBit = elemDescr.get_child("<xmlattr>.startBit").get_value<unsigned int>();
						unsigned int endBit = elemDescr.get_child("<xmlattr>.endBit").get_value<unsigned int>();
						if ((startBit > 16) || (endBit > 16))
							throw std::invalid_argument("Bit number > 16!");

						elemParm = startBit | (endBit << 8);
					}
					else
						throw std::runtime_error("Unknown element type!");

					tmpStruct[elemId] = ArrayElementDescription(elemType, elemWord, elemParm,
						name, unit, descr);
				}

				tmp[NameResolver::GetId(QString::fromStdString(arrayName))]	= tmpStruct;
			}
		}
	}
	catch (const std::exception& )
	{
		throw; //rethow
	}

	return tmp;
}

#pragma endregion

BU_Data::DataArrayId NameResolver::GetId(const QString& src)
{
	auto it = IdMap.find(src);
	if (it == IdMap.end())
		throw std::exception("Неподдерживаемый тип массива");

	return it->second;
}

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
		static_cast<double>(BU_Data::BUFloat(vals.at(wordNum).toUInt(), vals.at(wordNum+1).toUInt()).value()),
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
	if (valueType == et_ShortValue)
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
	else if (valueType == et_Float)
	{
		bool transformOk;
		float refFltVal = refVal.toFloat(&transformOk);
		if (!transformOk)
		{
			message = QString("входные данные не являются float");
			return false;
		}

		BU_Data::BUFloat buFlt(vals.at(wordNum).toUInt(), vals.at(wordNum+1).toUInt());
		float actualVal = buFlt.value();

		float errVal = std::get<2>(descr).toFloat();
		if (fabs(actualVal - refFltVal) > errVal) 
		{
			message = QString("выход за пределы допуска: эталон = %1, допуск = %2, значение = %3")\
				.arg(refFltVal).arg(errVal).arg(actualVal);
			return false;
		}

		return true;
	}
	else if (valueType == et_UTCTime)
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
	else if (valueType == et_BitValue)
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
	else
		throw std::invalid_argument("Неизвестный тип параметра!");

	return false;
}

QString ArrayDescriptionsHolder::DumpArray(const DataArrayId arrId, const QVariantList& vals)
{
	auto arrayDescr = BU_Data::ArrayDescriptionsHolder::ARRAYS.find(arrId);
	if (arrayDescr == BU_Data::ArrayDescriptionsHolder::ARRAYS.end())
		throw std::exception("Формат массива не описан!");

	QString strvals;
	for (auto it = arrayDescr->second.cbegin(); it != arrayDescr->second.cend(); ++it)
	{
		auto varDescr = it->second;
		int wordNum = std::get<1>(varDescr);

		strvals += QString("Элемент %1: %2\n").arg(it->first).arg(DumpElement(varDescr, vals));
	}	
	
	return strvals;
}
	
bool ArrayDescriptionsHolder::CheckArray(const DataArrayId arrId, const QVariantList& vals, 
	const QVariantList& refVals, QString& messages)
{
	auto arrayDescr = BU_Data::ArrayDescriptionsHolder::ARRAYS.find(arrId);
	if (arrayDescr == BU_Data::ArrayDescriptionsHolder::ARRAYS.end())
		throw std::exception("Формат массива не описан!");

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

}