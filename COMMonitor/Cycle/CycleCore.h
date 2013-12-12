#ifndef CYCLECORE_H
#define CYCLECORE_H

#include "CyclePrimitives.h"
#include "CycleOperations.h"

namespace BUCycle
{
	class ILineAccessor
	{
	public:
		virtual ~ILineAccessor() {};
		virtual void setupListener(BaseXChgListener* pListener, bool state) = 0;
		virtual QVariantList getOkValues(const QVariantList& ids) = 0;
	};

	class Stage : public QObject
	{
		Q_OBJECT
	public:
		Stage(QObject* pParent);
		typedef QList<BaseOperation*> Operations;

		int id;
		double startTime;
		QString descr;
		QString kuName;

		MkoOperation* initialOp;
		Operations operations;

		void Setup();
		void ForceStop();

		void SetExternalInterface(ILineAccessor* ptr);

	signals:
		void StageComplete(int _id, bool result, QVariantList messages);
	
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
		void reportResult(bool successFlag);
		//QList<QString> operationResults;
		QVariantList operationResults;
		Operations::iterator currentOp;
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
		const QVariantList& getMessages();
	
	public slots:
		void onStageComplete(int id, bool result, QVariantList messages);

	signals:
		void Completed(bool result, QVariantList messages);

	private:
		bool successFlag;
		QVariantList allMessages;
		QList<int> passedStageIDs;
		QList<Stage*> stages;
	};
}

#endif // CYCLECORE_H
