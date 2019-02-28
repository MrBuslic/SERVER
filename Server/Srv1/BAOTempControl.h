#ifndef BAOTEMPCONTROL_H
#define BAOTEMPCONTROL_H

#include <QThread>
#include <QApplication>
#include "application.h"

class BAOTempControlThread : public QThread
{
	Q_OBJECT

public:
	enum TYPE{ BAOPRI = 0, BAO400 };
	BAOTempControlThread(MApplication* _parent) : parent(_parent), SKU(0), BLK(0), counter(1), on(false), new_type(BAOPRI){};
	void run();
	void stop();

private:
	MApplication* parent;
	int mode;
	int SKU;
	int BLK;
	int counter;
	TYPE type;
	TYPE new_type;
	QVariantList res;
	double dt1;
	double dt2;
	double dt7;
	double dt8;
	double dt3;
	double dt4;
	double dt5;
	double dt6;
	double dt9;
	double dt11;
	double dt12;

	bool on;
	QSemaphore* sem;

	void init();
	bool check_blk();
	bool vkl_blk();
	bool check_sku();
	bool vkl_sku();
	bool getTermRezPri();
	bool getTermOsnPri();
	bool getTermRez400();
	bool getTermOsn400();
	void checkTerm();
	void calculateTemp(double cmr);

public slots:
	void setType(int _type);

signals:
	void toProtocol(QString message);
};

#endif