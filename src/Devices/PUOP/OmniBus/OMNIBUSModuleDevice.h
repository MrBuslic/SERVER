#ifndef OMNIBUSMODDEV_H
#define OMNIBUSMODDEV_H



#include "CRC/CrcUnit.h"

#include "omnibus_lib\omnibus.h"
#include "foimodule.h"

#pragma warning (push, 1)
#include <boost/format.hpp>
#include <boost/smart_ptr.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

#include <boost/assign.hpp>
#include <boost/assign/list_of.hpp>

#include <map>
#pragma warning (pop)

namespace bl = boost::lambda;

using std::make_pair;

class MApplication;

class Waiter : public Listener
{
public:
	Waiter(){}
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words);
	bool getGotSmthng()
	{
		return got_smthng;
	}
	void clearGotSmthng()
	{
		got_smthng = false;
	}
	bool getHasError()
	{
		return has_error;
	}
	void clearHasError()
	{
		has_error = false;
	}
	void setCode(int _code)
	{
		code = _code;
	}
private:
	bool got_smthng;
	bool has_error;
	int code;
};

//Verifyer должен знать <код ответа, "Сообщение о приеме", "количество СД, которые надо прочитать из 5па"
class Verifyer : public Listener
{
public:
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
		INTERRUPT_SUC   = 0x000A,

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
	Verifyer();

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words);
	bool data_expected()
	{
		return has_data;
	}
	int msgs_expected()
	{
		return msg_count;
	}
	QString form_error(const QVariantList& data, unsigned short data_crc)
	{
		QString msg;
		msg = m + "  ";
		Q_FOREACH(QVariant i, data)
		{
			msg += QString(" 0x%1").arg(i.toInt(), 0, 16);
			msg += ", ";
		}
		msg.chop(2);
		if(has_data && has_crc)
			msg += QString(" полученная от ТПО CRC: 0x%1 рассчитанная по полученным данным CRC: 0x%2").arg(crc, 0, 16).arg(data_crc, 0, 16);
		if(error || (has_data&&has_crc&&(data_crc != crc)))
			throw std::exception(msg.toLocal8Bit());

		return msg;
	}
	void set_command_flag(bool _flag)
	{
		command_flag = _flag;
	}
	bool getSpoStarted()
	{
		return spo_started;
	}
	void clearSpoStarted()
	{
		spo_started = false;
	}
	bool getInterrupt()
	{
		return interrupt_received;
	}
	void clearInterrupt()
	{
		interrupt_received = false;
	}
	bool getCBKConfig()
	{
		return cbk_config;
	}
	void clearCBKConfig()
	{
		cbk_config = false;
	}
	bool getGotSmthng()
	{
		return got_smthng;
	}
	void clearGotSmthng()
	{
		got_smthng = false;
	}
	void clearAll()
	{
		spo_started = false;
		interrupt_received = false;
		cbk_config = false;
		got_smthng = false;
		has_crc = false;
	}
private:
	typedef std::map<unsigned short, QString > VERDATA;
	VERDATA msgs;
	int exp_cmd;
	QString m;
	bool has_data;
	bool error;
	int msg_count;
	unsigned short crc;
	bool has_crc;
	bool command_flag;
	bool spo_started;
	bool interrupt_received;
	bool cbk_config;
	bool got_smthng;
};
class Reciever : public Listener
{
public:
	Reciever(){}
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		msgs_received+=1;
		words_received+=word_count*2;
		//data_crc = CalcCrc16(words, 2*word_count);
		std::copy(words, words + word_count, std::back_inserter(data));
	}
	const QVariantList& get_data() const
	{
		return data;
	}
	void clear_counter()
	{
		data.clear();
		msgs_received = 0;
		words_received = 0;
	}
	int get_msgs_received()
	{
		return msgs_received;
	}
	unsigned short data_crc()
	{
		boost::scoped_array<unsigned short> tmp_words(new unsigned short[data.count()]);
		for (int i=0; i<data.count(); i++)
			tmp_words[i] = data[i].toUInt();
		return CalcCrc16(tmp_words.get(), 2*data.count());
	}
