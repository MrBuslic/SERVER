#include "HWModule.h"
#include "frameReceiver.h"
#include <iterator>     // std::back_inserter
#include <algorithm>    // std::copy
#include <qfile.h>
#include <QCoreApplication>
#include <time.h>
#include <QTime>
#include <qdir.h>
#include "instruments.h"


FrameTcpBasic::FrameTcpBasic() : MsgRegN(0), msgHeaderLen(96),
	header_addr_receiver_ind(4), header_addr_sender_ind(8),  header_MsgTypeC_ind(12),	
	header_msg_reg_n_ind(16),	 header_sec_time_ind(20),	 header_usec_time_ind(24),  
	header_krp_timeout_ind(28),	 header_kro_timeout_ind(32), header_err_stat_ind(40), 
	header_LinkID_ind(48),		 header_linkStat_ind(52),	 header_datasize_ind(56),
	header_reserve_ru(60), header_reserve_rr(64), header_reserve_ab_mtua(68),
	header_reserve_ab_mvi(72), header_reserve_rezh_pku(76), header_reserve_rezh_inf(80), header_reserve_ind_ka(84),
	header_crc_header_ind(92),	 remoteHost(instr::GetIpFromSettings("MKI"))
{
		err_map.insert(ERR_RCV_MSG,			"Код общей ошибки - неуспешного приема сообщения");
		err_map.insert(ERR_PROC_MSG,		"Код общей ошибки – неуспешной обработки сообщения");
		err_map.insert(ERR_RCV_HEADER,		"Код общей ошибки приема заголовка");
		err_map.insert(ERR_HEADER_CODE,		"Некорректный код начала заголовка");
		err_map.insert(ERR_SYS_ADR_RCV,		"Некорректный системный адрес абонента- получателя сообщения");
		err_map.insert(ERR_SYS_ADR_SEND,	"Некорректный системный адрес абонента-отправителя сообщения");
		err_map.insert(ERR_MSG_TYPE,		"Некорректный код типа сообщения");
		err_map.insert(ERR_PRIOR_MSG,		"Некорректный код приоритета сообщения");
		err_map.insert(ERR_REG_NUM,			"Некорректный регистрационный номер сообщения");
		err_map.insert(ERR_TIME_SEND_MSG,	"Некорректное системное время выдачи сообщения");
		err_map.insert(ERR_TIME_WORK_MSG,	"Некорректное системное время действия сообщения");
		err_map.insert(ERR_CONNECT_CODE,	"Некорректный код соединения");
		err_map.insert(ERR_SEN_DATA_SIZE,	"Некорректный размер передаваемых данных сообщения");
}

// подсчет КС It's a MAGIC!!!
unsigned long FrameTcpBasic::sp_getCRC32(unsigned char *buf,unsigned long len)
{
	static int	crc_tab_sw  = 0;
	static unsigned long crc_table[256];
	unsigned long crc;
	int	i,j;

	if (crc_tab_sw == 0) 
	{
		for (i = 0; i < 256; i++) 
		{
			crc = i;
			for (j = 0; j < 8; j++)	crc = crc & 1 ? (crc >> 1) ^ 0xEDB88320UL : crc >> 1;
			crc_table[i] = crc;
		}
		crc_tab_sw =1;
	}
	crc = 0xFFFFFFFFUL;
	while (len--) crc = crc_table[(crc ^ *buf++) & 0xFF] ^ (crc >> 8);

	return (crc ^ 0xFFFFFFFFUL);
}

QByteArray FrameTcpBasic::createCommandHeader(const int& command, const int& dataSize, int id)
{
	QByteArray header;

	header.resize(msgHeaderLen);
	header.fill('0');

	//MsgTypeC
	numberIntoBA(header, command, header_MsgTypeC_ind);

	//PVC
	header[0] = BYTE(0x55); header[1] = BYTE(0xAA);	header[2] = BYTE(0x01); header[3] = BYTE(0x00);
	header[header_addr_receiver_ind] = BYTE(0x02);//Адреса получателя 
	header[header_addr_sender_ind] = BYTE(0x01);//Адреса отправителя

	numberIntoBA(header, ++MsgRegN, header_msg_reg_n_ind);//MsgRegN

	//Time
	unsigned long rcv_t_sec = numberFromBA<quint32>(header, header_sec_time_ind, 4);
	unsigned long rcv_t_usec = numberFromBA<quint32>(header, header_usec_time_ind, 4);

	my_timer.StopCounter();
	unsigned long send_sec = rcv_t_sec + my_timer.GetSec();
	unsigned long send_usec = rcv_t_usec + my_timer.GetUSec();

	numberIntoBA(header, send_sec, header_sec_time_ind);
	numberIntoBA(header, send_usec, header_usec_time_ind);
	//KRO_TIME_OUT
	const int max_wait_sec = 5;
	numberIntoBA(header, send_usec + max_wait_sec * 1000000, header_krp_timeout_ind);
	numberIntoBA(header, send_sec + max_wait_sec, header_kro_timeout_ind);
	//LinkId
	numberIntoBA(header, id, header_LinkID_ind);//сокет
	//LinkStat
	numberIntoBA(header, 0x10, header_linkStat_ind);
	//DataSize
	numberIntoBA(header, dataSize, header_datasize_ind);

	//CRC32
	unsigned int crc32_new = sp_getCRC32((unsigned char*)(header.data()), header.size() - 4);
	numberIntoBA(header, crc32_new, header_crc_header_ind);

	return header;
}

