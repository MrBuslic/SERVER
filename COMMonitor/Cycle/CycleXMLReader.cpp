#include "CycleXMLReader.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/foreach.hpp>

#include <QString>
#include <QTime>

namespace BUCycle
{
	using namespace boost::property_tree;

	static double TimeToSeconds( const std::wstring& bv )
	{
		return QTime::fromString("00:00:00", "hh:mm:ss").\
			secsTo(QTime::fromString(QString::fromStdWString(bv.c_str()), "hh:mm:ss"));
	}

	static MkoXchg MkoXchg_fromXML(wptree node)
	{
		MkoXchg ret;
		ret.line = node.get<int>(L"<xmlattr>.line");
		ret.addr = node.get<int>(L"<xmlattr>.addr");
		ret.saddr = node.get<int>(L"<xmlattr>.saddr");
		ret.wordStart = node.get<int>(L"<xmlattr>.wordStart");
		ret.wordNum = node.get<int>(L"<xmlattr>.wordNum");
		return ret;
	}

	static ValueFilter ValueFilter_fromXML(wptree node)
	{
		ValueFilter ret;
		ret.valueLo = node.get<int>(L"<xmlattr>.valueLo");
		ret.valueHi = node.get<int>(L"<xmlattr>.valueHi");
		ret.mask = node.get<int>(L"<xmlattr>.mask");
		return ret;
	}

	static MkoOperation MkoOperation_fromXML(wptree node)
	{
		MkoOperation ret;
		ret.parms = MkoXchg_fromXML(node.get_child(L"MkoXchg"));
		BOOST_FOREACH(const wptree::value_type & valNode, node.get_child(L"Values"))
		{
			if (valNode.first.compare(L"Value"))
				continue;
			ret.values.push_back(ValueFilter_fromXML(valNode.second));
		}
		return ret;
	}

	static WaitOperation WaitOperation_fromXML(wptree node)
	{
		WaitOperation ret;
		ret.delay = node.get<int>(L"<xmlattr>.delay");
		return ret;
	}

	static OkOperation OkOperation_fromXML(wptree node)
	{
		OkOperation ret;
		BOOST_FOREACH(const wptree::value_type & block, node)
		{
			if (block.first.compare(L"Block"))
				continue;

			ValueFilter flt = ValueFilter_fromXML(block.second.get_child(L"Value"));
			std::list<int> vals;

			BOOST_FOREACH(const wptree::value_type & value, block.second.get_child(L"OkIDs"))
			{
				if (value.first.compare(L"Ok"))
					continue;
				vals.push_back(value.second.get<int>(L"<xmlattr>.id"));
			}

			ret.values.push_back(OkOperation::OkValues(vals, flt));
		}
		return ret;
	}

	static Stage::Ptr StagePtr_fromXML(wptree node)
	{
		if (!node.get(L"<xmlattr>.dummy", L"").empty())
		{
			return nullptr;
		}

		Stage::Ptr pStage = Stage::Ptr(new Stage());
		pStage->id = node.get<int>(L"<xmlattr>.id");
		pStage->descr = node.get<std::wstring>(L"<xmlattr>.descr");
		pStage->startTime = TimeToSeconds(node.get<std::wstring>(L"<xmlattr>.time"));

		pStage->kuName = node.get<std::wstring>(L"MKO.<xmlattr>.kuName");
		pStage->initialOp = MkoOperation_fromXML(node.get_child(L"MKO.MkoOp"));

		BOOST_FOREACH(const wptree::value_type & opNode, node.get_child(L"Operations"))
		{
			BaseOperation::Ptr opPtr;
			if (!opNode.first.compare(L"OkOp"))
			{
				opPtr = BaseOperation::Ptr(
					new OkOperation(OkOperation_fromXML(opNode.second))
					);
			}
			else if (!opNode.first.compare(L"MkoOp"))
			{
				opPtr = BaseOperation::Ptr(
					new MkoOperation(MkoOperation_fromXML(opNode.second))
					);
			}
			else if (!opNode.first.compare(L"WaitOp"))
			{
				opPtr = BaseOperation::Ptr(
					new WaitOperation(WaitOperation_fromXML(opNode.second))
					);
			}
			else
				throw std::invalid_argument("Unsupported operation type!");

			pStage->operations.push_back(opPtr);
		}

		return pStage;
	}

	Cycle::Ptr Load( const std::string& fname )
	{
		wptree T;
		try
		{
			read_xml(fname, T);

			Cycle::Ptr ret = Cycle::Ptr(new Cycle());

			auto cycleData = T.get_child(L"Cycle"); // root node

			BOOST_FOREACH(const wptree::value_type & stageNode, cycleData)
			{
				if (stageNode.first.compare(L"Stage"))
					continue;

				Stage::Ptr pStage = StagePtr_fromXML(stageNode.second);
				if (pStage.get())
					ret->operations.push_back(pStage);
			}

			return ret;
		}
		catch( const std::exception& )
		{
			return nullptr;
		}
		return nullptr;
	}
}
