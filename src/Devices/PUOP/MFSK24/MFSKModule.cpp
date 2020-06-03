#include "MFSKModule.h"

#pragma warning (push, 0) 
// disabled warnings
#include <unmfsk24.h>
#include <QTextCodec>
#pragma warning (pop)


#include <boost/format.hpp>
#include <bitset>

void MFSKModuleDevice::init()
{
	int stat = unmfsk24_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МФСК24 %i (%s)", stat);
}

void MFSKModuleDevice::deinit()
{
	unmfsk24_close(handler);
}

MFSKModule::MFSKModule()
{
	RenewDevices();
#ifdef MKPD_SERVER
	add_dep("МФСК основной");
	add_dep("МФСК резервный");
#else

#ifdef MBK02_SERVER
	add_dep("КУ");
#else

	add_dep("РБШ");
	add_dep("АИ,МВКУ,КУ и МКУ");
	add_dep("ЦБК,ЛКА 14Р732,ЛКА 14Р733,НИ");
	add_dep("Z сигнал");
	add_dep("РК");
	add_dep("МШМ");
	add_dep("ПШМ");
#endif

#endif
}

void MFSKModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MFSKModule, MFSKModuleDevice>(*this);
}

int MFSKModule::getModelCode()
{
	return UNMFSK24_MODEL_CODE;
}

bool MFSKModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MFSKModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmfsk24_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МФСК24 %i (%s)", self_status);
		
		err_msg = device+": протестирован успешно";
		(**this)->tested = true;
		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}


void MFSKModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;
	int stat = unmfsk24_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка соединения с носителем %i (%s)", stat);
}

void MFSKModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unmfsk24_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw MFSK_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

// Замкнуть/разомкнуть указанный канал на время time ms
void MFSKModuleDevice::PulseChannel(int channel, int time) //каналы нумеруются с 1
{
	SetChannel(channel);
	Sleep(time);
	UnsetChannel(channel);
}

void MFSKModuleDevice::PulseChannels(int channelMask, int time)
{
	ViInt16 channelBuf[24];
	ZeroMemory(channelBuf, sizeof(channelBuf));
	// последний бит должен быть всегда 0, т.к. в битовой маске мы их храним в нумерации каналов, т.е.  начиная с 1.
	if ((channelMask & 1) != 0)
		throw std::logic_error("Последний бит в маске должен быть 0 (нумерация с 1!)");

	for (int i=1; i<=24; i++)
	{
		if (channelMask & (1<<i))
			channelBuf[i-1] = 1;
	}
	
	stat = unmfsk24_manual_group_cmd (handler, 1, channelBuf);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка замыкания группы каналов %i (%s)", stat);
	Sleep(time);
	stat = unmfsk24_manual_group_cmd (handler, 0, channelBuf);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка размыкания группы каналов %i (%s)", stat);
}

bool MFSKModuleDevice::PollChannel(int channel) //каналы нумеруются с 1
{
	ViBoolean states[CHANNELS];
	stat = unmfsk24_state(handler, states);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка опроса канала %i (%s)", stat);
	return (states[channel-1] == VI_ON); 
}

bool MFSKModuleDevice::PollChannels(int channelMask) //каналы нумеруются с 1
{
	ViBoolean states[CHANNELS];
	stat = unmfsk24_state(handler, states);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка опроса канала %i (%s)", stat);
	bool flag = true;
	for (int i=0; i<24; i++)
	{
		if (channelMask & (1<<i))
			flag &= (states[i] != 0);
	}
	return flag;
}

bool MFSKModuleDevice::PollChannels2(int channelMask) //каналы нумеруются с 1
{
	ViBoolean states[CHANNELS];
	stat = unmfsk24_state(handler, states);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка опроса канала %i (%s)", stat);
	bool flag = false;
	for (int i=0; i<24; i++)
	{
		if (channelMask & (1<<i))
			flag |= (states[i] != 0);
	}
	return flag;
}

void MFSKModuleDevice::SetChannel(int channel) //каналы нумеруются с 1
{
	stat = unmfsk24_manual_cmd (handler, channel, 1);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка замыкания канала %i (%s)", stat);
}

void MFSKModuleDevice::PulseChannelsAsync(int channelMask, int time) //каналы нумеруются с 1
{
	ViInt16 channelBuf[24];
	ZeroMemory(channelBuf, sizeof(channelBuf));
	for (int i=0; i<24; i++)
	{
		if (channelMask & (1<<(i+1)))
		{
			channelBuf[i] = 1;
			stat = unmfsk24_set_cmd_time (handler, i+1, ((double)time)/1000.0); 
			if(stat)
				format_message("Мезонин МФСК24: Ошибка установки длительности замыкания %i (%s)", stat);
		}
	}

	stat = unmfsk24_start(handler, channelBuf);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка старта замыкания %i (%s)", stat);
}

void MFSKModuleDevice::SetChannels(int channelMask) //каналы нумеруются с 1
{
	ViInt16 channelBuf[24];
	ZeroMemory(channelBuf, sizeof(channelBuf));
	for (int i=0; i<24; i++)
	{
		if (channelMask & (1<<i))
			channelBuf[i] = 1;
	}
	
	stat = unmfsk24_manual_group_cmd (handler, 1, channelBuf);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка замыкания группы каналов %i (%s)", stat);
}

void MFSKModuleDevice::UnsetChannel(int channel) //каналы нумеруются с 1
{
	stat = unmfsk24_manual_cmd (handler, channel, 0);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка размыкания канала %i (%s)", stat);
}

void MFSKModuleDevice::UnsetChannels(int channelMask) //каналы нумеруются с 1
{
	ViInt16 channelBuf[24];
	ZeroMemory(channelBuf, sizeof(channelBuf));
	for (int i=0; i<24; i++)
	{
		if (channelMask & (1<<i))
			channelBuf[i] = 1;
	}
	
	stat = unmfsk24_manual_group_cmd (handler, 0, channelBuf);
	if(stat)
		format_message("Мезонин МФСК24: Ошибка размыкания группы каналов %i (%s)", stat);
}