bool FrameTcpSender::checkKRP(const QByteArray& krp, const int& send_command)
{
	//DataSize
	unsigned int err  = numberFromBA<unsigned int>(krp, header_err_stat_ind);//беру только первый элемент массива ErrStat
	if(krp.size() != msgHeaderLen)
		emit toProtocol(QString("Отладочная информация: Размер КРП не соотвествует "\
						"требуемому. Принято - 0x%1, Требуется - 0x%2").arg(krp.size()).arg(msgHeaderLen));
	if(err)
		emit toProtocol(QString("Результат обработки КРП: %1").arg(getErrDesc(err)));

	unsigned int MsgTypeC = numberFromBA<unsigned int>(krp, header_MsgTypeC_ind);
	if((MsgTypeC - 1e9) != send_command)
		emit toProtocol(QString("Код типа сообщения не соответствует отправленному"
								"(минус 1e9).Отправлено - 0x%1, Принято(минус 1e9) - 0x%2")
								.arg(send_command, 4, 16, QChar('0'))
								.arg(unsigned int(MsgTypeC - 1e9), 4, 16, QChar('0')));

	return !err;
}


FrameTcpSender::FrameTcpSender(QObject* parent) : QObject(parent),
FrameTcpBasic(), sendSocket(0), port(50224), KROReceiveEvent(CreateEvent(NULL, TRUE, FALSE, NULL)),
	cur_frame_mode(VYKL)
{

}

FrameTcpSender::~FrameTcpSender()
{
	if(sendSocket)
	{
		sendSocket->disconnectFromHost();
		delete sendSocket;
	}
}

bool FrameTcpSender::isConnectedToMKI()
{
	if(!sendSocket)
		return false;

	return (QAbstractSocket::ConnectedState == sendSocket->state());
}

bool FrameTcpSender::connectToMKI()
{
	if(!isConnectedToMKI())
	{
		if(sendSocket)
		{
			sendSocket->disconnectFromHost();
			sendSocket->waitForDisconnected(3000);
			delete sendSocket;
		}
		sendSocket = new QTcpSocket;
		sendSocket->connectToHost(remoteHost, port);
		if(!sendSocket->waitForConnected(3000))
		{
			emit toProtocol(QString("Отладочная информация: Ошибка при работе с портом %1 : %2").arg(port).arg(sendSocket->errorString()));
			return false;
		}
	}
	return true;
}

void FrameTcpSender::disconnectFromMKI()
{
	if(sendSocket)
		sendSocket->disconnectFromHost();
}

bool FrameTcpSender::setMKU_RU(FrameTcpSender::RU_MODES mode)
{
	toProtocol("Передача команды RU");
	const int ru_command = 10102;
	QByteArray ba;
	numberIntoBA(ba, int(mode), 0);
	if(!execEasyByteCommand(ru_command, ba, false))
		return execEasyByteCommand(ru_command, ba);
	 
	return true;
}

bool FrameTcpSender::getMT_TKS(QByteArray &received_ba)
{
	toProtocol("Передача команды запроса массива МТ_ТКС");
	try
	{
		if (!connectToMKI())
			return false;

		if (!sendSocket)
		{
			emit toProtocol("Нет подключения к МКИ");
			return false;
		}
		QByteArray body;
		int dataSize = body.count(), crc_body_ind = body.count();
		QByteArray send_msg = createCommandHeader(0 , dataSize/*, port*/); /*0 - команда на запрос массива МТ-ТКС*/
		send_msg.resize(msgHeaderLen + dataSize);

		std::copy(body.begin(), body.end(), send_msg.begin() + msgHeaderLen);
		///body for CRC32
		QByteArray tmp;
		std::copy(send_msg.begin() + msgHeaderLen, send_msg.end(), std::back_inserter(tmp));
		numberIntoBA(send_msg, sp_getCRC32((unsigned char*)tmp.data(), 0), msgHeaderLen + crc_body_ind);//CRC32

		sendSocket->write(send_msg);


		if (!sendSocket->waitForReadyRead(5000) || !sendSocket->bytesAvailable())
			return false;
		else
			received_ba = sendSocket->readAll();
		
		unsigned int ru = numberFromBA<unsigned int>(received_ba, header_reserve_ru);
		qDebug() << received_ba.toHex();
		bool res = checkKRP(received_ba, 0);
		return res;
			
	}

	catch (...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpSender::execEasyByteCommand");
		return false;
	}
	return false;

}


bool FrameTcpSender::setMT_UA(const QList<int>& ip_list)
{
	toProtocol("Передача команды UA");
	const int ua_command = 1, dataSize = 808, addr_start_ind = 4, ip_start_ind = 404;
	int crc_body_ind = dataSize - 4;
	QByteArray ba; 
	ba.resize(dataSize);
	ba.fill(0, dataSize);
	numberIntoBA(ba, ip_list.size(), 0);//ADDR_N
	for(auto itr(ip_list.begin()), end(ip_list.end()); itr != end;  ++itr)
	{
		int ind = std::distance(ip_list.begin(), itr);
		numberIntoBA(ba, ind + 1, addr_start_ind + ind * 4);//ADDR[ADDR_N]
		numberIntoBA(ba, *itr, ip_start_ind + ind * 4);//IP_ADDR[ADDR_N]
	}
	if(!execEasyByteCommand(ua_command, ba, false))
		return execEasyByteCommand(ua_command, ba);
	
	return true;
}

