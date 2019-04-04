#ifndef SIGNALBREAK13_H
#define SIGNALBREAK13_H

#include <QThread>
#include <QApplication>
#include <QSettings>
#include <QSemaphore>
#include "OSC5Module.h"

class SignalBreak13Thread : public QThread
{
	Q_OBJECT
public:
	SignalBreak13Thread(OSC5ModuleDevice* _osc_handler, OSC5ModuleDevice::sources _chanel);
	void run();
	void stop();

private:
	OSC5ModuleDevice* osc_handler;
	bool working;
	OSC5ModuleDevice::sources current_chanel;
	int another_chanel;
	double range;
	double dt;
	double time;
	double pretime;
	double evaluate_level;
	ViInt32 pulse;
	QString current_line_name;
	QString another_line_name;

signals:
	void toLog(const QString& message);
	void toProtocol(const QString& message);
};
#endif