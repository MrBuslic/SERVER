#pragma once
#include "hwmodule.h"
#include <tuple>
#include <qvector.h>
class MKPRM_Err : public std::exception
{
public:

	MKPRM_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MKPRMModuleDevice : public HWMezonine
{

public:
	MKPRMModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr)
	{
		init();
		createParamTable();
	}
	~MKPRMModuleDevice()
	{
		deinit();
	}
	typedef QList< QList< QList <ViInt8> > > vectx3;
	typedef std::tuple<int, int, int, int, int> KPRM_PARAMS;
	typedef std::map<QString, KPRM_PARAMS> MAP_KPRM_PARAMS;
	void init();

	void deinit();
	void set_host(ViSession handle, QString _base_name);
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	ViSession get_base_handler() const
	{
		return base_handle;
	}
	QString get_base_name() const
	{
		return base_name;
	}
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}
	void set_mode(QString _mode);
	QString get_mode()
	{
		return mode;
	}
	QList<int> get_mode_params()
	{
		return params_mode_map[mode];
	}
	KPRM_PARAMS getKPRMParams(QString _mode)
	{
		return params[mode];
	}
	void inputeType(int type);
	/**
	 *  \brief Конфигурация ПСП
	 *  
	 *  Данная функция указывает длину и начальное состояние регистра маски, 
	 *	а также обратную связь для формирования маски.
	 *	\param mask_len - длина регистра маски
	 *	\param feedback - отводы обратной связи. В данном параметре передается 16-разрядное слово, 
	 *	в котором наличие единицы в каком либо из разрядов указывает на то, что соответствующий разряд 
	 *	регистра маски участвует в обратной связи.
	 *	\param inv_state - маска инверсии. В данном параметре передается 16-разрядное слово, которое 
	 *	определяет момент инверсии бита маски.
	 *	\param sync_state - маска синхронизации. В данном параметре передается 16-разрядное слово, которое 
	 *	определяет момент синхронизации (начало собственно информации).
	 *	\return длина строки.
	 */
	int configPSP(int mask_len, int feedback, int inv_state, int sync_state);
	void start();
	void stop();
	enum modes {BLOCK = 0, CYCLE};
	/*
	*	size - размер блока(для блочного / пакета (для непрерывного) режима) в байтах
	*/
	void setWorkMode(int mode, int size);
	void reset();
	//
	bool readyData(int need_data/*, ViInt32& str_count*/);
	void readStrBlock(int start_str, int str_count, ViPInt8 data, ViPInt8 mask);
	void readPacket(ViInt32 size, ViPInt8 data, ViPInt8 mask/*, ViPInt32 data_read, ViPInt32 str_count*/);
	void readStrPacket(ViInt32 count, ViPInt8 data, ViPInt8 mask, ViPInt32 str_read);
	void allocMemory(long bytes);
	void convertDataToFrames(const int& size, const int& N, const ViPInt8 data, QStringList& msg);
	int getReceiveFramesCount()
	{
		return receive_frames_count;
	}
	vectx3 getReceiveFrames()
	{
		return receive_frames;
	}
	void checkForZeroBits(int frame, int str, int par_rez_num, int& cur_fill_bits, int& words, QList<unsigned short>& local_array);

private:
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
	void readFrames(const int& size, const int& N, int& frame_start, const ViPInt8 data, QStringList& msg);
	void createParamTable();
	vectx3 receive_frames;
	int receive_frames_count;
	MAP_KPRM_PARAMS params;
	ViSession handler;
	ViSession base_handle;
	ViRsrc addr;
	int slot;
	QString base_name; 
	static const int max_buf_size = 256;
	friend class MKPRMModule;
	QString mode;
	QMap<QString, QList<int> > params_mode_map;
};


class MKPRMModule : public Dereferencer<MKPRMModuleDevice>
{
private:
	MKPRMModule();

	friend struct Loki::CreateUsingNew<MKPRMModule>;
public:
	static QString getNamePrefix()
	{
		return QString("МКПРМ");
	}
	bool selfTest(const QString& device);
	static int getModelCode();
private:
	friend class MBASEModule;
};

SINGLETON_DEF(MKPRMModule);