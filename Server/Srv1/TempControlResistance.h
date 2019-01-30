#ifndef TEMPCONTROLRESISTANCE_H
#define TEMPCONTROLRESISTANCE_H

#include <QThread>
#include <QApplication>
#include <QSemaphore>
#include <QSettings>

class TempControlResThread : public QThread
{
	Q_OBJECT

public:
	TempControlResThread(){};
	void run();
	void stop();

private:
	QVariantList td_data;
	QSemaphore* sem;
	QList<double> tech_res_bsdk;
	QList<double> tech_res_ukp;
	QList<double> poprav_res_bsdk;
	QList<double> poprav_res_ukp;

	bool writeBsdkData(QVariantList& _data);
	bool writeUkpData(QVariantList& _data);


signals:
	void needBSDKData(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX);
	void needUKPData(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX);
	void hasNewTdData(QVariantList data);
	void toProtocol(QString message);
};

#endif