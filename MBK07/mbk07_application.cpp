#include "mbk07_application.h"

#include "windows.h"
#include <QFile>
#include <QSettings>
#include <math.h>
#include "mbk07_socket_rpc.h"

MBK07Appl::MBK07Appl(QObject *parent)
: QObject(parent), file_seed(0), secured(false), rm_connected(false)
{
	this->QObject::setObjectName("Сервер КПА МБК07");
	sockbuf = new char[568];

	kpa_channels.insert("МНА_плюс_У", MNA_PLUS);
	kpa_channels.insert("МНА_минус_У", MNA_MINUS);
	kpa_channels.insert("ОНА", ONA);

	kpa_modes.insert("ПИ15", PI15);
	kpa_modes.insert("ПИ8", PI8);
	kpa_modes.insert("ВТФ", VTF);

	psp_codes.insert(1, MKO_PSP1);
	psp_codes.insert(2, MKO_PSP2);
	psp_codes.insert(3, MKO_PSP3);
	psp_codes.insert(4, MKO_PSP4);

	QSettings sett("Cometa", "СПО МКПА МЦА");
	QString ip_str = sett.value("mbk07_server_ip", "").toString();
	int slot_port = sett.value("mbk07_server_slot_port", 20009).toInt();
	int signal_port = sett.value("mbk07_server_signal_port", 20010).toInt();
	mbk07_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new mbk07_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	mbk07_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new mbk07_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();

	connect(&_sock, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(error_Slot(QAbstractSocket::SocketError)));
}

MBK07Appl::~MBK07Appl()
{
	if (_sock.state() == QAbstractSocket::ConnectedState)
		turn_off();
}

