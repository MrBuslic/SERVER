#include "bu_imit.h"
#include "FOIModule.h"
BU_Imitator::BU_Imitator() : QThread(), imit_event(CreateEventA(0, false, false, "imit_bu_event")),
										  imit_start(CreateEventA(0, false, false, "imit_bu_start")),
										  on(false)
{
}

void BU_Imitator::turn_on()
{
	on = true;
	chan = omni_handler->getSourceChannel();
	OMNI_Controller* ctrl = omni_handler->getController(chan);
	if (ctrl == NULL)
		omni_handler->addController(chan, true);
}

void BU_Imitator::turn_off()
{
	on = false;
	OMNI_Controller* ctrl = omni_handler->getController(chan);
	if (ctrl != NULL)
		omni_handler->removeController(chan, true);
}

int BU_Imitator::CBK_interupt()
{
	SetEvent(imit_event);
	return 0;
}

void BU_Imitator::start_program()
{
	SetEvent(imit_start);
}

void BU_Imitator::run()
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
				case BU_PAUSE: 
						Sleep(imit_data[i].data[0].toInt());
						break;
				case BU_WRITE_DATA:
						omni_handler->WriteToAbonent(chan, imit_data[i].adr, imit_data[i].subaddr, imit_data[i].data);
						break;
				case BU_READ_DATA:
						omni_handler->ReadFromAbonent(chan, imit_data[i].adr, imit_data[i].subaddr, imit_data[i].data);
						break;
				case BU_INTERRUPT:
						WaitForSingleObject(imit_event, INFINITE);
						ResetEvent(imit_event);

				};
			}
			catch(std::exception& err)
			{
				SSignalClass::Instance().toProtocol(err.what());
			}
		}
	}
}

void BU_Imitator::add_data(BU_Imit _imit_data)
{
	imit_data.push_back(_imit_data);
}

void BU_Imitator::clear_data()
{
	imit_data.clear();
}