bool FrameTcpSender::setMKU_RR(FrameTcpSender::RR_MODES mode)
{
	toProtocol("Передача команды RR");
	const int rr_command = 10101;
	QByteArray ba;
	numberIntoBA(ba, int(mode), 0);
	if(!execEasyByteCommand(rr_command, ba, false))
		return execEasyByteCommand(rr_command, ba);
	
	return true;
}

bool FrameTcpSender::setMZ_MVI(const QList<int>& addr_list, const int& I_TYPE)
{
	toProtocol("Передача команды MVI");
	const int mvi_command = 10110/*10107*/, dataSize = 248, type_arr_ind = 4, type_prd_ind = 84,  addr_start_ind = 164;
	QByteArray ba; 
	ba.resize(dataSize);
	ba.fill(0, dataSize);
	numberIntoBA(ba, addr_list.size(), 0);//ADDR_N
	numberIntoBA(ba, I_TYPE, type_arr_ind);//I_TYPE
	numberIntoBA(ba, 0,  type_prd_ind);//PRD
	for(auto itr(addr_list.begin()), end(addr_list.end()); itr != end;  ++itr)
	{
		int ind = std::distance(addr_list.begin(), itr);
		numberIntoBA(ba, I_TYPE, type_arr_ind + ind * 4);//I_TYPE
		numberIntoBA(ba, 0, type_prd_ind + ind * 4);//PRD
		numberIntoBA(ba, ind + 1, addr_start_ind + ind * 4);//ADDR[ADDR_N]
	}
	if(!execEasyByteCommand(mvi_command, ba, false))
		return execEasyByteCommand(mvi_command, ba);
	
	return true;
}

bool FrameTcpSender::setMKU_RPIK(FrameTcpSender::RPIK_MODES mode)
{
	/*if(cur_frame_mode == mode)
	{
		emit toProtocol((cur_frame_mode == RPIK_MODES::VYKL) ? "Уже выключен" : "Режим уже установлен.");
		return true;
	}*/
	toProtocol("Передача команды RPIK");
	cur_frame_mode = mode;
	const int rpik_command = 10103, ka_num = 123;
	QByteArray ba;
	numberIntoBA(ba, int(mode), 0);
	numberIntoBA(ba, ka_num, 4);
	if(!execEasyByteCommand(rpik_command, ba, false))
		return execEasyByteCommand(rpik_command, ba);
	
	return true;
}

bool FrameTcpSender::execEasyByteCommand(int command, QByteArray body, bool with_show_err)
{
	try
	{
		if(!connectToMKI())
			return false;

		if(!sendSocket)
		{
			emit toProtocol("Нет подключения к МКИ");
			return false;
		}
		int dataSize = body.count() + 4, crc_body_ind = body.count();
		QByteArray send_msg = createCommandHeader(command, dataSize/*, port*/);
		send_msg.resize(msgHeaderLen + dataSize);

		std::copy(body.begin(), body.end(), send_msg.begin() + msgHeaderLen);
		///body for CRC32
		QByteArray tmp;
		std::copy(send_msg.begin() + msgHeaderLen, send_msg.end(), std::back_inserter(tmp));
		numberIntoBA(send_msg, sp_getCRC32((unsigned char*)tmp.data(), dataSize - 4), msgHeaderLen + crc_body_ind);//CRC32

		sendSocket->write(send_msg);
		/*if(!sendSocket->isOpen() && !connectToMKI())
			return false;*/

		if(!sendSocket->waitForBytesWritten(5000))
		{
			if(with_show_err)
				toProtocol(QString("Ошибка записи сообщения %1").arg(sendSocket->errorString()));
		}
		else
		{
			/*if(!sendSocket->isOpen() && !connectToMKI())
					return false;*/

			if(!sendSocket->waitForReadyRead(5000) || !sendSocket->bytesAvailable())
			{
				if(with_show_err)
					toProtocol(QString("Ошибка: отсутствие КРП %1").arg(sendSocket->errorString()));
				else
					SSignalClass::Instance().toLog(QString("Ошибка: отсутствие КРП %1").arg(sendSocket->errorString()));
			}
			else
			{
				QByteArray ba = sendSocket->readAll();
				bool res = waitKRO(with_show_err);
				res &= checkKRP(ba, command);
				return res;
			}
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpSender::execEasyByteCommand " + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpSender::execEasyByteCommand");
		return false;
	}
	return false;
}

bool FrameTcpSender::waitKRO(bool with_show_err)
{
	try
	{
		QTime time;
		time.start();
		const int wait_time = 10000;
		//emit toProtocol("Ожидание КРО");
		while(MsgWaitForMultipleObjects(1, &KROReceiveEvent, FALSE, wait_time, QS_ALLEVENTS) == 1)
		{
			QCoreApplication::processEvents();
			if(time.elapsed() >= wait_time)
			{
				if(with_show_err)
					emit toProtocol("Ошибка превышен интервал ожидания КРО");
				else
					SSignalClass::Instance().toLog("Ошибка превышен интервал ожидания КРО");
				return false;
			}
		}
		ResetEvent(KROReceiveEvent);
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpSender::waitKRO " + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpSender::waitKRO");
		return false;
	}
	return last_kro_res;
}


