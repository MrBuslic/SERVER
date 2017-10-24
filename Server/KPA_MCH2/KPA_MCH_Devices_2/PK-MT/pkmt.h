// pkmt.h - заголовочный файл класса QPkmt

#ifndef PKMT_H_
#define PKMT_H_

#include <QDataStream>
#include "ksusrack.h"
#include "pkmtcommand.h"

struct ImssConfig
{
public:
	QByteArray etalon_;
	QByteArray received_;
	bool result;
	ImssConfig()
	{
		etalon_ = QByteArray();
		received_= QByteArray();
		result = false;
	}
};

class Pkmt : public KsusRack
{
	Q_OBJECT

public:
	Pkmt(const QString &ip, quint16 port, QObject *parent = 0);
	int sendCommand(QString name, QVariantList parameters = QVariantList());
	int getReport(int waiting_time_max = 5000);
	int checkImssConfiguration(QVariantList const &parameters, bool once, int waiting_time_max = 300);
	int checkFrequencyBar(int waiting_time_max = 900);
	const QMap<double, quint8> get_gs_speed_pr() const { return gs_speed_pr_; }
	const QMap<int, quint8> get_gs_speed_osb() const { return gs_speed_osb_; }
	const QMap<QString, quint8> get_decoder() const { return decoder_; }
	const QMap<QString, quint8> get_receive_mode_osb() const { return receive_mode_osb_; }
	const QMap<double, quint8> get_clock_speed_shps() const { return clock_speed_shps_; }
	const QMap<QString, quint8> get_shps_struct() const { return shps_struct_; }
	const QMap<QString, quint8> get_channel_type() const { return channel_type_; }
	const QMap<double, quint8> get_signal_speed() const { return signal_speed_; }
	const QMap<QString, quint8> get_signal_type() const { return signal_type_; }
	quint16 get_error_number() const { return error_number_; }
	QVariantList get_frequency_check_result() const { return frequency_check_result_; }
	const ImssConfig *get_imss_config_() const { return imss_; }
	void clearImssConf();

private:
	void createCommandList();
	void createParameterLists();
	void processReport(QDataStream &socket_stream);
	void processConnectionCheck();
	void processImssConfiguration(QDataStream &socket_stream);
	void processChannelsData(QDataStream &socket_stream);
	void processCommunicationQuality(QDataStream &socket_stream);
	void processTextMessage(QDataStream &socket_stream);
	QByteArray makeDataBlock(QString name, const QVariantList &parameters);
	void makeFrequencyValueArray(double frequency, quint8 *ar);
	void addImssConf(QDataStream &stream, const QVariantList &parameters);
	void addChannelsConf(QDataStream &stream, const QVariantList &parameters);
	void addShosNumber(QDataStream &stream, const QVariantList &parameters);
	void addFrequencyCheck(QDataStream &stream, const QVariantList &parameters);
	QMap<double, quint8> gs_speed_pr_;
	QMap<int, quint8> gs_speed_osb_;
	QMap<QString, quint8> decoder_;
	QMap<QString, quint8> receive_mode_osb_;
	QMap<double, quint8> clock_speed_shps_;
	QMap<QString, quint8> shps_struct_;
	QMap<QString, quint8> channel_type_;
	QMap<quint8, quint8> channel_direction_;
	QMap<double, quint8> signal_speed_;
	QMap<QString, quint8> signal_type_;
	QMap<QString, PkmtCommand> command_list_;
	QMap<QChar, QString> errors_list_;
	QByteArray channels_data_sent_;
	QByteArray channels_data_received_;
	ImssConfig imss_[3];
	quint8 report_kop_;
	quint16 error_number_;
	QString last_text_message_;
	QVariantList frequency_check_result_;
	ERROR_CODES report_check_;
	PkmtCommand last_command_;
	quint16 incoming_message_size_;

private slots:
	virtual int send();
	virtual void receive();
	virtual void connectionEstablished();
};



#endif