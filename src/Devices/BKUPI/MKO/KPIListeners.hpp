#ifndef KPILISTENERS_HPP
#define KPILISTENERS_HPP

#pragma warning (push, 0) 
#include <cmath>
#include <boost\assign.hpp>
#pragma warning (pop)

#include "BaseListeners.hpp"
#include "MKPA_MKOSender.hpp"

enum KPI_MSGS
{
	PUPS = 0x0011,
	SCHBK = 0x0007,
	KPI = 0x0013,
	END_CODE = 0x0802,
	END_ERR_CODE = 0x8802
};

class KPIVerifyer : public BaseVerifyer
{
public:
	KPIVerifyer(int time_out, boost::shared_ptr<BaseReciever> rec) : BaseVerifyer(time_out, rec, boost::assign::list_of(END_CODE)), pups_flag(false), schbk_flag(false)
	{
		setAwaitableMsgs(boost::assign::map_list_of	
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
													(0x0802, "Закончена обработка"));
	}

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		this->BaseVerifyer::receive_message(itface, chan, addr, subaddr, word_count, words);

		if (words[0] == PUPS)
		{
			pups_flag = true;
			if (word_count < 2)//todo Роману переделать, чтобы ПУПС приходил в 7й подадрес
				throw std::exception("Не передан ПУПС");

			pups = words[1];
			SSignalClass::Instance().toLog(QString("Получен ПУПС %1").arg(pups));
		}
		
		if(words[0] == SCHBK)
			schbk_flag = true;
	}

	bool clearAll()
	{	
		pups_flag = false;
		schbk_flag = false;
		pups = -1;

		return this->BaseVerifyer::clearAll();
	}

	bool Commit(bool timed_out, SAVER& sav)
	{
		if(pups_flag)
			sav.setPUPS(pups);

		if(schbk_flag)
			sav.setSCHBKFlag();
		
		return this->BaseVerifyer::Commit(timed_out, sav);
	}
	
private:
	bool pups_flag;
	bool schbk_flag;
	int pups;
};

#endif