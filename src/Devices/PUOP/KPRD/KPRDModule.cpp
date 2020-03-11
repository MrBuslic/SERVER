#include "KPRDModule.h"

#pragma warning (push, 0)
#include "general.h"

extern "C"
{
	#include "mkpa.h"
}
#include <QMessageBox>
#pragma warning (pop)

SINGLETON_DEF(KPRDModule);


bool KPRDModule::selfTest(const QString& device)
{
  return true;
}

HWModule& KPRDModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	try
	{
		(**this)->set_Adr(dev_name, _dev);
		SSignalClass::Instance().toLog(QString("Установлена зависимость %1 %2").arg(dep_name).arg(dev_name));
		(**this)->init();
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what()); 
	}
	return *this;
}

bool KPRDModule::set_kprd_power(int _power)
{
	switchDevice("КПРД");
	(**this)->set_kprd_power(_power);
	return true;
}

bool KPRDModule::toggle_ant(QString ANT)
{
	auto& ant = (**this)->mbk2_ant;
	if (ant.find(ANT) == ant.end())
		throw std::exception("Неверное наименование антенны");
	switchDevice("КПРД");
	return (**this)->toggle_ant(CHAN_LIST() << ant[ANT]);
}

bool KPRDModule::set_kprd_freq(int code_0, int code_1, int code_p)
{
	(**this)->set_kprd_freq(code_0, code_1, code_p);
	return true;
}

bool KPRDModule::set_kpi_length(QString _length)
{
	if ((**this)->kpi_length.find(_length) == (**this)->kpi_length.end())
		throw std::exception("Неверное наименование длины");
	(**this)->kpi.len = _length;
	(**this)->kpi_group.set_periods((**this)->kpi_length[_length]);
	return true;
}

bool KPRDModule::set_kpi_freq(QString _freq)
{
	if ((**this)->kpi_freq.find(_freq) == (**this)->kpi_freq.end())
		throw std::exception("Неверное наименование скорости");
	(**this)->kpi.speed = _freq;
	return (**this)->set_input_freq((**this)->kpi_freq[_freq]*(1e-6f));
}

bool KPRDModule::make_schbk(const QString& com_chan_mnem)
{
	if ((com_chan_mnem == "ПК1") && (omnibusKPI->getSCHBKReceived()))
	{
		BYTE* tmp_arr = (BYTE*)(&schbk);
		if (rezh)
			PrepareSCHBK_new((BYTE*)(&schbk));
		else
			PrepareSCHBK((BYTE*)(&schbk));
	}

	return true;
}

bool KPRDModule::vch_sync(QString com_chan_mnem, bool kontrol_mko)
{
	if (kontrol_mko)
		omnibusKPI->clearMsgsKpi();

	if (rezh)
		(**this)->vch_sync_new(com_chan_mnem);
	else
		(**this)->vch_sync(com_chan_mnem);

	if (kontrol_mko)
	{
		omnibusKPI->waitKPI();
		return make_schbk(com_chan_mnem);
	}
	return true;
}

bool KPRDModule::vch_sync_without_KPI(QString com_chan_mnem)
{
	// FIXME: убрать magic -> static const
	omnibusKPI->setNoWaitListener(3000);

	if (rezh)
		(**this)->vch_sync_new(com_chan_mnem);
	else
		(**this)->vch_sync(com_chan_mnem);

	omnibusKPI->waitKPI();
	
	return make_schbk(com_chan_mnem);
}

bool KPRDModule::vch_autosync(QString com_chan_mnem, int k)
{
	//omnibusKPI->clearMsgsKpi();

	(**this)->vch_autosync(com_chan_mnem, k);

	//omnibusKPI.waitKPI();
	return true;
}

bool KPRDModule::vch_kpi1(unsigned int _word, QString vid, bool _si, bool kontrol_mko)
{
	if (kontrol_mko)
		omnibusKPI->clearMsgsKpi();
	if (rezh)
		(**this)->vch_kpi1_new(_word, vid);
	else
		(**this)->vch_kpi1(_word, _si);

	if (kontrol_mko)
		omnibusKPI->waitKPI();

	return true;
}

bool KPRDModule::vch_kpi2(unsigned int _word, int mkpi2, bool _si, bool kontrol_mko)
{
	omnibusKPI->clearMsgsKpi();

	if (rezh)
		(**this)->vch_kpi2_new(_word, mkpi2, _si);
	else
		(**this)->vch_kpi2(_word, mkpi2, _si);

	omnibusKPI->waitKPI();

	return true;
}

bool KPRDModule::vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2)
{
	omnibusKPI->clearMsgsKpi();

	if (rezh)
		(**this)->vch_kpi2_din_new(_incr, _word, mkpi2);
	else
		(**this)->vch_kpi2_din(_incr, _word, mkpi2);

	omnibusKPI->waitKPI();

	return true;
}

void KPRDModule::vch_kpi_din(bool _incr, int _kprd)
{
	(**this)->vch_kpi_din(_incr, _kprd);
}

bool KPRDModule::vch_rkn(unsigned int _word, int rkn_type)
{
	if(rezh)
		(**this)->vch_rkn_new(_word, rkn_type);
	else
		(**this)->vch_rkn(_word);
	return true;
}

