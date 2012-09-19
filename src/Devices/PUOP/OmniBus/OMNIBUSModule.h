#pragma once

#include "OMNIBUSModuleDevice.h"

#pragma warning (push, 0)
#include "common.h"
#include <QApplication>
#pragma warning (pop)

class HWModule;
class MApplication;

class protocol_listener: public QObject, public Listener
{
	Q_OBJECT
public:
	virtual ~protocol_listener(){}
	virtual void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words);
signals:
	void toProtocol(QString message);
};

enum DIRECTIVE_CODES
{
	PRERYV = 0x01,
	VKL_MBK02 = 0x07,
	VKL_14P732 = 0x08,
	VKL_MBK04 = 0x09,
	VKL_BECH = 0x0A,
	VKL_14P733 = 0x0B,
	VKL_MBK07 = 0x0C,
	VKL_LKA05 = 0x0D,
	VKL_ASN = 0x0F,
	VKL_AFS = 0x10,
	SEND_MKO = 0x2D,
	VKL_VM1 = 0x23,
	VKL_VM2 = 0x24,
	VKL_VM3 = 0x25,
	VKL_VM4 = 0x26,
	VYKL_VM1 = 0x27,
	VYKL_VM2 = 0x28,
	VYKL_VM3 = 0x29,
	VYKL_VM4 = 0x2A,
	MKO_VED_0 = 0x2B,
	MKO_VED_1 = 0x2C,
	ZAPROS_0 = 0x38,
	CBK_RECONFIG = 0xFE
};

class OMNIBUSModule : public QObject, public Dereferencer<OMNIBUSModuleDevice>
{
	Q_OBJECT
	typedef bool (OMNIBUSModuleDevice::*CMD_EXECUTOR)(CHANNELS, int, int, const QList<QVariant>&);
	typedef bool (OMNIBUSModule::*SELF_EXECUTOR)(CHANNELS, int, int, const QList<QVariant>&);

	typedef QMap<QString, CMD_EXECUTOR> OMNI_COMMAND;
	typedef QMap<QString, SELF_EXECUTOR> TPO_COMMAND;
	///код директивы - время ожидания
	typedef std::pair<DIRECTIVE_CODES, int> DIRECTIVE_PAIR;
	///имя директивы - параметры
	typedef QMap<QString, DIRECTIVE_PAIR> CBK_DIRECTIVE;

private:
	OMNIBUSModule();

	template<typename F>
	void ExecuteCmd(F func, int A, bool tpo);
	void Apply_commandImpl(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_);
	void SendDirImpl(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout);
	
	friend struct Loki::CreateUsingNew<OMNIBUSModule>;

private:
	OMNI_COMMAND commands;
	TPO_COMMAND tpo_commands;
	bool waiting_messages;
	QString op_result;
	QTimer wait_timer;
	bool time_ended;
	CBK_DIRECTIVE directives;
	CHANNELS outChannel;
	commonLib::MonAppl monitor;
	///Выдача команды через ТПО. Объединяет все команды МКО, выдающиеся через ТПО
	bool TransferCommand(CHANNELS chan, const QList<QVariant>* SDN, unsigned short command[], int wait_time = 3000);
	int FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, unsigned short param, unsigned short res[]);
	HANDLE dataReceivedMutex;
	boost::shared_ptr<Verifyer> verifyer(OMNIBUSModuleDevice::PORTS _port)
	{
		return (**this)->getDefaultListener<Verifyer>(_port);
	}
public slots:
	void dataReceivedSlot(int subaddr);
	void on_timer_timeout()
	{
		time_ended = true;
	}
public:
	static QString getNamePrefix()
	{
		return "OmniBusBox";
	}
	bool wait_event(int wait_time);
	const commonLib::MonAppl* get_Monitor() const
	{
		return &monitor;
	}

	void set_waiting_messages(bool _flag)
	{
		waiting_messages = _flag;
	}
	bool get_waiting_messages()
	{
		return waiting_messages;
	}
	void RenewDevices();
	bool selfTest(const QString& device);
	/*!
	 * \brief Подключение к монитору шины
	 * \param param - Строка подключения к монитору шины
	 * \return TRUE - если подключение успешно
	 */
	bool Init(const QString& param);
	/*!
	 * \brief Выполнение команды из списка команд (см. Прил 4)
	 * \param IMYA - имя команды
	 * \param SDN_ZNACHENIEN_ - параметры команды
	 * \param tpo - флаг, true значение которого определяет способ выполнения команды через ТТПО
	 */
	void ExecuteFromList(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool tpo);
	/*!
	 * \brief Выполнение одной из базовых команд протокола МКО (ЗАПАБ, ЧТАБ, команды режима Ф4)
	 * \param IMYA - имя команды
	 * \param A - адрес целевого абонента
	 * \param P_A - подадрес целевого абонента
	 * \param SDN_ - слова данных для передачи абоненту
	 * \Функция кидает исключения в случае ошибок
	 */
	void Apply_command(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_);
	/*!
	 * \brief Выдача директив ТТПО
	 * \param SKN_ - командные слова данных
	 * \param SDN_ - данные директивы
	 * \param _timeout - время ожидания ответа
	 */
	void SendDir(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout);
	/*!
	 * \brief Выдача коротких директив ТТПО по управлению включением/выключением/конфигурацией устройств БКУПИ
	 * \param IMYA - имя директивы
	 * \param konf - параметр директивы
	 */
	void send_directive(const QString& IMYA, const QList<QVariant>& konf);
	/*!
	 * \brief Выдача запроса на начало или получение данных теста БТПО ЦБК
	 * \param type - 0 - требование запуска теста
	 * \param n_test - 1 - номер теста БТПО
	 */
	void BTPOTest(int type, int n_test);//todo Переделать параметр type в enum
	/*!
	 * \brief Выдача сформированной команды в формате протокола МКО через взаимодействие с ТТПО
	 * \param cmd - сформированное командное слово
	 * \param SDN - слова данных
	 */
	void SendKsSdTPO(int cmd, const QList<QVariant>& SDN);
	///Запись в абонент через ТПО
	bool WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN);
	///Чтение из абонента через ТПО
	bool ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN_);
	///Выдача команды Ф4 через ТПО
	bool F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);
#ifdef TEST_ENV
	static bool selfTest_res;
	static bool send_command_res;
	static bool send_command_res_SD;
	static bool Apply_command_res;
	static bool hasTPOConnected_res;
#endif

};
SINGLETON_DEF(OMNIBUSModule);