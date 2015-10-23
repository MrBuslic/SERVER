#include "CycleXMLReader.h"

#include "CycleCore.h"
#include "../Listeners/XChg.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/foreach.hpp>

#include <boost/assign.hpp>

#include <QString>
#include <QTime>
#include <QTextCodec>

namespace BUCycle
{
	using namespace boost::property_tree;

	static MkoXchgEndpoint MkoXchgEndpoint_fromXML(const wptree& node)
	{
		MkoXchgEndpoint ret;
		ret.line = node.get<int>(L"<xmlattr>.line");
		ret.addr = node.get<int>(L"<xmlattr>.addr");
		ret.saddr = node.get<int>(L"<xmlattr>.saddr");
		ret.wordStart = node.get<int>(L"<xmlattr>.wordStart");
		ret.wordNum = node.get<int>(L"<xmlattr>.wordNum");
		
		std::wstring swdStr = node.get<std::wstring>(L"<xmlattr>.replyWord");
		if (!swdStr.compare(L"NOFLAGS"))
			ret.swd = BaseXChgListener::SWD_NOFLAGS;
		else if (!swdStr.compare(L"NOREPLY"))
			ret.swd = BaseXChgListener::SWD_NOREPLY;
		else if (!swdStr.compare(L"IGNOREFLAGS"))
			ret.swd = BaseXChgListener::SWD_IGNOREFLAGS;
		else if (!swdStr.compare(L"IGNORE"))
			ret.swd = BaseXChgListener::SWD_IGNORE;
		else 
			ret.swd = node.get<int>(L"<xmlattr>.replyWord");

		return ret;
	}

	static ValueFilter ValueFilter_fromXML(const wptree& node)
	{
		ValueFilter ret;
		ret.valueLo = node.get<int>(L"<xmlattr>.valueLo");
		ret.valueHi = node.get<int>(L"<xmlattr>.valueHi");
		ret.mask = node.get<int>(L"<xmlattr>.mask");
		return ret;
	}

	static MkoDataXchg* MkoDataXchg_fromXML(const wptree& node)
	{
		MkoDataXchg* ret = new MkoDataXchg();
		ret->mkoParms = MkoXchgEndpoint_fromXML(node.get_child(L"MkoXchg"));
		ret->isReadOperation = (!node.get<std::wstring>(L"<xmlattr>.read").compare(L"True"));

		BOOST_FOREACH(const wptree::value_type & valNode, node.get_child(L"Values"))
		{
			if (valNode.first.compare(L"Value"))
				continue;
			ret->values.push_back(ValueFilter_fromXML(valNode.second));
		}
		return ret;
	}

	static MkoF4Xchg* MkoF4Xchg_fromXML(const wptree& node)
	{
		MkoF4Xchg* ret = new MkoF4Xchg();
		ret->mkoParms = MkoXchgEndpoint_fromXML(node.get_child(L"MkoXchg"));
		ret->f4cmd = node.get<int>(L"<xmlattr>.value");
		return ret;
	}

	static MkoForbiddenXchg* MkoForbiddenXchg_fromXML(const wptree& node)
	{
		MkoForbiddenXchg* ret = new MkoForbiddenXchg();
		ret->mkoParms = MkoXchgEndpoint_fromXML(node.get_child(L"MkoXchg"));
		ret->isReadOperation = (!node.get<std::wstring>(L"<xmlattr>.read").compare(L"True"));
		return ret;
	}

	//////////////////////////////////////////////////////////////////////////
	static BaseOperation* MkoOperation_fromXML(const wptree& node, QObject* parent = nullptr)
	{
		if (node.get_child_optional(L"ForbiddenExchange"))
		{
			ForbiddenMkoOperation* ret = new ForbiddenMkoOperation(parent);
			ret->opDescr = MkoForbiddenXchg_fromXML(node.get_child(L"ForbiddenExchange"));
			return ret;
		}
		else if (node.get_child_optional(L"OnboardAwait"))
		{
			return new OnboardTimeWaitOperation(parent);
		}
		else
		{
			MkoOperation* ret = new MkoOperation(parent);
			BOOST_FOREACH(const wptree::value_type & opNode, node/*.get_child(L"Operations")*/)
			{
				if (!opNode.first.compare(L"DataXchg"))
					ret->operations.push_back(MkoDataXchg_fromXML(opNode.second));
				else if (!opNode.first.compare(L"F4Command"))
					ret->operations.push_back(MkoF4Xchg_fromXML(opNode.second));
				else if (opNode.first.compare(L"<xmlattr>"))
					throw std::invalid_argument("Unknown MkoEventType!");
			
			}
			return ret;
		}
	}

	static BaseOperation* WaitOperation_fromXML(const wptree& node, QObject* parent = nullptr)
	{
		WaitOperation* ret = new WaitOperation(parent);
		ret->delay = node.get<int>(L"<xmlattr>.delay");
		return ret;
	}

