#include "ab_imit.h"
AB_Imitator::AB_Imitator(CHANNELS _chan, int _addr) : QThread(),
										  on(false),
										  working(false),
										  addr(_addr),
										  chan(_chan)
{
	connect(this, SIGNAL(start_signal()), this, SLOT(start_slot()), Qt::QueuedConnection);
}

void AB_Imitator::turn_on()
{
	QMutexLocker locker(&mutex);
	on = true;
	OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	if (ab == NULL)
		omni_handler->addAbonent(chan, addr, true);
	else
		ab->set_state(true);
}

void AB_Imitator::turn_off()
{
	QMutexLocker locker(&mutex);
	on = false;
	working = false;
	quit();
	wait();
	OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	if (ab != NULL)
		ab->set_state(false);
}

void AB_Imitator::reset_all_data()
{
	QMutexLocker locker(&mutex);
	//if (working)
	//	return;
	
	const int MAX_SUBADDR_DATA = 32;
	boost::scoped_array<unsigned short> words(new unsigned short[MAX_SUBADDR_DATA]);
	std::fill(words.get(), words.get() + MAX_SUBADDR_DATA, 0);
	OMNI_Abonent* abonent = omni_handler->getAbonent(chan, addr);
	if (!abonent)
		return;

	abonent->set_rwd(abonent->get_default_rwd());
	for (int subaddr = 1; subaddr < 31; ++subaddr)
	{
		abonent->send_data_packet_async(subaddr, MAX_SUBADDR_DATA, words.get());
	}
}

void AB_Imitator::start_program()
{
	QMutexLocker locker(&mutex);
	working = true;
	emit start_signal();
}

void AB_Imitator::start_slot()
{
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

				if (imit_data[i].rwd != 0)
					abonent->set_rwd(imit_data[i].rwd);
				break;

			};
		}
		catch (std::exception& err)
		{
			SRPCSignalClass::Instance().toLog(err.what());
			//SSignalClass::Instance().toProtocol(err.what());
		}
	}
}

void AB_Imitator::run()
{
	exec();
}

void AB_Imitator::BV_Slot(int bv, QDateTime UTC)
{
	QMutexLocker locker(&mutex);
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
			SRPCSignalClass::Instance().toLog(err.what());
			//SSignalClass::Instance().toProtocol(err.what());
		}

	}
}

void AB_Imitator::add_data_bv(int bv, int _subadr, QVariantList _data, unsigned short rwd)
{
	QMutexLocker locker(&mutex);
	imit_data_bv[bv][_subadr] = IMIT_DATA(_data, rwd);
}

void AB_Imitator::add_data(Imit _imit_data)
{
	QMutexLocker locker(&mutex);
	imit_data.push_back(_imit_data);
}

void AB_Imitator::clear_data()
{
	QMutexLocker locker(&mutex);
	working = false;
	imit_data.clear();
	imit_data_bv.clear();
}

void AB_Imitator::test_imit_os(unsigned short OS)
{
	QMutexLocker locker(&mutex);
	OMNI_Abonent* abonent = omni_handler->getAbonent(chan, addr);
	abonent->set_rwd(OS);
}