bool MBK07Appl::connect_gen()
{
	try
	{
		if (_ag_sock.state() == QAbstractSocket::ConnectedState)
			_ag_sock.disconnect();
		QSettings tmp_settings("Cometa", "СПО МКПА МЦА");
		_ag_sock.connectToHost(tmp_settings.value("IP_gen", "192.168.1.224").toString(), tmp_settings.value("PORT_gen", 5025).toInt()/*Порт для команд формата SCPI. Указан в документации.*/);
		if (!_ag_sock.waitForConnected(5000))
			throw std::exception(QString("Соединение с генератором не было установлено за указанный промежуток времени (%1 мс)").arg(5000).toLocal8Bit().data());
		Sleep(200);
		_ag_sock.write(":OUTP ON\r\n");
		if (!_ag_sock.waitForBytesWritten(2000))
			throw std::exception(QString("Команда на включение RF выхода не была отправлена за указанный промежуток времени (%1 мс)").arg(2000).toLocal8Bit().data());

	}
	catch(std::exception& err)
	{
		emit toLog(err.what(), 2);
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

bool MBK07Appl::connect_kpa()
{
	try
	{
		rm_connected = false;
		QSettings tmp_settings("Cometa", "СПО МКПА МЦА");
		if (_sock.state() == QAbstractSocket::ConnectedState)
			_sock.disconnect();
		_sock.connectToHost(tmp_settings.value("IP_rm", "192.168.0.100").toString(), tmp_settings.value("PORT_rm", 10001).toInt()/*Порт указан в документации.*/);
		if (!_sock.waitForConnected(3000))
			throw std::exception(QString("Соединение со стойкой РМ МБК07 не было установлено за указанный промежуток времени (%1 мс)").arg(3000).toLocal8Bit().data());

		CmdToSockbuf(LINK_CONFIRM, 2);		// запись в sockbuf (с вычислением длины и КС) команды запроса подтверждения наличия связи.
											// команда без параметров, поэтому длина команды = 2 байта (ИД команды)
		SendPacket (2, 5000);

		turn_on();
		cur_mode = PI15;

		if (connect_gen())
			rm_connected = true;
		else
			return false;
	}
	catch(std::exception& err)
	{
		emit toLog(err.what(), 2);
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

bool MBK07Appl::set_lit(double n)
{
	try
	{
		if (!rm_connected)
			if (!connect_kpa())
				return false;

		if (_ag_sock.state() != QAbstractSocket::ConnectedState)
			if (!connect_gen())
				return false;

		if (!secured)
		{
			secured = true;
			_ag_sock.write(":SYST:SEC:DISP OFF\r\n");
			if (!_ag_sock.waitForBytesWritten(2000))
				throw std::exception(QString("Команда на выключение дисплея не была отправлена за указанный промежуток времени (%1 мс)").arg(2000).toLocal8Bit().data());
		}

		Sleep(200);

		stop_bert();

		_ag_sock.write(QString("FREQ %1 GHz\r\n").arg(n).toLatin1());
		if (!_ag_sock.waitForBytesWritten(2000))
			throw std::exception(QString("Команда на переключение не была отправлена за указанный промежуток времени (%1 мс)").arg(2000).toLocal8Bit().data());
		Sleep(100);

		_ag_sock.write("FREQ?\r\n");
		if (!_ag_sock.waitForBytesWritten(2000))
			throw std::exception(QString("Команда запроса частоты не была отправлена за указанный промежуток времени (%1 мс)").arg(2000).toLocal8Bit().data());

		Sleep(500);

		if (!_ag_sock.waitForReadyRead(3000) || !_ag_sock.bytesAvailable())
			throw std::exception(QString("Ответ на команду запроса частоты не получен за указанный промежуток времени (%1 мс)").arg(3000).toLocal8Bit().data());

		double _freq = QString(_ag_sock.readAll()).toDouble();
		if (fabs(_freq - n*1e9) > (0.02*1e9))
			throw std::exception("Считанная частота слишком отличается от заданной");
		Sleep(200);

		_ag_sock.write(QString("POW:AMPL 1000 mV\r\n").toLatin1());
		if (!_ag_sock.waitForBytesWritten(2000))
			throw std::exception(QString("Команда на установку амплитуды не была отправлена за указанный промежуток времени (%1 мс)").arg(2000).toLocal8Bit().data());

		start_bert();
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

void MBK07Appl::checkCS(void)
{
	short rpLen = sockbuf[0]*256 + sockbuf[1];		// длина данных в принятом пакете (первые 2 байта)	
		if (rpLen > (568-45))  // EMAC_BLOCK_SIZE - ((ethernet+IP+UDP) headers - commandLen(2) - commandCode(2) + 1)
			throw std::exception("Длина поля данных, указанная в принятом пакете, превышает макс. допустимую!");
		if (rpLen == 0)  
			throw std::exception("В принятом пакете указана нулевая длина поля данных!");
	char rpCS = sockbuf[2+rpLen];							// КС поля данных в принятом пакете
	char rpCStmp = 0;
	for (int i=0; i<rpLen; i++)
		rpCStmp ^= sockbuf[2+i];				// КС - исключающее ИЛИ (1^1 = 0)
	if (rpCStmp != rpCS) 
		throw std::exception("Контрольная сумма в принятом пакете не сопадает!");
}

void MBK07Appl::CmdToSockbuf (short CmdID, short CmdLen)
{ 
char CmdCS=0;
cmd_code = CmdID;
sockbuf[0] = (CmdLen >> 8) & 255; // старший байт длины команды (ИД+данные)
sockbuf[1] = CmdLen & 255;		  // младший байт длины сообщения

sockbuf[2] = (CmdID >> 8) & 255; // старший байт идентификатора команды
sockbuf[3] = CmdID & 255;		 // младший байт идентификатора команды

for (short i=0; i<CmdLen; i++)
	CmdCS ^= sockbuf[i+2];				// КС - исключающее ИЛИ (1^1 = 0)

sockbuf[2+CmdLen] = CmdCS; 

}

void MBK07Appl::error_Slot(QAbstractSocket::SocketError socketError)
{
	QString tmp = _sock.errorString();
}

void MBK07Appl::SendPacket (int DataLen, int UseTimer)
{
	_sock.readAll();
	_sock.write(sockbuf, DataLen+3);
	//if (!_sock.waitForBytesWritten(2000))
	//	throw std::exception(QString("Команда не была отправлена за указанный промежуток времени (%1 мс)").arg(2000).toLocal8Bit().data());
	//delete[] sockbuf;
	if (!_sock.waitForReadyRead(UseTimer) || !_sock.bytesAvailable())
		throw std::exception(QString("Ответ на команду не получен за указанный промежуток времени (%1 мс)").arg(UseTimer).toLocal8Bit().data());


	int received_bytes = _sock.bytesAvailable();
	if (received_bytes < 4)
		throw std::exception(QString("Получено недостаточно данных. Нужно минимум 4 байта, а получено %1").arg(received_bytes).toLocal8Bit().data());
	//sockbuf = _sock.readAll().data();

	int ggg = _sock.read(sockbuf, received_bytes);
/*
	file_seed++;
	QFile tmp_file(QString("packet_%1").arg(file_seed));
	tmp_file.open(QIODevice::WriteOnly);
	tmp_file.write(sockbuf, received_bytes);
	tmp_file.close();
*/
	checkCS();

	int bu_resp = sockbuf[2]*256 + sockbuf[3];

	// проверка ответа контроллера на предмет сообщения об ошибке обмена
	switch (bu_resp)
	{	
		case ERROR_CMD_CS: // 0х0300
			throw std::exception("Контроллер БУ сообщает о несовпадении контрольной суммы в принятой команде. Команда проигнорирована!");

		case ERROR_CMD_UNKN: // 0х0301
			throw std::exception("Контроллер БУ не распознал поступившую команду!");

		case ERROR_CMD_EXEC: // 0х0302
			throw std::exception("Контроллер БУ сообщает о сбое в процессе исполнения принятой команды!");

		case ERROR_CMD_PAR: // 0х0303
			throw std::exception("Контроллер БУ обнаружил недопустимое значение параметра поступившей команды!");

		default:
			break;
	}

	bool match = false;

	// обработка ответов контроллера в зависимости от задачи.
	switch (cmd_code)
	{
		case LINK_CONFIRM:	
			if (bu_resp == LINK_OK)
				match = true;
			break;

		case P12_POWER:	
			if (bu_resp == P12_POWER_R)
				match = true;
			break;

		case P20_POWER:	
			if (bu_resp == P20_POWER_R)
				match = true;
			break;

		case P12_MFK:	
			if (bu_resp == P12_MFK_R)
				match = true;
			break;

		case P12_PSPOFF:	
			if (bu_resp == P12_PSPOFF_R)
				match = true;
			break;

		case P20_MU:	
			if (bu_resp == P20_MU_R)
				match = true;
			break;

		case P20_INTSYNC:	
			if (bu_resp == P20_INTSYNC_R)
				match = true;
			break;

		case P21_MU:	
			if (bu_resp == P21_MU_R)
				match = true;
			break;

		case P21_INTSYNC:	
			if (bu_resp == P21_INTSYNC_R)
				match = true;
			break;

		case P21_POWER:	
			if (bu_resp == P21_POWER_R)
				match = true;
			break;

		case PRBCH_CHANNEL_SWITCH:	
			if (bu_resp == PRBCH_CHANNEL_SWITCHED)
				match = true;
			break;

		case BERT_START:	
			if (bu_resp == BERT_STARTED)
				match = true;
			break;

		case 0x0006:	
			if (bu_resp == 0x0600)
				match = true;
			break;

		case PI8MT_TOGGLE:
			if (bu_resp == PI8MT_TOGGLED)
				match = true;
			break;

		case MKOCMD_SEND:	
			if (bu_resp == MKOCMD_SENT)
				match = true;
			break;

		default:
			throw std::exception("Сохранен неизвестный код команды.");
	}

	if (!match)
		throw std::exception(QString("Принят несоответствующий код ответа (0x%1)").arg(bu_resp, 4, 16, QChar('0')).toLocal8Bit().data());
		
	sockbuf = new char[568];
}


/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////


bool MBK07Appl::turn_on()
{
	try
	{
		toLog("Включение блока П12", 2);
		sockbuf[4] = '\xAA'; // параметр: "0xAA-вкл, 0x55-выкл"
		CmdToSockbuf(P12_POWER, 3);	// команда Ethernet: "питание блока П12" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с

		toLog("Включение блока П20", 2);
		sockbuf[4] = '\xAA'; // параметр: "0xAA-вкл, 0x55-выкл"
		CmdToSockbuf(P20_POWER, 3);	// команда Ethernet: "питание блока П20" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с

		toLog("Включение блока П21", 2);
		sockbuf[4] = '\xAA'; // параметр: "0xAA-вкл, 0x55-выкл"
		CmdToSockbuf(P21_POWER, 3);	// команда Ethernet: "питание блока П21" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

bool MBK07Appl::set_brtk(bool _on)
{
	try
	{
		if (!rm_connected)
			if (!connect_kpa())
				return false;


		if (_on)
		{
			toLog("Подключение входа БРТК", 2);
			sockbuf[4] = '\xAA'; // параметр: "0xAA-вкл, 0x55-выкл"
		}
		else
		{
			toLog("Отключение входа БРТК", 2);
			sockbuf[4] = '\x55'; // параметр: "0xAA-вкл, 0x55-выкл"
		}
		CmdToSockbuf(PI8MT_TOGGLE, 3);	// команда Ethernet: "питание блока П12" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}


bool MBK07Appl::turn_off()
{
	try
	{
		sockbuf[4] = 0x55; // параметр: "0xAA-вкл, 0x55-выкл"
		CmdToSockbuf(P12_POWER, 3);	// команда Ethernet: "питание блока П12" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с

		sockbuf[4] = 0x55; // параметр: "0xAA-вкл, 0x55-выкл"
		CmdToSockbuf(P20_POWER, 3);	// команда Ethernet: "питание блока П20" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с

		sockbuf[4] = 0x55; // параметр: "0xAA-вкл, 0x55-выкл"
		CmdToSockbuf(P21_POWER, 3);	// команда Ethernet: "питание блока П21" + параметр
		SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}


bool MBK07Appl::send_command(QString device_name, QString command_name, bool _on)
{
try
	{
		if (!rm_connected)
			if (!connect_kpa())
				return false;

		int command_code = 0;
		int command_data = 0;
		if (command_name == "СБРОС")
		{
			if (device_name == "П20")
				command_code = P20_RESET;
			else
				command_code = P21_RESET;

			CmdToSockbuf(command_code, 2);		// запись в sockbuf (с вычислением длины и КС) команды 
												// команда без параметров, поэтому длина команды = 2 байта (ИД команды)
			SendPacket (2, 3000);
		}
		else
		{
			if (_on)
				command_data = 0xAA;
			else
				command_data = 0x55;

			if (device_name == "П12")
			{
				if (command_name == "МФК")
					command_code = P12_MFK;
				if (command_name == "ОКЛ_АРУ_ПСП")
					command_code = P12_PSPOFF;
				if (command_name == "ПИТАНИЕ")
					command_code = P12_POWER;
			}
			else
			{
				if (command_name == "МУ")
					command_code = P20_MU;
				if (command_name == "ВНУТР_СИНХР")
					command_code = P20_INTSYNC;
				if (command_name == "ПИТАНИЕ")
					command_code = P20_POWER;
				if (device_name == "П21")
					command_code++;
			}

			sockbuf[4] = command_data; // параметр: "0xAA-вкл, 0x55-выкл"
			CmdToSockbuf(command_code, 3);	
			SendPacket (3, 6000); // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с

		}
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}


bool MBK07Appl::set_channel(QString chan_name)
{
	try
	{
		if (!rm_connected)
			if (!connect_kpa())
				return false;


		DATA_MAP::iterator itr = kpa_channels.find(chan_name);
		if(itr == kpa_channels.end())
			throw std::exception("Недопустимое имя канала");

		stop_bert();
		emit toLog(QString("Установка канала %1").arg(chan_name), 2);
		sockbuf[4] = *itr; // параметр: код номера канала
		CmdToSockbuf(PRBCH_CHANNEL_SWITCH, 3);	// команда Ethernet "переключить канал ПрБЧ", "общая длина команды (ИД+параметры)".
		SendPacket (3, 6000);  // длина команды Ethernet (ИД+параметры) = 3, таймер = 6с
		start_bert();
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

bool MBK07Appl::set_mode(QString mod_name, bool im, bool fm)
{
	try
	{
		if (!rm_connected)
			if (!connect_kpa())
				return false;

		if (mod_name == QString())
		{
			mod_name = cur_mode_string;
			if (mod_name == QString())
				throw std::exception("Установите какой-нибудь режим перед установкой ИМ");
			fm = cur_fm;
		}
		DATA_MAP::iterator itr = kpa_modes.find(mod_name);
		if(itr == kpa_modes.end())
			throw std::exception("Недопустимое имя режима");
		stop_bert();
		emit toLog(QString("Установка режима %1").arg(mod_name), 2);
		cur_mode = *itr;

		int mode_to_set = 0;

		if (mod_name == "ПИ15")
			mode_to_set |= 1;

		if (mod_name == "ПИ8")
			mode_to_set |= 2;

		if (mod_name == "ВТФ")
			mode_to_set |= 4;

		if (im)
			mode_to_set |= 16;

		if (fm)
			mode_to_set |= 64;

		mode_to_set |= (mode_to_set << 8); // зеркалируем байт режимов в старший байт слова

		sockbuf[4] = (MKOCMD_SETMODE >> 8) & 255;//
		sockbuf[5] = MKOCMD_SETMODE & 255;		 // код команды МКО
		sockbuf[6] = (mode_to_set >> 8) & 255;	//	
		sockbuf[7] = mode_to_set & 255;		// параметр команды МКО - код режимов
		CmdToSockbuf(MKOCMD_SEND, 6);	// команда Ethernet "послать команду МКО", "общая длина команды (ИД+параметры)".
		SendPacket (6, 6000);  // длина команды Ethernet (ИД+параметры) = 6, таймер = 6с
		

		start_bert();
		cur_mode_string = mod_name;
		cur_fm = fm;
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

bool MBK07Appl::set_psp(int n)
{
	try
	{
		if (!rm_connected)
			if (!connect_kpa())
				return false;

		if((n<1) || (n >4))
			throw std::exception("Недопустимый номер псп");
		stop_bert();

		int psp_code = psp_codes[n];
		sockbuf[4] = (MKOCMD_SETPSP >> 8) & 255;//
		sockbuf[5] = MKOCMD_SETPSP & 255;		// код команды МКО
		sockbuf[6] = (psp_code >> 8) & 255;	//	
		sockbuf[7] = psp_code & 255;			// параметр команды МКО - код литеры
		CmdToSockbuf(MKOCMD_SEND, 6);	// команда Ethernet "послать команду МКО", "общая длина команды (ИД+параметры)".
		SendPacket (6, 6000);  // длина команды Ethernet (ИД+параметры) = 6, таймер = 6с

		start_bert();
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

bool MBK07Appl::reset_decoder()
{
	try
	{
		stop_bert();
		CmdToSockbuf(0x0006, 2);		// запись в sockbuf (с вычислением длины и КС) команды сброса декодера.
											// команда без параметров, поэтому длина команды = 2 байта (ИД команды)
		SendPacket (2, 3000);
		start_bert();
	}
	catch(std::exception& err)
	{
		emit toProtocol(err.what());
		return false;
	}
	return true;
}

void MBK07Appl::start_bert()
{
	emit toLog("Запуск BERT", 2);
	sockbuf[4] = '\xAA'; // код запуска - "запуск"
	sockbuf[5] = '\x11'; // код параметра "тип теста (1,2,3)"
	sockbuf[6] = '\x22'; // тип BER-теста - всегда "2" ("1" - 0x11, "2" - 0x22, "3" - 0x33)
	sockbuf[7] = '\x22'; // код параметра "задержка на доли такта"
	sockbuf[8] = '\x0'; // без задержки


	sockbuf[9] = '\x33'; // код параметра "тип кадра"
	sockbuf[10] = cur_mode; // тип кадра

	sockbuf[11] =  '\x44'; // код параметра "инверторы кодера и декодера"
	sockbuf [12] = '\x55'; // "выкл. оба"

	CmdToSockbuf(BERT_START, 11);	// команда "запуск/останов BERT", "общая длина команды (ИД+параметры)".
	SendPacket (11, 6000);  // длина команды (ИД+параметры) = 2+5, таймер = 6с
	
}

void MBK07Appl::stop_bert()
{
	emit toLog("Останов BERT", 2);
	sockbuf[4] = 0x55; // код запуска - "останов"
	CmdToSockbuf(BERT_START, 3);	// команда "запуск/останов BERT", "общая длина команды (ИД+параметры)".
	SendPacket (3, 6000);  // длина команды (ИД+параметры) = 3, таймер = 6с
	
}