#ifndef SHM_H
#define SHM_H
#pragma warning (push, 0)
#include <QString>
#include <QMap>
#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QCoreApplication>
#pragma warning (pop)
#include "cbk_inf_descriptor.h"
#include "FrameDBController.hpp"
#include "FrameDBThread.h"

//#include <boost/thread/future.hpp>

//максимальное количество кадров
static int MAX_FRAMES_IN_MEMORY = 250;

/**
*	\class таймер
*
*/
class MyTimer
{
public:
	/**
	*	\brief конструктор
	*
	*/
	MyTimer() : CounterStart(0)
	{
		StartCounter();
		Sleep(1);
		LARGE_INTEGER li;
		QueryPerformanceCounter(&li);  
		Freq_In_mSec = li.QuadPart-CounterStart;
	}
	/**
	*	\brief запуск счетчика
	*
	*/
	bool StartCounter()
	{
		LARGE_INTEGER li;
		if(!QueryPerformanceFrequency(&li))
			return false;

		QueryPerformanceCounter(&li);
		CounterStart = li.QuadPart;
		return true;
	}
	/**
	*	\brief остановка счетчика
	*
	*/
	void StopCounter()
	{
		LARGE_INTEGER li;
		QueryPerformanceCounter(&li);
		CounterStop = li.QuadPart;
	}
	/**
	*	\brief получить секунды
	*
	*/
	long GetSec()
	{
		return static_cast<long>(
			std::ceil(double(CounterStop-CounterStart) / (Freq_In_mSec * 1000.0))
			);
	}
	/**
	*	\brief получить секунды
	*
	*/
	long GetUSec()
	{
		return static_cast<long>((CounterStop-CounterStart) * 1000 / Freq_In_mSec) ;
	}
private:
	__int64 CounterStart;
	__int64 CounterStop;
	__int64 Freq_In_mSec;
};

/**
*	\class для добавления в БА
*
*/
class BA_Inserter
{
public:
	template <typename T>
	/**
	*	\brief целое в БА
	* \param ba - массив БА
	* \param data - данные
	* \param start_ind - начальный индекс
	*/
	static void numberIntoBA(QByteArray& ba, T data, const int& start_ind)
	{
		int count = sizeof(T);

		if(start_ind + count > ba.size())
			ba.resize(start_ind + count);

		for(int i = 0; i < count; ++i)
		{
			ba[start_ind + i] = unsigned char(data);
			data = data >> 8;
	}	
	}
	template <typename T>
	/**
	*	\brief номер из БА
	* \param ba - массив БА
	* \param start_ind - начальный индекс
	* \param bytes_count - количество байт
	*/
	static T numberFromBA(const QByteArray& ba, const int& start_ind, const int bytes_count = 0)
	{
		QDataStream tmp(ba);
		tmp.setByteOrder(QDataStream::LittleEndian);
		tmp.skipRawData(start_ind);

		T data = 0;
		tmp >> data;
		/*int count = bytes_count ? bytes_count : sizeof(T);
		if(start_ind + count > ba.size())
			return -1;

		T data = 0;
		for(int i = start_ind + count - 1, end = start_ind; i >= end; --i)
			data = (data << 8) | unsigned char(ba.at(i));
			*/
		return data;
	}
};

