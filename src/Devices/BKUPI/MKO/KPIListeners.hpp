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
	/**
	 * \brief Инициализация верификатора сообщений от ТТПО при работе с 14Р732
	 * \param timeout - время ожидания сообщений
	 * \param rec - объект приема данных от ТТПО
	 */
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

	/**
	 * \brief Функция обработки поступивших данных от ТТПО
	 * \param itface - указатель на объект управления устройством OMNIBus Box
	 * \param chan - номер канала МКО, по которому осуществляется передача
	 * \param addr - адрес, на который поступили данные
	 * \param subaddr - подадрес, на который поступили данные
	 * \param word_count - количество слов поступивших данных
	 * \param words - поступившие слова данных
	 * 
	 * Полученные данные предварительно обрабатываются и записываются во временный буфер.
	 * \remark При получении сообщений не входящих в список ожидаемых или при несравнении контрольных сумм сообщений формируются исключительные ситуации.
	 */
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		if(!isBlocker())
			return;

		this->BaseVerifyer::receive_message(itface, chan, addr, subaddr, word_count, words);

		if (words[0] == PUPS)
		{
			pups_flag = true;
			if (word_count < 2)//todo Роману переделать, чтобы ПУПС приходил в 7й подадрес
				throw std::exception("Не передан ПУПС");

			pups = words[1];
			SSignalClass::Instance().toLog(QString("Получен ПУПС %1").arg(pups), ClientMessage::msgDebugLogging);
		}
		
		if(words[0] == SCHBK)
			schbk_flag = true;
	}

	/**
	 * \brief Функция сброса текущего состояния верификатора.
	 * 
	 * Если верификатор получил и обработал данные от ТТПО, то эти данные удаляются и состояние верификатора приводится к исходному.
	 * return Блокируещее состояние обработчика. Если верификатор блокирует выполнение до получения соответствующего сообщения от ТТПО - true
	 */
	bool clearAll()
	{	
		pups_flag = false;
		schbk_flag = false;
		pups = -1;

		return this->BaseVerifyer::clearAll();
	}

	/**
	* \brief Проверка корректности пришедших от ТТПО данных
	* \param timed_out - признак истечения времени ожидания валидных сообщений от ТТПО
	* \param sav - объект сохранения принятых данных в целевом прострастве
	* \return Если данные соответствуют ожидаемым - возвращается true.
	* \remark Если истечет время ожидания сообщений или вернется код ошибки от ТТПО будет сформирована исключительная ситуация.
	 */
	bool Commit(bool timed_out, SAVER* sav)
	{
		if(pups_flag)
			sav->setPUPS(pups);

		if(schbk_flag)
			sav->setSCHBKFlag();
		
		return this->BaseVerifyer::Commit(timed_out, sav);
	}
	
private:
	//Признак наличия ПУПС
	bool pups_flag;
	///Признак наличия СЧБК
	bool schbk_flag;
	///Значение принятого ПУПС
	int pups;
};

#endif