	static BaseOperation* DataArrayVerification_fromXML(const wptree& node, 
		QObject* parent = nullptr)
	{
		DataArrayVerification* ret = new DataArrayVerification(parent);
		ret->SetArrayType(QString::fromStdWString(node.get<std::wstring>(L"<xmlattr>.id")));
		BOOST_FOREACH(const wptree::value_type & valNode, node.get_child(L"Entries"))
		{
			if (valNode.first.compare(L"Entry"))
				continue;
			ret->AddOption(valNode.second.get<int>(L"<xmlattr>.num"),
				QString::fromStdWString(valNode.second.get<std::wstring>(L"<xmlattr>.value")));
		}
		return ret;
	}

	static BaseOperation* OkOperation_fromXML(const wptree& node, QObject* parent = nullptr)
	{
		OkOperation* ret = new OkOperation(parent);
		BOOST_FOREACH(const wptree::value_type & block, node)
		{
			if (block.first.compare(L"Block"))
				continue;

			ValueFilter flt = ValueFilter_fromXML(block.second.get_child(L"Value"));
			QList<int> vals;

			BOOST_FOREACH(const wptree::value_type & value, block.second.get_child(L"OkIDs"))
			{
				if (value.first.compare(L"Ok"))
					continue;
				vals.push_back(value.second.get<int>(L"<xmlattr>.id"));
			}

			ret->values.push_back(OkOperation::OkValues(vals, flt));
		}
		return ret;
	}
	
	static BaseOperation* OnboardTimeWaitOperation_fromXML(const wptree& node, QObject* parent = nullptr)
	{
		int startTime = node.get<int>(L"<xmlattr>.start");
		int endTime = node.get<int>(L"<xmlattr>.end");

		OnboardTimeWaitOperation* ret = new OnboardTimeWaitOperation(parent);
		ret->SetStartTime(startTime);
		ret->SetEndTime((endTime <= 0) ? startTime + 4 : endTime);
		return ret;	
	}
	//////////////////////////////////////////////////////////////////////////

	static QString fixFkenEncoding(const std::wstring& src)
	{
		std::string narrowstr(src.cbegin(), src.cend());
		return QString::fromUtf8(narrowstr.c_str());
	}

	static Stage* StagePtr_fromXML(const wptree& node, QObject* parent = nullptr)
	{
		if (!node.get(L"<xmlattr>.dummy", L"").empty())
		{
			return nullptr;
		}

		Stage* pStage = new Stage(parent);
		pStage->id = node.get<int>(L"<xmlattr>.id");
		
		pStage->descr = fixFkenEncoding(node.get<std::wstring>(L"<xmlattr>.descr"));

		pStage->startTime = node.get<double>(L"<xmlattr>.timeStart");
		pStage->endTime   = node.get<double>(L"<xmlattr>.timeEnd");
		pStage->waitTime  = node.get<double>(L"<xmlattr>.timeWait");
		
		pStage->deviceGroup = fixFkenEncoding(node.get<std::wstring>(L"<xmlattr>.group", L""));
		pStage->kuName = fixFkenEncoding(node.get<std::wstring>(L"InitialMkoEvent.<xmlattr>.kuName"));
		pStage->initialOp = static_cast<BUCycle::BaseMkoOperation *>\
			(MkoOperation_fromXML(node.get_child(L"InitialMkoEvent"), pStage));
		//pStage->initialOp->SetStartTime(pStage->startTime);

		typedef BaseOperation* (*tpOpParser)(const wptree&, QObject*);
		static const std::map<std::wstring, tpOpParser> parserMap = boost::assign::map_list_of\
			(L"OkOp",						&OkOperation_fromXML)
			(L"MkoOp",					&MkoOperation_fromXML)
			(L"WaitOp",					&WaitOperation_fromXML)
			(L"ArrayOp",				&DataArrayVerification_fromXML)
			(L"OnboardAwaitOp", &OnboardTimeWaitOperation_fromXML);

		BOOST_FOREACH(const wptree::value_type & opNode, node.get_child(L"Operations"))
		{
			auto it = parserMap.find(opNode.first);
			if (it == parserMap.end())
			{
				pStage->deleteLater();
				throw std::invalid_argument("Unsupported operation type!");
			}

			pStage->operations.push_back((*(it->second))(opNode.second, pStage));
		}

		return pStage;
	}

	Cyclogram* Cyclogram_LoadFromFile(const std::string& fname, QThread* targetThread)
{
		Cyclogram* ret = nullptr;
		wptree T;
		try
		{
			read_xml(fname, T);

			ret = new Cyclogram();
			auto cycleData = T.get_child(L"Cycle"); // root node

			BOOST_FOREACH(const wptree::value_type & stageNode, cycleData)
			{
				if (stageNode.first.compare(L"Stage"))
					continue;

				Stage* pStage = StagePtr_fromXML(stageNode.second, ret);
				if (pStage)
					ret->RegisterStage(pStage);
			}

			if (targetThread != nullptr)
				ret->moveToThread(targetThread);

			return ret;
		}
		catch( const std::exception& )
		{
			if (ret)
				ret->deleteLater();
			return nullptr;
		}
		return nullptr;
	}
}
