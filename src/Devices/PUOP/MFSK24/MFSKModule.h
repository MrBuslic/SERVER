#pragma once
#include "hwmodule.h"
#include "MBASEModule.h"

class MFSK_Err : public std::exception
{
public:

	MFSK_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MFSKModuleDevice : public HWMezonine
{
public:
	MFSKModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr)
	{
		init();
	}
	~MFSKModuleDevice()
	{
		deinit();
	}
	void init();
	void deinit();
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	int get_slot()
	{
		return slot;
	}
	void set_host(ViSession handle, QString _base_name);
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code);

	bool PulseChannel(int channel, int time=500);
	bool PollChannel(int channel);
	bool PollChannels(int channelMask);
	bool PollChannels2(int channelMask);
	// маска машин в виде битов, соответствующих парам контактов - до 24
	bool PulseChannels(int channelMask, int time=500);		
	bool SetChannel(int channel);
	bool SetChannels(int channelMask, bool on = true);
	bool PulseChannelsAsync(int channelMask, int time=500);
	bool UnsetChannel(int channel);
	bool UnsetChannels(int channelMask);
	QString get_base_name() const
	{
		return base_name;
	}
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}
private:
	ViSession base_handle;
	int slot;
	ViRsrc addr;
	QString base_name;
	ViStatus stat;

	static const int max_buf_size = 256;
	static const int CHANNELS = 24;

	friend class MFSKModule;
};


class MFSKModule : public Dereferencer<MFSKModuleDevice>
{
private:
	MFSKModule();

	friend struct Loki::CreateUsingNew<MFSKModule>;
	friend class MBASEModule;

	void format_message(const char* msg, int err_code);
	
public:
	bool selfTest(const QString& device);
	bool checkCBKtelemetry();
	void RenewDevices();
	static int getModelCode();
	static QString getNamePrefix() {return "МФСК24";}

};

SINGLETON_DEF(MFSKModule);