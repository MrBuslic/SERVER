#pragma warning (push, 0) 
#include <QString>
#include "OMNIBUSModuleDevice.h"
#include <qapplication.h>
#include "OmnibusKPI.h"
#pragma warning (pop)

SINGLETON_DEF(FOIModule);

CHANNELS OMNIBUSModuleDevice::getSelectedChannelAb(int addr)
{
	return auto_bus ? CHANNELS(mko_addresses[addr]) : getSelectedChannel();
}

OMNIBUSModuleDevice::OMNIBUSModuleDevice(char* _corenum) : HWDevice(), auto_bus(false), OMNIBUS_INTERFACE(CARD_1, static_cast<CORE_NUM>(QString(_corenum).toInt())), reserve_chan(false)
{
	f4_commands["ИСХ"]			= REINIT;
	f4_commands["БЛКПРД"]		= BLOCK_TRANSMITTER;
	f4_commands["РБЛКПРД"]		= DEBLOCK_TRANSMITTER;
	f4_commands["ПОС"]			= TRANSMIT_BW;
	f4_commands["СИНХР"]		= SYNC;
	f4_commands["ПРИНУПРИНТ"]	= TAKE_COMMAND;
	f4_commands["НАЧСАМОКОНТР"]	= START_SELFTEST;
	//f4_commands["ЗТД"]			= TAKE_COMMAND;

	mko_addresses.insert(1, CHANNEL_2);
	mko_addresses.insert(2, CHANNEL_2);
	mko_addresses.insert(3, CHANNEL_2);
	mko_addresses.insert(4, CHANNEL_2);
	mko_addresses.insert(5, CHANNEL_2);
	mko_addresses.insert(6, CHANNEL_2);
	mko_addresses.insert(7, CHANNEL_2);
	mko_addresses.insert(9, CHANNEL_2);

	mko_addresses.insert(12, CHANNEL_2);
	mko_addresses.insert(13, CHANNEL_2);
	mko_addresses.insert(18, CHANNEL_2);
	mko_addresses.insert(19, CHANNEL_2);
	mko_addresses.insert(20, CHANNEL_2);
	mko_addresses.insert(21, CHANNEL_2);

	mko_addresses.insert(10, CHANNEL_1);
	mko_addresses.insert(11, CHANNEL_1);
	mko_addresses.insert(23, CHANNEL_1);
	mko_addresses.insert(24, CHANNEL_1);

	mko_addresses.insert(14, CHANNEL_1);
	mko_addresses.insert(15, CHANNEL_1);
	mko_addresses.insert(16, CHANNEL_1);
	mko_addresses.insert(17, CHANNEL_1);
	mko_addresses.insert(27, CHANNEL_1);
	mko_addresses.insert(22, CHANNEL_1);


	selected_chan = CHANNEL_2;
}

void OMNIBUSModuleDevice::init(){}
void OMNIBUSModuleDevice::deinit(){}

bool OMNIBUSModuleDevice::self_test()
{
	bool res = OMNIBUS_INTERFACE::self_test();
	clear_objects();
	clear_default_listeners();
	return res;
}

void OMNIBUSModuleDevice::ForceController(CHANNELS chan)
{
	stopCore();
	OMNI_Abonent* ab = getAbonent(chan, MKPA_ADDRESS);
	if (ab != NULL)
	{
		ab->set_state(false);

	}
	//if (getAbonent(chan, MKPA_ADDRESS) != NULL)
	//{
	//	removeAbonent(chan, MKPA_ADDRESS, false);
	//	default_listeners.clear();
	//}

	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		addController(chan, false);

	startCore();
}

bool OMNIBUSModuleDevice::WriteToAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - не КШ");

	int cnt = SDN.count();
	if(cnt > OMNIBUSModule::SUBADDR_DATA_SIZE)
		throw std::exception("Превышение числа СД");
	if(adr > OMNIBUSModule::SUBADDR_MAX)
		throw std::exception("Недопустимый адрес команды");

	boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
	for (int i = 0; i < cnt; i++)
		words[i] = SDN[i].toInt();
	ctrl->set_bus(reserve_chan);
	try
	{
		ctrl->send_data(adr, sub_adr, cnt, words.get());
	}
	catch( std::exception &e)
	{
		exchange_flag = true;
		omniMD_last_cwd = ctrl->get_last_cwd();
		exchange_OS = ctrl->get_last_swd();
		throw e;
	}
	omniMD_last_cwd = ctrl->get_last_cwd();
	exchange_OS = ctrl->get_last_swd();
	return true;
}

