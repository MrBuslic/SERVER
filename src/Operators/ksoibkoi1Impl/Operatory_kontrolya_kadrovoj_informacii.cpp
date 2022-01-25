#include <application.h>
#include <tuple>
#include "msg_data.h"
//#include "fftw_wrapper.hpp"
//#include "fft_classes.hpp"

#include "cbk_inf_descriptor.h"
//#include "frameseries.h"
#include <cadr_converter.h>
#include <easy_frame_io.h>
#include <boost/range/combine.hpp>
#include <omp.h>
#include <QSet>

int MApplication::RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS)
{
	rcvs_fr_thread.read_write_frames(PUT, CHIS_CVS);
	if (!rcvs_fr_thread.isRunning())
	{
		toProtocol("Начало приёма кадров с РЦВС");
		rcvs_fr_thread.start();
	}
	else
	{
		toProtocol("Приём кадров с РЦВС уже запущен");
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int	 MApplication::RCVS_STOP_PRIYOM_CVS()
{
	if (rcvs_fr_thread.isRunning())
	{
		rcvs_fr_thread.set_if_thred_was_stoped(true);
		rcvs_fr_thread.quit();
		rcvs_fr_thread.wait();
		toProtocol("Приём кадров с РЦВС был остановлен");
	}
	else
		toProtocol("Приём кадров с РЦВС был остановлен ранее");
	return SUCCESS;
}

int	 MApplication::RCVS_OPROS(int& REZ)
{

	if (rcvs_fr_thread.is_thr_connected())
	{
		if (rcvs_fr_thread.isRunning())
		{
			REZ = 1;
		}
		else if (!rcvs_fr_thread.isRunning())
		{
			REZ = 0;
		}
	}
	else
		REZ = 2;
	toProtocol(QString("РЦВС находится в состоянии %1").arg(REZ));
	return SUCCESS;

}

int MApplication::VKLYUCHIT_NI_RTRCVS()
{
	QTcpSocket *rcvs_socket;
	QString src_ip;
	quint16 src_port;
	rcvs_socket = new QTcpSocket();
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString();
	src_port = config.value("RCVS_port", 50001).toInt();
	rcvs_socket->connectToHost(src_ip, src_port);
	bool t = rcvs_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		rcvs_socket->disconnectFromHost();
		return LOGIC_ERROR;
	}

	QByteArray data, temp;

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("00"));
	data.append(QByteArray::fromHex("00000000"));
	//data.append(QByteArray::fromHex("000021FF"));

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();

	data.clear();

	rcvs_socket->waitForReadyRead();

	if (rcvs_socket->bytesAvailable())
	{
		//SSignalClass::Instance().toProtocol("запись");
		temp = rcvs_socket->read(rcvs_socket->bytesAvailable());
		if (temp.isEmpty())
		{
			rcvs_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
			return 1;
		}
		/*QDataStream stream(data);
		stream.setByteOrder(QDataStream::BigEndian);*/
	}

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("58"));
	data.append(temp[92]);
	data.append(temp[93]);
	data.append(temp[94]);
	data.append(temp[95]);

	char wrd = data[8];

	wrd |= (1 << 0);

	data[8] = wrd;

	//rcvs_socket->waitForBytesWritten();

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();
	rcvs_socket->disconnectFromHost();

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_NI_RTRCVS()
{
	QTcpSocket *rcvs_socket;
	QString src_ip;
	quint16 src_port;
	rcvs_socket = new QTcpSocket();
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString();
	src_port = config.value("RCVS_port", 50001).toInt();
	rcvs_socket->connectToHost(src_ip, src_port);
	bool t = rcvs_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		rcvs_socket->disconnectFromHost();
		return LOGIC_ERROR;
	}

	QByteArray data, temp;

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("00"));
	data.append(QByteArray::fromHex("00000000"));

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();

	data.clear();

	rcvs_socket->waitForReadyRead();

	if (rcvs_socket->bytesAvailable())
	{
		temp = rcvs_socket->read(rcvs_socket->bytesAvailable());
		if (temp.isEmpty())
		{
			rcvs_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
			return 1;
		}
	}

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("58"));
	data.append(temp[92]);
	data.append(temp[93]);
	data.append(temp[94]);
	data.append(temp[95]);

	char wrd = data[8];

	wrd |= (0 << 0);

	data[8] = wrd;

	//rcvs_socket->waitForBytesWritten();

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();
	rcvs_socket->disconnectFromHost();

	return SUCCESS;
}

