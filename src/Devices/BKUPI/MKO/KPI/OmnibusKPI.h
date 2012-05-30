#pragma once

#include "OMNIBUSModule.h"
enum KPI_MSGS
{
	PUPS = 0x0011,
	SCHBK = 0x0007,
	KPI = 0x0013,
	END_CODE = 0x0802,
	END_ERR_CODE = 0x8802
};

class KPIMonitor : public Listener
{
public:
	KPIMonitor()
	{
		msgs = boost::assign::map_list_of	
			(0x0007, "СЧБК выдано")
			(0x0008, "Ошибка записи СЧБК")
			(0x800B, "Ошибка записи 14Р732")
			(0x800C, "Ошибка записи квитанций")
			(0x800D, "Ошибка состояния ВЧМ 14Р732")
			(0x800E, "ВЧМ 14Р732 выключены")
			(0x000F, "Конфигурация ВЧМ 14Р732")
			(0x8010, "Ошибка ПУПС 14Р732")
			(0x0011, "Достоверный ПУПС")
			(0x0012, "СЧБК записано")
			(0x0013, "Достоверная КПИ2")
			(0x8014, "Ошибка мажорирования КПИ2")
			(0x803B, "Ошибка считывания конфигурации 14Р732")
			(0x8802, "Ошибка при обработке прерывания")
			(0x0802, "Закончена обработка");
	}
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		if(word_count < 1)
			throw std::exception((boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str().c_str());

		VERDATA::iterator itr = msgs.find(words[0]);//Проверяем результат выполнения директивы
		if(itr == msgs.end())
			throw std::exception((boost::format("Неожиданный ответ от ТППО 0x%X") % words[0]).str().c_str());
		if (words[0] == PUPS)
		{
			pups_flag = true;
			if (word_count < 2)
				throw std::exception("Не передан ПУПС");
			pups = words[1];
			SSignalClass::Instance().toLog(QString("Получен ПУПС %1").arg(pups));
		}
		if (words[0] == KPI)
			kpi_flag = true;
		if (words[0] == SCHBK)
			schbk_flag = true;
		if (words[0] == END_CODE)
		{
			end_flag = true;
			SSignalClass::Instance().toLog(QString("Получен признак конца"));
		}
		if (words[0] == END_ERR_CODE)
			end_flag = true;
		error = (itr->first & 0x8000) != 0;
		m = itr->second;
		if (error)
			err_list << m;
		if(word_count > 2)
		{
			msg_count = words[1];
			crc = words[2];
		}
		has_data = (word_count > 1);

	}
	bool getKPIReceived()
	{
		return kpi_flag;
	}
	void clearKPIReceived()
	{
		kpi_flag = false;
	}
	bool getPUPSReceived()
	{
		return pups_flag;
	}
	bool getSCHBKReceived()
	{
		return schbk_flag;
	}	
	void clearPUPSReceived()
	{
		pups_flag = false;
	}
	void reset_kpi()
	{	
		pups_flag = false;
		kpi_flag = false;
		schbk_flag = false;
		end_flag = false;
		pups = -1;
		err_list.clear();
	}
	bool data_expected()
	{
		return has_data;
	}
	bool has_error()
	{
		return error;
	}
	int get_pups()
	{
		return pups;
	}
	bool get_ended()
	{
		return end_flag;
	}
	QString form_error(const QVariantList& data, unsigned short data_crc)
	{
		QString msg;
		msg = m + "  ";
		Q_FOREACH(QVariant i, data)
		{
			msg += QString(" 0x%1").arg(i.toInt(), 4, 16);
			msg += ", ";
		}
		msg.chop(2);
		if(has_data)
			msg += QString(" полученная от ТПО CRC: 0x%1 рассчитанная по полученным данным CRC: 0x%2").arg(crc, 0, 16).arg(data_crc, 0, 16);
		if(error || (has_data&&(data_crc != crc)))
			throw std::exception(msg.toLocal8Bit());

		return msg;
	}
	QStringList err_list;
private:
	typedef std::map<unsigned short, QString > VERDATA;
	VERDATA msgs;
	QString m;
	bool kpi_flag;
	bool pups_flag;
	bool schbk_flag;
	bool has_data;
	bool end_flag;
	bool error;
	int pups;
	int msg_count;
	unsigned short crc;

	QList<unsigned short> expected_vals;
};


class OmnibusKPI : public QObject
{
	Q_OBJECT
public:
	OmnibusKPI();
	///Ожидание получения КПИ
	bool waitKPI(int timeout = 2000);
	void clearKPIReceived();
	void setPUPS(int _pups);
	void setKPI(QVariantList _kpi);
	void setSCHBK(int _schbk);
	void clearPUPSReceived();
	void reset_kpi();
	void clearMsgsKpi();
	bool getKPIReceived();
	bool getPUPSReceived();
	bool getSCHBKReceived();
	int getPUPS();
	int getSCHBK();
	QVariantList getKPI();
	QVariantList readSubaddrKPI(int subaddr);
private:
	QString op_result;
	OMNIBUSModuleDevice* omnibus_handler;
	bool kpi_received;
	bool pups_flag;
	int pups;
	QVariantList kpi;
	int schbk;
	bool time_ended;
public slots:
	void timer_timeout()
	{
		time_ended = true;
	}
};

