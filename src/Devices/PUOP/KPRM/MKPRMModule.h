#pragma once
#include "hwmodule.h"
#include <tuple>

#pragma warning (push, 0)
#include <QVector>
#pragma warning (pop)

#ifdef TEST_ENV
#include <bitset>
#endif

struct ParamStruct
{
public:
    ParamStruct(int _inputs = 0,int _mask_len = 0, int _feedback = 0,
                int _inv_state = 0, int _sync_state = 0, int _sync_lvl = 0,
                int _adjust_lvl_start = 0, int _adjust_lvl_str = 0)
                : inputs(_inputs), mask_len(_mask_len), feedback(_feedback),
                  inv_state(_inv_state), sync_state(_sync_state), sync_lvl(_sync_lvl),
                  adjust_lvl_start(_adjust_lvl_start), adjust_lvl_str(_adjust_lvl_str)
    {}
    int inputs;
    int mask_len;
    int feedback;
    int inv_state;
    int sync_state;
    int sync_lvl;
    int adjust_lvl_start;
    int adjust_lvl_str;
};

class MKPRM_Err : public std::exception
{
public:

	MKPRM_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MKPRMModuleDevice : public HWMezonine
{

public:
	MKPRMModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr), success_read(false)
	{	
		init();
	}
	~MKPRMModuleDevice()
	{
		deinit();
	}
	
	typedef QList< QList< QList <BYTE> > > vectx3;

	typedef QMap<QString, ParamStruct> MAP_KPRM_PARAMS;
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
	void configLevels(int sync_lvl, int adjust_lvl_start, int adjust_lvl_str);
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
	void readStrBlock(const int& size, int start_str, int str_count, BYTE* data, BYTE* mask);
	void readPacket(ViInt32 size, BYTE* data, BYTE* mask/*, ViPInt32 data_read, ViPInt32 str_count*/);
	void allocMemory(long bytes);
	void convertDataToFrames(const int& size, const int& N, const BYTE* data, QStringList& msg);
	int getReceiveFramesCount()
	{
		return receive_frames_count;
	}
	vectx3 getReceiveFrames();
	void checkForZeroBits(int frame, int str, int par_rez_num, int& cur_fill_bits, int& words, QList<unsigned short>& local_array);
	void read_is_successful()
	{
		success_read = true;
	}
	QList<BYTE> readShiEtalons(QString name);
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
	void readFrames(const int& size, const int& N, int frame_start, const BYTE* data, QStringList& msg);
	vectx3 receive_frames;
	bool success_read;
	ViSession base_handle;
	ViRsrc addr;
	int slot;
	QString base_name; 
	static const int max_buf_size = 256;
	friend class MKPRMModule;
#ifdef TEST_ENV
public:
	enum read_err {NO_FRAME_ERROR = 100, NO_START_FRAME, NO_NEXT_FRAME, UNXPECTED_FRAME_START, UNXPECTED_ARRAY_END};
	enum control_name {NO_FRAMES = 0, SHOW, KFK, DTK, SPEC_INF, SCHBI, SCHZK, EMPTY, SCHBK_NO_PI15, SCHBK_PI15, CBK, FULL, CBK_VTF, SHI};
	enum special_err {NO_SPECIAL_ERROR = 200, LOST_SYMBOL, SYMBOL_ERR, SHORT_LENGTH, OVERLENGTH, NO_STR_WITH_SCHBK,NO_START_SYMBOL};
	static int cur_ready_state;
	static std::bitset<4> data_ready_bs; 
	static control_name receive_frames_test;
	static read_err need_read_err;
	static special_err need_special_err;
	static int schbk_len;
	static QString test_shi_name;
#endif

    static QString mode;
    static MAP_KPRM_PARAMS register_data;
	static QMap<QString, QList<int> > params_mode_map;
	static int receive_frames_count;
public:
    static const QList<int>& Get_PAR_REZH();
    static void set_mode(QString _mode);
    static QString get_mode()
    {
        return mode;
    }
	static ParamStruct getKPRMParams(QString _mode);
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