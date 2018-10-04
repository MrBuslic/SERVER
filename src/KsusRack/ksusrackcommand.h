// ibkupicommand.h - заголовочный файл структуры IbkupiCommand

#ifndef KSUSRACKCOMMAND_H_
#define KSUSRACKCOMMAND_H_

#include <QDataStream>
#include <QString>
#include <QStringList>

#include <memory>

enum ksus_rack_codes
{
	success = 0,
	first_report, // ждём первого донесения
	second_report, // ждём второго донесения
	third_report, // ждём третьего донесения
	// и т.д. 
	connection_error = 10,
	timeout,
	error,
	new_command = 0xFF
};

enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR
};

#define NULL_COMMAND 0xFFFF0000

class KsusRackCommand : public QObject
{
	Q_OBJECT

public:
	typedef std::shared_ptr<QObject> QObjPtr;
	typedef std::shared_ptr<KsusRackCommand> Ptr;
	KsusRackCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = true, int report_timeout = 30000, QObject * parent = 0);
	KsusRackCommand();
	KsusRackCommand(const KsusRackCommand & obj);
	virtual ~KsusRackCommand() {}
	KsusRackCommand & KsusRackCommand::operator=(const KsusRackCommand & obj);
	const quint16 getNumber() { return number_; }
	void setNumber(quint16 number) { number_ = number; }
	void setStatus(quint8 status) { status_ = status; }
	quint8 getStatus() { return status_; }
	const QString getName() { return name_; }
	void setArg(const QVariantList & arg) { arg_ = arg; }
	const QVariantList getArg() { return arg_; }
	const QByteArray getData() { return data_; }
	void setData(const QByteArray data) { data_.append(data); }
	const bool getNeedReport() { return need_report_; }
	void setChain(bool chain) { chain_ = chain; }
	const bool getChain() { return chain_; }
	void setSenderId(int sender_id) { sender_id_ = sender_id; }
	const int getSenderId() { return sender_id_; }
	void setReportTimeout(int waiting_time) { report_timeout_ = waiting_time; }
	const int getReportTimeout() { return report_timeout_; }
	QDataStream stream_;

protected:
	quint16 number_;
	QString name_;
	quint8 status_;
	QVariantList arg_;
	QByteArray data_;
	bool need_report_;
	int report_timeout_;
    // Флаг, определяющий, связана ли команда со следующей в очереди.
	bool chain_;
	// Идентификатор отправителя команды:
	// 0 - команда отправлена из в потока оператора и выполнение команды контролируется в потоке оператора
	// -1 - команда отправлена из потока ksusrack
	// >=10 -команда передана конечным автоматом и выполнение команды контролируется им
	int sender_id_;
};

Q_DECLARE_METATYPE(KsusRackCommand::Ptr);

#endif