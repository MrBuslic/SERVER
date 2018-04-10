// ikns.h - заголовочный файл класса Ikns

#ifndef IKNS_H_
#define IKNS_H_

#include <QDataStream>
#include "ksusrack.h"
#include "iknscommand.h"


class Ikns : public KsusRack
{
	Q_OBJECT

public:
	Ikns(const QString &ip, quint16 port, QObject *parent = 0);
	// 01 - 08, 0C
	//int sendCommand(QString name, quint8 additional_block_1 = 0);
	// 09, 0A, 0B, 0D
	//int sendCommand(QString name, const QByteArray &data);
	//int getReport(int waiting_time_max = 5000);
	int checkScenarioEnding();
	const QMap<QString, quint8> get_scenario_list() const { return scenario_list_; }
	const quint8 get_ikns_state() const { return ikns_state_; }
	const quint8 get_at_message_count() const { return at_message_count_; }
	void set_show_ikns_reports(bool status) { show_ikns_reports_ = status; }
public slots:
	void processIknsReport(QByteArray new_report);
private:
	void createCommandList();
	void createReportList();
	void createParameterLists();
	int processReport(KsusRackCommand::Ptr command);
	//void processReport(QDataStream &socket_stream);
	//void processReply(QDataStream &socket_stream);
	//void processIknsReport(QDataStream &socket_stream);
	void processConnectionCheck(QDataStream &socket_stream);
	void processScenarioReport(QDataStream &socket_stream);
	QMap<QString, IknsCommand> command_list_;
	QMap<QString, quint8> report_list_;
	QMap<QString, quint8> scenario_list_;
	quint8 report_kop_;
	quint8 ikns_state_;
	quint8 rd_count_;
	quint8 at_message_count_;
	quint8 at_message_received_;
	bool show_ikns_reports_;
	//ERROR_CODES report_check_;
	ksus_rack_codes report_check_;
	IknsCommand last_command_;
	quint8 scenario_sent_;
	quint8 scenario_received_;
	quint16 incoming_message_size_;

protected:
	virtual KsusRackCommand::Ptr makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = true);
	virtual QString receive();

private slots:
	//virtual int send();
	//virtual void receive();
	//virtual void connectionEstablished();
};


#endif