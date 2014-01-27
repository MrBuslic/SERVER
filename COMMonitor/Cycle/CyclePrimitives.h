#ifndef CYCLEPRIMITIVES_H
#define CYCLEPRIMITIVES_H

#include <QString>
#include <QVariantList>

class BaseXChgListener;

namespace BUCycle
{
	struct MkoXchgEndpoint
	{
		int line;
		int addr;
		int saddr;
		int wordStart;
		int wordNum;
		int swd;

		QString GetSwdDescription();
		QString Description();
	};

	struct ValueFilter
	{
		int valueLo;
		int valueHi;
		int mask;

		bool Check(int value);
	};

	struct MkoBaseXchg
	{
		MkoXchgEndpoint mkoParms;
		
		virtual ~MkoBaseXchg() {};
		virtual QString Description() = 0;
		virtual BaseXChgListener* SetupListener() = 0;
	};

	struct MkoDataXchg : public MkoBaseXchg
	{
		QList<ValueFilter> values;
		bool isReadOperation;

		QString Description() override;
		BaseXChgListener* SetupListener() override;
	private:
		QVariantList buildXChgFilter();
	};

	struct MkoF4Xchg : public MkoBaseXchg
	{
		int f4cmd;

		QString Description() override;
		BaseXChgListener* SetupListener() override;
	};

	struct MkoForbiddenXchg : public MkoBaseXchg
	{
		bool isReadOperation;

		QString Description() override;
		BaseXChgListener* SetupListener() override;
	};

}

#endif // CYCLEPRIMITIVES_H
