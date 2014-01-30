#include "OKReader.h"

#include "ResManager.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/foreach.hpp>

#include <iostream>
#include <string>
#include <string>
#include <sstream>
#include <locale>
#include <codecvt>

using boost::property_tree::wptree;
static const wptree& empty_ptree()
{
	static wptree t;
	return t;
}

static std::string NarrowString(const std::wstring& str, const char* localeName = "")
{
	std::string result;
	result.resize(str.size());

	std::locale loc(localeName);

	std::use_facet<std::ctype<wchar_t> >(loc).narrow(
		str.c_str(), str.c_str() + str.size(), '?',  &*result.begin());

	return result;
}

OK_DEVS OKController::ok_devs = OK_DEVS();
DEV_NAMES OKController::dev_names = DEV_NAMES();
OKS OKController::oks = OKS();
OKS OKController::dynamic_oks = OKS();
OK_NAME_MAPPING OKController::ok2name = OK_NAME_MAPPING();
ADDR_WORDS_MAPPING OKController::addr_words = ADDR_WORDS_MAPPING();

class OkDataInitializer : public OKController
{
public:
	OkDataInitializer()
	{
		Init();
	}

	bool Init()
	{
		const wchar_t* pDataRes = static_cast<const wchar_t*>(ResourceLoader().GetResourcePtr(L"IDR_OKDATA", L"OKDATA"));
		if (!pDataRes)
			return false;

		int size = ResourceLoader().GetResourceSize(L"IDR_OKDATA", L"OKDATA") / sizeof(wchar_t);

		std::wstringstream dataStream;
		dataStream.write(pDataRes, size);

		boost::property_tree::wptree T;
		try
		{
			read_xml(dataStream, T);
			//std::wstring fcont = dataStream.str();

			auto okdata = T.get_child(L"OKData"); // 1st node
			int devIdx = 0;

			BOOST_FOREACH(const boost::property_tree::wptree::value_type & devNode, okdata)
			{
				if (devNode.first.compare(L"device"))
					continue;

				std::wstring devName = devNode.second.get_child(L"<xmlattr>.name").data();
				dev_names[QString::fromStdWString(devName)] = devIdx;

				BOOST_FOREACH(const wptree::value_type &messageNode, devNode.second)
				{
					if (messageNode.first.compare(L"ok"))
						continue;

					int okId = messageNode.second.get_child(L"<xmlattr>.id").get_value<int>();
					std::wstring okName = messageNode.second.get_child(L"<xmlattr>.name").data();
					std::wstring okDesc = messageNode.second.get_child(L"<xmlattr>.descr").data();

					int okAddr = messageNode.second.get_child(L"<xmlattr>.mkoAddr").get_value<int>();
					int okSAddr = messageNode.second.get_child(L"<xmlattr>.mkoSAddr").get_value<int>();
					int okWord = messageNode.second.get_child(L"<xmlattr>.mkoWord").get_value<int>();

					int okBitStart = messageNode.second.get_child(L"<xmlattr>.mkoBitStart").get_value<int>();
					int okBitCount = messageNode.second.get_child(L"<xmlattr>.mkoBitCount").get_value<int>();

					int okCbkMsg = messageNode.second.get_child(L"<xmlattr>.cbkMsg").get_value<int>();
					int okCbkWord = messageNode.second.get_child(L"<xmlattr>.cbkWordNum").get_value<int>();

					std::vector<OK_CONSTANT> fields;
					BOOST_FOREACH(const wptree::value_type &stateNode, messageNode.second)
					{
						if (stateNode.first.compare(L"state"))
							continue;

						std::wstring stateName = stateNode.second.get_child(L"<xmlattr>.descr").data();
						unsigned int stateValue = stateNode.second.get_child(L"<xmlattr>.value")\
							.get_value<unsigned int>();
						fields.push_back(OK_CONSTANT(stateValue, QString::fromStdWString(stateName)));
					}

					OKDATA okData = OKDATA(okBitStart, okBitStart + okBitCount - 1,
						QString::fromStdWString(okDesc), fields);

					oks[okId] = OKDesc(okAddr, okSAddr, okWord,
						okData, okCbkMsg, okCbkWord);

					ok_devs[okId] = devIdx;

					if (okName.empty())
						ok2name.insert(
							OK_NAME_MAPPING::value_type(okId, QString("__%1").arg(okId))
						);
					else
						ok2name.insert(
							OK_NAME_MAPPING::value_type(okId, QString::fromStdWString(okName))
						);

					int addrHash = getAddrHash(static_cast<unsigned char>(okAddr), 
						static_cast<unsigned char>(okSAddr));
					auto it = addr_words.find(addrHash);

					if (it == addr_words.end())
						addr_words[addrHash] = okWord;
					else if (it->second < (okWord))
						it->second = okWord;
				}

				devIdx++;
			}

			//MessageBox(0, QString("Entries: %1/%2/%3/%4")\
			//	.arg(OKController::ok_devs.size())
			//	.arg(OKController::dev_names.size())
			//	.arg(OKController::oks.size())
			//	.arg(OKController::ok2name.size()).toStdWString().c_str()
			//	, L"", 32);
			return true;
		}
		catch (const std::exception&)
		{
			return false;
		}
	}};

static OkDataInitializer okInit;
