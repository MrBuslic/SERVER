#include "ab_imit.h"
AB_Imitator::AB_Imitator(CHANNELS _chan, int _addr) :
										  on(false), 
										  working(false),
										  addr(_addr),
										  chan(_chan)
{
}

void AB_Imitator::turn_on()
{
	on = true;
	OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	if (ab == NULL)
		omni_handler->addAbonent(chan, addr, true);
}

void AB_Imitator::turn_off()
{
	on = false;
	working = false;
	OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	if (ab != NULL)
		omni_handler->removeAbonent(chan, addr, true);
}

void AB_Imitator::start_program()
{
	working = true;
}

void AB_Imitator::BV_Slot(int bv, QDateTime UTC)
{
	if (on && working)
	{
		try
		{
			QMap<int, Imit>::iterator itr = imit_data.find(bv);
			if (itr != imit_data.end())
			{
				OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
				if (ab == NULL)
					omni_handler->addAbonent(chan, addr, true);
				int cnt = itr->data.count();
				if(cnt > 32)
					throw std::exception("Превышение числа СД");
		
				boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
				for (int j = 0; j < cnt; j++)
					words[j] = static_cast<unsigned short>(itr->data[j].toUInt()); 

				ab->send_data_async(itr->subaddr, cnt, words.get());
			}
		}
		catch(std::exception& err)
		{
			SSignalClass::Instance().toProtocol(err.what());
		}

	}
}

void AB_Imitator::add_data(int bv, Imit& _imit_data)
{
	imit_data.insert(bv, _imit_data);
}

void AB_Imitator::clear_data()
{
	working = false;
	imit_data.clear();
}
