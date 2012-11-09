#ifndef PUPS733LISTENER_HPP
#define PUPS733LISTENER_HPP

#pragma warning (push, 0)
#include <cmath>
#include <boost\assign.hpp>
#pragma warning (pop)

#include "BaseListeners.hpp"
#include "MKPA_MKOSender.hpp"

enum PUPS733_MSGS
{
	PUPS = 0x0011,
	END_CODE = 0x0806,
	END_ERR_CODE = 0x8806
};

class PUPS733Verifyer : public BaseVerifyer
{
public:
	PUPS733Verifyer(int time_out, boost::shared_ptr<BaseReciever> rec) : BaseVerifyer(time_out, rec, boost::assign::list_of(END_CODE)), pups_flag(false)
	{
		setAwaitableMsgs(boost::assign::map_list_of	
													(0x803C, "Ошибка считывания конфигурации 14Р733")
													(0x803D, "Ошибка сброса ПУПС 14Р733")
													(0x803E, "Неправильная конфигурация 14Р733")
													(0x003F, "Передача конфигурации ВЧМ 14Р733")
													(0x8040, "Ошибка в конфигурации ВЧМ 14Р733")
													(0x8041, "Ошибка в состоянии ПУПС 14Р733")
													(0x0042, "Достоверный ПУПС 14Р733")
													(0x8043, "Ошибка считывания состояния УПИ 14Р733")
													(0x0044, "Передаются данные состояния УПИ 14Р733")
													(0x8806, "Ошибка при обработке прерывания")
													(0x0806, "Закончена обработка"));
	}

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		this->BaseVerifyer::receive_message(itface, chan, addr, subaddr, word_count, words);

		if (words[0] == PUPS)
		{
			pups_flag = true;
			if (word_count < 2)
				throw std::exception("Не передан ПУПС");

			pups = words[1];
			SSignalClass::Instance().toLog(QString("Получен ПУПС 14Р733 %1").arg(pups));
		}
	}

	bool clearAll()
	{	
		pups_flag = false;
		pups = -1;

		return this->BaseVerifyer::clearAll();
	}

	bool Commit(bool timed_out, SAVER& sav)
	{
		if(pups_flag)
			sav.setPUPS(pups);
		return this->BaseVerifyer::Commit(timed_out, sav);
	}
	
private:
	bool pups_flag;
	int pups;
};

#endif