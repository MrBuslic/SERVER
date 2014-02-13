#include "frameReceiver.h"
#include <iterator>     // std::back_inserter
#include <algorithm>    // std::copy
#include <qfile.h>
#include <QCoreApplication>
#include <time.h>
#include <qmessagebox.h>
#include <qtcpserver.h>
#include <QTime>
#include <iterator>
#include <fstream>
#include <qdir.h>
#include <QMap>

FrameTcpBasic::FrameTcpBasic(QObject* parent) : QObject(parent), MsgRegN(0), msgHeaderLen(96),
	header_addr_receiver_ind(4), header_addr_sender_ind(8),  header_MsgTypeC_ind(12),	
	header_msg_reg_n_ind(16),	 header_sec_time_ind(20),	 header_usec_time_ind(24),  
	header_krp_timeout_ind(28),	 header_kro_timeout_ind(32), header_err_stat_ind(40), 
	header_LinkID_ind(48),		 header_linkStat_ind(52),	 header_datasize_ind(56),
	header_crc_header_ind(92),	 remoteHost("192.168.1.52")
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
	try
	{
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
		unsigned long rcv_t_sec = numberFromBA<unsigned long>(header, header_sec_time_ind, 4);
		unsigned long rcv_t_usec = numberFromBA<unsigned long>(header, header_usec_time_ind, 4);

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
	}
	catch(std::exception& e)
	{
		emit toProtocol(e.what());
	}
	catch (...)
	{
		emit toProtocol("Неизвестная ошибка");
	}
	//saveHeaderToLogFile(QString("%1/command_%2_%3.txt").arg(headers_path).arg(command).arg(frame_num), header);
	return header;
}

bool FrameTcpBasic::checkKRP(const QByteArray& krp, const int& send_command)
{
	//DataSize
	unsigned int err  = numberFromBA<unsigned int>(krp, header_err_stat_ind);//беру только первый элемент массива ErrStat
	if(krp.size() != msgHeaderLen)
		emit toProtocol(QString("Размер КРП не соотвествует требуемому. Принято - 0x%1, Требуется - 0x%2").arg(krp.size()).arg(msgHeaderLen));
	if(err)
		emit toProtocol(QString("Результат обработки КРП: %1").arg(err_map.value(err)));

	unsigned int MsgTypeC = numberFromBA<unsigned int>(krp, header_MsgTypeC_ind);
	if((MsgTypeC - 1e9) != send_command)
		emit toProtocol(QString("Код типа сообщения не соответствует отправленному(минус 1e9).Отправлено - 0x%1, Принято(минус 1e9) - 0x%2").arg(send_command, 4, 16, QChar('0')).arg(unsigned int(MsgTypeC - 1e9), 4, 16, QChar('0')));

	return !err;
}

bool FrameTcpBasic::checkKRO(const QByteArray& kro)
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
	
	int code = numberFromBA<unsigned int>(kro, msgHeaderLen);
	if(code)
		emit toProtocol(QString("Результат обработки КРО: %1").arg(err_map.value(code)));
	return !code;
}

FrameTcpSender::FrameTcpSender(QObject* parent) :
FrameTcpBasic(parent), sendSocket(0), port(50224), KROReceiveEvent(CreateEvent(NULL, TRUE, FALSE, NULL)),
	cur_frame_mode(RPIK_MODES::VYKL)
{

}

