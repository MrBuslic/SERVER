#include "tpo_imit.h"
#include "FOIModule.h"
TPO_Imitator::TPO_Imitator() : QThread(), imit_event(CreateEventA(0, false, false, "imit_event")),
										  imit_start(CreateEventA(0, false, false, "imit_start"))
{
}

void TPO_Imitator::turn_on()
{
	chan = omni_handler->getSourceChannel();
	OMNI_Controller* ctrl = omni_handler->getController(chan);
	if (ctrl == NULL)
		omni_handler->addController(chan, false);
}

void TPO_Imitator::turn_off()
{
	OMNI_Controller* ctrl = omni_handler->getController(chan);
	if (ctrl != NULL)
		omni_handler->removeController(chan, false);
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
			switch (imit_data[i].type)
			{
				case PAUSE: 
					Sleep(imit_data[i].data[0].toInt());
					break;
				case DATA:
					omni_handler->WriteToAbonent(chan, 1, imit_data[i].subaddr, imit_data[i].data);
				case INTERRUPT:
					WaitForSingleObject(imit_event, INFINITE);
					ResetEvent(imit_event);
					QVariantList tmp_list;
					tmp_list << 8;
					omni_handler->ReadFromAbonent(chan, 1, 1, tmp_list);
					if (tmp_list[7] != 0)
					{
						tmp_list = QVariantList();
						tmp_list << 30;
						omni_handler->ReadFromAbonent(chan, 1, 2, tmp_list);
					}

			};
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
