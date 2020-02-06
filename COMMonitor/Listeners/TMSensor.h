#ifndef TMSENSOR_HPP
#define TMSENSOR_HPP

#include "BaseListener.h"
#include <QStringList>
#include <qfile.h>
#include <qmutex.h>
#include "McaTmDbWriter.h"

class SKUData
{
public:
	SKUData() : cur_state(true)
	{}
	void setData(const int& ok, const QVariantList& ok_list);
	bool updateSkuState(const OMNI_msg& mko_msg);
	bool getState() const
	{
		return cur_state;
	}
	const QList<int>& getOKList() const 
	{
		return sensors_ok_list;
	}
private:
	bool cur_state;
	unsigned short  adr;
	unsigned short  sub;
	unsigned short  word;
	unsigned short  mask;
	QList<int> sensors_ok_list;
};

class SensorData
{
public:
	SensorData(unsigned short _addr, unsigned short _sub_addr, unsigned short _word_num, 
				unsigned short _low_bit, unsigned short _hi_bit, float _tm, int _ok_num, 
				const QString& _desc) 
				:	low_bit(_low_bit), hi_bit(_hi_bit), word_num(_word_num), 
					tm(_tm), dem(0.1), id((_addr << 8) | _sub_addr), ok_num(_ok_num),
					desc(_desc), work(true), err_count(0)
	{
	}
	void updateTM(const int& id, const QVariantList& vals);
	int getId() const
	{
		return id;
	}
	double getTM() const
	{
		return tm;
	}
	bool isWork() const
	{
		return work;
	}
	int getErrCount() const
	{
		return err_count;
	}
	int getOKNum() const
	{
		return ok_num;
	}
	const QString& getDesc() const
	{
		return desc;
	}
private:
	bool work;
	int err_count;
	unsigned short ok_num;
	double dem;
	unsigned short id;
	unsigned short word_num;
	unsigned short low_bit;
	unsigned short hi_bit;
	QString desc;
	double tm;
};

class PanelData
{
public:
	PanelData(QObject* _parent, const QString& _name, const int _num, const QMap<int, SensorData*>& _sensor_map);
	~PanelData();
	double getAverageTM(QFile* file = 0);
	QList<int> getIdList() const
	{
		return id_list;
	}
	const QString& getName() const
	{
		return name;
	}
	const int getNum() const
	{
		return num;
	}
	void updateTM(const int& sub, const QVariantList& vals);
	void setSensorsStates(const QList<int>& ok_list, bool state);
private :
	QObject* parent;
	int num;
	QString name;
	//номер ОК, датчик
	QMap<int, SensorData*> on_sensors;
	QMap<int, SensorData*> off_sensors;
	QList<int> id_list;
};

// Листенер, отвечающий за приём сообщений с телеметрией датчиков
class TMS_Listener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
public:
	TMS_Listener(QObject* parent = 0);
	~TMS_Listener()
	{
		for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++ itr)
			delete *itr;
		
		panel_list.clear();

		file.close();
	}
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false;}
	QVariantList getTmList(bool clear = true) 
	{
		QMutexLocker lock(&tm_mutex);
		QVariantList tmp_list = tm_list;
		if (clear)
			tm_list.clear();
		return tmp_list; 
	}

	std::vector<MsgFromTMDB> getTempList(bool clear = true)
	{
		QMutexLocker lock(&tm_mutex);
		std::vector<MsgFromTMDB> tmp_list = msg_list;
		if (clear)
			msg_list.clear();
		return tmp_list;
	}
private:
	SKUData sku_reserve;
	SKUData sku_main;
	QList<int> id_list;
	const QString st_path;
	void createDefValues();
	void updateTM();
	void createSKUData();
	QList<PanelData*> panel_list;
	QFile file;

	QMutex tm_mutex;
	QVariantList tm_list;

	std::vector<MsgFromTMDB> msg_list;

signals:
	void tmChanged(QVariantList tm_list);
	void toProtocolList(QVariantList message_list);
public slots:
	void getPanelNames(QStringList& _panel_list);
};

#endif //TMSENSOR_HPP