/**
*	\class базовый кадр
*
*/
class FrameTcpBasic : public BA_Inserter
{
public:
	FrameTcpBasic();
			/*
		SUCCESS				Код успешного приема сообщения
		ERR_RCV_MSG			Код общей ошибки - неуспешного приема сообщения
		ERR_PROC_MSG		Код общей ошибки – неуспешной обработки сообщения
		ERR_RCV_HEADER		Код общей ошибки приема заголовка 
		ERR_HEADER_CODE		Некорректный код начала заголовка 
		ERR_SYS_ADR_RCV		Некорректный системный адрес абонента- получателя сообщения
		ERR_SYS_ADR_SEND	Некорректный системный адрес абонента-отправителя сообщения
		ERR_MSG_TYPE		Некорректный код типа сообщения
		ERR_PRIOR_MSG		Некорректный код приоритета сообщения
		ERR_REG_NUM			Некорректный регистрационный номер сообщения
		ERR_TIME_SEND_MSG	Некорректное системное время выдачи сообщения
		ERR_TIME_WORK_MSG	Некорректное системное время действия сообщения
		ERR_CONNECT_CODE	Некорректный код соединения  
		ERR_SEN_DATA_SIZE	Некорректный размер передаваемых данных сообщения
	*/
	enum ERRORS {	SUCCESS = 0,		ERR_RCV_MSG,		ERR_PROC_MSG,	  ERR_RCV_HEADER,	ERR_HEADER_CODE, 
		ERR_SYS_ADR_RCV,	ERR_SYS_ADR_SEND,   ERR_MSG_TYPE,	  ERR_PRIOR_MSG,	ERR_REG_NUM, 
		ERR_TIME_SEND_MSG,  ERR_TIME_WORK_MSG,  ERR_CONNECT_CODE, ERR_SEN_DATA_SIZE
	};
	/**
	*	\brief создать заголовок команды
	* \param command - команда
	* \param dataSize - размер данных
	* \param id - идентификатор
	*/

	QByteArray createCommandHeader(const int& command, const int& dataSize, int id = 0);
	
	unsigned long sp_getCRC32(unsigned char *buf,unsigned long len);
	QString getErrDesc(int err)
	{
		return err_map.value(err, "");
	}
	/**
	*	\brief получить таймер
	*
	*/
	MyTimer& getTimer()
	{
		return my_timer;
	}
	const int header_addr_sender_ind;
	const int header_addr_receiver_ind;
	const int header_MsgTypeC_ind;
	const int header_msg_reg_n_ind;
	const int header_sec_time_ind;
	const int header_usec_time_ind;  
	const int header_krp_timeout_ind;
	const int header_kro_timeout_ind;
	const int header_LinkID_ind;
	const int header_linkStat_ind;
	const int header_err_stat_ind;
	const int header_datasize_ind; 
	const int header_crc_header_ind;
	const int msgHeaderLen;
	const QString remoteHost;
private:
	MyTimer my_timer;
	int MsgRegN;
	QMap<int, QString> err_map;
};

/**
*	\class отправщик кадра
*
*/
class FrameTcpSender : public QObject, public FrameTcpBasic
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	FrameTcpSender(QObject* parent = 0);
	/**
	*	\brief деструктор
	*
	*/
	~FrameTcpSender();
	enum RR_MODES{RR = 1, PBR = 2, BR = 3};
	enum RU_MODES{MU = 1, TSU = 2};
	enum RPIK_MODES{VYKL = 0, VTF = 1, IK8 = 2, IK15 = 3};
	/**
	*	\brief установка МКУ_РУ
	* \param mode - режим
	*/
	bool setMKU_RU(RU_MODES mode);
	/**
	*	\brief установка МТ_УА
	* \param ip_list - список адресов
	*/
	bool setMT_UA(const QList<int>& ip_list);
	/**
	*	\brief установка МКУ_РР
	* \param mode - режим
	*/
	bool setMKU_RR(RR_MODES mode);
	/**
	*	\brief установка МЗ_МВИ
	* \param  addr_ip_list - адрес
	* \param I_TYPE - тип
	*/
	bool setMZ_MVI(const QList<int>& addr_ip_list, const int& I_TYPE);
	/**
	*	\brief установка МКУ_РПИК
	* \param mode - режим
	*/
	bool setMKU_RPIK(RPIK_MODES mode);
	/**
	*	\brief соединение с МКИ
	*
	*/
	bool connectToMKI();
	/**
	*	\brief отсоедиение от МКИ
	*
	*/
	void disconnectFromMKI();
	/**
	*	\brief проверка соединения с МКИ
	*
	*/
	bool isConnectedToMKI();
	/**
	*	\brief ожидание КРО
	* \param with_show_err - флаг ошибки
	*/
	bool waitKRO(bool with_show_err = true);
