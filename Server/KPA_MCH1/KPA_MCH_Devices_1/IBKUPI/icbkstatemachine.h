// icbkstatemachine.h - заголовочный файл класса IcbkStateMachine, конечного автомата для работы имитатора ЦБК (Icbk)

#ifndef ICBKSTATEMACHINE_H_
#define ICBKSTATEMACHINE_H_

#include <QState>
#include <QFinalState>
#include <QStateMachine>
#include <QTimer>
#include <QSignalTransition>
#include "ksusrackcommand.h"
#include <QTime>
#include <QQueue>
#include <QDebug>

// Методы, предоставляемые конечным автоматам
class StateMachineInterface : public QObject
{
	Q_OBJECT
public:
	virtual ~StateMachineInterface() {};
	// Отправляет команду в ИБКУПИ
	virtual quint16 sendCommand(QString command_name, QVariantList arg, int sender_id, bool chain = false) = 0;
	// Возвращает СД, полученные в последнем обмене по МКО
	const virtual QList<quint16> getMkoData() = 0;
	// Возвращает СД, полученные с последним сообщением БАЛОИ
	const virtual QList<quint16> getMessageData() = 0;
	// Возвращает значение переменной ИЦБК
	virtual quint16 getVariable(QString name, quint16 first_index = 0xFFFF, quint16 second_index = 0xFFFF, quint16 third_index = 0xFFFF) = 0;
	// Устанавливает значение переменной ИЦБК
	virtual void setVariable(QString name, quint16 value, quint16 first_index = 0xFFFF, quint16 second_index = 0xFFFF, quint16 third_index = 0xFFFF) = 0;
	// Формирует командное слово МКО
	virtual quint16 makeMkoCommandWord(bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number) = 0;
	// Формирует сообщение БАЛОИ
	virtual QVariantList makeBaloiMessage(quint16 message_code, quint16 length) = 0;
	// Пишет в протокол
	virtual void toProtocol(QString message) = 0;
	// Пишет в журнал
	virtual void toLog(QString message) = 0;
	// Сброс признаков
	virtual void sbrosPriznakov() = 0;
	// Формирование СД К-БРТК-А
	virtual quint16 k_brtk_a(bool LPCH) = 0;
};

// Конечный автомат ИЦБК, базовый класс
class IcbkStateMachine : public QStateMachine
{
	Q_OBJECT

public:
	// Тип - указатель на функцию класса IcbkStateMachine
	typedef void(IcbkStateMachine::*SMFunc) ();
	IcbkStateMachine(QString name, QObject* parent = 0);
	virtual ~IcbkStateMachine() {};
	QString timeStamp() { return QTime::currentTime().toString("hh:mm:ss.zzz"); }
	virtual void setInterface(StateMachineInterface * ptr);
	void startTimer(int time) { timer_.start(time); }
	virtual void addIcbkState(SMFunc function = nullptr);
	void addTimerState(int pause);
	void addStopState();
	void addIcbkMachine(IcbkStateMachine* machine, bool connect_stop_signal = true);
	int get_id() { return id_; }

public slots:
	virtual void start();
	void checkCommand(KsusRackCommand::Ptr ptr);
	
protected:
	StateMachineInterface* methods_interface_;
	QList<QState*> states_;
	QTimer timer_;
	// Очередь номеров команд, позволяет передать в ksusrack сразу несколько команд, чтобы гарантировать, что они будут выполнены последовательно
	//QQueue<quint32> command_numbers_;
	QList<quint32> command_numbers_;
	QList<IcbkStateMachine*> child_machines_;
	// Список состояний, во время машина ждёт в течение заданного кол-ва миллисекунд
	QMap<QState*, int> pauses_;
	// Результат работы автомата
	int result_;
	// Статический счётчик для формирования идентификатора автомата
	static int global_id_;
	// Идентификатор автомата
	int id_;
	virtual void makeTransitions();
	virtual void next() { emit nexts(); }

private slots:
	void pause();
	void setSuccess() { result_ = 0; }
	void clearCommands() { command_numbers_.clear(); }

signals:
	void nexts();
	void moves();
	void commands(KsusRackCommand::Ptr command);
};

