#pragma warning (push, 0)
#include <windows.h>
#pragma warning (pop)

#include "OMNI_abonent.h"

class SPOListener : public Listener
{
public:
	explicit SPOListener(int timeout) : Listener(timeout), Spo_Stated(false)
	{
	}

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		if(!isBlocker())
			return;
		if(words[0] == 0x03)
			Spo_Stated = true;//todo Сделать по приему трех в течении трех секунд
	}
	bool clearAll() override
	{
		Spo_Stated = false;
		return isBlocker();
	}
	bool Commit(bool timed_out, SAVER& sav)
	{
		if(timed_out && !Spo_Stated)
			throw std::exception("СПО ЦБК не запущено");
		
		return Spo_Stated;
	}
private:
	bool Spo_Stated;
};

class TPOMessageWaiter : public Listener
{
public:
	explicit TPOMessageWaiter(int timeout, int awaitable_code) : Listener(timeout), waitSuccess(false), code(awaitable_code)
	{
	}

	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		if(!isBlocker())
			return;

		if (code == words[0])
			waitSuccess = true;
	}
	bool clearAll() override
	{
		waitSuccess = false;
		return isBlocker();
	}
	bool Commit(bool timed_out, SAVER& sav)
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
	bool waitSuccess;
	int code;
};
