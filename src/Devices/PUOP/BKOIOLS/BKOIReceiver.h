#pragma once
#include <QThread>
#include <QMutex>
#include "cbk_inf_descriptor.h"
#include "BKOIOLSModule.h"
#include "frameSettings.hpp"
#include <QVector>
typedef QList<int> CHAN_LIST;
//максимальное количество кадров
static int MAX_FRAMES_IN_MEMORY_BKOI = 250;

/**
*	\class приём БКОИ
*
*/
class BKOIReceiver : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	BKOIReceiver(QObject* parent = 0);
	/**
	*	\brief получение количества кадров
	*
	*/
	int receiveFramesCount()
	{
		int val = pfi.receiveFramesCount();
		return (val < MAX_FRAMES_IN_MEMORY_BKOI) ? val : frame_num;
	}
	/**
	*	\brief получить режим
	*
	*/
	QString getMode() const;
	/**
	*	\brief установка режима
	*
	*/
	bool setMode(const QString& mode);
	/**
	*	\brief установка максимальног очисла кадров
	*
	*/
	void setMaxReceiveFrames(const int& N)
	{
		need_frames = (N == 0) ? INFINITE : N;
	}
	/**
	*	\brief отправка кпи
	*
	*/
	void kpiSend();
	/**
	*	\brief остановка отправки кадровой информации
	*
	*/
	void stopSendFrameInf();
	//void receiveFrame(QByteArray& ba);
	/**
	*	\brief остановка приёма кадров
	*
	*/
	void stopReceiveFrames();
	/**
	*	\brief установка пути для кадров
	*
	*/
	bool setFramesPath(const QString& new_path);
	/**
	*	\brief получение строк кадров
	*  \param frameNum - номер кадра
	*  \param startStrNum - начало строки
	*  \param endStrNum - конец строки
	*  \param ret_list - итоговый список строк
	*/
	QString getFrameStrs(int frameNum, int startStrNum, int endStrNum,
		QList<QByteArray> & ret_list);
	/**
	*	\brief получение информации дискриптора
	*  
	*/
	ProcessFrameInf& getCBKInfDescriptor()
	{
		return pfi;
	}
	/**
	*	\brief установка стандартного пути
	*  \param path - путь
	*/
	bool setDefaultPath(const QString& path)
	{
		if (!checkPath(path))
			return false;

		default_frames_path = path;
		return true;
	}
	/**
	*	\brief запуск чтения кадров
	*  \param count - число кадров
	*/
	void startReadFrames(int count);
	/**
	*	\brief остановка чтения кадров
	*
	*/
	void stopReadFrames();
	static QString ols_frames_path;
protected:
	/**
	*	\brief запуск
	*
	*/
	void run();
private:
	QString getFramesPathWithPSP() const;
	/**
	*	\brief удаление псп
	*
	*/
	void removePSP(QByteArray& frame_data);
	QString pspFramesCommonName();
	QMutex mtx;
	FrameParams::frameParmsMap fpm;
	bool checkPath(QString path);
	quint32 need_frames;
	QString default_frames_path;
	QString frame_name_templ;
	QString frames_path;
	
	ProcessFrameInf pfi;
	quint32 frame_num;
	quint32 frame_for_sync_num;
	QString cur_mode;
	bool imit_inf;
	bool working;
	int need_read_frames;
	int psp_size;
	int bytes_in_str;
	int str_count;
public slots:
/**
*	\brief процесс кадров
*
*/
	void processFrame(int cur_frame);
signals:
	/**
	*	\brief занесение в журнал
	*  \param msg - сообщение
	*/
	void toFramesLog(QString msg);
	/**
	*	\brief занесение в протокол
	*  \param msg - сообщение
	*/
	void toProtocol(QString msg);
	/**
	*	\brief окончание получения
	*  \param frames_count - количество кадров
	*/
	void finishReceive(int frames_count);
	/**
	*	\brief сохранение в файл
	*  \param str - путь
	*/
	void frameInfToFile(QString str);
};

