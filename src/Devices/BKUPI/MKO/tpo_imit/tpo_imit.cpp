#include "tpo_imit.h"
#include "FOIModule.h"
TPO_Imitator::TPO_Imitator() : QThread(), imit_event(CreateEventA(0, false, false, "imit_event")),
										  imit_start(CreateEventA(0, false, false, "imit_start")),
										  on(false)
{
}

void TPO_Imitator::turn_on()
{
	on = true;
	chan = omni_handler->getSourceChannel();
	OMNI_Controller* ctrl = omni_handler->getController(chan);
	if (ctrl == NULL)
		omni_handler->addController(chan, true);
}

void TPO_Imitator::turn_off()
{
	on = false;
	OMNI_Controller* ctrl = omni_handler->getController(chan);
	if (ctrl != NULL)
		omni_handler->removeController(chan, true);
}

int TPO_Imitator::CBK_interupt()
{
	SetEvent(imit_event);
	return 0;
}

void TPO_Imitator::start_program()
{
	SetEvent(imit_start);
}

void TPO_Imitator::run()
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
						omni_handler->WriteToAbonent(chan, 1, imit_data[i].subaddr, imit_data[i].data);
						break;
					case INTERRUPT:
						WaitForSingleObject(imit_event, INFINITE);
						ResetEvent(imit_event);
						QVariantList tmp_list;
						tmp_list << 8;
						omni_handler->ReadFromAbonent(chan, 1, 1, tmp_list);
						QVariantList com_data = omni_handler->val;
						if (com_data.count() != 8)
							throw std::exception("Неверное число считанных данных");
						if (com_data.at(7).toInt() != 0)
						{
							tmp_list = QVariantList();
							tmp_list << 30;
							omni_handler->ReadFromAbonent(chan, 1, 2, tmp_list);
						}

				};
			}
			catch(std::exception& err)
			{
				SSignalClass::Instance().toProtocol(err.what());
			}
		}
	}
}

void TPO_Imitator::add_data(Imit _imit_data)
{
	imit_data.push_back(_imit_data);
}

void TPO_Imitator::clear_data()
{
	imit_data.clear();
}