// Конечный автомат ИЦБК верхнего уровня, базовый класс
class TopLevelMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	TopLevelMachine(QString name, QObject* parent = 0);
	virtual ~TopLevelMachine() {};

protected slots:
	virtual void end();

signals:
	// Сигнал для передачи результата работы автомата
	void machineEndeds(int result);
};

// Включение приёма СП13
class Vkl13Machine : public TopLevelMachine
{
	Q_OBJECT

public:
	Vkl13Machine(quint8 channel, QObject* parent = 0);
	void setChannel(quint8 channel) { channel_ = channel; }

private:
	quint8 channel_;
	virtual void addIcbkState(void(Vkl13Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();

};

// Отключение приёма СП13
class Otkl13Machine : public TopLevelMachine
{
	Q_OBJECT

public:
	Otkl13Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(Otkl13Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

// Автомат для выполнения чтения по МКО
class MkoReadMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	MkoReadMachine(int address, int subaddress, int sd_number, QObject* parent = 0);

private:
	int address_;
	int subaddress_;
	int sd_number_;
	virtual void addIcbkState(void(MkoReadMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
};

// Автомат для выполнения записи по МКО
class MkoWriteMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	MkoWriteMachine(int address, int subaddress, QVariantList sd = QVariantList(), QObject* parent = 0);
	void setSubaddress(int subaddress) { subaddress_ = subaddress; }
	void setSd(QVariantList sd) { sd_ = sd; }

private:
	int address_;
	int subaddress_;
	QVariantList sd_;
	virtual void addIcbkState(void(MkoWriteMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
};

// Автомат для выполнения циклической выдачи пакета сообщений МКО
class MkoPacketMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	MkoPacketMachine(QObject* parent = 0);
	void addMessage(bool read_write, int address, int subaddress, int sd_number, QVariantList sd = QVariantList());
	void setPeriod(quint16 period) { period_ = period; }

private:
	quint16 period_;
	QVariantList messages_;
	QVariantList get_parameter_blocks_;
	virtual void addIcbkState(void(MkoPacketMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
	void state_2();
	void state_3();
};

// Конечный автомат ИЦБК для обработки сообщений БАЛОИ, базовый класс
class MessageMachine : public TopLevelMachine
{
	Q_OBJECT

public:
	MessageMachine(quint16 message_code, bool make_transtitons = false, QObject* parent = 0);
	virtual ~MessageMachine() {};
	void setIokReading(bool on_off) { iok_reading_ = on_off; }
	virtual void setInterface(StateMachineInterface * ptr);

protected:
	bool iok_reading_;
	MkoReadMachine iok_reading_machine_;

private slots:
	virtual void end();
};

// Автомат для отправки сообщений в БАЛОИ
class MessageSendMachine : public TopLevelMachine
{
	Q_OBJECT

public:
	MessageSendMachine(quint16 message_code, int length, QObject* parent = 0);
	void setMessageCode(quint16 message_code) { message_code_ = message_code; }
	void setLength(int length) { length_ = length; }

private:
	quint16 message_code_;
	int length_;
	virtual void addIcbkState(void(MessageSendMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
};

// Включение_БПА_АТ
class VklBpaAtMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	VklBpaAtMachine(bool LPCH, int pause, QObject* parent = 0);
	void setPause(int pause) { pause_ = pause; }

private:
	bool LPCH_;
	int pause_;
	virtual void addIcbkState(void(VklBpaAtMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
	void state_5();
};

// Контроль_ЗТМ
class KontrolZtmMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	KontrolZtmMachine(bool LPCH, QObject* parent = 0);
	void setLpch(bool LPCH) { LPCH_ = LPCH; }

private:
	bool LPCH_;
	virtual void addIcbkState(void(KontrolZtmMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_2();
};

// Отключение_каналов_АФАР
class OtklAfarMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	OtklAfarMachine(QObject* parent = 0);
};

// Включение_АФАР
class VklAfarMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	VklAfarMachine(QObject* parent = 0);

private:
	quint16 vkl_prd_0_[4][28];
	virtual void addIcbkState(void(VklAfarMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }
	int i_;
	int j_;

private slots:
	void state_1();
	void state_5();
	void state_6();
	void state_8();
	void state_11();
	void state_13();
	void state_14();
};

// Контроль_АФАР
class KontrolAfarMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	KontrolAfarMachine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(KontrolAfarMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_2();
};

// Отключение_АТ
class OtklAtMachine : public IcbkStateMachine
{
	Q_OBJECT

public:
	OtklAtMachine(QObject* parent = 0);

private:
	int i_;
	quint16 sd_otkl_[2];
	virtual void addIcbkState(void(OtklAtMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
	void state_2();
	void state_4();
	void state_5();
	void state_6();
	void state_8();
	void state_9();
	void state_13();
	void state_15();
	void state_17();
};

// Операция_0x0962
class Operation0962Machine : public TopLevelMachine
{
	Q_OBJECT

public:
	Operation0962Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(Operation0962Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
};

// Контроль_исправности
class KontrolIsprMachine : public TopLevelMachine
{
	Q_OBJECT

public:
	KontrolIsprMachine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(KontrolIsprMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots:
	void state_1();
	void state_4();
};

// Контроль_БАУ
class KontrolBauMachine : public TopLevelMachine
{
	Q_OBJECT

public:
	KontrolBauMachine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(KontrolBauMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_3();
};

class C312Machine : public MessageMachine
{
	Q_OBJECT

public:
	C312Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(C312Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class A524Machine : public MessageMachine
{
	Q_OBJECT

public:
	A524Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(A524Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class C514Machine : public MessageMachine
{
	Q_OBJECT

public:
	C514Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(C514Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class A021Machine : public MessageMachine
{
	Q_OBJECT

public:
	A021Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(A021Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_2();
};

class B474Machine : public MessageMachine
{
	Q_OBJECT

public:
	B474Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(B474Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
	void state_3();
};

class C918Machine : public MessageMachine
{
	Q_OBJECT

public:
	C918Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(C918Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class BE71Machine : public MessageMachine
{
	Q_OBJECT

public:
	BE71Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(BE71Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class D233Machine : public MessageMachine
{
	Q_OBJECT

public:
	D233Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(D233Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class D435Machine : public MessageMachine
{
	Q_OBJECT

public:
	D435Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(D435Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class D839Machine : public MessageMachine
{
	Q_OBJECT

public:
	D839Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(D839Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
	void state_4();
	void state_5();
	void state_7();
	void state_10();
};

class _9041Machine : public MessageMachine
{
	Q_OBJECT

public:
	_9041Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(_9041Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class DB3AMachine : public MessageMachine
{
	Q_OBJECT

public:
	DB3AMachine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(DB3AMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
	void state_2();
	void state_4();
};

class DE3FMachine : public MessageMachine
{
	Q_OBJECT

public:
	DE3FMachine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(DE3FMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
	void state_4();
	void state_5();
};

// Сообщения 9A4B, 9C4D, 9948, 9342
class AtErrorMachine : public MessageMachine
{
	Q_OBJECT

public:
	AtErrorMachine(QObject* parent = 0);
};

class DD3CMachine : public MessageMachine
{
	Q_OBJECT

public:
	DD3CMachine(QObject* parent = 0);
};

class _8455Machine : public MessageMachine
{
	Q_OBJECT

public:
	_8455Machine(QObject* parent = 0);
};

class _8756Machine : public MessageMachine
{
	Q_OBJECT

public:
	_8756Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(_8756Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class B171Machine : public MessageMachine
{
	Q_OBJECT

public:
	B171Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(B171Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
	void state_4();
	void state_5();
};

class B272Machine : public MessageMachine
{
	Q_OBJECT

public:
	B272Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(B272Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

	private slots :
		void state_1();
	void state_4();
	void state_5();
};

class A627Machine : public MessageMachine
{
	Q_OBJECT

public:
	A627Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(A627Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class A928Machine : public MessageMachine
{
	Q_OBJECT

public:
	A928Machine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(A928Machine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

class CC1DMachine : public MessageMachine
{
	Q_OBJECT

public:
	CC1DMachine(QObject* parent = 0);

private:
	virtual void addIcbkState(void(CC1DMachine::*function) ()) { IcbkStateMachine::addIcbkState(static_cast<SMFunc>(function)); }

private slots :
	void state_1();
};

#endif