FrameTcpReceiver::FrameTcpReceiver(QObject* parent) : QThread(parent),
	FrameTcpBasic(), working(true),  port(50164), need_receive_frames(false),
	default_frames_path(QCoreApplication::applicationDirPath() + "/RECEIVE_INFO/frames"),
	frame_num(0), imit_inf(false), need_frame_num(-1), frame_name_templ("frame%1.bin"), hat_size(64), listenServer(0)
{
	before_clean_path = "BEFORE_CLEAN";
	frames_path = default_frames_path;
	frame_db_thread = new FrameDBThread();
	connect(this, &FrameTcpReceiver::frameToDb, frame_db_thread, &FrameDBThread::newFrameSignal);
	connect(&pfi, SIGNAL(toProtocol(QString)), &SSignalClass::Instance(), SLOT(toProtocol(QString)));
	frame_db_thread->start();
}


bool FrameTcpReceiver::checkKRO(const QByteArray& kro)
{
	int code =0;
	try
	{
		const int bytes_in_frame = 532;
		if(kro.size() < msgHeaderLen)
		{
			emit toProtocol("Ошибка: размер сообщения меньше заголовка");
			return false;
		}

		/*unsigned int MsgTypeC = numberFromBA<unsigned int>(kro, header_MsgTypeC_ind);
		if((MsgTypeC - 2e9) != send_command)
			emit toProtocol(QString("Код типа сообщения не соответствует отправленному(минус 2e9).Отправлено - 0x%1, Принято(минус 2e9) - 0x%2").arg(send_command, 4, 16, QChar('0')).arg(unsigned int(MsgTypeC - 2e9), 4, 16, QChar('0')));*/

		//DataSize
		unsigned int data_size  = numberFromBA<unsigned int>(kro, header_datasize_ind);
		if(data_size != bytes_in_frame)
			emit toProtocol(QString("Размер сообщения не соотвествует требуемому. Принято(в заголовке) - 0x%1, Требуется - 0x%2").arg(data_size).arg(bytes_in_frame));
	
		code = numberFromBA<unsigned int>(kro, msgHeaderLen);
		if(code)
			emit toProtocol(QString("Результат обработки КРО: %1").arg(getErrDesc(code)));
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::checkKRO " + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::checkKRO");
		return false;
	}
	return !code;
}

FrameTcpReceiver::~FrameTcpReceiver()
{
	stopListen();
}

