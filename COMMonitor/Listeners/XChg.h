#ifndef BaseXChgListener_HPP
#define BaseXChgListener_HPP

#include "BaseListener.h"
#include <vector>
#include <tuple>

#include "MonXChgStates.h"

// Базовый класс листенера, контролирующего обмены МКО
class BaseXChgListener : public QObject, public MonitorListenerInterface, 
	public MonitorServicesConsumer
{
	Q_OBJECT
public:
	typedef std::shared_ptr<BaseXChgListener> SPtr;
	typedef std::weak_ptr<BaseXChgListener> WPtr;

	// Зарезервированные значения для ОС
	enum
	{
		SWD_IGNORE		= 0xFFFF0000, // ОС не контролируется
		SWD_NOFLAGS		= 0x0FFF0000, // корректное ОС (зависит от адреса абонента), без флагов
		SWD_NOREPLY		= 0x00FF0000, // нет ответа
		SWD_IGNOREFLAGS	= 0x000F0000  // отбрасываем все флаги
	};

	// Тип списка из сообщений
	typedef std::vector<OMNI_msg::SPtr> MSG_VECTOR;

	BaseXChgListener(int xchgid, bool _singleShot);

	// Задаёт временные границы для ожидания сообщеений
	void setupTimeBoundaries(const double _timeStart, const double _timeEnd, 
		const double _waitTime);
	// Задаёт ожидаемое ОС
	void setupAwaitedSWD(const int _swd);

	int getId() const { return id; };
	XChgMon::XChgState getCurrentState() const { return currentState; };
	const MSG_VECTOR& getMatchedMessages() const { return matchedMessages; };

	// Задаёт интерфейс к службам, предоставляемым монитором 
	void SetMonitorService(MonitorServicesInterface* _pService) { pService = _pService; };

	void Commit(const OMNI_msg::SPtr& mko_msg) override;

	bool IsFinished() const override { return finished; }
	void EnforceFinalization() { finished = true; }

public slots:
	void reportResult();

signals:
	// Выдаётся при завершении контрля
	void Completed(BaseXChgListener* pThis);
	// Выдаётся при регистрации подходящего сообщения
	void MessageMatched(const OMNI_msg* pMessage);

protected:
	// Идентификатор обмена
	int id;
	// Ожидаемое ОС
	int swd;
	// Номер линии и адрес
	int line, addr;

	// Описывают временные интервалы контроля
	double timeStart, timeEnd, waitTime;

	// Флаг завершения работы при регистрации первого подоходящего сообщения
	bool singleShot;
	// Флаг работы по заданным границам БВ. 
	// Если false - листенер активен в течение "waitTime" секунд с момента создания
	bool obeyOnboardTimeBoundaries;
	bool finished;
	XChgMon::XChgState currentState;

	MSG_VECTOR matchedMessages;

	void saveMatchedMessage(const OMNI_msg::SPtr& mko_msg);

	bool checkSwdMatch(const OMNI_msg& mko_msg);
	virtual bool checkMessageMatch(const OMNI_msg& mko_msg) = 0;
};

class DataXChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	DataXChgListener(int xchgid, bool _singleShot);
	void setup(int _line, int _addr, int _saddr, 
		const QVariantList& _dataWords, bool _rxFlag);

protected:
	typedef std::tuple<
		unsigned char /*номер СД*/, 
		unsigned short /*значение min*/,
		unsigned short /*значение max*/,
		unsigned short /*маска*/
	> WORD_MATCH_DATA;
	typedef std::list<WORD_MATCH_DATA> MESSAGE_MATCH_DATA;
	typedef std::list<MESSAGE_MATCH_DATA> FILTER_DATA;

	bool checkMessageMatch(const OMNI_msg& mko_msg) override;

	FILTER_DATA messageFilters;

	int saddr;
	bool rxFlag;
};

class F4XChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	F4XChgListener(int xchgid, bool _singleShot);
	void setup(int _line, int _addr, int _f4cmd);

protected:
	bool checkMessageMatch(const OMNI_msg& mko_msg) override;

	int f4cmd;
};

class DummyXChgListener : public BaseXChgListener
{
	Q_OBJECT
public:
	DummyXChgListener();

protected:
	bool checkMessageMatch(const OMNI_msg& mko_msg) override;
};


#endif //BaseXChgListener_HPP
