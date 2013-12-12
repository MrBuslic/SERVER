#ifndef CYCLEOPERATIONS_H
#define CYCLEOPERATIONS_H

#include "CyclePrimitives.h"

#include <QObject>
#include <QVariantList>

class BaseXChgListener;

namespace BUCycle
{
	class ILineAccessor;
	
	class BaseOperation : public QObject
	{
		Q_OBJECT
	protected:
		ILineAccessor* pExt;
	public:
		explicit BaseOperation(QObject* parent) \
			: QObject(parent), pExt(nullptr) {};
		void SetExternalInterface(ILineAccessor* ptr) 
			{ pExt  = ptr; }

		virtual bool Setup() = 0;
		virtual void ForceStop() = 0;
		virtual QString Description() = 0;

	signals:
		void Completed(QString message);
	};

	class WaitOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		WaitOperation(QObject* parent = nullptr);
		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		int delay;

	private slots:
		void onWaitCompleted();
	};

	class OkOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit OkOperation(QObject* parent = nullptr);
		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		typedef QPair<QList<int>, ValueFilter> OkValues;
		QList<OkValues> values;
	private:
		void VerifyOKNumbers();
	};

	class MkoOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit MkoOperation(QObject* parent = nullptr);
		~MkoOperation();

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		void SetTimeout(int timeoutSeconds);
		void SetStartTime(double stime);

		QList<MkoBaseXchg*> operations;

	protected slots:
		void onExchangeResult(BaseXChgListener* pXChgList);

	protected:
		static const int OP_TIMEOUT = 4;

		BaseXChgListener* SetupOperation(MkoBaseXchg* op);

		QList<BaseXChgListener*> pListeners;
		double startTime;
		int timeout;
		int nCompletedListeners;
	};
}

#endif // CYCLEOPERATIONS_H