bool FrameTcpReceiver::startListen()
{
	try
	{
		if(!listenServer)
			return false;

		if(listenServer->isListening())
			return true;

		pfi.clearData();


		serv_adr = QHostAddress(instr::GetIpFromSettings("comapp1_server_ip")/*"192.168.1.101"*/);
		if(listenServer->listen(/*QHostAddress::Any*/serv_adr, port))
			connect(listenServer, SIGNAL(newConnection()), this, SLOT(receiveSlot())/*, Qt::QueuedConnectionction*/);
		else
		{
			emit toProtocol(QString("Отладочная информация: ошибка при подключении приема. Ошибка при работе с портом %1 : %2").arg(port).arg(listenServer->errorString()));
			return false;
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::startListen " + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::startListen");
		return false;
	}
	return true;
}
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
bool FrameTcpReceiver::processingMSG(QByteArray& receive_inf, QTcpSocket* socket)
{
	bool res = true;
	try
	{
		//SSignalClass::Instance().toLog("Принята информация от МКИ");
		QByteArray msg_header;
		std::copy(receive_inf.begin(), receive_inf.begin() + msgHeaderLen, \
					std::back_inserter(msg_header));
		{
			unsigned long receive_crc32 = numberFromBA<quint32>(msg_header, \
												header_crc_header_ind);
			unsigned long generate_crc32 = sp_getCRC32((unsigned char*)(msg_header.data()), \
												msg_header.size() - 4);
			if(receive_crc32 != generate_crc32)
			{
				emit toProtocol(QString("Некорректный заголовок сообщения CRC 32 \n\tПРИНЯТАЯ:\
										%1\n\tСГЕНЕРЕННАЯ: %2")
										.arg(receive_crc32)
										.arg(generate_crc32)
										.toLocal8Bit()
								);

				return false;
			}
		}
		//MsgTypeC
		unsigned int MsgTypeC = numberFromBA<unsigned int>(receive_inf, header_MsgTypeC_ind); 

		if(MsgTypeC > 2e9) 
		{
			res = checkKRO(receive_inf);
			SSignalClass::Instance().toProtocol("Принято КРО");
			emit KROReceived(res);
		}
		else
		{
				unsigned int receiver = numberFromBA<unsigned int>(receive_inf, \
											header_addr_receiver_ind);//Адреса получателя 
				unsigned int sender = numberFromBA<unsigned int>(receive_inf, \
											header_addr_sender_ind);//Адреса отправителя
				unsigned int MsgRegN = numberFromBA<unsigned int>(receive_inf, \
											header_msg_reg_n_ind);//MsgRegN
				if(need_receive_frames)
				{
					++frame_num;
					if(frame_num > pfi.getMaxFrames())
					{
						frame_num = 1;
						max_frames_need_receive -= pfi.getMaxFrames();
					} 
					res = saveFrame(receive_inf);
					if(max_frames_need_receive && (frame_num >= max_frames_need_receive))
					{
						need_receive_frames = false;
						int n = pfi.receiveFramesCount();
						emit toProtocol(QString("Прием кадров остановлен. "
							"Достигнуто требуемое количество кадров: %1\n"
							"Успешно принятых %2\n С ошибками(сбойных) %3")
							.arg(max_frames_need_receive)
							.arg(n)
							.arg(max_frames_need_receive - n));
					}
				}
				//Формирование квитанции по заголовку
				int command = numberFromBA<unsigned int>(msg_header, header_MsgTypeC_ind);
				QByteArray new_header = createCommandHeader(command, 0);

				//Меняем получателя и отправителя
				numberIntoBA(new_header, receiver, header_addr_sender_ind);
				numberIntoBA(new_header, sender, header_addr_receiver_ind);
				socket->write(new_header);
				if(!socket->waitForBytesWritten(3000))
				{
					emit toProtocol(QString("Ошибка отправки квитанции о принятии кадра %1")
									.arg(socket->errorString()));
					res = false;
				}
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::processingMSG " + QString(e.what()));
		res = false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::processingMSG");
		res = false;
	}
	return res;
}


bool FrameTcpReceiver::saveFrame(QByteArray& receive_inf)
{
	try
	{
		//С МКИ
		QString bf_clean_fname = QString("%1/%2/%3")
									.arg(frames_path)
									.arg(before_clean_path)
									.arg(frame_name_templ.arg(frame_num, 5, 10, QChar('0')));

		if(receive_inf.count() < msgHeaderLen)
		{
			emit frameInfToFile(QString("Размер кадра %1 %2 меньше заголовка %3")
									.arg(frame_name_templ.arg(frame_num, 5, 10, QChar('0'))).arg(receive_inf.count()).arg(msgHeaderLen));
			return false;
		}

		if(receive_inf.count() < (bytes_in_str * str_count ))
		{
			emit frameInfToFile(QString("Размер кадра с МКИ %1 %2 меньше размера кадра после снятия ПСП %3")
									.arg(frame_name_templ.arg(frame_num, 5, 10, QChar('0'))).arg(receive_inf.count()).arg(bytes_in_str * str_count));
			return false;
		}

		//QFile frame_file1(bf_clean_fname);
		//if(!frame_file1.open(QIODevice::WriteOnly))
		//	toProtocol(QString("Ошибка: невозможно создать файл %1").arg(bf_clean_fname));
		//else
		//{
		//	frame_file1.write(receive_inf, receive_inf.count());
		//	frame_file1.close();
		//}
	
		//Удаляем информацию МКИ
		receive_inf.remove(0, msgHeaderLen);

		QString inf_str = QString("\nОбработка информации принятого кадра %3 №%1 %2")
							.arg(frame_num)
							.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
							.arg(cur_mode);

		checkHatAndRemove(receive_inf);
		checkFrameAndRemoveSpecInf(receive_inf);
		QString with_psp_f_name = QString("%1/%2%3.bin").arg(getFramesPathWithPSP())
			.arg(pspFramesCommonName())
			.arg(frame_num, 5, 10, QChar('0'));
		QFile frame_file3(with_psp_f_name);
		if(!frame_file3.open(QIODevice::WriteOnly))
		{
			toProtocol(QString("Ошибка: невозможно создать файл %1").arg(with_psp_f_name));
			//return false;
		}
		else
		{
			frame_file3.write(receive_inf, receive_inf.count());
			frame_file3.close();
		}
		//Удаляем ПСП
		removePSP(receive_inf);

		QString f_name = QString("%1/%2").arg(frames_path)
			.arg(frame_name_templ.arg(frame_num, 5, 10, QChar('0')));

		if(receive_inf.count() != (bytes_in_str * str_count ))
		{
			emit frameInfToFile(QString("Размер кадра %1 %2 не соотвествует требуемому кадр %3")
									.arg(f_name)
									.arg(receive_inf.count())
									.arg(bytes_in_str * str_count));
			return false;
		}
		/////////////////////////////////////////////////////////////////////////////////////
		//receive_frames.append(receive_inf);
		if(frame_num == 1)
			toProtocol("Начат прием кадровой информации.");

		int need_next_frame_num = (need_frame_num +1 > pfi.getMaxFrames()) 
									? 1 : need_frame_num +1;

		bool need_sync = (need_frame_num != 0);
		if(need_sync)
		{
			if(frame_num == (need_next_frame_num + 10))
				need_frame_num = 0;
		}

		QString fetch_inf_str = pfi.fetchInf(receive_inf, need_sync, imit_inf, with_psp_f_name);
		emit frameInfToFile(inf_str);
		emit frameInfToFile(fetch_inf_str);
	
		FrameInf* last_inf = pfi.getFrameInf();
		MsgFromFrameDB tmp_msg;
		tmp_msg.folder = "";
		tmp_msg.frame_num = frame_num;
		tmp_msg.kfk = last_inf->CHBN;
		tmp_msg.kks = true;
		tmp_msg.dtk = (last_inf->getDTKData() == 0x0FF0);
		tmp_msg.ks = last_inf->bkoi_res;
		tmp_msg.mode = cur_mode;
		tmp_msg.path = f_name;

		const FrameInf::CBK_DATA_M cbk_arrays(last_inf->getCBKInf());
		tmp_msg.arrays = "";
		QStringList tmp_arr_list;
		QStringList tmp_arr_string_list;
		for (FrameInf::CBK_DATA_M::const_iterator itr = cbk_arrays.begin(), end = cbk_arrays.end(); itr != end; itr++)
		{
			QString tmp_str = QDateTime::fromTime_t(itr.key() * 4).toUTC().toString("hh:mm:ss ");
			tmp_arr_list.clear();
			for (FrameInf::M_ARR_DATA::const_iterator arr_itr = itr->begin(), arr_end = itr->end(); arr_itr != arr_end; arr_itr++)
			{
				tmp_arr_list << QString("М%1").arg(arr_itr.key() + 1);
			}
			tmp_str += tmp_arr_list.join(" ");
			tmp_arr_string_list << tmp_str;
		}
		tmp_msg.arrays = tmp_arr_string_list.join("\n");

		tmp_msg.kvit = last_inf->getFindKvit();
		emit frameToDb(QVariant::fromValue(tmp_msg));
	
		QFile frame_file2(f_name);
		if(!frame_file2.open(QIODevice::WriteOnly))
		{
			toProtocol(QString("Ошибка: невозможно создать файл %1").arg(f_name));
			return false;
		}
		frame_file2.write(receive_inf, receive_inf.count());
		frame_file2.close();
		emit frameInfToFile(QString("Обработан кадр %2 №%1").arg(frame_num).arg(cur_mode));
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::saveFrame " + QString(e.what()));
		return false;
	}
	catch(...)
	{
		toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::saveFrame");
		return false;
	}
	return true;
}

void FrameTcpReceiver::readData(QTcpSocket* tcp_socket)
{
	try
	{
		if(!tcp_socket)
			return;

		QTime full_read_time;
		full_read_time.start();
		getTimer().StartCounter();

		receive_inf.clear();
		int bytes_in_frame = msgHeaderLen, work_time = 0;
		{
			QTime rec_frame_time;
			rec_frame_time.start();
			QByteArray tmp_ba;
			do
			{
				bool first = receive_inf.isEmpty();
				if(!tcp_socket->waitForReadyRead(3000) || !tcp_socket->bytesAvailable())
					return ;//emit toProtocol(QString("Отладочная информация: истекло время ожидания команды. "\
											"Ошибка при работе с портом %1 : %2").arg(port).arg(tcp_socket->errorString()));

				if (first && tmp_ba.count() < msgHeaderLen)
					tmp_ba.append(tcp_socket->readAll());
				else
					tmp_ba = tcp_socket->readAll();

				//если первый раз и данных хватает задаем требуемый размер
				if(first && tmp_ba.count() >= msgHeaderLen)
					bytes_in_frame = numberFromBA<unsigned int>(tmp_ba, header_datasize_ind) + msgHeaderLen;
				
				//Если не первый раз, или если первый раз и данных хватает, то добавляем данные
				if (!first || (first && tmp_ba.count() >= msgHeaderLen))
					std::copy(tmp_ba.begin(), tmp_ba.end(), std::back_inserter(receive_inf));

				work_time = rec_frame_time.elapsed();
				if(work_time > 3000)
					return emit toProtocol(QString("Отладочная информация: Превышен интервал ожидания в 3 секунды. Принято %1 байт").arg(tmp_ba.count()));

			}while(receive_inf.count() < bytes_in_frame);
		}

		if(receive_inf.isEmpty())
			return;

		//Обработка сообщения
		if(!processingMSG(receive_inf, tcp_socket))
			return; //emit toProtocol("Ошибка обработки приемной информации");

		int tmp = full_read_time.elapsed();
		if(tmp > 4000)
			emit toProtocol(QString("Время приема кадра превысило 4 секунды : %1").arg(tmp));
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::readData " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::readData");
	}
}

