#include "N9010AModule.h"
#include <qcoreapplication.h>
#include <QTextCodec>
#include <qfile.h>
#include <bitset>
#include <qdir.h>
#include "Settings.h"
#include <boost\filesystem.hpp>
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
	rs_socket.readAll();
	rs_socket.write("*TST?\r\n");
	rs_socket.waitForBytesWritten(3000);
	Sleep(100);
	rs_socket.waitForReadyRead(3000);
	QString tmp = rs_socket.readAll();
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
	AddDevice<N9010AModuleDevice>("N9010A", "*");
}


void N9010AModuleDevice::deinit()
{
	rs_socket.close();
}

void N9010AModuleDevice::init()
{
	SettingsManager config("Cometa", "СПО МКПА МЦА");
	
	rs_socket.connectToHost(config.GetString("an_addr", "10.44.4.40"),5025); //FIXME: Oleg: hardcoded addr?
	if (!rs_socket.waitForConnected(5000))
		throw N9010A_Err(QString("N9010A: ошибка соединения %1").arg(rs_socket.error()).toUtf8(), rs_socket.error());
		
}

N9010AModuleDevice::~N9010AModuleDevice()
{
	deinit();
}

N9010AModuleDevice::N9010AModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
	convert_map.insert("Гц", "Hz");
	convert_map.insert("кГц", "kHz");
	convert_map.insert("МГЦ", "MHz");
}

void N9010AModuleDevice::mode_preset()
{
	rs_socket.write(QString(":SYST:PRES\r\n").toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void N9010AModuleDevice::set_freq(int level, double znach, QString ed_izm)
{
	//QString ed = convert_map.contains(ed_izm) ? convert_map[ed_izm] : "MHz";
	if (level == 0)
	{
		rs_socket.write(QString("FREQ:START %1 %2\r\n").arg(znach).arg(ed_izm/*ed*/).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	}
	if (level == 1)
	{
		rs_socket.write(QString("FREQ:STOP %1 %2\r\n").arg(znach).arg(ed_izm/*ed*/).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	}
}

void N9010AModuleDevice::res_bw(double znach, QString ed_izm)
{
	//QString ed;
	//ed = convert_map.value(ed_izm, "kHz");
	rs_socket.write(QString("BAND %1 %2\r\n").arg(znach).arg(ed_izm).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void N9010AModuleDevice::set_trace_max(int way)
{
	rs_socket.write(QString("TRAC%1:TYPE MAXH\r\n").arg(way).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void N9010AModuleDevice::set_ed_izm(QString ed_izm)
{
//	QString ed;
//	ed = convert_map.value(ed_izm, "kHz");
	rs_socket.write(QString("UNIT:POW %1\r\n").arg(ed_izm).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}


void N9010AModuleDevice::copy_save(QString fname)
{
	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("Windows-1251"));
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
	//QString in_path = QString("%1\\%2.png").arg(qpath).arg(fname);
	QString in_path = QString("D:\\2.png");
	QString out_path = QString("Z:\\%1.png").arg(tmptimes);
	Sleep(5000);
	rs_socket.write(QString(":MMEM:STOR:SCR \"D:/Fromhere/%1.png\"\r\n").arg(/*fname+"_" + */tmptimes).toLatin1()); 
		if (!rs_socket.waitForBytesWritten(3000))
			throw N9010A_Err(QString("N9010A: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	 static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	 in_path = dir.toNativeSeparators(in_path);
	 in_path.toStdString();
	 in_path = codec->fromUnicode(in_path);
	 out_path = dir.toNativeSeparators(out_path);
	 out_path.toStdString();
	 out_path = codec->fromUnicode(out_path);
	 Sleep(2000);
	  std::string command = std::string("xcopy") + std::string(" ") + out_path.toStdString() + std::string(" ") + in_path.toStdString() + " /H /C";
		 system( command.c_str() ); 
		  QFile::copy(out_path,"C:\\234.png");
	 QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
}

double N9010AModuleDevice::pick_search()
{
	rs_socket.write(QString("CALC:MARK1:MAX\r\n").toLatin1());
	if(!rs_socket.waitForBytesWritten(3000))
		throw N9010A_Err(QString("Ошибка передачи данных %1 %2").
		arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);

	rs_socket.write(QString("CALC:MARK1:Y?\r\n").toLatin1());
	if(!rs_socket.waitForBytesWritten(3000))
		throw N9010A_Err(QString("Ошибка передачи данных %1 %2").
		arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
	if(!rs_socket.waitForReadyRead(3000))
		throw N9010A_Err(QString("Ошибка приема данных %1 %2").
		arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	return QString(rs_socket.readAll()).toDouble();
}