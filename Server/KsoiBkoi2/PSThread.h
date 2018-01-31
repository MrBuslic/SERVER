#ifndef PSTHREAD_H
#define PSTHREAD_H

#include <QThread>
#include "PSModule.h"

class PSThread : public QThread
{
	Q_OBJECT
public:
	PSThread() {}
	void run();
	double getBKOI_U() { return BKOI_U; }
	double getBKOI_I() { return BKOI_I; }
	double getSERVICE_U() { return SERVICE_U; }
	double getSERVICE_I() { return SERVICE_I; }
private:
	double BKOI_U;
	double BKOI_I;
	double SERVICE_U;
	double SERVICE_I;

	PSModuleDevice* bkoi_dev;
	PSModuleDevice* service_dev;
signals:
	void changeSPStatus(QString state);
};

#endif