#include "TMSensor.h"
#include <OKReader.h>
#include <numeric> 

void SensorData::updateTM(const int&  sub, const QVariantList& vals)
{
	if(sub_addr != sub)
		return;

	if(vals.count() < word_num)
		throw std::exception(QString("Неверная длина сообщения %1, требуется %2")
							.arg(vals.count()).arg(word_num).toStdString().c_str());

	quint16 val = vals[word_num - 1].toUInt();

	int s = (16 - hi_bit);
	tm = ((val << s) >> (s + low_bit)) * dem;
}

double PanelData::getAverageTM() const
{
	double tmp_tm = std::accumulate(sensor_list.begin(), sensor_list.end(), 0.0, 
			[](const double& val, const SensorData& s){return val + s.getTM();});

	return tmp_tm / sensor_list.count();
}

void PanelData::updateTM(const int&  sub, const QVariantList& vals)
{
	if(!sub_addrs.contains(sub))
		return;

	for(auto itr(sensor_list.begin()), end(sensor_list.end()); itr != end; ++itr)
		itr->updateTM(sub, vals);
}

TMS_Listener::TMS_Listener(QObject* parent)
{
	panel_list.push_back(PanelData(B_II, getSensorListByNums(QList<int>() 
					<< 5 << 33 << 36 << 1 << 3 << 34 << 2 << 4 << 35)));

	panel_list.push_back(PanelData(B_IV, getSensorListByNums(QList<int>() 
					<< 6 << 7 << 8 << 39 << 40 << 41 << 9 << 37 << 38)));

	panel_list.push_back(PanelData(ONA_BKUPI, getSensorListByNums(QList<int>() 
										<< 28 << 29 << 32 << 60 << 61 << 62)));

	panel_list.push_back(PanelData(ONA_BRTK, getSensorListByNums(QList<int>() 
		<< 10 << 11 << 12 << 13 << 14 << 15 << 42 << 43 << 44 << 45 << 46 << 47)));

	panel_list.push_back(PanelData(AFAR, getSensorListByNums(QList<int>()
		<< 16 << 17 << 18 << 19 << 20 << 21 << 22 << 23 << 24 << 25 << 26 
										<< 27 << 54 << 56 << 57 << 58)));

	foreach(const PanelData& p, panel_list)
	{
		foreach(const int& i, p.getSubAddrs())
		{
			if(!subaddrs.contains(i))
				subaddrs.push_back(i);
		}
	}
}

QList<SensorData> TMS_Listener::getSensorListByNums(const QList<int>& s_list)
{
	OKController ctrl;
	QList<SensorData> ret_list;
	foreach(int num, s_list)
	{
		const OKDesc* ok_desc = ctrl.getDescByNom((num - 1) * ok_step + ok_start_num);
		std::pair<unsigned short, unsigned short> bits = ok_desc->get<3>().bits;
		unsigned short sub = ok_desc->get<1>();
		unsigned short word = ok_desc->get<2>();
		ret_list.push_back(SensorData(num, sub, word, bits.first, bits.second, 0.0));
	}
	return ret_list;
}

void TMS_Listener::Commit(const OMNI_msg& mko_msg) 
{
	if((mko_msg.addr != BU_TIMESTAMP_ADDR) || !subaddrs.contains(mko_msg.saddr))
		return;

	QVariantList tm_list;
	for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++itr)
	{
		itr->updateTM(mko_msg.saddr, mko_msg.words);
		tm_list.push_back(itr->getAverageTM());
	}
	emit tmChanged(tm_list);
}

QVariantList TMS_Listener::getAveragePanelsTM() const
{
	QVariantList vals;
	for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++itr)
		vals.push_back(itr->getAverageTM());
	
	return vals;
}