int MApplication::ISPOLZOVAT_BI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4)
{
	QTcpSocket *rcvs_socket;
	QString src_ip;
	quint16 src_port;
	rcvs_socket = new QTcpSocket();
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString();
	src_port = config.value("RCVS_port", 50001).toInt();
	rcvs_socket->connectToHost(src_ip, src_port);
	bool t = rcvs_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		rcvs_socket->disconnectFromHost();
		return LOGIC_ERROR;
	}

	QByteArray data, temp;

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("00"));
	data.append(QByteArray::fromHex("00000000"));

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();

	data.clear();

	rcvs_socket->waitForReadyRead();

	if (rcvs_socket->bytesAvailable())
	{
		temp = rcvs_socket->read(rcvs_socket->bytesAvailable());
		if (temp.isEmpty())
		{
			rcvs_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
			return 1;
		}
	}

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("0C"));
	data.append(temp[16]);
	data.append(temp[17]);
	data.append(temp[18]);
	data.append(temp[19]);

	char wrd;

	if (FZU1 == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 0);

		data[9] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 0);

		data[9] = wrd;
	}

	if (FZU2 == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 1);

		data[9] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 1);

		data[9] = wrd;
	}

	if (FZU3 == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 2);

		data[9] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 2);

		data[9] = wrd;
	}

	if (FZU4 == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 3);

		data[9] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 3);

		data[9] = wrd;
	}


	//rcvs_socket->waitForBytesWritten();

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();
	rcvs_socket->disconnectFromHost();

	return SUCCESS;
}

int MApplication::VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ)
{
	QTcpSocket *rcvs_socket;
	QString src_ip;
	quint16 src_port;
	rcvs_socket = new QTcpSocket();
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString();
	src_port = config.value("RCVS_port", 50001).toInt();
	rcvs_socket->connectToHost(src_ip, src_port);
	bool t = rcvs_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		rcvs_socket->disconnectFromHost();
		return LOGIC_ERROR;
	}

	QByteArray data, temp;

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("00"));
	data.append(QByteArray::fromHex("00000000"));

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();

	data.clear();

	rcvs_socket->waitForReadyRead();

	if (rcvs_socket->bytesAvailable())
	{
		temp = rcvs_socket->read(rcvs_socket->bytesAvailable());
		if (temp.isEmpty())
		{
			rcvs_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
			return 1;
		}
	}

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("0C"));
	data.append(temp[16]);
	data.append(temp[17]);
	data.append(temp[18]);
	data.append(temp[19]);

	char wrd;

	if (SHPK_OSN == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 4);

		data[9] = wrd;

		wrd = data[8];

		wrd |= (1 << 3);

		data[8] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 4);

		data[9] = wrd;

		wrd = data[8];

		wrd &= ~(1 << 3);

		data[8] = wrd;
	}

	if (SHPK_REZ == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 5);

		data[9] = wrd;

		wrd = data[8];

		wrd |= (1 << 4);

		data[8] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 5);

		data[9] = wrd;

		wrd = data[8];

		wrd &= ~(1 << 4);

		data[8] = wrd;
	}

	if (UPK_OSN == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 6);

		data[9] = wrd;

		wrd = data[8];

		wrd |= (1 << 5);

		data[8] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 6);

		data[9] = wrd;

		wrd = data[8];

		wrd &= ~(1 << 5);

		data[8] = wrd;
	}

	if (UPK_REZ == "ДА")
	{
		wrd = data[9];

		wrd |= (1 << 7);

		data[9] = wrd;

		wrd = data[8];

		wrd |= (1 << 6);

		data[8] = wrd;
	}
	else
	{
		wrd = data[9];

		wrd &= ~(1 << 7);

		data[9] = wrd;

		wrd = data[8];

		wrd &= ~(1 << 6);

		data[8] = wrd;
	}


	//rcvs_socket->waitForBytesWritten();

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();
	rcvs_socket->disconnectFromHost();

	return SUCCESS;
}

