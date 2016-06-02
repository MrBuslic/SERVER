#ifndef IBEPTHREAD_H
#define IBEPTHREAD_H

#include <QObject>
#include <QString>
#include <QThread>
#include <QMutex>
class IbepStateThread : public QThread
{
	Q_OBJECT
public:
	IbepStateThread(QObject* parent = 0) : QThread(parent), npk_mosch_armed(false), npk_izol_armed(false)
	{

	}
	void stopSend()
	{
		working = false;
	}
	void SetNPKMoschArmed(bool flag)
	{
		npk_mosch_armed = flag;
	}
	void SetNPKIzolhArmed(bool flag)
	{
		npk_izol_armed = flag;
	}
	bool GetNPKMoschArmed()
	{
		return npk_mosch_armed;
	}
	bool GetNPKIzolhArmed()
	{
		return npk_izol_armed;
	}
	void SetMaxPower(double mp)		
	{
		max_power = mp;
	}
	void SetMinresistance(double mr)		
	{
		min_resistance = mr;
	}
	QString strByParams(double U, double I, double P, int Rmin, int Rmax)
	{
		QString ibep_state = "";
		QString err_color = "<font color=\"red\">";
		QString normal_color = "<font color=\"green\">";

		ibep_state += QString("Напр:%1 %2В</font>; ").arg(((U <= 25) || (U > 30)) ? err_color : normal_color).arg(U, 0, 'g', 5);
		ibep_state += QString("Ток:%1 %2А</font>; ").arg(((I <= 0) || (I > 100)) ? err_color : normal_color).arg(I, 0, 'g', 5);
		ibep_state += QString("Мощ:%1 %2Вт</font>; ").arg((P <= 0) ? err_color : normal_color).arg(P, 0, 'g',5);
		ibep_state += QString("<br>R-:%1 %2КОм</font>; ").arg((Rmin < 0) ? err_color : normal_color, 5).arg(Rmin/1000);
		ibep_state += QString("R+:%1 %2КОм</font>.").arg((Rmax < 0) ? err_color : normal_color, 5).arg(Rmax/1000);
		
		return ibep_state;
	}
	QMutex mutex;
protected:
	void run();
private:
	bool npk_izol_armed;
	bool npk_mosch_armed;
	double max_power;
	double min_resistance;
	bool working;
	void sendIbepState();
signals:
	void toProtocol(QString str);
	void changeIbepStatus(QString state_str);
	void izolError();
	void overPowerError();
};

#endif