#pragma once
#include "cbk_inf_descriptor.h"
#include "FrameDBThread.h"
#include <QTcpSocket>
#include <QMutexLocker>
#include <QMutex>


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
	QByteArray FKPCH_list;
	QByteArray Err_list;
	//QFile upk_file, shpk_file;
	ProcessFrameInf pfi;
	QString src_ip;
	quint16 src_port;
	QString dir;
	bool is_created_socket = false;
	int frame_count;
	bool infinity = false;

	void run();
	void read_write_frames(QString _dir, int _frame_count);
	bool is_thr_connected();
	void set_if_thred_was_stoped(bool b);
private:
	QMutex mutex;
	bool if_thred_was_stoped = false;
	public slots :
		
signals:

};

