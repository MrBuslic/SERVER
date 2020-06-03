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
	QVariantList SHPK_list;
	QVariantList UPK_list;
	QVariantList Err_list;
	void run();
private:
	public slots :
		void KIA_ReadyRead();
signals:

};

