#ifndef CYCLECORE_H
#define CYCLECORE_H

#include "CyclePrimitives.h"
#include "CycleOperations.h"
#include "BU_ArrayIDs.h"

namespace BUCycle
{
	class ILineAccessor
	{
	public:
		virtual ~ILineAccessor() {};
		virtual void setupListener(BaseXChgListener* pListener, bool state) = 0;
		virtual QVariantList getOkValues(const QVariantList& ids) = 0;
		virtual QVariantList getArray(const BU_Data::DataArrayId arrId) = 0;
		virtual void addDebugMessages(const QVariantList& msgs) = 0;
	};

	class Stage : public QObject
	{
		Q_OBJECT
	public:
		Stage(QObject* pParent);
		typedef QList<BaseOperation*> Operations;

		int id;
		bool noFailures;
		QString descr;
		QString kuName;

		double startTime, endTime, waitTime;
		QString timeLimits;

		BaseMkoOperation* initialOp;
		Operations operations;

		void Setup();
		void ForceStop();

		void SetExternalInterface(ILineAccessor* ptr);
		
		QVariantList GetCurrentMessages();

	signals:
		void StageComplete(int _id, bool result, QString extraInfo, QVariantList messages);

	public slots:
		void onOperationCompleted(QString result);
		void onInitialOpCompleted(QString result);
	
	private:
		enum State 
		{
			ss_Invalid = 0,
			ss_WaitingInitial,
			ss_WaitingOperaton,
			ss_WaitingStop,
			ss_Completed
		};
		
		State currentState;
		//QList<QString> operationResults;
		QVariantList operationResults;
		Operations::iterator currentOp;
		ILineAccessor* pExt;

		void reportResult(bool successFlag);
		QVariantList getCurrentOpDescr();
	};

	class Cyclogram : public QObject
	{
		Q_OBJECT
	public:
		void SetExternalInterface(ILineAccessor* ptr);
		void FilterStages(const QVariantList& validIDs);
		void RegisterStage(Stage* ptr);

		void Setup();
		void ForceStop();

		bool getSuccess();
		QVariantList getMessages();
	
	public slots:
		void onStageComplete(int id, bool result, QString extraInfo, QVariantList messages);

	signals:
		void Completed(bool result, QVariantList messages);
		void EmitStageMessages(QVariantList messages);

	private:
		bool successFlag;
		QVariantList allMessages;
		QList<int> passedStageIDs;
		QList<Stage*> stages;
	};
}

#endif // CYCLECORE_H