private:
	/**
	*	\brief упроверка КРП
	* \param ba - массив ба 
	* \param send_command - команда
	*/
	bool checkKRP(const QByteArray& ba, const int& send_command);
	HANDLE KROReceiveEvent;
	QTcpSocket* sendSocket;
	const int port;
	bool last_kro_res;
	RPIK_MODES cur_frame_mode;
private:
	bool execEasyByteCommand(int command, QByteArray body, bool with_show_err = true);
signals :
	/**
	*	\brief занести в протокол
	*
	*/
	void toProtocol(QString str);
public slots:
/**
*	\brief принять КРО
* \param res - результат
*/
	void KROReceived(bool res)
	{
		last_kro_res = res;
		SetEvent(KROReceiveEvent);
	}
};

/**
*	\class приёмщик кадров
*
*/
class FrameTcpReceiver : public QThread, public FrameTcpBasic
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	FrameTcpReceiver(QObject* parent = 0);
	/**
	*	\brief деструктор
	*
	*/
	~FrameTcpReceiver();
	/*enum RR_MODES{RR = 1, PBR = 2, BR = 3};
	enum RU_MODES{MU = 1, TSU = 2};
	enum RPIK_MODES{VYKL = 0, VTF = 1, IK8 = 2, IK15 = 3, VTF_I = 4, IK8_I = 5, IK15_I = 6};*/
	
	/**
	*	\brief начать приём
	*
	*/
	bool startListen();
	/**
	*	\brief остановить прием
	*
	*/
	void stopListen();
	/**
	*	\brief установка параметров режима
	* \param mode - режим
	* \param mode_params - парметры режима
	*/
	bool setModeParams(QString mode, QList<int> mode_params)
	{
		bool res = true;
		cur_mode = mode;
		QString err_str = pfi.setModeParams(mode, mode_params);
		if(!err_str.isEmpty())
		{
			emit toProtocol(err_str);
			res = false;
		}
		bytes_in_str = mode_params[1];
		str_count = mode_params[0];
		psp_size = mode_params[26];
		
		return res;
	}
	/**
	*	\brief получение дескриптора цбк
	*
	*/
	ProcessFrameInf& getCBKInfDescriptor()
	{
		return pfi;
	}
	/**
	*	\brief получене пути для кадров
	*
	*/
	QString getFramesPath()
	{
		return frames_path;
	}
	/**
	*	\brief установка флага приёма
	* \param receiveFlag - флаг приёма
	*/
	void setReceiveFramesFlag(bool receiveFlag)
	{
		bool tmp = need_receive_frames;
		need_receive_frames = receiveFlag;
		frame_num = 0;
		if(receiveFlag)
			pfi.clearData();
		else
		{		
			if(tmp)
				toProtocol("Завершен прием кадровой информации.");
		}
	}
	/**
	*	\brief установка максимума приёма
	* \param N - максимум
	*/
	void setMaxReceiveFrames(const int& N)
	{
		max_frames_need_receive = (N == 0) ? INFINITE : N;
	}
	/**
	*	\brief установка сохранить имитацию цбк
	* \param flag - флаг сохранения
	*/
	void setSaveImitInfCBK(bool flag)
	{
		imit_inf = flag;
	}
	/**
	*	\brief отправка кпи
	*
	*/
	void kpiSend();
	/**
	*	\brief остановка отправки кадров
	*
	*/
	void stopSendFrameInf();
	/**
	*	\brief установка пути для кадров
	* \param new_path - путь
	*/
	bool setFramesPath(const QString& new_path);
	/**
	*	\brief получение строки кадров
	* \param frameNum - номер кадра
	* \param startStrNum начало строки
	* \param endStrNum - конец строки
	* \param res - результат
	*/
	QList<QByteArray> getFrameStrs(int frameNum, int startStrNum, int endStrNum, QString& res);
	/**
	*	\brief чтение строк кадров
	* \param f_name - имя файла
	* \param startStrNum начало строки
	* \param endStrNum - конец строки
	* \param bytes_in_str - байт в строке
	* \param ret_list - итоговый список строк
	*/
	static QString readFrameStrs(QString f_name, int startStrNum, int endStrNum, int bytes_in_str, QList<QByteArray>& ret_list);
	void setFrameHatSize(int frame_hat_size)
	{
		 hat_size = frame_hat_size;
	}
	/**
	*	\brief получение имени кадров псп
	* \param i - номер кадра
	* \param fname - имя файла
	*/
	QByteArray getFrameWithPSPFullName(int i, QString& fname) const;
	/**
	*	\brief установка стандартного пути
	* \param path - путь
	*/
	bool setDefaultPath(const QString& path)
	{
		if(!checkPath(path))
			return false;
	
		default_frames_path = path;
		return true;
	}
	/**
	*	\brief получить количество кадров
	*
	*/
	int receiveFramesCount()
	{
		int val = pfi.receiveFramesCount();
		return (val < MAX_FRAMES_IN_MEMORY) ? val : frame_num;
	}
	static QString pspFramesCommonName();
