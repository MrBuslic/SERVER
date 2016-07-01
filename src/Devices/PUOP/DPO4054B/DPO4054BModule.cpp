#include "DPO4054BModule.h"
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


bool DPO4054BModule::found = false;

bool DPO4054BModule::selfTest(const QString& device)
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

bool DPO4054BModuleDevice::selfTest()
{
	rs_socket.readAll();
	rs_socket.write("*TST?\r\n");
	rs_socket.waitForBytesWritten(3000);
	Sleep(100);
	rs_socket.waitForReadyRead(3000);
	QString tmp = rs_socket.readAll();
	bool tmp_ok;
	if ((tmp.toInt(&tmp_ok) != 0)||!tmp_ok)
		throw DPO4054B_Err(tmp.toStdString().c_str(), 1);
	return true;
}

DPO4054BModule::DPO4054BModule()
{
	RenewDevices();
	found = true;
}

void DPO4054BModule::RenewDevices()
{
	AddDevice<DPO4054BModuleDevice>("DPO4054B", "*");
}


void DPO4054BModuleDevice::deinit()
{
	rs_socket.close();
}

void DPO4054BModuleDevice::init()
{
	SettingsManager config("Cometa", "СПО МКПА МЦА");
	
	
	rs_socket.connectToHost(config.GetString("osc_addr", "192.168.1.41"),4000); //FIXME: Oleg: hardcoded addr?
	if (!rs_socket.waitForConnected(5000))
		throw DPO4054B_Err(QString("DPO4054B: ошибка соединения %1").arg(rs_socket.error()).toUtf8(), rs_socket.error());
		
}

DPO4054BModuleDevice::~DPO4054BModuleDevice()
{
	deinit();
}

DPO4054BModuleDevice::DPO4054BModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

void DPO4054BModuleDevice::autoset()
{
	rs_socket.write(QString("AUTOSET EXECUTE\r\n").toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::scale_hor(int val, QString units)
{
	QString units_val;
	if (units == "мкс")
		units_val = "E-6";
	if (units == "мс")
		units_val = "E-3";
	if (units == "с")
		units_val = "";
	rs_socket.write(QString("HOR:SCA %1%2 \r\n").arg(QString::number(val)).arg(units_val).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::scale_vert(int ch, int val, QString units)
{
	QString units_val;
	if (units == "мВ")
		units_val = "E-3";
	if (units == "В")
		units_val = "";
	rs_socket.write(QString("CH%1:SCA %2%3 \r\n").arg(ch).arg(val).arg(units_val).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::TriggerLevel(int ch, int val, QString units)
{
	QString units_val;
	if (units == "мВ")
		units_val = "E-3";
	if (units == "В")
		units_val = "";
	rs_socket.write(QString("TRIGger:A:LEVel:CH%1 %2%3 \r\n").arg(ch).arg(val).arg(units_val).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::singleSeq()
{
	rs_socket.write(QString("ACQuire:STOPAfter RUNSTop\r\n").toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	rs_socket.write(QString("ACQUIRE:STATE RUN\r\n").toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	rs_socket.write(QString("ACQUIRE:STOPAFTER SEQ\r\n").toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::save_oscill(QString name, int ch)
{

	QDateTime tmptime;
	
	QString strtmp = tmptime.currentDateTime().toString("dd-MM-yyyy hh.mm.ss");
	QString format = ".isf";
	rs_socket.write(QString("SAVE:WAVEFORM:FILEFORMAT INTERNal \r\n").arg(ch).arg(name).arg(ch).arg(strtmp).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	rs_socket.write(QString("SAVE:WAVEFORM CH%1,\"E:/%2 Ch%3 %4%5\"\r\n").arg(ch).arg(name).arg(ch).arg(strtmp).arg(format).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::set_trigger(QString mode)
{
	rs_socket.write(QString("TRIGger:A:EDGE:SLOpe %1\r\n").arg(mode).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::save_image(QString fname)
{
	rs_socket.write(QString("SAV:IMAG \"E:/%1.png\"\r\n").arg(fname).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
}

void DPO4054BModuleDevice::select_channel(QString sost, int ch)
{
	if (sost == "ВКЛ")
	{
		rs_socket.write(QString("SELECT:CH%1 1\r\n").arg(ch).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	}
	else
	{
		rs_socket.write(QString("SELECT:CH%1 0\r\n").arg(ch).toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	}
}

void DPO4054BModuleDevice::stop_pusk(QString SOSTOYANIE)
{
	if (SOSTOYANIE == "ПУСК")
	{
		rs_socket.write(QString("ACQUIRE:STATE RUN\r\n").toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	}
	else
	{
		rs_socket.write(QString("ACQUIRE:STATE STOP\r\n").toLatin1());
		if (!rs_socket.waitForBytesWritten(3000))
			throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
			" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	}
}

void DPO4054BModuleDevice::default_setup()
{
	rs_socket.write(QString("FPAnel:PRESS DEFaultsetup\r\n").toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw DPO4054B_Err(QString("DPO4054B: Ошибка передачи данных при"
		" сбросе настроек %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);//ГДЕ РАБОТАЕТ?
}

void DPO4054BModuleDevice::singleSeqPause(int val)
{
	QTimer::singleShot(val, this, SLOT(SlotSingleSeq()));
}

void DPO4054BModuleDevice::SlotSingleSeq()
{
	singleSeq();
}