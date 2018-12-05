#ifndef CYCLECORE_H
#define CYCLECORE_H

#include "CyclePrimitives.h"
#include "CycleOperations.h"
#include "BU_ArrayIDs.h"
#include <QDateTime>
#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <loki/Singleton.h>

#ifndef SINGLETON_DEF
#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::NoDestroy> S##x;
#endif 


//#define MON_AUTO_CYCLOGRAM_CONNECTIONS

#ifdef MON_AUTO_CYCLOGRAM_CONNECTIONS
#define CORECONNTYPE 
#else
#define CORECONNTYPE , Qt::DirectConnection
#endif

namespace BUCycle
{
	class BU_Logger
	{
	private:
		BU_Logger()
		{
			log_file_name = QCoreApplication::applicationDirPath() + "/common.log"; 			
			QFile log_file(log_file_name);
			log_file.open(QIODevice::WriteOnly);
			log_file.close();
		}
		QString log_file_name;
		friend struct Loki::CreateUsingNew<BU_Logger>;
	public:
		void write(QString msg)
		{
			QFile log_file(log_file_name);
			log_file.open(QIODevice::Append);
			QTextStream log_stream(&log_file);
			log_stream << msg << "\n";
			log_file.close();
		}
	};

	SINGLETON_DEF(BU_Logger);

	// Методы, предоставляемые элементам циклограммы
	class ILineAccessor : public QObject
	{
		Q_OBJECT
	public:
		virtual ~ILineAccessor() {};
		// Устанавливает листенер в указанное состояние
		virtual void enableListener(std::shared_ptr<BaseXChgListener> pListener) = 0;
		virtual void disableListener(std::shared_ptr<BaseXChgListener> pListener) = 0;
		// Возвращает список значений ОКов в предыдущий такт СПО-БУ
		virtual QVariantList getOkValues(const QVariantList& ids) = 0;
		// Возвращает значения элементов массива в предыдущий такт СПО-БУ
		virtual QVariantList getArray(const BU_Data::DataArrayId arrId) = 0;
		// Выводит отладочные сообщения в журнал клиента
		virtual void addDebugMessages(const QVariantList& msgs) = 0;
	signals:
		void OnboardTimeTick(int newTime, QDateTime newUTCTime);
	};

	// Описывает шаг циклограммы
	class Stage : public QObject
	{
		Q_OBJECT
	public:
		Stage(QObject* pParent);
		// Список входящих в шаг операций контроля
		typedef QList<BaseOperation*> Operations;

		// Номер шага
		int id;
		// Флаг успешности выполненных операций
		bool noFailures;
		// Описание шага
		QString descr;
		// Название команды, выдаваемой на шаге
		QString kuName;
		// Название устройства или группы операций, к которой относится данный шаг
		QString deviceGroup;

		// Времена начала и окончания шага
		double startTime, endTime, waitTime;
		// Хранит текстовое описание временных границ шага
		QString timeLimits;

		// Начальная операция шага
		BaseMkoOperation* initialOp;
		// Список операций шага
		Operations operations;

		// Выставляет шаг на контроль
		void Setup();
		void ForceStop();

		// Задаёт используемый операциями интерфейс доступа к монитору
		void SetExternalInterface(ILineAccessor* ptr);
		
		// Возврщает накопленные сообщения от операций
		QVariantList GetCurrentMessages();

signals:
		// Сигнализирует о завершении шага
		void StageComplete(int _id, bool result, QString extraInfo, QVariantList messages);

	public slots:
		void onOperationCompleted(QString result);
		void onInitialOpCompleted(QString result);
	
	private:
		// Возможные состояния шага
		enum State 
		{
			ss_Invalid = 0,
			ss_WaitingInitial,
			ss_WaitingOperaton,
			ss_WaitingStop,
			ss_Completed
		};
		
		// Состояние шага
		State currentState;
		// Результаты завершившихся операций
		QVariantList operationResults;
		// Указывает на операцию, обрабатываемую в настоящее время
		Operations::iterator currentOp;
		ILineAccessor* pExt;

		void reportResult(bool successFlag);
		// Возвращает описание текущей операции
		QVariantList getCurrentOpDescr();
	};

	// Интерфейс верхнего уровня циклограммы 
	// Содержит список шагов
	class Cyclogram : public QObject
	{
		Q_OBJECT
	public:
		typedef QMap<int, bool> STEP_TO_RESULT;
		typedef QMap<QString, bool> DEVICE_TO_RESULT;

		void SetExternalInterface(ILineAccessor* ptr);
		// Оставляет в циклограмме только перечисленные шаги
		void FilterStages(const QVariantList& validIDs);
		// Добавляет в список шагов новый
		void RegisterStage(Stage* ptr);

		// Возвращает признак беспроблемного выполнения шагов
		bool GetSuccess();
		// Возвращает накопленные сообщения от шагов циклограммы
		QVariantList getMessages();
		// Возвращает признак успешного завершения всех перечисленных операций
		static bool GetStagesSuccess(const STEP_TO_RESULT& source, const QVariantList& stepIDs);
		bool GetStagesSuccess(const QVariantList& stepIDs);
		// Возвращает признак успешного завершения всех операций, относящихся к указанной категории
		static bool GetDeviceSuccess(const DEVICE_TO_RESULT& source, const QString& device);
		bool GetDeviceSuccess(const QString& device);
		
	
	public slots:
		// Регистрируется при завершении каждого шага циклограммы
		void onStageComplete(int id, bool result, QString extraInfo, QVariantList messages);
		// Устанавливает все шаги циклограммы на контрль
		void Setup();
		// Принудительная остановка выполняющихся шагов и снятие циклограммы с контроля
		void ForceStop();
		//// Костыль под удаление после снятия всех листенеров
		//void SafeToDelete();

	signals:
		// Выдаётся при завершении всех шагов циклограммы
		void Completed(bool result, QVariantList messages, 
			BUCycle::Cyclogram::STEP_TO_RESULT cyclogramResults,
			BUCycle::Cyclogram::DEVICE_TO_RESULT deviceResults);
		// Выдаётся при завершении каждого шага циклограммы
		void EmitStageMessages(QVariantList messages);

	private:
		// Флаг успешного прохождения всех шагов
		bool successFlag;
		// Хранит сообщения от всех шагов циклограммы
		QVariantList allMessages;
		// Список завершившихся шагов
		QList<int> passedStageIDs;
		// Список всех контролируемых шагов
		QList<Stage*> stages;
		// Результаты проверки завершившихся шагов
		STEP_TO_RESULT stageResults;
		// Статус по отдельным устройствам
		DEVICE_TO_RESULT deviceResults;
	};
}

#endif // CYCLECORE_H
