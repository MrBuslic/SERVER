#ifndef IRQLISTENER_HPP
#define IRQLISTENER_HPP

#pragma warning (push, 0) 
#include <cmath>
#include <boost\assign.hpp>
#pragma warning (pop)

#include "BaseListeners.hpp"

/**
 * \class TTPO_Codes
 * \brief Класс хранитель возможных кодов сообщений ТТПО
 */
class TTPO_Codes
{
public:
	//Перечисление кодов сообщений ТТПО
	enum RESPONCES
	{
		SPO_START       = 0x0001,
		CBK_POST        = 0x0002,
		CBK_PDO         = 0x0003,
		OK_CHANGE       = 0x0004,
		CBK_CONFIG      = 0x0005,
		SCHBK_ERR       = 0x8006,
		SCHBK_SUC       = 0x0007,
		SCHBK_732_ERR   = 0x8008,
		INTERRUPT_ERR   = 0x8009,
		INTERRUPT_SUC   = 0x0045,
		ZAPROS0_SUC		= 0x0046,

		CMD_UNDEFINED   = 0x8017,
		CMD_DONE_ERROR  = 0x8019,
		CMD_DONE        = 0x0019,
		OU_WR_ERR       = 0x8020,
		OU_RD_ERR       = 0x8021,
		RAM_WR_ERR      = 0x8022,
		RAM_DATA        = 0x0023,
		MBK02_ERROR     = 0x0024,
		MBK04_ERROR     = 0x0025,
		CONFIG_SET      = 0x0026,
		TEST_DONE       = 0x0027,
		VM_ERROR        = 0x8028,
		MKO_CHNG        = 0x8029,
		OS_MISS         = 0x802A,
		BUP_OFF_ERR     = 0x802B,
		MBK02_OK        = 0x002C,
		R732_OK         = 0x002D,
		ASN_OK          = 0x002E,
		BECH_OK         = 0x002F,
		R733_OK         = 0x0030,
		MBK07_OK        = 0x0031,
		BUP_OK          = 0x0032,
		REQUEST_FINIK   = 0x0033,
		REQUEST_FHV     = 0x0034,
		VM_ON_ERR       = 0x8035,
		VM_OFF_ERR      = 0x8036,

		ERR_CBK_RECONF  = 0x8102,
		CMD_PARAM_ERROR = 0x8400,
		CMD_CRC_ERROR   = 0x8401,
		DATA_CRC_ERROR  = 0x8402,
		MKO_INT_ERROR   = 0x8403,
		MKO_NO_OS_ERROR = 0x8404,
		MKO_LINK_ERROR  = 0x8405,
		MKO_DATA_ERROR  = 0x8406,
		MKO_DEVICE_BUSY = 0x8407,
		INTERNAL_ERROR  = 0x8408,
		MISS_OK_NUMBER  = 0x8409,
	};
public:
	///Список кодов сообщений ТТПО
	static BaseVerifyer::VERDATA msgs; 
};

//Verifyer должен знать <код ответа, "Сообщение о приеме", "количество СД, которые надо прочитать из 5па"
class Verifyer : public BaseVerifyer
{
public:

public:
	/**
	 * \brief Инициализация объекта верификации данных
	 * \param timeout - время ожидания сообщений
	 * \param rec - объект приема данных от ТТПО
	 * \param success_codes - список кодов завершения обработки
	 */
	Verifyer::Verifyer(int time_out, boost::shared_ptr<BaseReciever> rec, const std::set<unsigned int>& success_codes) : BaseVerifyer(time_out, rec, success_codes)
	{
		setAwaitableMsgs(TTPO_Codes::msgs);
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

		if(word_count == 2)
		{
			SetError("Пришло 2 слова. Ошибка ТПО");
			return;
		}

		if ((words[0] != TTPO_Codes::CBK_PDO/*3*/)&&(words[0] != TTPO_Codes::CMD_DONE/*19*/))
			SSignalClass::Instance().toProtocol(QString("%1 0x%2").arg(getMsg(words[0])).arg(words[0], 4, 16, QChar('0')));
	}
};

/**
 * \class Waiter
 * \brief Класс объектов ожидающих определенных сообщений от ТТПО
 */
class Waiter : public BaseWaiter
{
public:
	/**
	 * \brief Инициализация объекта ожидания
	 * \param timeout - время ожидания сообщений
	 */
	explicit Waiter(int timeout) : BaseWaiter(timeout)
	{
	}
	/**
	* \brief Проверка корректности пришедших от ТТПО данных
	* \param timed_out - признак истечения времени ожидания валидных сообщений от ТТПО
	* \param sav - объект сохранения принятых данных в целевом прострастве
	* \return Если данные соответствуют ожидаемым - возвращается true.
	* \remark Если истечет время ожидания сообщений или вернется код ошибки от ТТПО будет сформирована исключительная ситуация.
	*/
	bool Commit(bool timed_out, SAVER& sav) override
	{
		if(!has_data())
		{
			QString msg;
			msg = "Получена ошибка ТПО ";
			Q_FOREACH(QVariant i, get_data())
			{
				msg += QString(" 0x%1").arg(i.toInt(), 0, 16);
				msg += ", ";
			}
			msg.chop(2);

			throw std::exception(((msg + ": " + TTPO_Codes::msgs[get_data()[0].toInt()]).toLocal8Bit().data()));
		}
		return this->BaseWaiter::Commit(timed_out, sav);
	}
};

#endif