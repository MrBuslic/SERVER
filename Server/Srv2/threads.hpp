#ifndef THREADS_H
#define THREADS_H

#pragma warning (push, 0)
#include <bitset>
#include <map>
#include <winsock2.h>
#include <boost/shared_ptr.hpp>
#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>
#include <boost/unordered_map.hpp>
#include <boost/tuple/tuple.hpp>
#include <QApplication>
#include <QTimer>
#include <QTime>
#pragma warning (pop)
#include "HWModule.h"

#include "RRC101Module.h"
#include "RbStdModule.h"
#include "PSModule.h"
#include "KP50Module.h"
#include "VVKModule.h"
#include "IS4Module.h"
#include "OLSModule.h"
#include "MBASEModule.h"
#include "MN8Module.h"
#include "MN3Module.h"
#include "MFSKModule.h"
#include "RS422Module.h"
//#include "ASN/ASNModule.h"
#include "OSC5Module.h"
#include "ADSModule.h"
#include "NRPZModule.h"
#include "Test_1003.h"
#include "FRAMEModule.h"
#include "STUFFModule.h"
#include "N9010AModule.h"
#include "DPO4054BModule.h"
#include "Settings.h"

#include "table.h"
#include "kiak_table.h"

#include <windows.h>


class KP100_thread : public QThread
{
	Q_OBJECT
public:
	KP100_thread() : QThread(), running(false){}
	void set_kp50_handler(KP50ModuleDevice* _kp50_handler)
	{
		kp50_handler = _kp50_handler;
	}
	void stop_thread()
	{
		running = false;
	}
	void run();
private:
	bool running;
	KP50ModuleDevice* kp50_handler;
signals:
	void kp100_u(double u);
};


class ResistUIKsoi_thread : public QThread
{
	Q_OBJECT
public:
	ResistUIKsoi_thread() : QThread(), running(false), is4(nullptr), vvk(nullptr),
		etalon_resist(100000.0), izm_delay(3000.0), izm_resist(14000.0), puop_minus(10e9), puop_plus(10e9), measuring_flag(false)
	{}

	void setHandlers(IS4ModuleDevice* is4, VVKModuleDevice* vvk)
	{
		this->is4 = is4;
		this->vvk = vvk;
	}
	void stop_thread()
	{
		running = false;
	}
	void measure(double& U1, double& U2, double& Rplus, double& Rmin);
	QMutex mtx;
	void run();
	void setEtalonResist(const double& etalon_resist);
	void set_params(int etalon, int delay, double izm)
	{
		etalon_resist = static_cast<double>(etalon) * 1000;
		izm_delay = static_cast<double>(delay) * 1000;
		izm_resist = static_cast<double>(izm) * 1000;
	}
private:
	double etalon_resist;
	double izm_delay;
	double izm_resist;
	double puop_minus;
	double puop_plus;
	double et_minus;
	double et_plus;
	IS4ModuleDevice* is4;
	VVKModuleDevice* vvk;
	bool running;
	bool measuring_flag;

	int meas_r_a;
	int meas_r_b;
signals:
	void toProtocol(QString msg);
	void toLog(QString msg);
	void resistChanged(double Rp, double Rm, double et_p, double et_m);
	void resistChanged_db(std::vector<MsgFromMCADB>& msg_list);
	void resistMeasureErr();
	void measuring(bool flag);
};

#endif