FrameTcpSender::~FrameTcpSender()
{
	if(sendSocket)
		delete sendSocket;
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
			delete sendSocket;
		
		sendSocket = new QTcpSocket;
		sendSocket->connectToHost(remoteHost, port);
		if(!sendSocket->waitForConnected(3000))
		{
			emit toProtocol(QString("Ошибка при работе с портом %1 : %2").arg(port).arg(sendSocket->errorString()));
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
	const int ru_command = 10102;
	return execOneByteCommand(ru_command, int(mode));
}

bool FrameTcpSender::setMT_UA(const QList<int>& ip_list)
{
	if(!connectToMKI())
		return false;

	if(!sendSocket)
	{
		emit toProtocol("Нет подключения к МКИ");
		return false;
	}

	const int ua_command = 1, dataSize = 808, addr_start_ind = 4, ip_start_ind = 404;
	const int crc_body_ind = dataSize - 4;
	QByteArray send_msg = createCommandHeader(ua_command, dataSize/*, port*/);
	send_msg.resize(send_msg.size() + dataSize);
	std::fill_n(send_msg.begin() + msgHeaderLen, dataSize, 0);

	numberIntoBA(send_msg, ip_list.size(), msgHeaderLen);//ADDR_N
	for(auto itr(ip_list.begin()), end(ip_list.end()); itr != end;  ++itr)
	{
		int ind = std::distance(ip_list.begin(), itr);
		numberIntoBA(send_msg, ind + 1, msgHeaderLen + addr_start_ind + ind * 4);//ADDR[ADDR_N]
		numberIntoBA(send_msg, *itr, msgHeaderLen + ip_start_ind + ind * 4);//IP_ADDR[ADDR_N]
	}
	
	///body for CRC32
	QByteArray body;
	body.resize(dataSize);
	std::copy(send_msg.begin() + msgHeaderLen, send_msg.end(), body.begin());
	numberIntoBA(send_msg, sp_getCRC32((unsigned char*)body.data(), dataSize - 4), msgHeaderLen + crc_body_ind);//CRC32

	sendSocket->write(send_msg);

	if(!sendSocket->waitForBytesWritten(3000))
		toProtocol(QString("Ошибка записи сообщения %1").arg(sendSocket->errorString()));
	else
	{
		if(!sendSocket->waitForReadyRead(10000))
			toProtocol(QString("Ошибка: отсутствие КРП").arg(sendSocket->errorString()));
		else
		{
			QByteArray ba = sendSocket->readAll();
			bool res = waitKRO();
			res &= checkKRP(ba, ua_command);
			return res;
		}
	}
	return false;
}

bool FrameTcpSender::setMKU_RR(FrameTcpSender::RR_MODES mode)
{
	const int rr_command = 10101;
	return execOneByteCommand(rr_command, int(mode));
}

bool FrameTcpSender::setMZ_MVI(const QList<int>& addr_list, const int& I_TYPE)
{
	if(!connectToMKI())
		return false;

	if(!sendSocket)
	{
		emit toProtocol("Нет подключения к МКИ");
		return false;
	}
	const int mvi_command = 10110, dataSize = 248, type_arr_ind = 4, type_prd_ind = 84,  addr_start_ind = 164;
	
	const int crc_body_ind = dataSize - 4;
	QByteArray send_msg = createCommandHeader(mvi_command, dataSize/*, port*/);
	send_msg.resize(msgHeaderLen + dataSize);
	std::fill_n(send_msg.begin() + msgHeaderLen, dataSize, 0);

	numberIntoBA(send_msg, addr_list.size(), msgHeaderLen);//ADDR_N
	numberIntoBA(send_msg, I_TYPE, msgHeaderLen + type_arr_ind);//I_TYPE
	numberIntoBA(send_msg, 0, msgHeaderLen + type_prd_ind);//PRD
	
	for(auto itr(addr_list.begin()), end(addr_list.end()); itr != end;  ++itr)
	{
		int ind = std::distance(addr_list.begin(), itr);
		numberIntoBA(send_msg, I_TYPE, msgHeaderLen + type_arr_ind + ind * 4);//I_TYPE
		numberIntoBA(send_msg, 0, msgHeaderLen + type_prd_ind + ind * 4);//PRD
		numberIntoBA(send_msg, ind + 1, msgHeaderLen + addr_start_ind + ind * 4);//ADDR[ADDR_N]
	}
	///body for CRC32
	QByteArray body;
	body.resize(dataSize);
	std::copy(send_msg.begin() + msgHeaderLen, send_msg.end(), body.begin());
	numberIntoBA(send_msg, sp_getCRC32((unsigned char*)body.data(), dataSize - 4), msgHeaderLen + crc_body_ind);//CRC32

	sendSocket->write(send_msg);

	if(!sendSocket->waitForBytesWritten(3000))
		toProtocol(QString("Ошибка записи сообщения %1").arg(sendSocket->errorString()));
	else
	{
		if(!sendSocket->waitForReadyRead(10000))
			toProtocol(QString("Ошибка: отсутствие КРП").arg(sendSocket->errorString()));
		else
		{
			QByteArray ba = sendSocket->readAll();
			bool res = waitKRO();
			res &=  checkKRP(ba, mvi_command);
			return res;
		}
	}
	return false;
}

bool FrameTcpSender::setMKU_RPIK(FrameTcpSender::RPIK_MODES mode)
{
	/*if(cur_frame_mode == mode)
	{
		emit toProtocol((cur_frame_mode == RPIK_MODES::VYKL) ? "Уже выключен" : "Режим уже установлен.");
		return true;
	}*/
	cur_frame_mode = mode;
	const int rpik_command = 10103;
	return execOneByteCommand(rpik_command, int(mode));
}

bool FrameTcpSender::execOneByteCommand(int command, int one_byte_body)
{
	if(!connectToMKI())
		return false;

	if(!sendSocket)
	{
		emit toProtocol("Нет подключения к МКИ");
		return false;
	}
	const int dataSize = 8, crc_body_ind = 4;
	QByteArray send_msg = createCommandHeader(command, dataSize/*, port*/);
	send_msg.resize(msgHeaderLen + dataSize);

	numberIntoBA(send_msg, one_byte_body, msgHeaderLen);//MODE
	///body for CRC32
	QByteArray body;
	std::copy(send_msg.begin() + msgHeaderLen, send_msg.end(), std::back_inserter(body));
	numberIntoBA(send_msg, sp_getCRC32((unsigned char*)body.data(), dataSize - 4), msgHeaderLen + crc_body_ind);//CRC32

	sendSocket->write(send_msg);

	if(!sendSocket->waitForBytesWritten(5000))
		toProtocol(QString("Ошибка записи сообщения %1").arg(sendSocket->errorString()));
	else
	{
		if(!sendSocket->waitForReadyRead(5000))
			toProtocol(QString("Ошибка: отсутствие КРП").arg(sendSocket->errorString()));
		else
		{
			QByteArray ba = sendSocket->readAll();
			bool res = waitKRO();
			res &= checkKRP(ba, command);
			return res;
		}
	}
	
	return false;
}

bool FrameTcpSender::waitKRO()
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
			emit toProtocol("Ошибка превышен интервал ожидания КРО");
			return false;
		}
	}
	ResetEvent(KROReceiveEvent);
	return last_kro_res;
}