int KPRDModule::getPUPS()
{
	return omnibusKPI->getPUPS();
}

QVariantList KPRDModule::getKPI()
{
	return omnibusKPI->getKPI();
}

unsigned int KPRDModule::getSCHBK()
{
	return schbk;
}

void KPRDModule::setSCHBK(unsigned int _schbk)
{
	schbk = _schbk;
}

void KPRDModule::send_message(BYTE *MESSAGE, BYTE *Kvit, BYTE **SCHBK)
{
	omnibusKPI->clearMsgsKpi();

	(**this)->vch_message(MESSAGE);

	omnibusKPI->waitKPI();

	*Kvit = 0;
	if (omnibusKPI->getPUPSReceived())
		*Kvit = omnibusKPI->getPUPS();

	if (omnibusKPI->getSCHBKReceived())
	{
		*SCHBK = (BYTE*)(&schbk);
	}
}

QString KPRDModule::get_speed()
{
	return (**this)->kpi.speed;
}

QString KPRDModule::get_len()
{
	return (**this)->kpi.len;
}

int KPRDModule::get_nk()
{
	return (**this)->kpi.nk;
}

unsigned char KPRDModule::get_nvs()
{
	return (**this)->kpi.nvs;
}

unsigned char KPRDModule::get_nkp()
{
	return (**this)->kpi.nkp;
}

unsigned char KPRDModule::get_nkl()
{
	return (**this)->kpi.nkl;
}

unsigned char KPRDModule::get_nr()
{
	return (**this)->kpi.nr;
}

void KPRDModule::set_nk(int _nk)
{
	(**this)->kpi.nk = _nk;
}

void KPRDModule::set_schzk(unsigned short s1, unsigned short s2, unsigned short s3, unsigned short s4, unsigned short s5)
{
	unsigned short tmp_arr[5];
	tmp_arr[0] = s1;
	tmp_arr[1] = s2;
	tmp_arr[2] = s3;
	tmp_arr[3] = s4;
	tmp_arr[4] = s5;
	memcpy((**this)->kpi.schzk, tmp_arr, 10);
}

void KPRDModule::set_nvs(unsigned char _nvs)
{
	(**this)->kpi.nvs = _nvs;
}

void KPRDModule::set_pause_cycles(int _pause_cycles)
{
	(**this)->kpi.pause_cycles = _pause_cycles;
}

void KPRDModule::set_nkp(unsigned char _nkp)
{
	(**this)->kpi.nkp = _nkp;
}

void KPRDModule::set_nkl(unsigned char _nkl)
{
	(**this)->kpi.nkl = _nkl;
}

bool KPRDModule::get_mode()
{
	return rezh;
}

void KPRDModule::set_mode(bool _mode)
{
	rezh = _mode;
}

void KPRDModule::set_nr(unsigned char _nr)
{
	(**this)->kpi.nr = _nr;
}

void KPRDModule::RenewDevices()
{

}

QString KPRDModule::getNamePrefix()
{
	return "КПРД";
}

KPI_KPI_CODE KPRDModule::getKPI_kpi_code(const QString& SOM) const
{
	QMap<QString, KPI_KPI_CODE>::const_iterator itr = (**this)->kpi_kpi_code.constFind(SOM);
	if(itr == (**this)->kpi_kpi_code.constEnd())
		throw std::exception("Неверное наименование режима");
	return *itr;
}

KPI_SYNC_CODE KPRDModule::getKPI_SYNC_code(const QString& SOM) const
{
	QMap<QString, KPI_SYNC_CODE>::const_iterator itr = (**this)->kpi_sync_code.constFind(SOM);
	if(itr == (**this)->kpi_sync_code.constEnd())
		throw std::exception("Неверное наименование режима");
	return *itr;
}

#if _MSC_VER > 1800
void KPRDModule::setTransport(OMNIBUSModule* omni)
{
	omnibusKPI = boost::shared_ptr<OmnibusKPI>(new OmnibusKPI(omni));
}
#endif

bool KPRDModule::getRezh()
{
	return rezh;
}

KPRDModule::KPRDModule() : rezh(false)
{
	AddDevice<KPRDModuleDevice>("КПРД", "0");
#if _MSC_VER == 1800
	omnibusKPI = boost::shared_ptr<OmnibusKPI>(new OmnibusKPI());
#endif
}

WORD SendMessageKPI
//
// Передача сообщения на борт и прием с борта квитанции,
// а в режиме ПК1 еще и СЧБК
//
// ВОЗВРАТ: ERROR - ошибка
//          OK    - успех
(
 BYTE *MESSAGE, // ВХОД: выдаваемое на борт сообщение
 BYTE *Kvit,    // ВЫХОД: принимаемая с борта квитанция
 BYTE **SCHBK    // ВЫХОД: принимаемое с борта только в режиме ПК1 СЧБИ
)
{
 // Надо наполнить содержанием
 // 1. Выдать на борт сообщение
 // 2. Принять с борта квитанцию
 // 3. В режиме ПК1 принять с борта СЧБИ
 // 4. Установить код возврата
	SKPRDModule::Instance().send_message(MESSAGE, Kvit, SCHBK);
 return OK;
}
