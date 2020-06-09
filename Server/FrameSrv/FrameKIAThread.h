#pragma once
#include "cbk_inf_descriptor.h"
#include "FrameDBThread.h"
#include <QTcpSocket>


/**
*	\class поток чтения кадров
*
*/
class FrameKIAThread : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	FrameKIAThread(QObject* parent = 0)
	
	{
	
	}

	/**
	*	\brief запуск
	*
	*/
	QTcpSocket *kia_socket;
	QByteArray SHPK_list;
	QByteArray UPK_list;
	QByteArray Err_list;
	//QFile upk_file, shpk_file;
	ProcessFrameInf pfi;
	QString src_ip;
	quint16 src_port;
	QString dir;
	bool is_created_socket = false;
	int frame_count;
	bool if_thred_was_stoped = false;
	bool infinity = false;

	void run();
	void read_write_frames(QString _dir, int _frame_count);
	bool is_thr_connected();
private:
	public slots :
		
signals:

};

