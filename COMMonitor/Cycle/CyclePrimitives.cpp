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
		if (mkoParms.wordNum == 0)
			return QVariantList();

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

	std::shared_ptr<BaseXChgListener> MkoDataXchg::MakeAndConfigureListener()
	{
		std::shared_ptr<DataXChgListener> pListener = std::make_shared<DataXChgListener>(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, mkoParms.saddr,
			buildXChgFilter(), isReadOperation);
		pListener->setupAwaitedSWD(mkoParms.swd);
		return std::static_pointer_cast<BaseXChgListener>(pListener);
	}


	std::shared_ptr<BaseXChgListener> MkoF4Xchg::MakeAndConfigureListener()
	{
		std::shared_ptr<F4XChgListener> pListener = std::make_shared<F4XChgListener>(-1, true);
		pListener->setup(mkoParms.line, mkoParms.addr, f4cmd);
		pListener->setupAwaitedSWD(mkoParms.swd);
		return std::static_pointer_cast<BaseXChgListener>(pListener);
	}

	QString MkoF4Xchg::Description()
	{
		return QString(" Ф4(%1/%2: команда %3, %4)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(f4cmd).arg(mkoParms.GetSwdDescription());
	}

	QString MkoForbiddenXchg::Description()
	{
		QString subaddr = (mkoParms.saddr == 0) ? "все" : 
			QString("%1").arg(mkoParms.saddr); 
		QString wordDescr = (mkoParms.wordNum == 0) ? "все" :
			QString("%1").arg(mkoParms.wordNum);

		return QString(" Запрещённые команды(%1/%2, %3 п/а, %4 СД)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(subaddr).arg(wordDescr);
	}
}
