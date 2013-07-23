#ifndef BASELISTEBERS_HPP
#define BASELISTEBERS_HPP

#include "OMNI_abonent.h"
#include "MKPA_MKOSender.hpp"

/**
*	\class TimeoutException
*	\brief Ошибка окончания времени ожидания
*/
class TimeoutException : public std::exception
{
public:
	/**
	*	\brief Конструктор класса TimeoutException
	*	\param msg - текст сообщения
	*/
	TimeoutException(const char* msg) : std::exception(msg){}
};


/**
 * \class BaseWaiter
 * \brief Базовый класс для классов ожидающих определенные данные на подадресе
 */
class BaseWaiter : public Listener
{
public:
	/**
	 * \brief Инициализация объекта ожидания
	 * \param timeout - время ожидания сообщений
	 */
	explicit BaseWaiter(int timeout) : Listener(timeout)
	{
	}
	///Удаление объекта ожидания
	virtual ~BaseWaiter(){}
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
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) throw()
	{
		if(!isBlocker())
			return;
		
		std::copy(words, words + word_count, std::back_inserter(data));
	}

	/**
	 * \brief Функция сброса текущего состояния обработчика.
	 * 
	 * Если обработчик получил и обработал данные от ТТПО, то эти данные удаляются и состояние обработчика приводится к исходному.
	 * return Блокируещее состояние обработчика. Если обработчик блокирует выполнение до получения соответствующего сообщения от ТТПО - true
	 */
	bool clearAll() override
	{
		data.clear();

		return isBlocker();
	}
	/**
	* \brief Проверка корректности пришедших от ТТПО данных
	* \param timed_out - признак истечения времени ожидания валидных сообщений от ТТПО
	* \param sav - объект сохранения принятых данных в целевом прострастве
	* \return Если данные соответствуют ожидаемым - возвращается true.
	* \remark Если истечет время ожидания сообщений или вернется код ошибки от ТТПО будет сформирована исключительная ситуация.
	*/
	virtual bool Commit(bool timed_out, SAVER* sav) override
	{
		if(timed_out)
			resetBlocker();

		return !isBlocker();
	}
	/**
	 * \brief Получение данных, принятых от ТТПО
	 * \return массив полученных данных
	 */
	const QVariantList& get_data() const
	{
		return data;
	}
	/**
	 * \brief Определение наличия данных от ТТПО
	 * \return екгу - true - если данные были получены.
	 */
	bool has_data()
	{
		return !data.empty();
	}

private:
	///Полученные данные
	QVariantList data;
};

/**
 * \class BaseReciever
 * \brief Базовый класс объектов получателей данных от ТТПО
 */
class BaseReciever : public BaseWaiter
{
public:
	/**
	 * \brief Инициализация объекта приема данных
	 * \param timeout - время ожидания сообщений
	 */
	explicit BaseReciever(int timeout) : BaseWaiter(timeout)
	{
	}
	///Удаление объекта приема данных
	virtual ~BaseReciever(){}

	///Функция расчета контрольной суммы принятых данных
	unsigned short data_crc(int _byte_count) const
	{
		const QVariantList& data = get_data();
		boost::scoped_array<unsigned short> tmp_words(new unsigned short[data.count()]);
		
		for (int i=0; i<data.count(); i++)
			tmp_words[i] = data[i].toUInt();
		
		return CalcCrc16(tmp_words.get(), _byte_count);
	}
};


/**
 * \class BaseVerifyer
 * \brief Базовый класс для объктов проверки корректности принятых от ТТПО данных
 */