void FrameTcpReceiver::removePSP(QByteArray& frame_data)
{
	try
	{
		const int spec_inf = 8;
		int cur_err_count = 0;
		for(int cur_ind = 0, str_num = 0, count = frame_data.count(); cur_ind < count; cur_ind += bytes_in_str, ++str_num)
		{		
			frame_data.remove(cur_ind, psp_size);
			int end = cur_ind +  bytes_in_str;
			if((cur_ind + bytes_in_str) >= count)
				end = count;
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::removePSP " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::removePSP");
	}
}

void FrameTcpReceiver::checkFrameAndRemoveSpecInf(QByteArray& frame_data)
{
	try
	{
		QDataStream tmp(frame_data);
		tmp.setByteOrder(QDataStream::LittleEndian);
		const int spec_inf = 8;
		int cur_err_count = 0, ss_err_count = 0, sev_err_count = 0, fk_err_count = 0;
		for(int cur_ind = 0, str_num = 0, count = frame_data.count(); cur_ind < count; cur_ind += (bytes_in_str +psp_size), ++str_num)
		{		
			int end = cur_ind +  bytes_in_str + psp_size;
			if(end >= count)
				end = count;
			
			tmp.skipRawData(bytes_in_str + psp_size);
			
			quint32 v1 = 0, v2 = 0;
			tmp >> v1;
			tmp >> v2;
			///Проверка строки на наличие сбоев
			frame_data.remove(end, spec_inf);

			if ((v1 & 0x8000) && (ss_err_count < 6))
			{
				++ss_err_count;
				emit frameInfToFile(QString("Выставлен флаг ошибки СС в строке номер %1. Данные: %2").arg(str_num).arg(v1 & 0x7fff));
			}
				

			if ((v2 & 0x04000000) && (sev_err_count < 6))
			{
				++sev_err_count;
				emit frameInfToFile(QString("Выставлен флаг ошибки СЕВ в строке номер %1. Данные: %2").arg(str_num).arg(v2 & 0x00ffffff));
			}
				
			 
			if ((v2 & 0x08000000) && (fk_err_count < 6))
			{
				++fk_err_count;
				emit frameInfToFile(QString("Выставлен флаг ошибки ФК в строке номер %1.").arg(str_num));
			}
				
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::checkFrameAndRemoveSpecInf " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::checkFrameAndRemoveSpecInf");
	}
}

