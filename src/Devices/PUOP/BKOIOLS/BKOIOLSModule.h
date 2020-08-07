/**
*\file BkoiOlsModule.h
* Модуль взаимодействия БКОИ и ОЛСов
*/

#pragma once
#include "hwmodule.h"
#include "OLSModule.h"
#include <QThread>
#include <QMutex>
#include <QVector>

typedef QList<int> CHAN_LIST;
/**
* Дл выбора режима.
*
*/
enum BKOI_FRAME_IMIT_REZH
{
	SHPK_REZH = 0,
	UPK_REZH = 1,
	FKPCH_REZH = 2
};

/**
* \class BKOIOLSModuleDevice
* Класс взимодействия БКОИ и ОЛСов (устройств).
*
*/
class BKOIOLSModuleDevice : public HWDevice
{
public:
	BKOIOLSModuleDevice(ViRsrc _addr) {}
	///Инициализация устройства
	void init(){}

	///Деинициализация устройства
	void deinit(){}
};

class BKOIOLSLoadThread : public QThread
{
public:
	BKOIOLSLoadThread(QStringList _filelist, boost::shared_ptr<OLSModuleDevice> _load_dev) : filelist(_filelist), load_dev(_load_dev) {}
protected:
	void run();
private:
	BKOIOLSLoadThread(){}
	boost::shared_ptr<OLSModuleDevice> load_dev;
	QStringList filelist;

};

/**
* \class BKOIOLSModule
* Класс взимодействия программного БКОИ и ОЛСов.
*
*/
class BKOIOLSModule : public QObject, public Dereferencer<BKOIOLSModuleDevice>
{
	Q_OBJECT
protected:
	BKOIOLSModule() : cycle(false), shpk_frames_count(0), upk_frames_count(0) { AddDevice<BKOIOLSModuleDevice>("БКОИ-ОЛС", "0"); bkoi_thr = boost::shared_ptr<BKOI_Frame_Thread>(new BKOI_Frame_Thread()); }
public:
	/**
	* \var Loki
	* структура для библиотек LOKI
	*/
	static BKOIOLSModule& Instance()
	{
		static BKOIOLSModule inst;
		return inst;
	}
	BKOIOLSModule(BKOIOLSModule const&) = delete;
	BKOIOLSModule& operator= (BKOIOLSModule const&) = delete;
private:
	/**
	* \var DEV_MAP
	* список зависимых устройств
	*/
	typedef QMap<int, boost::shared_ptr<OLSModuleDevice> > DEV_MAP;
	/**
	* \var read_dev
	* указатель на устройство
	*/
	boost::shared_ptr<OLSModuleDevice> read_dev;
	/**
	* \var dev_map_shpk
	* устройства шпк
	*/
	DEV_MAP dev_map_shpk;
	/**
	* \var dev_map_upk
	* устройства упк
	*/
	DEV_MAP dev_map_upk;

	/**
	* \var shpk_frames_count
	* для количество кадров шпк
	*/
	int shpk_frames_count;
	/**
	* \var upk_frames_count
	* количество кадров упк
	*/
	int upk_frames_count;
	/**
	* \var cycle
	* флаг циклического приёма кадров
	*/
	bool cycle;
	/**
	* \var mode
	* режим
	*/
	QString mode;
	/**
	* \var FRAMES_BY_OLS
	* стандартное количество кадров
	*/
	static const int FRAMES_BY_OLS = 50;

	boost::shared_ptr<BKOIOLSLoadThread> shpk_thread;
	boost::shared_ptr<BKOIOLSLoadThread> upk_thread;

