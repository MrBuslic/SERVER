#ifndef APPLICATION_H
#define APPLICATION_H

#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QTimer>
#include <QMap>
#include <QTime>
#include <QUDPSocket>
#include <QTCPSocket>

#include "KPAdefines.h"

enum KPA_CHANNELS
{
	MNA_PLUS,
	ONA,
	MNA_MINUS
};

enum KPA_MODES
{
	PI15 = 0x11,
	PI8 = 0x22,
	VTF = 0x33
};

/**
 *	\brief Основной объект монитора, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой OmniBusBox
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MBK07Appl : public QObject
{
    Q_OBJECT

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{B50292B7-C942-4FDC-AB73-817A971A2EA0}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{A0ABCBFE-A7FC-4201-B3FE-97F832357991}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{C8E39B98-71E0-4C24-B910-6650645FD9DE}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

public:
	MBK07Appl(QObject *parent = 0);
	~MBK07Appl();
signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLog(QString message, int code);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в протокол
	 *	\param message - текст сообщения
	 */
	void toProtocol(QString message);

public slots:
	bool connect_kpa();
	bool connect_gen();
	bool turn_on();
	bool turn_off();
	bool set_channel(QString chan_name);
	bool set_mode(QString mod_name, bool im, bool fm);
	bool set_psp(int n);
	bool set_brtk(bool _on);
	bool reset_decoder();
	bool set_lit(double n);
	bool send_command(QString device_name, QString command_name, bool _on);

	void error_Slot(QAbstractSocket::SocketError socketError);


private:
	typedef QMap<QString, int> DATA_MAP;
	QMap<int, int> psp_codes;
	DATA_MAP kpa_channels;
	DATA_MAP kpa_modes;
	int file_seed;
	QUdpSocket _sock;
	QTcpSocket _ag_sock;
	char* sockbuf;
	int cmd_code;

	bool secured;
	void checkCS();
	bool rm_connected;
	void CmdToSockbuf(short CmdID, short CmdLen);	// запись в буфер сокета команды, отсылаемой в БУ КПА. (длинакоманды(2)-команда(х)-КСкоманды(1))
													// CmdID - идентификатор команды (2 байта), CmdLen - длина команды (ИД+параметры) (2 байта)

	void SendPacket (int DataLen, int UseTimer);// 	функция отправки пакета с подтверждением его получения.
																// DataLen - размер буфера с данными (длина данных) <= sockbuf
																// UseTimer - период в мс*10, в течении которого ожидается подтверждение. Если 0 - запуск таймера не производится.



	int cur_mode;
	bool cur_fm;
	QString cur_mode_string;
	void start_bert();
	void stop_bert();
};
#endif