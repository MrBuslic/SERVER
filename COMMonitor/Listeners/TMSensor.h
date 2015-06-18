#ifndef TMSENSOR_HPP
#define TMSENSOR_HPP

#include "BaseListener.h"
#include <QStringList>
#include <qfile.h>

class SensorData
{
public:
	SensorData(unsigned short _addr, unsigned short _sub_addr, unsigned short _word_num, 
				unsigned short _low_bit, unsigned short _hi_bit, float _tm) 
				:	low_bit(_low_bit), hi_bit(_hi_bit), word_num(_word_num), 
					tm(_tm), dem(0.1), id((_addr << 8) | _sub_addr)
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
private:
	double dem;
	unsigned short id;
	unsigned short word_num;
	unsigned short low_bit;
	unsigned short hi_bit;
	double tm;
};

class PanelData
{
public:
	PanelData(const QString& _name, const int _num, const QList<SensorData>& _sensor_list) 
		: name(_name), sensor_list(_sensor_list), num(_num)
	{
		foreach(const SensorData& s, sensor_list)
		{
			if(!id_list.contains(s.getId()))
				id_list.push_back(s.getId());
		}
	}
	double getAverageTM(QFile* file = 0) const;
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
private :
	int num;
	QString name;
	QList<int> id_list;
	QList<SensorData> sensor_list;
};

// Листенер, отвечающий за приём сообщений с телеметрией датчиков
class TMS_Listener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
	enum Panels{B_II = 0, B_IV, ONA_BKUPI, ONA_BRTK, AFAR};
public:
	TMS_Listener(QObject* parent = 0);
	~TMS_Listener()
	{
		file.close();
	}
	void Commit(const OMNI_msg& mko_msg) override;
	bool IsFinished() const override { return false;}
private:
	QList<int> id_list;
	const QString st_path;
	void createDefValues();
	void updateTM();
	QList<PanelData> panel_list;
	QFile file;
signals:
	void tmChanged(QVariantList tm_list);
public slots:
	void getPanelNames(QStringList& _panel_list);
};

#endif //TMSENSOR_HPP
