// ibkupi.h - заголовочный файл класса Ibkupi

#ifndef IBKUPI_H_
#define IBKUPI_H_

#include <boost/lambda/lambda.hpp>
#include <QDataStream>
#include <QVariantList>
#include <QQueue>
#include <QTimer>
#include "ibkupicommand.h"
#include "ksusrack.h"

// Добавлено для совместимости с классом OKFormer из МКПА
namespace bl = boost::lambda;

class Ibkupi : public KsusRack
{
	Q_OBJECT

public:
	Ibkupi(const QString &ip, quint16 port, QObject *parent = 0);
	virtual int sendCommand(QString name, bool mutex_mode, QVariantList arg = QList<QVariant>(), bool chain = false, bool need_report = true, int waiting_time = 30000);
	void set_mko_line(quint8 mko_line) { mko_line_ = mko_line; }
	QString get_mko_line_str() { return (mko_line_ ? "Р" : "О"); }
	const QVariantList &get_mko_bufer(quint8 index) const { return mko_bufer_[index]; }
	const quint16 get_os(quint8 index) const { return os_[index]; }
	QString makeSdString(QList<quint16> sd);
	QString makeBaloiString(quint16 crc, quint16 ticket, QList<quint16> sd) { return QString("КС 0x%1; Квитанция 0x%2\n%3").arg(sdToString(crc), sdToString(ticket), makeSdString(sd)); }
	quint16 makeMkoCommandWord(bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number);
	const QMap<QString, quint16> &get_relay_command_list() const { return relay_command_list_; }
	const QMap<QString, quint8> &get_mko_line_list() const { return mko_line_list_; }
	const QMap<QString, quint8> &get_relay_channel_list() const { return relay_channel_list_; }
	const QMap<QString, quint8> &get_sec_marks_channel_list() const { return sec_marks_channel_list_; }
	//const QMap<QString, quint8> &get_request13_channel_list() const { return request13_channel_list_; }
	const QMap<QString, quint16> &get_f4commands_list() const { return f4commands_; }
	const QMap<QString, quint16> &get_temp_sens_sd_list() const { return temp_sens_sd_list_; }
	const QMap<QString, quint16> &get_temp_sens_byte_list() const { return temp_sens_byte_list_; }
	QByteArray pi8_data_to_ibkupi;
	
private:
	void createCommandList();
	void createReportList();
	void createReportListReverse();
	void createRelayCommandList();
	void createIbkupiParametersList();
	void createParametersLists();
	int processReport(KsusRackCommand * command);
	void processIbkupiState(QDataStream &message_stream);
	bool check_field(quint32 mask, quint32 state, bool mode); //для проверки состояния ИБКУПИ
	void processRelayCommandSent(QDataStream &message_stream);
	void processMkoMessageSent(QDataStream &message_stream, quint16 expected_command_word, quint8 index);
	void processMkoMessagePacketSent(QDataStream &message_stream, QList<quint16> command_words, quint8 index);
	void processBaloiTicket(QDataStream &message_stream, quint16 expected_message_code);
	void processBaloiMessage(QDataStream &message_stream);
	void processParameterValue(QDataStream &message_stream, quint8 index);
	int sendMkoPacket(bool mutex_mode, QVariantList arg, bool chain, int waiting_time);
	QString sdToString(quint16 sd) { return QString("%1").arg(sd, 4, 16, QChar('0')).toUpper(); }
	quint16 addMkoMessageDataBlock(QDataStream &message_stream, QVariantList arg);
	QString makeLogString(const quint16 command_word, const quint16 answer_word, QList<quint16> sd = QList<quint16>());
	quint8 mko_line_; // 0 - основная, 1 - резервная
	QMap<QString, quint8> mko_line_list_;
	QMap<QString, quint8> relay_channel_list_;
	QMap<QString, quint8> sec_marks_channel_list_;
	//QMap<QString, quint8> request13_channel_list_;
	QMap<quint16, QString> answer_word_flags_;
	QMap<QString, quint16> f4commands_;
	QVariantList mko_bufer_[2]; // Два буфера МКО. Первый - для команд, выдаваемых через операторы. Второй - для имитатора ЦБК.
	quint16 os_[2]; // Два ОС. Первое - для команд, выдаваемых через операторы. Второе - для имитатора ЦБК.
	QMap<QString, IbkupiCommand> command_list_;
	QMap<QString, quint8> report_list_;
	QMap<quint16, QString> report_list_reverse_;
	QMap<QString, quint16> relay_command_list_;
	QMap<quint16, QList<quint16>> ibkupi_parameters_list_;
	// КС МКО сообщения, СД последнего отправленного МКО сообщения с таким КС
	QMap<quint16, QList<quint16>> last_sd_sent_;
	// Код сообщения БАЛОИ, все СД последнего отправленного сообщения БАЛОИ с таким кодом
	QMap<quint16, QList<quint16>> sent_baloi_message_;
	QList<quint16> mko_packet_command_words_;
	// Название датчика - Подадрес
	QMap<QString, quint16> temp_sens_sd_list_;
	// Название датчика - Байт СД(1, 2)
	QMap<QString, quint16> temp_sens_byte_list_;
	quint32 ibkupi_state_;
	//quint8 report_kop_;
	ksus_rack_codes report_check_;
	IbkupiCommand * last_command_;
	quint16 incoming_report_size_;
	
	
protected:
	virtual KsusRackCommand * makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = true);
	virtual QString receive();

public slots:
	void setMkoBufer(QVariantList sd) { mko_bufer_[0] = sd; }
	void setPI8dataToIbkupi(QByteArray data_array) { 
		pi8_data_to_ibkupi.clear();
		pi8_data_to_ibkupi.append(data_array); }

private slots :
	void processMessage(QByteArray data);

signals:
	void baloiMessages(quint16 ticket, QList<quint16> sd);
};

#endif