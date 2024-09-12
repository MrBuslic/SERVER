#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#ifdef WIN32
#include "winsock2.h"
#endif
#include <QObject>
#include <QString>
#include <QWidget>
#include <QThread>
#include <QTextEdit>
#include <QScrollBar>
#include <QCheckBox>
#include <QTimer>
#include <QMutex>
#include <QPushButton>
#include <memory>
#include <qlayout.h>
#include <loki/Singleton.h>

#include "yota_rpc.h"

#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::NoDestroy> S##x;

class MainWidget : public QWidget
{
	Q_OBJECT
public:
	MainWidget();
public slots:

	void btn_clicked();

private:
	RPC_yota_SLOT_Thread yota_slot_thr;
	RPC_yota_SIGNAL_Thread yota_signal_thr;
	QPushButton* btn;

};

#endif //MAINWIDGET_H