#include "KPRDModule.h"

bool KPRDModule::selfTest(const QString& device)
{
	return true;
}

#include <QMessageBox>

HWModule& KPRDModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{

	try
	{
	switchDevice(dep_name);
	(**this)->addr_map[dev_name] = rsrc;
	(**this)->init();
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(err.what()); 
	}
	return *this;
}

bool KPRDModule::switch_on()
{
	return false;
}
bool KPRDModule::switch_off()
{
	return false;
}

bool KPRDModule::set_kprd_power(int _power)
{
	switchDevice("КПРД");
	(**this)->set_kprd_power(_power);
	return true;
}

bool KPRDModule::toggle_ant(QString ANT)
{
	switchDevice("КПРД");
	CHAN_LIST chan_list;
	chan_list << mbk2_ant[ANT];
	(**this)->ant_group.set_channels(chan_list);
	(**this)->add_channels((**this)->ant_group);
	(**this)->set_channels((**this)->ant_group);
	return true;
}

bool KPRDModule::set_kprd_freq(int code_0, int code_1, int code_p)
{
	(**this)->set_kprd_freq(code_0, code_1, code_p);
	return true;
}
bool KPRDModule::set_kpi_length(QString _length)
{
	(**this)->kpi_group.set_periods(kpi_length[_length]);
	return true;
}
bool KPRDModule::set_kpi_freq(QString _freq)
{
	return (**this)->set_ols_freq(kpi_freq[_freq]*(1e-6));
}
bool KPRDModule::vch_sync(QString com_chan_mnem)
{
	omnibusKPI.clearMsgsKpi();

	(**this)->vch_sync(com_chan_mnem);

	omnibusKPI.waitKPI();
	return true;
}
bool KPRDModule::vch_kpi1(unsigned int _word, bool _si)
{
	omnibusKPI.clearMsgsKpi();

	(**this)->vch_kpi1(_word, _si);

	omnibusKPI.waitKPI();

	return true;
}
bool KPRDModule::vch_kpi2(unsigned int _word, int mkpi2)
{
	omnibusKPI.clearMsgsKpi();

	(**this)->vch_kpi2(_word, mkpi2);

	omnibusKPI.waitKPI();

	return true;
}

bool KPRDModule::vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2)
{
	omnibusKPI.clearMsgsKpi();

	(**this)->vch_kpi2_din(_incr, _word, mkpi2);

	omnibusKPI.waitKPI();

	return true;
}

bool KPRDModule::vch_rkn(unsigned int _word)
{
	(**this)->vch_rkn(_word);
	return true;
}

int KPRDModule::getPUPS()
{
	return omnibusKPI.getPUPS();
}

QVariantList KPRDModule::getKPI()
{
	return omnibusKPI.getKPI();
}