void FrameTcpReceiver::checkFrameAndRemoveSpecInfAndPSP(QByteArray& frame_data)
{
	try
	{
		const int spec_inf = 8;
		int cur_err_count = 0;
		for(int cur_ind = 0, str_num = 0, count = frame_data.count(); cur_ind < count; cur_ind += bytes_in_str, ++str_num)
		{		
			frame_data.remove(cur_ind, psp_size);
			int end = cur_ind +  bytes_in_str;
			if((cur_ind + bytes_in_str) >= count)
				end = count;

			///Проверка строки на наличие сбоев
			BYTE first = frame_data[end];
			BYTE second = frame_data[end + 1];
			frame_data.remove(end, spec_inf);

			WORD control_word = (second << 8) | first;
			int max_err_in_frame = 5, inf_in_str = bytes_in_str;
			if(control_word & 0x8000)//смотрим выставлен-ли бит ошибки
			{
				inf_in_str = control_word & 0x7fff;
				if(cur_err_count < max_err_in_frame)
					emit toProtocol(QString("Выставлен флаг ошибки в строке номер %1").arg(str_num));
				if(cur_err_count == max_err_in_frame)
					emit toProtocol("Количество ошибок превысило допустимое");
			
				++cur_err_count;
			}
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::checkFrameAndRemoveSpecInfAndPSP " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::checkFrameAndRemoveSpecInfAndPSP");
	}
}

void FrameTcpReceiver::stopListen()
{
	try
	{
		disconnect(listenServer, SIGNAL(newConnection()), this, SLOT(receiveSlot()));
		if(listenServer)
			listenServer->close();

	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::stopListen " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::stopListen");
	}
	quit();
}

void FrameTcpReceiver::receiveSlot()
{
	try
	{
		if (receiveSocket != std::shared_ptr<QTcpSocket>())
		{
			receiveSocket->disconnectFromHost();
			receiveSocket.reset();
		}
		receiveSocket = std::shared_ptr<QTcpSocket>(listenServer->nextPendingConnection());
		readData(receiveSocket.get());
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::receiveSlot " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::receiveSlot");
	}
}

bool FrameTcpReceiver::checkPath(QString path)
{
	QDir dir(path);
	if(!dir.exists())
		return dir.mkpath(path);
	/*else
	{
		bool res= true;
		foreach(QString dirFile, dir.entryList(QDir::NoDotAndDotDot | QDir::Files))
			res &= dir.remove(dirFile);
	}*/
	return true;
}


bool FrameTcpReceiver::checkHatAndRemove(QByteArray& frame_data)
{
	bool res = true;
	try
	{
		static QMap<int, QString> err_map;
		err_map.insert(1, "Ошибка строковой синхронизации (КС)");
		err_map.insert(2, "Ошибка кадровой синхронизации (НК)");
		err_map.insert(3, "Недопустимый размер кадра");
		err_map.insert(4, "Ошибка информации кадра (по чистой “ПСП”)");
		
		const int n_usniun_ind = 4, n_komp_ind = 8, tForm_ind = 12, 
				  tWork_ind = 20,	nF_ind = 28,	pIm_ind = 32, 
				  pSb_ind = 36,		kSb_ind = 40,	errSev_ind = 44, 
				  errStr_ind = 48,		strSize_ind = 52,	numStr_ind = 56,
				  ka_num = 60, pss_num = 64, crc32_ind = frame_data.size() - 5;

		
		int datasize = numberFromBA<int>(frame_data, 0);
		int pSb = numberFromBA<int>(frame_data, pSb_ind);
		res &= (pSb != 1);//1 норма, 2 - err
		if(!res)
		{
			int kSb = numberFromBA<int>(frame_data, kSb_ind);
			emit toProtocol("Отладочная информация: Ошибка шапки сообщения кадра: " 
							+ err_map.value(kSb, "неизвестная ошибка"));
			int errStr = numberFromBA<int>(frame_data, errStr_ind);
			if(errStr)
				emit toProtocol(QString("Отладочная информация: Количество сбойных строк кадра %1")
										.arg(errStr));
		}
		int strSize = numberFromBA<int>(frame_data, pSb_ind);
		int numStr = numberFromBA<int>(frame_data, numStr_ind);
		//emit toProtocol(QString("Количество строк: %1; размер строки в байтах: %2").arg(numStr).arg(strSize));
	
		unsigned long receive_crc32 = numberFromBA<quint32>(frame_data, crc32_ind);
		unsigned long generate_crc32 = sp_getCRC32((unsigned char*)(frame_data.data()), hat_size);
		/*if(receive_crc32 != generate_crc32)
		{
			emit toProtocol(QString("Некорректная контрольная сумма сообщения: CRC 32 \n\tПРИНЯТАЯ: %1\n\tСГЕНЕРЕННАЯ: %2")
				.arg(receive_crc32)
				.arg(generate_crc32)
				.toStdString().c_str()
				);

			res = false;
		}*/
		frame_data.remove(0, hat_size);
		frame_data.chop(4);//удаляем CRC32
	}
	catch(std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::checkHatAndRemove " + QString(e.what()));
		res = false;
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::checkHatAndRemove");
		res = false;
	}
	return res;
}

