#ifndef TMSENSOR_HPP
#define TMSENSOR_HPP

#include "BaseListener.h"

class SensorData
{
public:
	SensorData(unsigned short _num, unsigned short _sub_addr, unsigned short _word_num, 
				unsigned short _low_bit, unsigned short _hi_bit, float _tm) 
				:	num(_num), low_bit(_low_bit), hi_bit(_hi_bit), sub_addr(_sub_addr), 
					word_num(_word_num), tm(_tm), dem(0.4)
	{}
	void updateTM(const int&  sub, const QVariantList& vals);
	int getSubAddr() const
	{
		return sub_addr;
	}
	double getTM() const
	{
		return tm;
	}
private:
	const double dem;
	unsigned short num;
	unsigned short sub_addr;
	unsigned short word_num;
	unsigned short low_bit;
	unsigned short hi_bit;
	double tm;
};

class PanelData
{
public:
	PanelData(int _num, const QList<SensorData>& _sensor_list) 
		: num(_num), sensor_list(_sensor_list)
	{
		foreach(const SensorData& s, sensor_list)
		{
			if(!sub_addrs.contains(s.getSubAddr()))
				sub_addrs.push_back(s.getSubAddr());
		}
	}
	double getAverageTM() const;
	QList<int> getSubAddrs() const
	{
		return sub_addrs;
	}
	void updateTM(const int& sub, const QVariantList& vals);
private :
	int num;
	QList<int> sub_addrs;
	QList<SensorData> sensor_list;
};

// Листенер, отвечающий за приём сообщений с телеметрией датчиков
class TMS_Listener : public QObject, public MonitorListenerInterface
{
	Q_OBJECT
	static const int BU_TIMESTAMP_ADDR = 22;
	enum Panels{B_II = 0, B_IV, ONA_BKUPI, ONA_BRTK, AFAR};
public:
	TMS_Listener(QObject* parent = 0);
	void Commit(const OMNI_msg& mko_msg) override;
	bool IsFinished() const override { return false;}
	QVariantList getAveragePanelsTM() const;
private:
	static QList<SensorData> getSensorListByNums(const QList<int>& s_list);
	void updateTM();
	QList<int> subaddrs;
	static const int ok_start_num = 25602;
	static const int ok_step = 12;
	QList<PanelData> panel_list;
signals:
	void tmChanged(QVariantList tm_list);
};

#endif //TMSENSOR_HPP
