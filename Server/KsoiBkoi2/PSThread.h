#ifndef PSTHREAD_H
#define PSTHREAD_H

#include <QThread>

class PSThread : public QThread
{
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
};

#endif