void FrameTcpReceiver::kpiSend()
{
	need_frame_num = (frame_num + 1 > pfi.getMaxFrames()) ? 1 : frame_num + 1;
}

void FrameTcpReceiver::stopSendFrameInf()
{
	need_frame_num = 0;
}

void FrameTcpReceiver::run()
{
	pfi.clearData();
	if(listenServer)
		delete listenServer;
	listenServer = new QTcpServer();
	
	serv_adr = QHostAddress(instr::GetIpFromSettings("comappFrame_server_ip")/*"192.168.1.13"*/);
	if(listenServer->listen(/*QHostAddress::Any*/serv_adr, port))
		connect(listenServer, SIGNAL(newConnection()), this, SLOT(receiveSlot()), Qt::DirectConnection);
	else
	{
		emit toProtocol(QString("Отладочная информация: ошибка при подключении приема. "\
						"Ошибка при работе с портом %1 : %2")
						.arg(port).arg(listenServer->errorString()));
		return;
	}
	while(listenServer->isListening())
		listenServer->waitForNewConnection(INFINITE);
}

QList<QByteArray> FrameTcpReceiver::getFrameStrs(int frameNum, int startStrNum, int endStrNum, QString& res)
{
	res.clear();
	if(frame_num > pfi.getMaxFrames())
		frame_num %= pfi.getMaxFrames();

	QString f_name = QString("%1/%2").arg(frames_path).arg(frame_name_templ.arg(frameNum, 5, 10, QChar('0')));
	QList<QByteArray> ret_list;
	res = readFrameStrs(f_name, startStrNum, endStrNum, bytes_in_str, ret_list);
	return ret_list;
}

QString FrameTcpReceiver::readFrameStrs(QString f_name, int startStrNum, int endStrNum, 
										int bytes_in_str, QList<QByteArray>& ret_list)
{
	QString res = "";
	QFile file(f_name);
	if(!file.open(QIODevice::ReadOnly))
	{
		ret_list.clear();
		return  QString("Ошибка чтения файла %1").arg(file.fileName());
	}

	if(endStrNum < startStrNum)
	{
		int tmp = startStrNum;
		startStrNum = endStrNum;
		endStrNum = tmp;
	}

	if(startStrNum < 0)
		startStrNum = 0;

	if(endStrNum < 0)
		endStrNum = 0;

	int need_strs = (endStrNum == startStrNum) ? 1 : endStrNum - startStrNum + 1;

	file.seek(startStrNum * bytes_in_str);
	for(int i = 0; i < need_strs; ++i)
		ret_list.push_back(file.read(bytes_in_str));
	file.close();

	return res;
}

bool FrameTcpReceiver::setFramesPath(const QString& new_path)
{
	frames_path = new_path;

	frames_path = frames_path.trimmed();
	if(frames_path.isEmpty())
		frames_path = default_frames_path;
	else
	{
		if(!frames_path.contains(QRegExp("^\\w\\:.*")))
			frames_path = QCoreApplication::applicationDirPath() + ((frames_path.at(0) != '/') ? "/"  : "") + frames_path;
	}
	if(!checkPath(getFramesPathWithPSP()) || !checkPath(QString("%1/%2").arg(frames_path).arg(before_clean_path)))
		return false;
	
	return true;
}

QString FrameTcpReceiver::getFramesPathWithPSP() const 
{
	QString tmp_path = QString("%1/PSP").arg(frames_path);
	tmp_path = tmp_path.replace("//", "/");
	return tmp_path;
}

QString FrameTcpReceiver::pspFramesCommonName()
{
	return "with_psp_frame";
}

QByteArray FrameTcpReceiver::getFrameWithPSPFullName(int i, QString& fname) const
{
	QByteArray ba;
	fname = QString("%1/%2%3.bin").arg(getFramesPathWithPSP()).arg(pspFramesCommonName()).arg(i);
	QFile file(fname);

	if(file.open(QIODevice::ReadOnly) && (i > 0))
		ba = file.readAll();

	file.close();
	return ba;
}