private:
	QVariantList data;
	int msgs_received;
	int words_received;
};


class OMNIBUSModuleDevice : public QObject, public HWDevice, public OMNIBUS_INTERFACE
{
	Q_OBJECT
public:
	enum PORTS
	{
		COMMAND_OUT = 1,
		COMMAND_PARAMS = 2,
		DYN_STOP = 4,
		DYN_DATA = 5,
		R732_RESP = 6,
		R732_RESP_DATA = 7,
		SCHBK = 8,
		RESPONSE = 16,
		RESPONSE_DATA = 17
	};
	enum CMDS
	{
		INTERRUPT = 0x01,
		WRITE_AB = 0x03,
		READ_AB  = 0x04,
		MBK2_ON  = 0x07,
		R732_ON  = 0x08,
		MBK4_ON  = 0x09,
		BECH_ON  = 0x0A,
		R733_ON  = 0x0B,
		MBK7_ON  = 0x0C,
		LKA5_ON  = 0x0D,

		ASN_ON   = 0x0F,

		BTPO_TEST = 0x17,

		SEND_CMD  = 0x2D,
		READ_OK	  = 0x30

	};
	static const CHANNELS def_channel = CHANNEL_2;

public:
	static const int MKPA_ADDRESS = 1;

	OMNIBUSModuleDevice(char* _corenum);

	bool self_test();
	///Непосредственная запись в абонент
	bool WriteToAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN);
	///Непосредственное чтение из абонента
	bool ReadFromAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN_);
	///Непосредственная выдача команды Ф4
	bool F4Command(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);
	///Запись в абонент через ТПО
	bool WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN);
	///Чтение из абонента через ТПО
	bool ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN_);
	///Выдача команды Ф4 через ТПО
	bool F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);
	///Тестирование ЦБК с помощью БТПО
	bool BTPOTest(CHANNELS chan, int type, int n_test, const QList<QVariant>& SDN_);
	///Выдача директивы для ЦБК
	bool sendTPODirective(CHANNELS chan, int code, int timeout, const QList<QVariant>& SDN_);
	bool readOK(CHANNELS chan, int code, int timeout, const QList<QVariant>& SDN_);
	///Выдача директивы с указанием готовых слов для 1-го и 2-го подадресов МКПА
	bool SendDir(CHANNELS chan, const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout = 3000);
	///Непосредственная выдача команды KS с данными SDN_
	bool SendKsSd(CHANNELS chan, int KS, const QList<QVariant>& SDN_);
	///Выдача команды с указанием КС и СД
	bool SendKsSdTPO(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_);


	bool wait_for_messages(int sub_adr, int wait_time = 3000, bool only_errors = false, int _code = -1);

	///Анализ на признак Ф4
	bool f4_flag(const QString& cmd, F4_COMMAND& f4_code);
	///Ожидане запуска СПО ЦБК
	bool waitSPO(CHANNELS chan = def_channel);
	bool waitIRQ(int n, int timeout = 3000);
	bool get_exchange_flag();
	bool hasTPOConnected(CHANNELS chan = def_channel) const;
	
	const QVariantList& Data_Received() const;
	///Установка целевого канала
	void setTargetChannel(CHANNELS _chan);
	void clear_default_listeners();
	void setSelectedChannel(CHANNELS _chan);
	void set_os(int _os);
	void set_exchange_flag(bool _flag);

	void setLineC(bool _line);
	void setDeviationC(bool _dev);
	void ForceController(CHANNELS chan);
	void ForceAbonent(CHANNELS chan);

	void set_waiting_messages(bool _flag)
	{
		waiting_messages = _flag;
	}
	bool get_waiting_messages()
	{
		return waiting_messages;
	}
	void setVoltage(int voltage);

	CHANNELS getSourceChannel();
	CHANNELS getSelectedChannel();

	int FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, unsigned short param, unsigned short res[]);
	int get_os();
	int get_cwd();

	OMNI_Abonent* getDefaultAbonent(CHANNELS chan) const;
	OMNI_Abonent* addDefaultAbonent(CHANNELS chan = def_channel);

	template <class T>
	boost::shared_ptr<T> getDefaultListener(int sub_adr) const
	{
		DLIST::const_iterator itr = default_listeners.find(sub_adr);
		if(itr == default_listeners.end())
			throw std::exception("На данном подадресе данные не ожидаются");
		boost::shared_ptr<T> t_obj = boost::shared_dynamic_cast<T,Listener>(itr->second);
		if (t_obj == boost::shared_ptr<T>())
			throw std::exception("Обработчик не задан");
		return t_obj;
	}

	template <class T>
	void addDefaultListener(CHANNELS chan, int sub_addr)
	{
		OMNI_Abonent* abonent = getDefaultAbonent(chan);
		if(!abonent)
			return;

		if(default_listeners.find(sub_addr) == default_listeners.end())
			default_listeners[sub_addr] = new T;
		abonent->add_listener(sub_addr, default_listeners[sub_addr]);
	}

