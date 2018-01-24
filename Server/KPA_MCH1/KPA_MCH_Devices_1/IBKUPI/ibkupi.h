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
	const QVariantList &get_mko_bufer() const { return mko_bufer_; }
	const quint16 get_os() const { return os_; }
	QString get_mko_bufer_str();
	void set_expected_baloi_message(quint16 message_code) { expected_baloi_message_ = message_code; }
	// 01, 02, 10, 11, 20, 30, 31, 32, 33, 41, 42, 50, 51, 52, 53_3, 54
	IbkupiCommand sendCommand(QString name, quint32 additional_block_1 = 0, quint32 additional_block_2 = 0);
	// 13, 15, 53_1, 53_2, 56
	IbkupiCommand sendCommand(QString name, quint32 additional_block_1, char *filename, quint32 additional_block_2 = 0, quint32 additional_block_3 = 0);
	// 12
	IbkupiCommand sendCommand(QString name, bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number, QList<quint16> &data_words = QList<quint16>());
	// 14, 40
	IbkupiCommand sendCommand(QString name, quint32 additional_block_1, quint32 additional_block_2, QByteArray &data_array);
	// 55
	IbkupiCommand sendCommand(QString name, quint32 additional_block_1, quint32 additional_block_2, quint32 additional_block_3, QList<quint16> &data_words = QList<quint16>());
	
	int getReport(const QString &name, quint16 comm_number, int waiting_time_max = 30000, quint16 expected_data = 0, int command_waiting_time = 3000);
	int getReportForComm(const IbkupiCommand &sent_comm, int report_waiting_time = 30000, int command_waiting_time = 30000);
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
	void set_command_counter(quint16 new_command_counter) { command_counter_ = new_command_counter; }
	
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
	void processReport(const QString &name, quint16 expected_data = 0);
	void processIbkupiState(QDataStream &message_stream);
	bool check_field(quint32 mask, quint32 state, bool mode); //для проверки состояния ИБКУПИ
	void processRelayCommandSent(QDataStream &message_stream);
	void processMkoMessageSent(QDataStream &message_stream, quint16 expected_command_word);
	void processMkoMessagePaketSent(QDataStream &message_stream);
	void processBaloiTicket(QDataStream &message_stream);;
	void processBaloiMessage(QDataStream &message_stream);
	void processParameterValue(QDataStream &message_stream);
	quint8 mko_line_; // 0 - основная, 1 - резервная
	QMap<QString, quint8> mko_line_list_;
	QMap<QString, quint8> relay_channel_list_;
	QMap<QString, quint8> sec_marks_channel_list_;
	QMap<QString, quint8> request13_channel_list_;
	QMap<quint16, QString> answer_word_flags_;
	QMap<QString, quint16> f4commands_;
	QVariantList mko_bufer_;
	quint16 os_;
	QMap<QString, IbkupiCommand> command_list_;
	QMap<QString, quint16> report_list_;
	QMap<quint16, QString> report_list_reverse_;
	QQueue<IbkupiReport> report_queue_;
	//для очереди комманд
	QQueue<IbkupiCommand> command_queue_;
	void checkCanSendCommand();
	void waitForCanSend();
	int waitForCommand(quint16 commnum, int waiting_time);

	QMap<QString, quint16> message_to_baloi_list_;
	QMap<QString, quint16> message_from_baloi_list_;
	quint16 ignored_baloi_messages_[5];
	QStringList baloi_requests_;
	QMap<QString, quint16> relay_command_list_;
	QMap<quint16, QList<quint16>> ibkupi_parameters_list_;
	// Название датчика - Подадрес
	QMap<QString, quint16> temp_sens_sd_list_;
	// Название датчика - Байт СД(1, 2)
	QMap<QString, quint16> temp_sens_byte_list_;
	quint32 ibkupi_state_;
	quint8 report_kop_;
	ERROR_CODES report_check_;
	IbkupiCommand last_command_;
	quint16 incoming_report_size_;
	quint16 sent_baloi_message_;
	quint16 expected_baloi_message_;
	quint16 baloi_rns_;
	//массив для последнего сообщения БАЛОИ пересланного ИБКУПИ
	QByteArray last_baloi_msg_;
	quint16 baloi_msg_block_size_;

	HANDLE can_send_command_;
	HANDLE command_sent_;

	QTimer msg_timer_;

	quint16 command_counter_;
	quint16 makeNewCommandNumber();

public slots:
void start_timer() { emit startTimer(); }
void stop_timer() { emit stopTimer(); }


private slots:
	virtual int send();
	virtual void receive();
	virtual void connectionTerminated();

	void msg_ping();

signals:
	void startTimer();
	void stopTimer();
};


#endif