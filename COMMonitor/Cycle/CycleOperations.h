#ifndef CYCLEOPERATIONS_H
#define CYCLEOPERATIONS_H

#include "CyclePrimitives.h"
#include "BU_ArrayIDs.h"

#include <QObject>
#include <QVariantList>

class BaseXChgListener;
class DataXChgListener;
class DummyXChgListener;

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
		void DebugMessages(const QVariantList& msgs);

		virtual bool Setup() = 0;
		virtual void ForceStop() = 0;
		virtual QString Description() = 0;

	signals:
		void Completed(QString message = "");
	};

	class WaitOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit WaitOperation(QObject* parent = nullptr);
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
	
	private slots:
			void onTimer();

	private:
		static const int OK_DELAY = 4;		
		QString VerifyOKNumbers();
	};

	class BaseMkoOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit BaseMkoOperation(QObject* parent = nullptr);

		void SetTimeout(double tout);
		void SetStartTime(double stime);
		void SetEndTime(double etime);

	protected:
		static const int OP_TIMEOUT = 4;
		double startTime, endTime, timeout;
	};

	class MkoOperation : public BaseMkoOperation
	{
		Q_OBJECT
	public:
		explicit MkoOperation(QObject* parent = nullptr);
		~MkoOperation();

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		QList<MkoBaseXchg*> operations;

	protected slots:
		void onExchangeResult(BaseXChgListener* pXChgListener);

	protected:
		BaseXChgListener* SetupOperation(MkoBaseXchg* op);

		QList<BaseXChgListener*> pListeners;
		int nCompletedListeners;
	};

	class ForbiddenMkoOperation : public BaseMkoOperation
	{
		Q_OBJECT
	public:
		explicit ForbiddenMkoOperation(QObject* parent = nullptr);
		~ForbiddenMkoOperation();

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		MkoForbiddenXchg* opDescr;

	protected slots:
		void onExchangeResult(BaseXChgListener* pXChgListener);

	protected:
		DataXChgListener* pListener;
	};

	class OnboardTimeWaitOperation : public BaseMkoOperation
	{
		Q_OBJECT
	public:
		explicit OnboardTimeWaitOperation(QObject* parent = nullptr);

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

	protected slots:
		void onExchangeResult(BaseXChgListener* pXChgListener);

	protected:
		DummyXChgListener* pListener;
	};

	class DataArrayVerification : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit DataArrayVerification(QObject* parent = nullptr);

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		void SetArrayType(QString sType1);
		void AddOption(int elemId, QString refValue);

	private slots:
		void onTimer();

	private:
		static const int DATA_DELAY = 5;
		QVariantList refValues;
		BU_Data::DataArrayId arrId;
		QString mName;
	};
}

#endif // CYCLEOPERATIONS_H
