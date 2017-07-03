#include "ab_imit.h"
AB_Imitator::AB_Imitator(CHANNELS _chan, int _addr) : QThread(), imit_event(CreateEventA(0, false, false, "imit_ab_event")),
										  imit_start(CreateEventA(0, false, false, "imit_ab_start")),
										  on(false),
										  working(false),
										  addr(_addr),
										  chan(_chan)
{
}

void AB_Imitator::turn_on()
{
	mutex.lock();
	on = true;
	OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	if (ab == NULL)
		omni_handler->addAbonent(chan, addr, true);
	mutex.unlock();
}

void AB_Imitator::turn_off()
{
	mutex.lock();
	on = false;
	working = false;
	OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	if (ab != NULL)
		omni_handler->removeAbonent(chan, addr, true);
	mutex.unlock();
}

void AB_Imitator::start_program()
{
	mutex.lock();
	working = true;
	mutex.unlock();
	SetEvent(imit_start);
}

void AB_Imitator::run()
{
	while(true)
	{
		WaitForSingleObject(imit_start, INFINITE);
		ResetEvent(imit_start);
		for (int i = 0; i < imit_data.count(); i++)
		{
			try
			{
				switch (imit_data[i].type)
				{
					case PAUSE: 
						Sleep(imit_data[i].data[0].toInt());
						break;
					case DATA:
						OMNI_Abonent* abonent = omni_handler->getAbonent(chan, addr);
						int cnt = imit_data[i].data.count();
		
						boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
						for (int j = 0; j < cnt; j++)
							words[j] = static_cast<unsigned short>(imit_data[i].data[j].toUInt()); 

						abonent->send_data_packet_async(imit_data[i].subaddr, cnt, words.get());

						if (imit_data[i].rwd != 0 )
							abonent->set_rwd(imit_data[i].rwd);
						break;

				};
			}
			catch(std::exception& err)
			{
				SSignalClass::Instance().toProtocol(err.what());
			}
		}
	}
}

void AB_Imitator::BV_Slot(int bv, QDateTime UTC)
{
	mutex.lock();
	if (on && working)
	{
		try
		{
			QMap<int, SUBADR_MAP>::iterator itr = imit_data_bv.find(bv);
			if (itr != imit_data_bv.end())
			{
				OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
				if (ab == NULL)
					omni_handler->addAbonent(chan, addr, true);

				for (SUBADR_MAP::iterator sub_itr = itr->begin(); sub_itr != itr->end(); ++sub_itr)
				{
					int cnt = sub_itr->first.count();
		
					boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
					for (int j = 0; j < cnt; j++)
						words[j] = static_cast<unsigned short>(sub_itr->first.at(j).toUInt());

					ab->send_data_packet_async(sub_itr.key(), cnt, words.get());
					ab->set_rwd(sub_itr->second);
				}
			}
		}
		catch(std::exception& err)
		{
			SSignalClass::Instance().toProtocol(err.what());
		}

	}
	mutex.unlock();
}

void AB_Imitator::add_data_bv(int bv, int _subadr, QVariantList _data, unsigned short rwd)
{
	mutex.lock();
	imit_data_bv[bv][_subadr] = IMIT_DATA(_data, rwd);
	mutex.unlock();
}

void AB_Imitator::add_data(Imit _imit_data)
{
	imit_data.push_back(_imit_data);
}

void AB_Imitator::clear_data()
{
	mutex.lock();
	working = false;
	imit_data.clear();
	imit_data_bv.clear();
	mutex.unlock();
}

void AB_Imitator::test_imit_os(unsigned short OS)
{
	mutex.lock();
	OMNI_Abonent* abonent = omni_handler->getAbonent(chan, addr);
	abonent->set_rwd(OS);
	mutex.unlock();
}
