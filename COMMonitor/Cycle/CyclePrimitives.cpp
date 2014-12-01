#include "CycleCore.h"

#include "../Listeners/XChg.h"
#include <cassert>

namespace BUCycle
{

	bool ValueFilter::Check( int value )
	{
		int maskedValue = (value & mask);
		return ((maskedValue >= (valueLo & mask)) &&
			(maskedValue <= (valueHi & mask)));
	}

	QString MkoXchgEndpoint::GetSwdDescription()
	{
		switch(swd)
		{
		case BaseXChgListener::SWD_IGNORE:
			return "ОС: не контролируется";
		case BaseXChgListener::SWD_NOFLAGS:
			return "ОС: без признаков";
		case BaseXChgListener::SWD_NOREPLY:
			return "ОС: отсутствует";
		case BaseXChgListener::SWD_IGNOREFLAGS:
			return "ОС: признаки не контролируются";
		default:
			return QString("ОС: 0x%1").arg(swd, 0, 16);
		}
	};

	QString MkoXchgEndpoint::Description()
	{
		if (wordNum > 1)
			return QString(" (%1/%2/%3: %4+%5 сл., %6)").arg(line)\
			.arg(addr).arg(saddr).arg(wordStart).arg(wordNum)\
			.arg(GetSwdDescription());
		else
			return QString(" (%1/%2/%3: %4 сл., %5)").arg(line)\
			.arg(addr).arg(saddr).arg(wordStart)\
			.arg(GetSwdDescription());
	}


	QVariantList MkoDataXchg::buildXChgFilter()
	{
		QVariantList innerFilter, messageFilter, topmostList;
		assert(mkoParms.wordNum == std::distance(values.begin(), values.end()));

		int idx = mkoParms.wordStart;
		auto it = values.begin();
		for (	; it != values.end(); ++it, ++idx)
		{
			innerFilter.push_back(QVariantList() << idx << it->valueLo 
				<< it->mask << it->valueHi);
		}

		messageFilter.push_back(innerFilter);
		return messageFilter;
	}

	QString MkoDataXchg::Description()
	{
		QString opDescr = isReadOperation ? "чтение" : "запись";
		return opDescr + mkoParms.Description();
	}

	BaseXChgListener* MkoDataXchg::MakeAndConfigureListener()
	{
		DataXChgListener* pListener = new DataXChgListener(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, mkoParms.saddr,
			buildXChgFilter(), isReadOperation);
		pListener->setupAwaitedSWD(mkoParms.swd);
		return pListener;
	}


	BaseXChgListener* MkoF4Xchg::MakeAndConfigureListener()
	{
		F4XChgListener* pListener = new F4XChgListener(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, f4cmd);
		pListener->setupAwaitedSWD(mkoParms.swd);
		return pListener;
	}

	QString MkoF4Xchg::Description()
	{
		return QString(" Ф4(%1/%2: команда %3, %4)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(f4cmd).arg(mkoParms.GetSwdDescription());
	}


	BaseXChgListener* MkoForbiddenXchg::MakeAndConfigureListener()
	{
		DataXChgListener* pListener = new DataXChgListener(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, mkoParms.saddr,
			QVariantList(), isReadOperation);
		return pListener;
	}

	QString MkoForbiddenXchg::Description()
	{
		QString subaddr = (mkoParms.saddr == 0) ? QString("%1").arg(mkoParms.saddr) : "все"; 
		return QString(" Запрещённые команды(%1/%2, %3 п/а)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(subaddr);
	}
}
