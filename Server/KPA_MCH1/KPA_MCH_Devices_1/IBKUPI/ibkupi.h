// ibkupi.h - заголовочный файл класса Ibkupi

#ifndef IBKUPI_H_
#define IBKUPI_H_

#include <boost/lambda/lambda.hpp>
#include <QDataStream>
#include <QVariantList>
#include <QQueue>
#include <QTimer>
#include "ibkupicommand.h"
#include "ibkupireport.h"
#include "ksusrack.h"

// Добавлено для совместимости с классом OKFormer из МКПА
namespace bl = boost::lambda;

class Ibkupi : public KsusRack
{
	Q_OBJECT

public:
	Ibkupi(const QString &ip, quint16 port, QObject *parent = 0);
	void set_mko_line(quint8 mko_line) { mko_line_ = mko_line; }
	QString get_mko_line_str() { return (mko_line_ ? "Р" : "О"); }
	const QVariantList &get_mko_bufer(quint8 index) const { return mko_bufer_[index]; }
	const quint16 get_os(quint8 index) const { return os_[index]; }
	QString get_mko_bufer_str(quint8 index);
	void set_expected_baloi_message(quint16 message_code) { expected_baloi_message_ = message_code; }
	quint16 makeMkoCommandWord(bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number);
	void makeBaloiMessage(QList<quint16> &baloi_message, const quint16 message_code, const QVariantList &data_words);
	QList<quint16> makeCodeSev();
	const QMap<QString, quint16> &get_relay_command_list() const { return relay_command_list_; }
	const QMap<QString, quint16> &get_message_to_baloi_list() const { return message_to_baloi_list_; }
	const QMap<QString, quint16> &get_message_from_baloi_list() const { return message_from_baloi_list_; }
	const QMap<QString, quint8> &get_mko_line_list() const { return mko_line_list_; }
	const QMap<QString, quint8> &get_relay_channel_list() const { return relay_channel_list_; }
	const QMap<QString, quint8> &get_sec_marks_channel_list() const { return sec_marks_channel_list_; }
	const QMap<QString, quint8> &get_request13_channel_list() const { return request13_channel_list_; }
	const QMap<QString, quint16> &get_f4commands_list() const { return f4commands_; }
	const QMap<QString, quint16> &get_temp_sens_sd_list() const { return temp_sens_sd_list_; }
	const QMap<QString, quint16> &get_temp_sens_byte_list() const { return temp_sens_byte_list_; }
	QList<int> get_message_to_baloi();
	QList<int> get_message_from_baloi();
	const QList<int> message_to_baloi_;
	const QList<int> message_from_baloi_;
	
private:
	void createCommandList();
	void createReportList();
	void createReportListReverse();
	void createBaloiMaps();
	void createRelayCommandList();
	void createIbkupiParametersList();
	void createParametersLists();
	bool writeReportToQueue(QDataStream &socket_stream);
	bool checkIgnoredBaloiMessage(const IbkupiReport &new_report);
	int processReport(KsusRackCommand * command);
	void processIbkupiState(QDataStream &message_stream);
	bool check_field(quint32 mask, quint32 state, bool mode); //для проверки состояния ИБКУПИ
	void processRelayCommandSent(QDataStream &message_stream);
	void processMkoMessageSent(QDataStream &message_stream, quint16 expected_command_word, quint8 index);
	void processMkoMessagePaketSent(QDataStream &message_stream);
	void processBaloiTicket(QDataStream &message_stream);;
	void processBaloiMessage(QDataStream &message_stream);
	void processParameterValue(QDataStream &message_stream, quint8 index);
	quint8 mko_line_; // 0 - основная, 1 - резервная
	QMap<QString, quint8> mko_line_list_;
	QMap<QString, quint8> relay_channel_list_;
	QMap<QString, quint8> sec_marks_channel_list_;
	QMap<QString, quint8> request13_channel_list_;
	QMap<quint16, QString> answer_word_flags_;
	QMap<QString, quint16> f4commands_;
	QVariantList mko_bufer_[2]; // Два буфера МКО. Первый - для команд, выдаваемых через операторы. Второй - для имитатора ЦБК.
	quint16 os_[2]; // Два ОС. Первое - для команд, выдаваемых через операторы. Второе - для имитатора ЦБК.
	QMap<QString, IbkupiCommand> command_list_;
	QStringList command_types_[5];
	QMap<QString, quint16> report_list_;
	QMap<quint16, QString> report_list_reverse_;
	QMap<QString, quint16> message_to_baloi_list_;
	QMap<QString, quint16> message_from_baloi_list_;
	QStringList baloi_requests_;
	QMap<QString, quint16> relay_command_list_;
	QMap<quint16, QList<quint16>> ibkupi_parameters_list_;
	// Название датчика - Подадрес
	QMap<QString, quint16> temp_sens_sd_list_;
	// Название датчика - Байт СД(1, 2)
	QMap<QString, quint16> temp_sens_byte_list_;
	quint32 ibkupi_state_;
	//quint8 report_kop_;
	ksus_rack_codes report_check_;
	IbkupiCommand * last_command_;
	quint16 incoming_report_size_;
	quint16 sent_baloi_message_;
	quint16 expected_baloi_message_;
	quint16 baloi_rns_;
	//массив для последнего сообщения БАЛОИ пересланного ИБКУПИ
	QByteArray last_baloi_msg_;
	quint16 baloi_msg_block_size_;
	QTimer msg_timer_;

	KsusRackCommand * msg_command_;
	

protected:
	virtual KsusRackCommand * makeCommand(quint16 number, QString name, QVariantList arg);
	virtual QString receive();
	virtual void disconnectedOnEntry();

public slots:
void start_timer() { emit startTimer(); }
void stop_timer() { emit stopTimer(); }


private slots:
	//virtual int send();
	void msg_ping();
	void msgError();
	void msgCheck(QObject * ptr);

signals:
	void startTimer();
	void stopTimer();
};

#endif