int MApplication::ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT)
{
	QTcpSocket *rcvs_socket;
	QString src_ip;
	quint16 src_port;
	rcvs_socket = new QTcpSocket();
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString();
	src_port = config.value("RCVS_port", 50001).toInt();
	rcvs_socket->connectToHost(src_ip, src_port);
	bool t = rcvs_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		rcvs_socket->disconnectFromHost();
		return LOGIC_ERROR;
	}

	QByteArray data, temp;

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("00"));
	data.append(QByteArray::fromHex("00000000"));

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();

	data.clear();

	rcvs_socket->waitForReadyRead();

	if (rcvs_socket->bytesAvailable())
	{
		temp = rcvs_socket->read(rcvs_socket->bytesAvailable());
		if (temp.isEmpty())
		{
			rcvs_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
			return 1;
		}
	}

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("0C"));
	data.append(temp[16]);
	data.append(temp[17]);
	data.append(temp[18]);
	data.append(temp[19]);

	char wrd = data[8];

	if (REAL_IMIT == "ИМИТБАО")
	{
		wrd = data[8];

		wrd |= (1 << 0);

		data[8] = wrd;
	}
	else
	{
		wrd = data[8];

		wrd &= ~(1 << 0);

		data[8] = wrd;
	}

	if (RPR_RFS_IMIT == "РФС")
	{
		wrd = data[8];

		wrd |= (1 << 1);

		data[8] = wrd;
	}
	else
	{
		wrd = data[8];

		wrd &= ~(1 << 1);

		data[8] = wrd;
	}

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();
	rcvs_socket->disconnectFromHost();

	return SUCCESS;
}

int MApplication::DOSTAVKA_RTRCVS(QString DOSTAVKA)
{
	QTcpSocket *rcvs_socket;
	QString src_ip;
	quint16 src_port;
	rcvs_socket = new QTcpSocket();
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString();
	src_port = config.value("RCVS_port", 50001).toInt();
	rcvs_socket->connectToHost(src_ip, src_port);
	bool t = rcvs_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		rcvs_socket->disconnectFromHost();
		return LOGIC_ERROR;
	}

	QByteArray data, temp;

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("00"));
	data.append(QByteArray::fromHex("00000000"));

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();

	data.clear();

	rcvs_socket->waitForReadyRead();

	if (rcvs_socket->bytesAvailable())
	{
		temp = rcvs_socket->read(rcvs_socket->bytesAvailable());
		if (temp.isEmpty())
		{
			rcvs_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
			return 1;
		}
	}

	data.append(QByteArray::fromHex("CAFEBABE"));
	data.append(QByteArray::fromHex("01"));
	data.append(QByteArray::fromHex("58"));
	data.append(temp[92]);
	data.append(temp[93]);
	data.append(temp[94]);
	data.append(temp[95]);

	char wrd = data[7];

	if (DOSTAVKA == "ЗАПРЕТ")
	{
		wrd = data[7];

		wrd &= ~(1 << 1);

		data[7] = wrd;
	}
	else
	{
		wrd = data[7];

		wrd |= (1 << 1);

		data[7] = wrd;
	}

	rcvs_socket->write(data);
	rcvs_socket->waitForBytesWritten();
	rcvs_socket->disconnectFromHost();

	return SUCCESS;
}