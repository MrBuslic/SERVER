// pkmt.h - заголовочный файл класса QPkmt

#ifndef PKMT_H_
#define PKMT_H_

#include <QDataStream>
#include "ksusrack.h"
#include "pkmtcommand.h"

struct ImssConfig
{
public:
	QByteArray sent_;
	QByteArray received_;
	bool result;
	ImssConfig()
	{
		sent_ = QByteArray();
		received_= QByteArray();
		result = false;
	}
};

class Pkmt : public KsusRack
{
	Q_OBJECT

public:
	Pkmt(const QString &ip, quint16 port, QObject *parent = 0);
	// 01, 02, 03, 04, 05, 08, 09, 0A, 0B, 0D, 0E, 0F
	int sendCommand(QString name, quint16 additional_block_1 = 0);
	// 06_1
	int sendCommand(QString name, int nomer_imss, double chastota_prd, double skorost_gs_prd, double chastota_prm, double skorost_gs_prm, QString dekoder);
	// 06_2
	int sendCommand(QString name, int nomer_imss, int nomer_lin, int skorost_gs, QString rezhim_pr, double chastota_shps, int klyuch_shps, QString struktura_shps);
	// 07
	int sendCommand(QString name, QVariantList arg);
	// 0C
	int sendCommand(QString name, int nomer_imss, int nomer_lin, int adres_x, int adres_y, int adres_z);
	int getReport(int waiting_time_max = 5000);
	int checkImssConfiguration(bool once);
	int checkFrequencyBar();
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
	void makeFrequencyValueArray(double frequency, quint8 *ar);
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
	QMap<char, QString> errors_list_;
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