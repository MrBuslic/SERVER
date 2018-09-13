#ifndef BAOTEMPCONTROL_H
#define BAOTEMPCONTROL_H

#include <QThread>
#include <QApplication>

class BAOTempControlThread : public QThread
{
	Q_OBJECT
	enum MODE{ KSH = 0, TPO, SPO };
	enum TYPE{BAO400 = 0, BAOPRI};
public:
	BAOTempControlThread() : SKU(0), BLK(0){};
	void run();

private:
	int SKU;
	int BLK;
	MODE mode;
	TYPE type;
	QVariantList res;
	double dt1;
	double dt2;
	double dt7;
	double dt8;

	void read_ab(int A, int P_A, int CHSD);
	void check_blk();
	bool vkl_blk();
	void check_sku();
	void vkl_sku();
	void getTermRez();
	void getTermOsn();
	void checkTerm();

public slots:
	void setMode(int _mode);
	void setType(int _type);

signals:
	void read_ab_signal(int A, int P_A, int CHSD, int mode, QVariantList& res, bool &ready);
	void write_ab(int A, int P_A, QVariantList data, int mode);
	void toProtocol(QString message);
};

#endif