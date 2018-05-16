// mtools.h - заголовочный файл класса Measurement Tools
//


#ifndef MTOOLS_H_
#define MTOOLS_H_

#include <ksusrack.h>
#include <QTextStream>
#include <QTimer>


class MTOOLS : public KsusRack
{
	Q_OBJECT

public:
	MTOOLS(const QString &ip, quint16 port, QObject *parent = 0);
	~MTOOLS() {};
	const QString& get_message() const { return received_message_; };
	const double get_freq(int freq_num) { return freq_table_.value(freq_num); };
	
private:
	int processReport(KsusRackCommand::Ptr command);
	QString received_message_;
	ksus_rack_codes report_check_;
	QMap<int, double> freq_table_;

protected:
	virtual KsusRackCommand::Ptr makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = false, int report_timeout = 30000);
	virtual QString receive();
};

#endif