FrameTcpReceiver::FrameTcpReceiver(QObject* parent) :
	FrameTcpBasic(parent), working(true),  socket(NULL), port(50164), need_receive_frames(false),
	frames_path(QCoreApplication::applicationDirPath() + "/RECEIVE_INFO/frames"),
	frame_num(0), imit_inf(false), need_frame_num(-1)
{
	//checkPath(frames_path);
	checkPath(frames_path + "/RECEIVE_INFO");
	kvitSCHZK_fut = kvitSCHZK_prom.get_future();
	kvitKPI_fut = kvitKPI_prom.get_future();
	schbk_fut = schbk_prom.get_future();
//	connect(&pfi, SIGNAL(toProtocol(QString)), this, SIGNAL(toProtocol(QString)));
}

FrameTcpReceiver::~FrameTcpReceiver()
{
	stopListen();
}

bool FrameTcpReceiver::startListen()
{
	if(listenServer.isListening())
		return true;

	pfi.clearData();

	if(listenServer.listen(QHostAddress::Any, port))
		connect(&listenServer, SIGNAL(newConnection()), this, SLOT(receiveSlot()));
	else
	{
		emit toProtocol(QString("Ошибка при подключении приема. Ошибка при работе с портом %1 : %2").arg(port).arg(listenServer.errorString()));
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
bool FrameTcpReceiver::processingMSG(QByteArray& receive_inf)
{

	QByteArray msg_header;
	std::copy(receive_inf.begin(), receive_inf.begin() + msgHeaderLen, std::back_inserter(msg_header));
	//saveHeaderToLogFile(QString("%1/receive_header%2.txt").arg(headers_path).arg(++frame_num), msg_header);
	{
		unsigned long receive_crc32 = numberFromBA<unsigned long>(msg_header, header_crc_header_ind);
		unsigned long generate_crc32 = sp_getCRC32((unsigned char*)(msg_header.data()), msg_header.size() - 4);
		if(receive_crc32 != generate_crc32)
		{
			emit toProtocol(QString("Некорректный заголовок сообщения CRC 32 \n\tПРИНЯТАЯ: %1\n\tСГЕНЕРЕННАЯ: %2")
									.arg(receive_crc32)
									.arg(generate_crc32)
									.toLocal8Bit()
							);

			return false;
		}
	}
	unsigned int receiver = numberFromBA<unsigned int>(receive_inf, header_addr_receiver_ind);//Адреса получателя 
	unsigned int sender = numberFromBA<unsigned int>(receive_inf, header_addr_sender_ind);//Адреса отправителя
	unsigned int MsgRegN = numberFromBA<unsigned int>(receive_inf, header_msg_reg_n_ind);//MsgRegN
	unsigned int MsgTypeC = numberFromBA<unsigned int>(receive_inf, header_MsgTypeC_ind);//MsgTypeC 
	
	bool res = true;

	if(MsgTypeC > 2e9) 
	{
		res = checkKRO(receive_inf);
		emit KROReceived(res);
	}
	else
	{
		if(need_receive_frames)
		{
			++frame_num;
			res = saveFrame(receive_inf);

			//Формирование квитанции по заголовку
			int command = numberFromBA<unsigned int>(msg_header, header_MsgTypeC_ind);
			QByteArray new_header = createCommandHeader(command, 0/*, port*/);

			//Меняем получателя и отправителя
			numberIntoBA(new_header, receiver, header_addr_sender_ind);
			numberIntoBA(new_header, sender, header_addr_receiver_ind);
			socket->write(new_header);
			if(!socket->waitForBytesWritten(3000))
			{
				emit toProtocol(QString("Ошибка отправки квитанции о принятии кадра %1").arg(socket->errorString()));
				res = false;
			}
			if(max_frames_need_receive && (frame_num == max_frames_need_receive))
			{
				need_receive_frames = false;
				frame_num = 0;
				emit toProtocol(QString("Прием кадров остановлен. Достигнуто требуемое количество кадров: %1").arg(max_frames_need_receive));
			}
		}
	}
	
	return res;
}


bool FrameTcpReceiver::saveFrame(QByteArray& receive_inf)
{
	receive_inf.remove(0, msgHeaderLen);
	QFile frame_file(QString("%1/RECEIVE_INFO/shit_frame%2.bin").arg(frames_path).arg(frame_num));
	if(!frame_file.open(QIODevice::WriteOnly))
		return false;

	frame_file.write(receive_inf, receive_inf.count());
	frame_file.close();

	QString res_str = QString("Обработка информации принятого кадра №%1").arg(frame_num);
	checkHatAndRemove(receive_inf);
	checkFrameAndRemoveSpecInf(receive_inf);
	//receive_frames.append(receive_inf);
	res_str += pfi.fetchCBKInf(receive_inf);
	FrameInf fi;
	res_str += pfi.fetchAnotherData(receive_inf, fi, imit_inf);
	if(frame_num == need_frame_num)
	{
		kvitKPI_prom.set_value(fi.getFindKvit() & FrameInf::DA_KPI);
		kvitSCHZK_prom.set_value(fi.getFindKvit() & FrameInf::DA_SCHZK);
		schbk_prom.set_value(fi.getSCHBK());
		need_frame_num = -1;
	}


	emit toProtocol(res_str);

	QFile frame_file2(QString("%1/RECEIVE_INFO/frame%2.bin").arg(frames_path).arg(frame_num));
	if(!frame_file2.open(QIODevice::WriteOnly))
		return false;

	frame_file2.write(receive_inf, receive_inf.count());
	frame_file2.close();
	
	return true;
}

void FrameTcpReceiver::readData()
{
	try
	{
		if(!socket)
			return;

		QTime full_read_time;
		full_read_time.start();
		getTimer().StartCounter();

		receive_inf.clear();
		int bytes_in_frame = 0, work_time = 0;
		{
			QTime rec_frame_time;
			rec_frame_time.start();
			do
			{
				if(!socket->waitForReadyRead(3000))
					return emit toProtocol(QString("Истекло время ожидания команды. Ошибка при работе с портом %1 : %2").arg(port).arg(socket->errorString()));

				QByteArray tmp_ba = socket->readAll();

				bool first = receive_inf.isEmpty();
				if(first && tmp_ba.count() >= msgHeaderLen)
					bytes_in_frame = numberFromBA<unsigned int>(tmp_ba, header_datasize_ind);
				
				std::copy(tmp_ba.begin(), tmp_ba.end(), std::back_inserter(receive_inf));

				work_time = rec_frame_time.elapsed();
				if(work_time > 3000)
					return emit toProtocol("Превышен интервал ожидания в 3 секунды");

			}while(receive_inf.count() < bytes_in_frame);
		}

		if(receive_inf.isEmpty())
			return;

		//Обработка сообщения
		if(!processingMSG(receive_inf))
			return emit toProtocol("Ошибка обработки приемной информации");

		int tmp = full_read_time.elapsed();
		if(tmp > 4000)
			emit toProtocol(QString("Время приема кадра превысило 4 секунды : %1").arg(tmp));
	}
	catch(std::exception& e)
	{
		emit toProtocol(e.what());
	}
	catch (...)
	{
		emit toProtocol("Неизвестная ошибка");
	}
}

void FrameTcpReceiver::checkFrameAndRemoveSpecInf(QByteArray& frame_data)
{
	const int spec_inf = 8;
	int cur_err_count = 0;
	for(int cur_ind = 0, str_num = 0, count = receive_inf.count(); cur_ind < count; cur_ind += bytes_in_str, ++str_num)
	{		
		receive_inf.remove(cur_ind, psp_size);
		int end = cur_ind +  bytes_in_str;
		if((cur_ind + bytes_in_str) >= count)
			end = count;

		///Проверка строки на наличие сбоев
		BYTE first = receive_inf[end];
		BYTE second = receive_inf[end + 1];
		receive_inf.remove(end, spec_inf);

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

void FrameTcpReceiver::stopListen()
{
	socket->disconnectFromHost();
	disconnect(&listenServer, SIGNAL(newConnection()), this, SLOT(receiveSlot()));
	listenServer.close();
}

void FrameTcpReceiver::receiveSlot()
{
	if(!socket)
		delete socket;
		
	socket = listenServer.nextPendingConnection();

	readData();
}

void FrameTcpReceiver::checkPath(QString path)
{
	QDir dir(path);
	if(!dir.exists())
		dir.mkpath(path);
	else
	{
		foreach(QString dirFile, dir.entryList(QDir::NoDotAndDotDot | QDir::Files))
		dir.remove(dirFile);
	}
}

void FrameTcpReceiver::saveHeaderToLogFile(const QString& f_name, const QByteArray& header)
{	
	QFile file(f_name);
	file.open(QIODevice::WriteOnly | QIODevice::Text);
	parToFile(&file, header, "PVC", 0);
	parToFile(&file, header, "ToAddr", 4);
	parToFile(&file, header, "FromAddr", 8);
	parToFile(&file, header, "MsgTypeC", 12);
	parToFile(&file, header, "MsgRegN", 16);
	parToFile(&file, header, "SendTimeSec", 20);
	parToFile(&file, header, "SendTimeUSec", 24);
	parToFile(&file, header, "KRP_TimeOut", 28);
	parToFile(&file, header, "KRO_TimeOut", 32);
	parToFile(&file, header, "ILV_WaitTime", 36);
	parToFile(&file, header, "ErrStat", 40, 8);
	parToFile(&file, header, "LinkID", 48);
	parToFile(&file, header, "LinkStat", 52);
	parToFile(&file, header, "DataSize", 56);
	parToFile(&file, header, "Reserve", 60, 32);
	parToFile(&file, header, "HdrCRC32", 92);
	file.close();
}

void FrameTcpReceiver::parToFile(QFile* file, const QByteArray& header, QString name, int start_ind, int bytes_len)
{
	qlonglong val = numberFromBA<qlonglong>(header, start_ind, bytes_len);
	file->write(QString("%1: 0x%2\n").arg(name).arg(val, 16, 16, QChar('0')).toLocal8Bit());
}

const QList<FrameInf>& FrameTcpReceiver::getReceiveData()
{
	return pfi.getReceiveData();
}

bool FrameTcpReceiver::checkHatAndRemove(QByteArray& frame_data)
{
	QMap<int, QString> err_map;
	err_map.insert(1, "Ошибка строковой синхронизации (КС)");
	err_map.insert(2, "Ошибка кадровой синхронизации (НК)");
	err_map.insert(3, "Недопустимый размер кадра");
	err_map.insert(4, "Ошибка информации кадра (по чистой “ПСП”)");
	bool res = true;
	const int n_usniun_ind = 4, n_komp_ind = 8, tForm_ind = 12, 
			  tWork_ind = 20,	nF_ind = 28,	pIm_ind = 32, 
			  pSb_ind = 36,		kSb_ind = 40,	errSev_ind = 44, 
			  errStr_ind = 48,		strSize_ind = 52,	numStr_ind = 56,
			  hat_size = 60, crc32_ind = frame_data.size() - 5;

	int pSb = numberFromBA<int>(frame_data, pSb_ind);
	res &= (pSb != 1);//1 норма, 2 - err
	if(!res)
	{
		int kSb = numberFromBA<int>(frame_data, kSb_ind);
		emit toProtocol("Ошибка шапки сообщения кадра: " + err_map.value(kSb, "неизвестная ошибка"));
		int errStr = numberFromBA<int>(frame_data, errStr_ind);
		if(errStr)
			emit toProtocol(QString("Количество сбойных строк кадра %1").arg(errStr));
	}
	int strSize = numberFromBA<int>(frame_data, pSb_ind);
	int numStr = numberFromBA<int>(frame_data, numStr_ind);
	emit toProtocol(QString("Количество строк: %1; размер строки в байтах: %2").arg(numStr).arg(strSize));
	
	unsigned long receive_crc32 = numberFromBA<unsigned long>(frame_data, crc32_ind);
	unsigned long generate_crc32 = sp_getCRC32((unsigned char*)(frame_data.data()), hat_size);
	if(receive_crc32 != generate_crc32)
	{
		emit toProtocol(QString("Некорректная контрольная сумма сообщения: CRC 32 \n\tПРИНЯТАЯ: %1\n\tСГЕНЕРЕННАЯ: %2")
			.arg(receive_crc32)
			.arg(generate_crc32)
			.toStdString().c_str()
			);

		res = false;
	}
	frame_data.remove(0, hat_size);
	frame_data.chop(4);//удаляем CRC32
	
	return res;
}

void FrameTcpReceiver::kpiSend()
{
	if(kvitKPI_fut.is_ready())
		kvitKPI_fut.get();

	if(kvitSCHZK_fut.is_ready())
		kvitSCHZK_fut.get();

	if(schbk_fut.is_ready())
		schbk_fut.get();

	need_frame_num = frame_num + 1;
}