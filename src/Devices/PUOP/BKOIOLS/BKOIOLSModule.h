#pragma once
#include "hwmodule.h"
#include "OLSModule.h"
#include <QThread>
#include <QMutex>
#include <QVector>

typedef QList<int> CHAN_LIST;

enum BKOI_FRAME_IMIT_REZH
{
	SHPK_REZH = 0,
	UPK_REZH = 1,
	FKPCH_REZH = 2
};


class BKOIOLSModuleDevice : public HWDevice
{
public:
	BKOIOLSModuleDevice(ViRsrc _addr) {}
	///Инициализация устройства
	void init(){}

	///Деинициализация устройства
	void deinit(){}
};

class BKOIOLSModule : public QObject, public Dereferencer<BKOIOLSModuleDevice>
{
	Q_OBJECT
protected:
	BKOIOLSModule() : shpk_frames_count(0), upk_frames_count(0) { AddDevice<BKOIOLSModuleDevice>("БКОИ-ОЛС", "0"); bkoi_thr = boost::shared_ptr<BKOI_Frame_Thread>(new BKOI_Frame_Thread()); }
private:
	///Список зависимых устройств
	typedef QMap<int, boost::shared_ptr<OLSModuleDevice> > DEV_MAP;
	boost::shared_ptr<OLSModuleDevice> read_dev;
	DEV_MAP dev_map_shpk;
	DEV_MAP dev_map_upk;
	friend struct Loki::CreateUsingNew<BKOIOLSModule>;
	int shpk_frames_count;
	int upk_frames_count;
	bool cycle;
	QString mode;
	static const int FRAMES_BY_OLS = 50;
	class BKOI_Frame_Thread : public QThread
	{
	public:
		BKOI_Frame_Thread() : QThread() { setObjectName("bkoi_thr"); }
		DEV_MAP dev_map_shpk;
		DEV_MAP dev_map_upk;
		int shpk_frames_count;
		int upk_frames_count;
		bool cycle;
		bool work;
		int framecount;
	protected:
		void run();
	};
	boost::shared_ptr<BKOI_Frame_Thread> bkoi_thr;
public:
	void set_cycle(bool _cycle);
	///Установка связи между именем устройства и его номером
	void set_dev_num_shpk(int i, boost::shared_ptr<HWDevice> _dev);
	void set_dev_num_upk(int i, boost::shared_ptr<HWDevice> _dev);
	void set_read_dev(boost::shared_ptr<HWDevice> _dev);
	bool load_frame_shpk(QString filename, bool _r);
	bool load_frame_upk(QString filename, bool _r);
	void setUout(double Uout);
	void start_imit();
	void stop_imit();
	void reset_imitator(bool shpk);
	bool set_frames_count(int _count, bool shpk);
	void set_read_params(int _count, bool pi15);
	void save_bkoi_from_ols(QString pathname);
	int opr_sost();
	int getFrame();
	static QString frametmpl;
	bool selfTest(const QString& device)
	{
		return true;
	}
	///Обновление списка устройств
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

SINGLETON_DEF(BKOIOLSModule);
///попробуем разделить
//далее всё будет для БКОИ
//тупоскопировано с мкпрм

//вопрос к олегу: совмещать ли бкои_фрейм и ресивер или создать бкоимодуль и с него делать????




class BKOI_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор классаBKOI_Err
	*/
	BKOI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код исключения
	int code;
};