class BaseVerifyer : public Listener
{
public:
	///Тип ожидаемых сообщений о ТТПО
	typedef std::map<unsigned short, QString > VERDATA;
	///Тип ожидаемых сообщений завершения ожидания
	typedef std::set<unsigned int> VER_SUCCESS;
	/**
	 * \brief Инициализация объекта верификации данных
	 * \param timeout - время ожидания сообщений
	 * \param rec - объект приема данных от ТТПО
	 * \param success_codes - список кодов завершения обработки
	 */
	BaseVerifyer::BaseVerifyer(int time_out, boost::shared_ptr<BaseReciever> rec, const VER_SUCCESS& success_codes) : Listener(time_out),
																																 reciever(rec), 
																																 error(false), 
																																 success(false)
	{
		success_results = success_codes;
	}
	///Удаление объекта верификации
	virtual ~BaseVerifyer(){}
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
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) throw()
	{
		if(word_count < 1)
		{
			err_msg = (boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str();
			return;
		}
		/*
		VERDATA::iterator itr = msgs.find(words[0]);//Проверяем результат выполнения директивы
		if(itr == msgs.end())
		{
			err_msg = (boost::format("Неожиданный ответ от ТППО 0x%X") % words[0]).str().c_str();
			return;
		}
		*/
		if (success_results.find(words[0]) != success_results.end())
		{
			if(word_count == 3)
			{
				crc = words[2];
				byte_count = words[1];
			}
			success = true;
		}
		error   = words[0];
	}
	/**
	 * \brief Функция сброса текущего состояния верификатора.
	 * 
	 * Если верификатор получил и обработал данные от ТТПО, то эти данные удаляются и состояние верификатора приводится к исходному.
	 * return Блокируещее состояние обработчика. Если верификатор блокирует выполнение до получения соответствующего сообщения от ТТПО - true
	 */
	bool clearAll()
	{
		success = false;
		error = 0;
		crc = -1;
		err_msg.clear();

		return this->Listener::isBlocker();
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
		if(!err_msg.empty())
			throw std::exception(err_msg.c_str());

		if(timed_out)
			throw TimeoutException((boost::format("Истекло время ожидания %i мс") % getTimeout()).str().c_str());
		
		if((error & 0x8000) != 0)
			throw std::exception(msgs[error].toLocal8Bit());

		if(crc >=0 && crc != get_Reciever()->data_crc(byte_count))
			throw std::exception((boost::format("Несравнение контрольных сумм: ожидалось %i принято %i") % crc % get_Reciever()->data_crc(byte_count)).str().c_str());

		if(success)
		{
			sav->SetMKOBuf(reciever->get_data());
			resetBlocker();
			reciever->resetBlocker();
			success = false;
			//if(msgs.find(error) != msgs.end())
			//	SSignalClass::Instance().toProtocol((boost::format(msgs[error].toLocal8Bit()).str().c_str()));

			return true;
		}

		return success;
	}
	/**
	 * \brief Функция задания ожидаемых сообщений
	 * \param in_msgs - список ожидаемых сообщений
	 */
	void setAwaitableMsgs(const VERDATA& in_msgs)
	{
		msgs = in_msgs;
	}
	/**
	 * \brief Функция задания ожидаемых кодов завершения
	 * \param in_msgs - список ожидаемых сообщений
	 */
	void setSuccessCodes(const VER_SUCCESS& in_msgs)
	{
		success_results = in_msgs;
	}

	VER_SUCCESS getSuccessCodes()
	{
		return success_results;
	}
	///Получение связанного с верификатором приемника сообщений от ТТПО
	boost::shared_ptr<BaseReciever>& get_Reciever()
	{
		return reciever;
	}
protected:
	/**
	 * \brief Получение строки состояния, соответствующей принятому сообщению ТТПО
	 * \param Код полученного сообщения
	 * \return Строка соответствующего состояния верификатора
	 */
	QString getMsg(int code)
	{
		if(msgs.find(code) == msgs.end())
			//throw std::exception((boost::format("Пришло очередное новое сообщение от ТТПО %i") % code).str().c_str());
			return "Неожидаемый ответ от ТТПО";

		return msgs[code];//Используется там, где уже бросится Exception если нет такого кода
	}
	/**
	 * Установить состояние ошибки верификации
	 */
	void SetError(const std::string& err)
	{
		err_msg = err;
	}
private:
	///Сообщение об ошибки верификатора
	std::string err_msg;
	///Список ожидаемых сообщений от ТТПО
	VERDATA msgs;
	///Признак успешной верификации данных
	bool success;
	///Код ошибки
	unsigned short error;
	///Связанный с верификатором приемник данных от ТТПО
	boost::shared_ptr<BaseReciever> reciever;
	///Список ожидаемых кодов завершения
	VER_SUCCESS success_results;
	int crc;
	int byte_count;
};

#endif