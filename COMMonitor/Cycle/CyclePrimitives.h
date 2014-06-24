#ifndef CYCLEPRIMITIVES_H
#define CYCLEPRIMITIVES_H

#include <QString>
#include <QVariantList>

class BaseXChgListener;

namespace BUCycle
{
	// Описывает обмен на шине МКО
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

	// Фильтр для значения
	struct ValueFilter
	{
		int valueLo;
		int valueHi;
		int mask;

		bool Check(int value);
	};

	// Базовый интерфейс для формирования листенеров для различных типов обменов
	struct MkoBaseXchg
	{
		MkoXchgEndpoint mkoParms;
		
		virtual ~MkoBaseXchg() {};
		// Возвращает описание контролируемого обмена
		virtual QString Description() = 0;
		// Создаёт листенер для обмена
		virtual BaseXChgListener* MakeAndConfigureListener() = 0;
	};

	// Описывает операцию чтения-записи данных по шине МКО
	struct MkoDataXchg : public MkoBaseXchg
	{
		QList<ValueFilter> values;
		bool isReadOperation;

		QString Description() override;
		BaseXChgListener* MakeAndConfigureListener() override;
	private:
		QVariantList buildXChgFilter();
	};

	// Описывает обмен в формате Ф4
	struct MkoF4Xchg : public MkoBaseXchg
	{
		int f4cmd;

		QString Description() override;
		BaseXChgListener* MakeAndConfigureListener() override;
	};

	// Описывает запрещённый обмен 
	struct MkoForbiddenXchg : public MkoBaseXchg
	{
		bool isReadOperation;

		QString Description() override;
		BaseXChgListener* MakeAndConfigureListener() override;
	};

}

#endif // CYCLEPRIMITIVES_H
