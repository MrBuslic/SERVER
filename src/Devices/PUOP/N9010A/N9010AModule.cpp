#include "N9010AModule.h"
#include <qcoreapplication.h>
#include <QTextCodec>
#include <qfile.h>
#include <bitset>
#include <qdir.h>
#include "Settings.h"
//#include <boost\filesystem.hpp>
#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <strsafe.h>


bool N9010AModule::found = false;

bool N9010AModule::selfTest(const QString& device)
{
	try
	{
		switchDevice(device);
		bool res = (**this)->selfTest();
		if (res)
		{
			err_msg = QString("%1 протестирован успешно").arg(device);

			(**this)->tested = true;
		}
		return res;
	}
	catch (std::exception& err)
	{
		err_msg = err.what();
		return false;
	}
}

bool N9010AModuleDevice::selfTest()
{
	QString tmp = queryCommand("*TST?");
	bool tmp_ok;
	if ((tmp.toInt(&tmp_ok) != 0)||!tmp_ok)
		throw N9010A_Err(tmp.toStdString().c_str(), 1);
	return true;
}

N9010AModule::N9010AModule()
{
	RenewDevices();
	found = true;

}

void N9010AModule::RenewDevices()
{
	SettingsManager config("Cometa", "СПО МКПА МЦА");
	QString an_addr = config.GetString("an_addr", "192.168.1.218");
	AddDevice<N9010AModuleDevice>("N9010A", QString("%1:%2:").arg(an_addr).arg(5025).toLocal8Bit().data());
}


void N9010AModuleDevice::deinit()
{
}

void N9010AModuleDevice::init()
{

	start();
	if (!wait_connected())
		throw std::exception(QString("N9010A %1: ошибка соединения").arg(get_rsrc_addr()).toUtf8());

		
}

N9010AModuleDevice::~N9010AModuleDevice()
{
	deinit();
}

N9010AModuleDevice::N9010AModuleDevice(ViRsrc _addr) : SCPIDevice(_addr)
{
	init();
	convert_map.insert("Гц", "Hz");
	convert_map.insert("кГц", "kHz");
	convert_map.insert("МГЦ", "MHz");
}

void N9010AModuleDevice::mode_preset()
{
	sendCommand(":SYST:PRES");
}

void N9010AModuleDevice::set_freq(int level, double znach, QString ed_izm)
{
	//QString ed = convert_map.contains(ed_izm) ? convert_map[ed_izm] : "MHz";
	if (level == 0)
	{
		sendCommand(QString("FREQ:START %1 %2").arg(znach).arg(ed_izm/*ed*/));
	}
	if (level == 1)
	{
		sendCommand(QString("FREQ:STOP %1 %2").arg(znach).arg(ed_izm/*ed*/));
	}
}

void N9010AModuleDevice::res_bw(double znach, QString ed_izm)
{
	//QString ed;
	//ed = convert_map.value(ed_izm, "kHz");
	sendCommand(QString("BAND %1 %2").arg(znach).arg(ed_izm));
}

void N9010AModuleDevice::set_trace_max(int way)
{
	sendCommand(QString("TRAC%1:TYPE MAXH").arg(way));
}

void N9010AModuleDevice::set_ed_izm(QString ed_izm)
{
//	QString ed;
//	ed = convert_map.value(ed_izm, "kHz");
	sendCommand(QString("UNIT:POW %1").arg(ed_izm));
}


void N9010AModuleDevice::copy_save(QString fname)
{
	QString qpath =QString("%1\\N9010AScreenshots").arg(QCoreApplication::applicationDirPath());
	QDir dir(qpath);
	if(!dir.exists())
		dir.mkpath(qpath);
	QTime time = QTime::fromString("hh.ms");

	QTime ttime = QTime::currentTime();
	QString times = ttime.toString();
	QString  tmptimes;
	tmptimes.trimmed();
	for(int i=0; i<=times.length()-1; i++)
	{
		if(times[i] != ':')
		tmptimes += times[i];
	}

	qpath = dir.toNativeSeparators(qpath);
	QString in_path = QString("%1\\%2.png").arg(qpath).arg(fname+"_"+tmptimes);
	SettingsManager config("Cometa", "СПО МКПА МЦА");
	QString an_addr = config.GetString("an_addr", "192.168.1.218");
	QString out_path = QString("\\\\%1\\fromhere\\%2.png").arg(an_addr).arg(fname+"_"+tmptimes);
	//Sleep(5000);
	sendCommand(QString(":MMEM:STOR:SCR \"D:/Fromhere/%1.png\"").arg(fname+"_"+tmptimes)); 
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	in_path = dir.toNativeSeparators(in_path);
	in_path.toStdString();
	in_path = codec->fromUnicode(in_path);
	out_path = dir.toNativeSeparators(out_path);
	out_path.toStdString();
	out_path = codec->fromUnicode(out_path);
	Sleep(2000);
    QFile::copy(out_path,in_path);
//	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
}

double N9010AModuleDevice::pick_search()
{
	sendCommand(QString("CALC:MARK1:MAX"));
	QString resp = queryCommand(QString("CALC:MARK1:Y?"));
	return resp.toDouble();
}