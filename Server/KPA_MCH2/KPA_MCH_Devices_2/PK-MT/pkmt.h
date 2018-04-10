// pkmt.h - заголовочный файл класса QPkmt

#ifndef PKMT_H_
#define PKMT_H_

#include <QDataStream>
#include <QTimer>
#include <QFile>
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
		received_ = QByteArray();
		result = false;
	}
};

class Pkmt : public KsusRack
{
	Q_OBJECT

public:
	Pkmt(const QString &ip, quint16 port, QObject *parent = 0);
	//int sendCommand(QString name, QVariantList parameters = QVariantList());

	void processChannelsData(QDataStream &socket_stream);

	int getReport(int waiting_time_max = 5000);
	int checkImssConfiguration(QVariantList const &parameters, quint8 mode, int waiting_time); // mode - режим ПР, ОСБ, контроль и не используется - 0х00, 0х01 0х02, 0х03 соответственно
	int checkChannelsConfiguration(QVariantList const &parameters, int waiting_time);
	int checkFrequencyBar(int waiting_time_max = 900);
	const QMap<double, quint8> get_gs_speed_pr() const { return gs_speed_pr_; }
	const QMap<int, quint8> get_gs_speed_osb() const { return gs_speed_osb_; }
	const QMap<QString, quint8> get_decoder() const { return decoder_; }


	const QMap<QString, quint8> get_shps_struct() const { return shps_struct_; }
	const QMap<QString, quint8> get_channel_type() const { return channel_type_; }
	const QMap<double, quint8> get_signal_speed() const { return signal_speed_; }
	const QMap<QString, quint8> get_signal_type() const { return signal_type_; }

	const QMap<QString, quint8> get_ref_signal_state() const { return ref_signal_state_; }
	const QMap<QString, quint8> get_sequence_type() const { return sequence_type_; }
	const QMap<QString, quint8> get_test_length() const { return test_length_; }
	const QMap<double, quint8> get_speed_gs_prd() const { return speed_gs_prd_; }
	const QMap<double, quint8> get_speed_gs_prm() const { return speed_gs_prm_; }
	const QMap<int, quint8> get_recive_gs_speed() const { return recive_gs_speed_; }
	const QMap<QString, quint8> get_receive_mode_osb() const { return receive_mode_osb_; }
	const QMap<QString, quint8> get_clock_speed_shps() const { return clock_speed_shps_; }
	const QMap<QString, quint8> get_struct_shps_prm() const { return struct_shps_prm_; }
	const QMap<QString, quint8> get_key_shps_prm() const { return key_shps_prm_; }
	const QByteArray get_PK_MT_state() const { return last_PKMT_state_; }
	const QString get_last_text_message() const { return last_text_message_; }
	const QByteArray get_last_PI8_data() const { return last_PI8_data_; }

	quint16 get_error_number() const { return error_number_; }
	QVariantList get_frequency_check_result() const { return frequency_check_result_; }
	const ImssConfig *get_imss_config_() const { return imss_; }
	void clearImssConf();

	void Set_PI8_full_file_name(QString file_name)
	{ 
		PI8_full_file_name_.clear();
		PI8_full_file_name_ = file_name;
	}
	void Set_PI8_write_mode(bool write_mode) { PI8_write_mode_ = write_mode; }
	void Set_PI8_write_counter(bool counter_mode) { PI8_write_counter_ = counter_mode; }
	void Set_PI8_timer_interval(uint timer_interval)
	{ 
		PI8_timer_interval_ = timer_interval;
		pi8_timer_.setInterval(PI8_timer_interval_);
	}
	
public slots:
	void getPI8Data();
	void startTimer()
	{ 
		/*sendCommand("Получить данные ПИ8", false);
		QFile file_pi8(PI8_full_file_name_);
		if (PI8_write_mode_)
		{
			if (!file_pi8.open(QIODevice::Append))
			{
				toProtocol("Ошибка открытия файла для данных ПИ8");
				throw std::exception("Ошибка открытия файла для данных ПИ8");
			}
		}
		else
		{
			if (!file_pi8.open(QIODevice::WriteOnly))
			{
				toProtocol("Ошибка открытия файла для данных ПИ8");
				throw std::exception("Ошибка открытия файла для данных ПИ8");
			}
		}
		file_pi8.write(last_PI8_data_);
		file_pi8.close();*/
		emit startPI8Timer();
	}
	void stopPTimer() { emit stopPI8Timer(); }

private:
	void createCommandList();
	void createParameterLists();
	int processReport(KsusRackCommand::Ptr command);
	void processConnectionCheck();
	void processImssConfiguration(QDataStream &socket_stream);

