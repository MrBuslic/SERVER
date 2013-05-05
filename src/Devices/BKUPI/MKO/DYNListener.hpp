#pragma warning (push, 0)
#include <windows.h>
#pragma warning (pop)

#include "OMNI_abonent.h"

class TPOMessageWaiter : public Listener
{
public:
	/**
	 * \brief Инициализация объекта ожидания
	 * \param timeout - время ожидания сообщений
	 * \param awaitable_code - код ожидаемого сообщения
	 */
	explicit TPOMessageWaiter(int timeout, int awaitable_code) : Listener(timeout), waitSuccess(false), code(awaitable_code)
	{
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

		if (code == words[0])
			waitSuccess = true;
	}
	/**
	 * \brief Функция сброса текущего состояния обработчика.
	 * 
	 * Если обработчик получил и обработал данные от ТТПО, то эти данные удаляются и состояние обработчика приводится к исходному.
	 * return Блокируещее состояние обработчика. Если обработчик блокирует выполнение до получения соответствующего сообщения от ТТПО - true
	 */
	bool clearAll() override
	{
		waitSuccess = false;
		return isBlocker();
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
		if(timed_out && !waitSuccess)
			throw std::exception((boost::format("Ожидаемый ответ %i не получен от ТТПО за заданное время %i") % code % getTimeout()).str().c_str());
		
		if(waitSuccess)
			resetBlocker();

		return waitSuccess;
	}
	bool isSuccessfull()
	{
		return waitSuccess;
	}
private:
	///Признак успешного завершения ожидания
	bool waitSuccess;
	///Код ожидаемого сообщения
	int code;
};
