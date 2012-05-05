#include <locale>
#include <windows.h>
#include <QObject>
#include <QtTest/QtTest>
#include "../omnibus.h"

struct msg
{
	int word_count;
	unsigned short* words;
};

class save_listener: public Listener
{
public:
	QList<msg> buff;
	virtual ~save_listener(){}
	virtual void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		msg tmp;
		tmp.word_count = word_count;
		tmp.words = words;
		buff.push_back(tmp);
	}
};


class OmnibusTest: public QObject
{
	Q_OBJECT
private slots:

	void init()
	{

	}
	void cleanup()
	{

	}
	void f1_test();
	void f2_test();
	void monitor_test();
	void cbk_imit();
	void default_abonent();
};
