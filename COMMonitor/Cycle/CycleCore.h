#ifndef CYCLECORE_H
#define CYCLECORE_H

#include <list>
#include <vector>
#include <tuple>
#include <string>

#include <QObject>
#include <QVariantList>

class XChgListener;

namespace BUCycle
{
	class ILineAccessor
	{
	public:
		virtual ~ILineAccessor() {};
		virtual void setupListener(XChgListener* pListener, bool state) = 0;
		virtual QVariantList getOkValues(const QVariantList& ids) = 0;
	};

	struct MkoXchgEndpoint
	{
		int line;
		int addr;
		int saddr;
		int wordStart;
		int wordNum;
	};

	struct ValueFilter
	{
		int valueLo;
		int valueHi;
		int mask;

		bool Check(int value);
	};

	struct MkoXchg
	{
		MkoXchgEndpoint mkoParms;
		QList<ValueFilter> values;

		QVariantList buildXChgFilter();
		QString Description();
	};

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

		typedef std::pair<std::list<int>, ValueFilter> OkValues;
		std::list<OkValues> values;
	};

	class MkoOperation : public BaseOperation
	{
		Q_OBJECT
		static const int OP_TIMEOUT = 4;
	public:
		explicit MkoOperation(QObject* parent = nullptr);

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		void SetTimeout(int timeoutSeconds);
		void SetStartTime(double stime);
		
		QList<MkoXchg> operations;
	private slots:
		void onExchangeResult(XChgListener* pXChgList);

	private:
		int timeout;
		double startTime;
		QVariantList buildXChgFilter();

		QList<XChgListener*> pListeners;
		int nCompletedListeners;
	};

	class Stage : public QObject
	{
		Q_OBJECT
	public:
		Stage(QObject* pParent);
		typedef std::list<BaseOperation*> Operations;

		int id;
		double startTime;
		std::wstring descr;
		std::wstring kuName;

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
		std::vector<int> passedStageIDs;
		std::vector<Stage*> stages;
	};
}

#endif // CYCLECORE_H
