#ifndef PUPS733LISTENER_HPP
#define PUPS733LISTENER_HPP

#pragma warning (push, 0)
#include <cmath>
#include <boost\assign.hpp>
#pragma warning (pop)

#include "BaseListeners.hpp"
#include "MKPA_MKOSender.hpp"

///Перечисление обрабатываемых кодов сообщений ТТПО при работе с 14Р733
enum PUPS733_MSGS
{
	PUPS		 = 0x0042,
	END_CODE	 = 0x0806,
	END_ERR_CODE = 0x8806
};

/**
 * \class PUPS733Verifyer
 * \brief Обработчик сообщений ТТПО на 16 подадресе при работе с 14Р733
 */
class PUPS733Verifyer : public BaseVerifyer
{
public:
	/**
	 * \brief Инициализация обработчика
	 *
	 * Инициализируется базовый обработчик. Формируется список обрабатываемых сообщений.
	 * \param time_out - время ожидания сообщения от ТТПО
	 * \param rec - соответствующий обработчик данных от ТТПО
	 */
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
	 */
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		if(!isBlocker())
			return;

		this->BaseVerifyer::receive_message(itface, chan, addr, subaddr, word_count, words);

		if (words[0] == PUPS)
		{
			pups_flag = true;
			if (word_count < 2)
				throw std::exception("Не передан ПУПС");

			pups = words[1];
			SSignalClass::Instance().toLog(QString("Получен ПУПС 14Р733 %1").arg(pups),
				ClientMessage::msgDebugLogging);
		}
	}
	/**
	 * \brief Функция сброса текущего состояния обработчика.
	 * 
	 * Если обработчик получил и обработал данные от ТТПО, то эти данные удаляются и состояние обработчика приводится к исходному.
	 * return Блокируещее состояние обработчика. Если обработчик блокирует выполнение до получения соответствующего сообщения от ТТПО - true
	 */
	bool clearAll()
	{	
		pups_flag = false;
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
		return this->BaseVerifyer::Commit(timed_out, sav);
	}
	
private:
	///Признак наличия ПУПС в данных
	bool pups_flag;
	///Значение ПУПС
	int pups;
};

#endif