private:
	///Выдача команды через ТПО. Объединяет все команды МКО, выдающиеся через ТПО
	bool TransferCommand(CHANNELS chan, const QList<QVariant>* SDN, unsigned short command[], int wait_time = 3000);
	CHANNELS getTargetChannel();
	//в случае непосредственной выдачи эти каналы совпадают, но для выдачи через тпо могут отличаться
	///Установка канала для выдачи информации
	void setSourceChannel(CHANNELS _chan);

	
private:
	QString op_result;

	bool exchange_flag;

	bool reserve_chan;
	bool dev_flag;
	bool time_ended;

	int exchange_OS;
	int last_cwd;

	bool waiting_messages;

	CHANNELS target_chan;
	CHANNELS source_chan;
	CHANNELS selected_chan;

	typedef std::map<QString, F4_COMMAND> FCOMMNADS;
	FCOMMNADS f4_commands;

	typedef std::map<int, boost::shared_ptr<Listener> > DLIST;
	DLIST default_listeners;

	QVariantList val;

	QMutex time_mutex;

	boost::shared_ptr<Waiter> waiter;
public slots:
	void timer_timeout()
	{
		time_ended = true;
	}

#ifdef TEST_ENV
public:
	///Непосредственная запись в абонент
	static bool WriteToAbonent_res;
	///Непосредственное чтение из абонента
	static bool ReadFromAbonent_res;
	///Непосредственная выдача команды Ф4
	static bool Execute_Command_res;
	///Запись в абонент через ТПО
	static bool WriteToAbonentAsAbonent_res;
	///Чтение из абонента через ТПО
	static bool ReadFromAbonentAsAbonent_res;
	///Выдача команды Ф4 через ТПО
	static bool Execute_CommandAsAbonent_res;
	///Тестирование ЦБК с помощью БТПО
	static bool BTPOTest_res;
	///Выдача директивы для ЦБК
	static bool sendTPODirective_res;
	///Выдача директивы с указанием готовых слов для 1-го и 2-го подадресов МКПА
	static bool SendDir_res;
	///Непосредственная выдача команды KS с данными SDN_
	static bool SendNep_res;
	///Анализ на признак Ф4
	static bool has_command_res;
	///Ожидание запуска СПО ЦБК
	static bool waitSPO_res;
	///Выдача команды с указанием КС и СД
	static bool TransCommand_res;
	static bool hasTPOConnected_res;
	static QVariantList test_val;
	static int last_cwd_res;
	static int test_exchange_os;
	class error
	{
	public:
		error(){}
		virtual void run() = 0;
	};
	static error* err;
	class noError : public OMNIBUSModuleDevice::error
	{
	public:
		noError(){}
		void run(){}
	};
	class throwError : public OMNIBUSModuleDevice::error
	{
	public:
		throwError(){}
		void run()
		{
			throw std::exception("тест");
		}
	};
#endif
};


#endif