	void processPKMTstate(QDataStream &socket_stream);
	void processPI8data(QDataStream &socket_stream);

	//void processChannelsData(QDataStream &socket_stream);
	void processCommunicationQuality(QDataStream &socket_stream);
	void processTextMessage(QDataStream &socket_stream);
	QByteArray makeDataBlock(QString name, const QVariantList &parameters);
	void makeFrequencyValueArray(double frequency, quint8 *ar);
	void addImssConf(QDataStream &stream, const QVariantList &parameters);
	void addChannelsConf(QDataStream &stream, const QVariantList &parameters);
	void addShosNumber(QDataStream &stream, const QVariantList &parameters);

	void makeRefSignalBlock(QDataStream &stream, const QVariantList &parameters);
	void makeAttenuationBPRblock(QDataStream &stream, const QVariantList &parameters);
	void makeAttenuationIMSSblock(QDataStream &stream, const QVariantList &parameters);
	void makeSequenceTypeIDCKblock(QDataStream &stream, const QVariantList &parameters);
	void makeTestLengthBlock(QDataStream &stream, const QVariantList &parameters);
	void makeComplexTestBlock(QDataStream &stream, const QVariantList &parameters);
	void makeStopComplexTestBlock(QDataStream &stream, const QVariantList &parameters);
	void makeBPRfrequencyBlock(QDataStream &stream, const QVariantList &parameters);

	void addFrequencyCheck(QDataStream &stream, const QVariantList &parameters);
	QMap<double, quint8> gs_speed_pr_;
	QMap<int, quint8> gs_speed_osb_;
	QMap<QString, quint8> decoder_;

	QMap<QString, int> freq_table_;

	QMap<QString, quint8> shps_struct_;

	QMap<quint8, quint8> channel_direction_;
	QMap<double, quint8> signal_speed_;
	QMap<QString, quint8> signal_type_;
	QMap<QString, PkmtCommand> command_list_;
	QMap<QChar, QString> errors_list_;
	QByteArray channels_data_sent_;
	QByteArray channels_data_received_;
	ImssConfig imss_[3];
	quint8 report_kop_;
	quint32 report_message_length_;
	quint16 error_number_;
	QString last_text_message_;
	QVariantList frequency_check_result_;
	ksus_rack_codes report_check_;
	PkmtCommand last_command_;
	quint16 incoming_message_size_;
	QByteArray last_PKMT_state_;
	QByteArray last_PI8_data_;
	QByteArray ARM_state_;
	QByteArray Ref_Signal_state_;
	QByteArray IMSS_1_mode_; // Загруженные на ИМСС режимы
	QByteArray IMSS_2_mode_;
	QByteArray IMSS_3_mode_;
	QByteArray IMSS_1_state_; // Состояние ИМСС
	QByteArray IMSS_2_state_;
	QByteArray IMSS_3_state_;
	QByteArray Channels_state_;

	//Для новых параметров
	QMap<double, quint8> speed_gs_prd_;
	QMap<double, quint8> speed_gs_prm_;
	QMap<QString, quint8> imss_station_mode_;
	QMap<int, quint8> imss_station_number_;
	QMap<int, quint8> line_number_;
	QMap<int, quint8> recive_gs_speed_;
	QMap<QString, quint8> receive_mode_osb_;
	QMap<QString, quint8> clock_speed_shps_;
	QMap<QString, quint8> struct_shps_prm_;
	QMap<QString, quint8> key_shps_prm_;
	QMap<QString, quint8> channel_type_;
	QMap<QString, quint8> test_length_;
	QMap<QString, quint8> sequence_type_;
	QMap<QString, quint8> ref_signal_state_;
	QMap<double, quint8> attenuation_value_;

	// Для обработки ПИ-8
	QTimer pi8_timer_;
	HANDLE can_send_command_;
	QString PI8_full_file_name_;
	bool PI8_write_mode_; //false - перезапись, true - дозапись
	bool PI8_write_counter_;
	uint PI8_timer_interval_;

protected:
	virtual KsusRackCommand::Ptr makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = true);
	virtual QString receive();

private slots:
	//virtual int send();
	//virtual void receive();
	//virtual void connectionEstablished();

signals:
	void startPI8Timer();
	void stopPI8Timer();
	void newPI8data(QByteArray);
};



#endif