#include "MainWidget.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>


MainWidget::MainWidget() : QWidget()
{
	QVBoxLayout* v_lay = new QVBoxLayout(this);
	btn = new QPushButton("RECONNECT");
	connect(btn, &QPushButton::clicked, this, &MainWidget::btn_clicked);

	yota_slot_thr.set_connection_params("10.44.4.202", 40001);
	yota_slot_thr.start();
	yota_signal_thr.set_connection_params("10.44.4.202", 40002);
	yota_signal_thr.start();
}

void MainWidget::btn_clicked()
{
	yota_slot_thr.get_yota_obj()->turn_off();
	Sleep(5000);
	yota_slot_thr.get_yota_obj()->turn_on();
}