protected:
	/**
	*	\brief запуск
	*
	*/
	void run();
private:
	int hat_size;
	QHostAddress serv_adr;
	QString default_frames_path;
	QString frame_name_templ;
	QString before_clean_path;
	quint32 need_frame_num;
	bool imit_inf;
	int psp_size;
	int psp_bytes_in_str;
	QTcpServer* listenServer;
	bool working;
	QString cur_mode;//текущий режим
	int bytes_in_str;
	int str_count;
	quint32 frame_num;
	QByteArray receive_inf;
	ProcessFrameInf pfi;
	QString frames_path;
	bool need_receive_frames;
	quint32 max_frames_need_receive;
	const int port;
	std::shared_ptr<QTcpSocket> receiveSocket;
	FrameDBThread* frame_db_thread;
private:
	/**
	*	\brief получпение кадра с псп
	*
	*/
	QString getFramesPathWithPSP() const;
	/**
	*	\brief проверка КРО
	* \param ba - массив 
	*/
	bool checkKRO(const QByteArray& ba);
	/**
	*	\brief сохранить кадр
	* \param receive_inf - данные
	*/
	bool saveFrame(QByteArray& receive_inf);
	/**
	*	\brief сообщение
	* \param receive_inf - данные
	* \param socket - сокет
	*/
	bool processingMSG(QByteArray& receive_inf, QTcpSocket* socket);
	/**
	*	\brief редактирование кадра
	* \param receive_inf - данные
	*/
	bool checkHatAndRemove(QByteArray& receive_inf);
	/**
	*	\brief проверка ошибок
	* \param code - код ошибки
	*/
	bool checkErrCode(int code);
	/**
	*	\brief удаление спец информации
	* \param frame_data - данные кадров
	*/
	void checkFrameAndRemoveSpecInf(QByteArray& frame_data);
	/**
	*	\brief удаление спец информации и псп
	* \param frame_data - данные кадров
	*/
	void checkFrameAndRemoveSpecInfAndPSP(QByteArray& frame_data);
	/**
	*	\brief удаление псп
	* \param frame_data - данные кадров
	*/
	void removePSP(QByteArray& frame_data);
	/**
	*	\brief чтение данных
	* \param tcp_socket - сокет
	*/
	void readData(QTcpSocket* tcp_socket);
	/**
	*	\brief проверка пути
	* \param path - путь
	*/
	bool checkPath(QString path);
public slots:
/**
*	\brief пролучение данных
*
*/
	void receiveSlot();
signals:
	/**
	*	\brief получение КРО
	* \param res - результат
	*/
	void KROReceived(bool res);
	/**
	*	\brief занесение в протокол
	* \param str - строка
	*/
	void toProtocol(QString str);
	/**
	*	\brief кадр в файл
	* \param str - строка
	*/
	void frameInfToFile(QString str);
	void frameToDb(QVariant msg);
};

#endif