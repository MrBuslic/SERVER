// e4440a.h - заголовочный файл класса E4440A
//


#ifndef E4440A_H_
#define E4440A_H_

#include <ksusrack.h>
#include <QTextStream>
#include <QTimer>


class E4440A : public KsusRack
{
	Q_OBJECT

public:
	E4440A(const QString &ip, quint16 port, QObject *parent = 0);
	~E4440A();
	//int sendCommand(const QString &command, bool wait_for_reply = true, int max_waiting_time = 3000);
	const QString& get_message() const { return received_message_; };
	const int get_freq_output(int freq_input) const;
	const QMap<QString, quint16> get_sa_map() { return sa_map_; }
	
private:
	int processReport(KsusRackCommand::Ptr command);
	QString received_message_;
	HANDLE message_ready_;
	QByteArray makeQuery(const QString &command);
	bool checkAnswer(const QString &answer);
	QMap<QString, quint16> sa_map_;
	ksus_rack_codes report_check_;

protected:
	virtual KsusRackCommand::Ptr makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = false);
	virtual QString receive();

private slots:
//	virtual void receive();
};

#endif