	/**
	* \class BKOI_Frame_Thread
	* Поток для БКОИ.
	*
	*/
	class BKOI_Frame_Thread : public QThread
	{
	public:
		/**
		* \var BKOI_Frame_Thread
		* конструктор потока
		*/
		BKOI_Frame_Thread() : QThread() { setObjectName("bkoi_thr"); }
		/**
		* \var dev_map_shpk
		* устройства шпк
		*/
		DEV_MAP dev_map_shpk;
		/**
		* \var dev_map_upk
		* устройства упк
		*/
		DEV_MAP dev_map_upk;
		/**
		* \var shpk_frames_count
		* количество кадров шпк
		*/
		int shpk_frames_count;
		/**
		* \var upk_frames_count
		* количество кадров упк
		*/
		int upk_frames_count;
		/**
		* \var cycle
		* флаг циклического приёма кадров
		*/
		bool cycle;
		/**
		* \var work
		* флаг состояния работы
		*/
		bool work;
		/**
		* \var framecount
		* количество кадров
		*/
		int framecount;
	protected:
		void run();
	};
	boost::shared_ptr<BKOI_Frame_Thread> bkoi_thr;
public:
	/**
	*  \brief Установка флага цикличности
	*
	* \param _cycle - флаг цикличности
	*/
	void set_cycle(bool _cycle);
	/**
	*  \brief Установка устройства в шпк
	* \param i - номер устройства
	* \param _dev - указатель на устройство
	*/
	void set_dev_num_shpk(int i, boost::shared_ptr<HWDevice> _dev);
	/**
	*  \brief Установка устройства упк
	*	\param i - номер устрйоства
	*	\param _dev - указатель на устройство
	*/
	void set_dev_num_upk(int i, boost::shared_ptr<HWDevice> _dev);
	/**
	*  \brief Установка устройства на чтение
	*	\param _dev - указатель на устройство
	*	
	*/
	void set_read_dev(boost::shared_ptr<HWDevice> _dev);
	/**
	*  \brief Загрузка кадра ШПК
	*	\param filename - имя файла	
	*	\param _r - флаг перезаписи
	*/
	bool load_frame_shpk(QString filename, bool _r);
	/**
	*  \brief Загрузка кадра УПК
	*	\param filename - имя файла
	*	\param _r - флаг перезаписи
	*/
	bool load_frame_upk(QString filename, bool _r);
	/**
	*  \brief Загрузка массива кадров ШПК
	*
	*
	*/
	void load_frames_shpk(QStringList filelist);
	/**
	*  \brief Загрузка массива кадров УПК
	*
	*
	*/
	void load_frames_upk(QStringList filelist);
	///Выбор режима УПК: УПК или ФКПЧ
	void set_upk_mode(int _rezh);
	///Ожидание окончания потоков
	void wait_threads();
	///Ожидание чтения кадров
	void wait_frames_read();
	/**
	*  \brief Установка выходного напряжения
	*	\param Uout - напряжение
	*
	*/
	void setUout(double Uout, QString _rezh);
	/**
	*  \brief Запуск имитации
	*
	*
	*/
	void start_imit();
	/**
	*  \brief остановка имитации
	*
	*
	*/
	void stop_imit();
	/**
	*  \brief Перезагрузка имитации
	*	\param shpk - режим кадров
	*
	*/
	void reset_imitator(bool shpk);
	/**
	*  \brief Установка количества кадров
	* \param _count - количество кадров
	* \param shpk - режим кадров
	*/
	bool set_frames_count(int _count, bool shpk);
	/**
	*  \brief Установка параметров чтения
	* \param _count - количество параметров
	* \param pi15 - флаг режима
	*/
	void set_read_params(int _count, bool pi15);
	/**
	*  \brief Сохранение данных БКОИ с олса.
	*	\param pathname - путь
	*
	*/
	void save_bkoi_from_ols(QString pathname);
	/**
	*  \brief Опрос состояния
	*
	*
	*/
	int opr_sost();
	/**
	*  \brief Получение кадра
	*
	*
	*/
	int getFrame();
	static QString frametmpl;
	/**
	*  \brief Самотест
	* \param device - устройство
	*
	*/
	bool selfTest(const QString& device)
	{
		return true;
	}
	/**
	*  \brief Обновление списка устройств
	*
	*
	*/
	void RenewDevices(){}
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "БКОИ-ОЛС";
	}
	//ProcessFrameInf& getCBKInfDescriptor();
	/**
	*	\brief Устанавливает режим работы
	*	\param _mode - режим работы
	*/
	//bool set_mode(QString _mode);
	/**
	*	\brief Возвращает текущий режим работы
	*	\return Режим работы
	*/
	/*static QString get_mode()
	{
		return mode;
	}*/
};

typedef BKOIOLSModule SBKOIOLSModule;

/**
* \class BKOI_Err
* Класс ошибок БКОИ
*
*/
class BKOI_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса BKOI_Err
	*  \param msg - сообщение о ошибке
	*  \param err_code 
	*/
	BKOI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код исключения
	int code;
};