bool OMNIBUSModuleDevice::WriteToAbonentBigData(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN, int mcsecs_timeout)
{
	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - не КШ");

	if (adr > OMNIBUSModule::SUBADDR_MAX)
		throw std::exception("Недопустимый адрес команды");
	int cnt = SDN.count();
	int packs_cnt = SDN.count() / 32;
	if (SDN.count() % 32)
		packs_cnt++;
	boost::scoped_array<unsigned short> words(new unsigned short[packs_cnt*32]);
	std::fill(words.get(), words.get() + packs_cnt*32, 0);
	for (int i = 0; i < cnt; i++)
		words[i] = SDN[i].toInt();
	ctrl->set_bus(reserve_chan);
	try
	{
		ctrl->send_big_data(adr, sub_adr, packs_cnt, words.get(), mcsecs_timeout);
	}
	catch (std::exception &e)
	{

		throw e;
	}

	return true;
}

bool OMNIBUSModuleDevice::WriteToAbonentCycle(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN, int mcsecs_timeout)
{
	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - не КШ");

	int cnt = SDN.count();
	if(cnt > OMNIBUSModule::SUBADDR_DATA_SIZE)
		throw std::exception("Превышение числа СД");
	if(adr > OMNIBUSModule::SUBADDR_MAX)
		throw std::exception("Недопустимый адрес команды");

	boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
	for (int i = 0; i < cnt; i++)
		words[i] = SDN[i].toInt();
	ctrl->set_bus(reserve_chan);
	try
	{
		ctrl->send_data_cycle(adr, sub_adr, cnt, words.get(), mcsecs_timeout);
	}
	catch( std::exception &e)
	{
		throw e;
	}
	return true;
}

bool OMNIBUSModuleDevice::ReadFromAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN_)
{
	val.clear();

	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - не КШ");

	unsigned short words[OMNIBUSModule::SUBADDR_DATA_SIZE];
	int wordsToRead = SDN_.at(0).toInt();
	ctrl->set_bus(reserve_chan);
	omniMD_last_cwd = -1;
	try
	{
		if ((sub_adr == 0) || (sub_adr == 31))
			ctrl->send_command(adr, F4_COMMAND(wordsToRead), words);
		else
		{
			for (int fullCycles = 0; fullCycles < wordsToRead / OMNIBUSModule::SUBADDR_DATA_SIZE; 
				++fullCycles, wordsToRead -= OMNIBUSModule::SUBADDR_DATA_SIZE)
			{
				ctrl->query_data(adr, sub_adr, OMNIBUSModule::SUBADDR_DATA_SIZE, words);
				std::copy(words, words + OMNIBUSModule::SUBADDR_DATA_SIZE,
					std::back_inserter(val));
				omniMD_last_cwd = ctrl->get_last_cwd();
			}
			if (int readTail = wordsToRead % OMNIBUSModule::SUBADDR_DATA_SIZE)
			{
				ctrl->query_data(adr, sub_adr, readTail, words);
				std::copy(words, words + readTail, std::back_inserter(val));
				if (omniMD_last_cwd == -1)
					omniMD_last_cwd = ctrl->get_last_cwd();
			}
		}
	}
	catch(const std::exception &e)
	{
		exchange_flag = true;
		omniMD_last_cwd = ctrl->get_last_cwd();
		exchange_OS = ctrl->get_last_swd();
		throw e;
	}
	exchange_OS = ctrl->get_last_swd();
	return true;
}
bool OMNIBUSModuleDevice::F4Command(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_)
{
	val.clear();

	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - не КШ");

	USHORT data;
	if (SDN_.count())
		data = SDN_.front().toInt();
	ctrl->set_bus(reserve_chan);
	try
	{
		bool res = ctrl->send_command(adr, F4_COMMAND(cmd), &data);
	}
	catch(const std::exception &e)
	{
		exchange_flag = true;
		exchange_OS = ctrl->get_last_swd();
		omniMD_last_cwd = ctrl->get_last_cwd();
		throw e;
	}
	val.push_back(data);	
	omniMD_last_cwd = ctrl->get_last_cwd();
	exchange_OS = ctrl->get_last_swd();
	return true;
}


