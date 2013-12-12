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
		if (mkoParms.wordNum > 1)
			return QString(" (%1/%2/%3: %4-%5 сл.)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(mkoParms.saddr).arg(mkoParms.wordStart)\
			.arg(mkoParms.wordStart + mkoParms.wordNum);
		else
			return QString(" (%1/%2/%3: %4 сл.)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(mkoParms.saddr).arg(mkoParms.wordStart);
	}

	BaseXChgListener* MkoDataXchg::SetupListener()
	{
		DataXChgListener* pListener = new DataXChgListener(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, mkoParms.saddr,
			buildXChgFilter(), true);
		return pListener;
	}

	BaseXChgListener*  MkoF4Xchg::SetupListener()
	{
		F4XChgListener* pListener = new F4XChgListener(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, f4cmd);
		return pListener;
	}

	QString MkoF4Xchg::Description()
	{
		return QString(" Ф4(%1/%2: команда %3)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(f4cmd);
	}

}
