#ifndef CYCLEOPERATIONS_H
#define CYCLEOPERATIONS_H

#include "CyclePrimitives.h"
#include "BU_ArrayIDs.h"

#include <QObject>
#include <QVariantList>
#include <QdateTime>
#include <exception>

class BaseXChgListener;
class DataXChgListener;
class DummyXChgListener;

namespace BUCycle
{
	class ILineAccessor;

	class CyclogramException : public std::runtime_error
	{
	public:
		explicit CyclogramException(const char* descr) 
			: std::runtime_error(descr) {};
	};

	
	// Базовый класс для всех операций в шаге циклограммы
	class BaseOperation : public QObject
	{
		Q_OBJECT
	protected:
		ILineAccessor* pExt;
	public:
		explicit BaseOperation(QObject* parent) \
			: QObject(parent), pExt(nullptr) {};
		void SetExternalInterface(ILineAccessor* ptr);
		// Выдача отладочных сообщений в журнал клиента
		void DebugMessages(const QVariantList& msgs);

		// Установка шага на контроль
		virtual bool Setup() = 0;
		// Принудительное завершение шага
		virtual void ForceStop() = 0;
		// Описание шага
		virtual QString Description() = 0;

signals:
		// Выдаётся при завершении шага.
		// Если ошибок не было, сообщение пустое; иначе содержит описание ошибки
		void Completed(QString message = "");

protected slots:
		virtual void OnTimeTick(int tickId, QDateTime UTC) {};
	};

	// Операция ожидания в течение заданного количества секунд
	class WaitOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit WaitOperation(QObject* parent = nullptr);
		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		// Время ожидания, секунды
		int delay;

	private slots:
		void onWaitCompleted();
	};

	// Операция контроля значений ОК. 
	// При установке ждёт OK_DELAY секунд, после чего запрашивает и сравнивает
	// значения сигналов ОК из **предыдущего** дискрета БВ
	// Считается успешной, если все значения совпали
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
		bool isWaitingForTick;
		// Фильтрует и отбрасывает несуществующие номера ОКов
		QString VerifyOKNumbers();

	protected slots:
		virtual void OnTimeTick(int tickId, QDateTime UTC);
	};

	// Базовый класс для операций, связанных с обменами МКО
	class BaseMkoOperation : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit BaseMkoOperation(QObject* parent = nullptr);

		// Задаёт время ожидания операции, в секундах
		void SetTimeout(double tout);
		void SetStartTime(double stime);
		void SetEndTime(double etime);

	protected:
		// Предельное время ожидания операции, по умолчанию
		static const int OP_TIMEOUT = 4;
		double startTime, endTime, timeout;
	};

	// Описывает несколько операций контроля обменов МКО, выполняемых совместно
	// Считается успешной, если будут обнаружены все контролируемые обмены
	class MkoOperation : public BaseMkoOperation
	{
		Q_OBJECT
	public:
		explicit MkoOperation(QObject* parent = nullptr);
		~MkoOperation();

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		// Список контролируемых обменов
		std::list<MkoBaseXchg::UPtr> operations;

	protected slots:
		// Принимает результат завершения операции контроля
		void onExchangeResult(BaseXChgListener* pXChgListener);

	protected:
		// Создаёт листенер для операции контроля
		std::shared_ptr<BaseXChgListener> BuildAndSetupListener(MkoBaseXchg* op);
		std::shared_ptr<BaseXChgListener> ResolveListenerPtr(BaseXChgListener* pListener) const;

		// Список созданных листенеров
		QList<std::shared_ptr<BaseXChgListener> > pListeners;
		// Счётчик завершившихся операций контроля
		int nCompletedListeners;
	};

	// Описывает запрещённый обмен по МКО
	// Считается успешной, если не обнаружит ни одного подходящего обмена
	class ForbiddenMkoOperation : public BaseMkoOperation
	{
		Q_OBJECT
	public:
		explicit ForbiddenMkoOperation(QObject* parent = nullptr);
		~ForbiddenMkoOperation();

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		// Описание запрещённого обмена
		MkoForbiddenXchg::UPtr opDescr;

	protected slots:
		void onExchangeResult(BaseXChgListener* pXChgListener);

	protected:
		std::shared_ptr<BaseXChgListener> pListener;
	};

	// Операция ожидания заданного значения БВ
	// Завершается успешно, если зафиксированы сообщения по МКО в заданный 
	// или больший момент БВ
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
		std::shared_ptr<DummyXChgListener> pListener;
	};

	// Операция сравнения массивов МКО
	// При установке ожидает DATA_DELAY секунд, после чего запрашивает и сравнивает
	// данные указанного массива из **предыдущего** дискрета БВ
	// Считается успешной, если все значения совпали
	class DataArrayVerification : public BaseOperation
	{
		Q_OBJECT
	public:
		explicit DataArrayVerification(QObject* parent = nullptr);

		bool Setup() override;
		void ForceStop() override;
		QString Description() override;

		// Задаёт имя контролируемого массива
		void SetArrayType(QString sType1);
		// Добавляет значение в список эталонных
		void AddOption(int elemId, QString refValue);

	protected slots:
		virtual void OnTimeTick(int tickId, QDateTime UTC);

	private:
		bool isWaitingForTick;
		// Список эталонных значений
		QVariantList refValues;
		// Идентификатор контролируемого массива
		BU_Data::DataArrayId arrId;
		// Имя массива
		QString mName;
	};
}

#endif // CYCLEOPERATIONS_H