bool OMNIBUSModuleDevice::SendKsSd(CHANNELS chan, int KS, int stub, const QList<QVariant>& SDN_)
{
	OMNI_Controller* controller = getController(chan);
	if(!controller)
		throw std::exception("Не настроен режим КШ МКПА");
	int cnt_d= SDN_.count();
	if(cnt_d > OMNIBUSModule::SUBADDR_DATA_SIZE)
		throw std::exception("Превышение числа СД");
	boost::scoped_array<unsigned short> words_d(new unsigned short[cnt_d]);
	for (int i = 0; i < cnt_d; i++)
		words_d[i] = SDN_[i].toInt();
	bool res = false;
	try
	{
		res = controller->send_nep(KS, cnt_d, words_d.get());
	}
	catch(const std::exception &e)
	{
		exchange_flag = true;
		exchange_OS = controller->get_last_swd();
		omniMD_last_cwd = controller->get_last_cwd();
		throw e;
	}
	omniMD_last_cwd = controller->get_last_cwd();
	exchange_OS = controller->get_last_swd();
	return true;
}

bool OMNIBUSModuleDevice::f4_flag(const QString& cmd, F4_COMMAND& f4_code)
{
	bool res = false;
	FCOMMNADS::iterator itr = f4_commands.find(cmd);

	if(res = (itr != f4_commands.end()))
		f4_code = itr->second;

	return res;
}

const QVariantList& OMNIBUSModuleDevice::Data_Received() const
{
	return val;
}

void OMNIBUSModuleDevice::setTargetChannel(CHANNELS _chan)
{
	target_chan = _chan;
}
CHANNELS OMNIBUSModuleDevice::getTargetChannel()
{
	return target_chan;
}
void OMNIBUSModuleDevice::setSourceChannel(CHANNELS _chan)
{
	source_chan = _chan;
}
CHANNELS OMNIBUSModuleDevice::getSourceChannel()
{
	return source_chan;
}
void OMNIBUSModuleDevice::setSelectedChannel(CHANNELS _chan)
{
	selected_chan = _chan;
	target_chan = selected_chan;//на данный момент выбранный в клиенте канал является целевым
}
CHANNELS OMNIBUSModuleDevice::getSelectedChannel()
{
	return selected_chan;
}
void OMNIBUSModuleDevice::clear_default_listeners()
{
	default_listeners.clear();
}
int OMNIBUSModuleDevice::get_os()
{
	return exchange_OS;
}
int OMNIBUSModuleDevice::get_cwd()
{
	return omniMD_last_cwd;
}
bool OMNIBUSModuleDevice::get_exchange_flag()
{
	return exchange_flag;
}
void OMNIBUSModuleDevice::set_os(int _os)
{
	exchange_OS = _os;
}
void OMNIBUSModuleDevice::set_exchange_flag(bool _flag)
{
	exchange_flag = _flag;
}
void OMNIBUSModuleDevice::setLineC(bool _line)
{
	reserve_chan = !_line;
	setLine(_line);
}

void OMNIBUSModuleDevice::setErrorOn(bool _dev)
{
	OMNI_Controller* controller = getController(selected_chan);
	if(!controller)
		throw std::exception("Не настроен режим КШ МКПА");

	controller->set_error(_dev);
}
void OMNIBUSModuleDevice::setErrorType(std::string _name, int value, int count, int wordpos, int bitpos)
{
	OMNI_Controller* controller = getController(selected_chan);
	if(!controller)
		throw std::exception("Не настроен режим КШ МКПА");

	controller->set_error_type(_name, value, count, wordpos, bitpos);
}