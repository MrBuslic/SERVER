#ifndef BAOTEMPCONTROL_H
#define BAOTEMPCONTROL_H

#include <QThread>
#include <QApplication>
#include "application.h"

class BAOTempControlThread : public QThread
{
	Q_OBJECT

public:
	enum TYPE{ BAO400 = 0, BAOPRI };
	BAOTempControlThread(MApplication* _parent) : parent(_parent), SKU(0), BLK(0), on(false){};
	void run();
	void stop();

private:
	MApplication* parent;
	int SKU;
	int BLK;
	TYPE type;
	QVariantList res;
	double dt1;
	double dt2;
	double dt7;
	double dt8;

	bool on;

	bool check_blk();
	bool vkl_blk();
	bool check_sku();
	bool vkl_sku();
	bool getTermRez();
	bool getTermOsn();
	void checkTerm();

public slots:
	void setType(int _type);

signals:
	void toProtocol(QString message);
};

#endif