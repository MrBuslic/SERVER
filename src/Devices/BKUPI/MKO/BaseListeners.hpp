#ifndef BASELISTEBERS_HPP
#define BASELISTEBERS_HPP

#include "OMNI_abonent.h"
#include "MKPA_MKOSender.hpp"

class BaseWaiter : public Listener
{
public:
	explicit BaseWaiter(int timeout) : Listener(timeout)
	{
	}
	
	virtual ~BaseWaiter(){}

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) throw()
	{
		if(!isBlocker())
			return;
		
		std::copy(words, words + word_count, std::back_inserter(data));
	}

	bool clearAll() override
	{
		data.clear();

		return isBlocker();
	}

	virtual bool Commit(bool timed_out, SAVER& sav) override
	{
		if(timed_out)
			resetBlocker();

		return !isBlocker();
	}

	const QVariantList& get_data() const
	{
		return data;
	}

	bool has_data()
	{
		return data.empty();
	}

private:
	QVariantList data;
};

class BaseReciever : public BaseWaiter
{
public:
	explicit BaseReciever(int timeout) : BaseWaiter(timeout)
	{
	}
	
	virtual ~BaseReciever(){}

	unsigned short data_crc() const
	{
		const QVariantList& data = get_data();
		boost::scoped_array<unsigned short> tmp_words(new unsigned short[data.count()]);
		
		for (int i=0; i<data.count(); i++)
			tmp_words[i] = data[i].toUInt();
		
		return CalcCrc16(tmp_words.get(), 2*data.count());
	}
};


//Verifyer должен знать <код ответа, "Сообщение о приеме", "количество СД, которые надо прочитать из 5па"
class BaseVerifyer : public Listener
{
public:
	typedef std::map<unsigned short, QString > VERDATA;
	typedef std::set<unsigned int> VER_SUCCESS;
	BaseVerifyer::BaseVerifyer(int time_out, boost::shared_ptr<BaseReciever> rec, const VER_SUCCESS& success_codes) : Listener(time_out),
																																 reciever(rec), 
																																 error(false), 
																																 success(false)
	{
		success_results = success_codes;
	}

	virtual ~BaseVerifyer(){}

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) throw()
	{
		if(!isBlocker())
			return;

		if(word_count < 1)
		{
			err_msg = (boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str();
			return;
		}

		VERDATA::iterator itr = msgs.find(words[0]);//Проверяем результат выполнения директивы
		if(itr == msgs.end())
		{
			err_msg = (boost::format("Неожиданный ответ от ТППО 0x%X") % words[0]).str().c_str();
			return;
		}

		if(word_count == 3 && words[2] != get_Reciever()->data_crc())
		{
			err_msg = (boost::format("Несравнение контрольных сумм: ожидалось %i принято %i") % words[2] % get_Reciever()->data_crc()).str().c_str();
			return;
		}

		success = (success_results.find(words[0]) != success_results.end());
		error   = words[0];
	}

	bool clearAll()
	{
		success = false;
		error = 0;
		err_msg.clear();

		return this->Listener::isBlocker();
	}

	bool Commit(bool timed_out, SAVER& sav)
	{
		if(!err_msg.empty())
			throw std::exception(err_msg.c_str());

		if(timed_out)
			throw std::exception((boost::format("Истекло время ожидания %i мс") % getTimeout()).str().c_str());
		
		if((error & 0x8000) != 0)
			throw std::exception(msgs[error].toLocal8Bit());

		if(success)
		{
			sav.SetMKOBuf(reciever->get_data());
			resetBlocker();
			reciever->resetBlocker();
			success = false;
			SSignalClass::Instance().toProtocol((boost::format(msgs[error].toLocal8Bit()).str().c_str()));

			return true;
		}

		return success;
	}

	void setAwaitableMsgs(const VERDATA& in_msgs)
	{
		msgs = in_msgs;
	}
	void setSuccessCodes(const VER_SUCCESS& in_msgs)
	{
		success_results = in_msgs;
	}
	boost::shared_ptr<BaseReciever>& get_Reciever()
	{
		return reciever;
	}
protected:
	QString getMsg(int code)
	{
		if(msgs.find(code) == msgs.end())
			throw std::exception((boost::format("Пришло очередное новое сообщение от ТТПО %i") % code).str().c_str());

		return msgs[code];//Используется там, где уже бросится Exception если нет такого кода
	}
	void SetError(const std::string& err)
	{
		err_msg = err;
	}
private:
	std::string err_msg;
	VERDATA msgs;
	bool success;
	unsigned short error;
	boost::shared_ptr<BaseReciever> reciever;
	VER_SUCCESS success_results;
};

#endif