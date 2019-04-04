#ifndef CYCLEPRIMITIVES_H
#define CYCLEPRIMITIVES_H

#include <QString>
#include <QVariantList>
#include <memory>

class BaseXChgListener;
//typedef std::shared_ptr<BaseXChgListener> XChgListenerPtr;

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
		typedef std::unique_ptr<MkoBaseXchg> UPtr;

		MkoXchgEndpoint mkoParms;
		//MkoBaseXchg(const MkoBaseXchg&) = delete;
		
		virtual ~MkoBaseXchg() {};
		// Возвращает описание контролируемого обмена
		virtual QString Description() = 0;
		// Создаёт листенер для обмена
		virtual std::shared_ptr<BaseXChgListener> MakeAndConfigureListener() = 0;
	};

	// Описывает операцию чтения-записи данных по шине МКО
	struct MkoDataXchg : public MkoBaseXchg
	{
		typedef std::unique_ptr<MkoDataXchg> UPtr;

		QList<ValueFilter> values;
		bool isReadOperation;

		QString Description() override;
		std::shared_ptr<BaseXChgListener> MakeAndConfigureListener() override;
	protected:
		QVariantList buildXChgFilter();
	};

	// Описывает обмен в формате Ф4
	struct MkoF4Xchg : public MkoBaseXchg
	{
		typedef std::unique_ptr<MkoF4Xchg> UPtr;

		int f4cmd;

		QString Description() override;
		std::shared_ptr<BaseXChgListener> MakeAndConfigureListener() override;
	};

	// Описывает запрещённый обмен 
	struct MkoForbiddenXchg : public MkoDataXchg
	{
		typedef std::unique_ptr<MkoForbiddenXchg> UPtr;

		QString Description() override;
	};

}

#endif // CYCLEPRIMITIVES_H
