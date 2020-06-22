#include "OLSModule.h"

#pragma warning (push, 0)
#include <QTextCodec>
#include <QApplication>
#include <unols.h>
#pragma warning (pop)

#define UNOLS_Rg5KF	    ((ViBusAddress) 0x0210)  /* (R/W)  Регистр адреса DDR_A  КФ*/
#define UNOLS_Rg6KF	    ((ViBusAddress) 0x0214)  /* (R/W)  Регистр данных DDR_A  КФ*/
#define UNOLS_Rg5KR	    ((ViBusAddress) 0x0410)  /* (R/W)  Регистр адреса DDR_A  КR*/
#define UNOLS_Rg6KR	    ((ViBusAddress) 0x0414)  /* (R/W)  Регистр данных DDR_A  КR*/ 
#define UNOLS_Rg27KR	((ViBusAddress) 0x0468)  /* (R/W)  Регистр количества зарегистрированных периодов  */
#define UNOLS_Rg8KR	    ((ViBusAddress) 0x041C)  /* (R/W)  Регистр адреса RAM_KR  КР*/
#define UNOLS_Rg9KR	    ((ViBusAddress) 0x0420)  /* (R/W)  Регистр данных RAM_KR КР*/
#define UNOLS_Rg27KR	((ViBusAddress) 0x0468)  /* (R/W)  Регистр количества зарегистрированных периодов  */
#define UNOLS_Rg28KR	((ViBusAddress) 0x046C)  /* (R/W)  Регистр количества сформированных периодов */  
#define UNOLS_Rg29KR	((ViBusAddress) 0x0470)  /* (R/W)  Регистр количества циклов повторения текущего пакета */ 

bool OLSModuleDevice::sent = false;
bool OLSModuleDevice::m_sent = false;
bool OLSModuleDevice::m_read = false;
int OLSModuleDevice::m_frames_read = 0;
int OLSModuleDevice::received = 0;
bool OLSModuleDevice::string_end = false;
int OLSModuleDevice::frame_count = 0;

QDateTime OLSModuleDevice::last_m_time = QDateTime::currentDateTime();

QMap<int, int> OLSModuleDevice::m_send_interrupts = QMap<int, int>();
QMutex OLSModuleDevice::string_end_mutex;

typedef struct _sRBF_
{
	ViPUInt8 buf;
	ViUInt32 offset;
	ViUInt32 size;
} sRBF, *psRBF;

typedef struct _mTST_
{
	ViUInt32 interrupt[2];  
	ViUInt32 numberInp;
	ViUInt32 numberOut;
	ViUInt32 nFileInp;			 // количество ожидаемых кадров на прием  
} TST_data, *mData;

typedef struct {
	ViUInt16	la;               
	ViUInt16	mf_la;       
	ViUInt16	slot;           
	ViSession	defaultRM;       
	ViAddr  	callback;
	ViUInt16	status;						// состояние инструмента
	ViUInt16	diT[2];						// диапазон периода импульсов для внутреннего генератора
	ViReal64	T[2];						// период импульсов для внутреннего генератора
	ViUInt32 	startEvent[2][2];   		// коды синхрособытий 
	ViUInt32 	startChanEvent[2][2];   	// маски каналов, определяющие коды синхрособытий
	ViUInt32 	stopEvent[2][2];   			// коды синхрособытий 
	ViUInt32 	stopChanEvent[2][2];   		// маски каналов, определяющие коды синхрособытий
	ViUInt32 	stateChans[2][2];			// состояния каналов, формирующих/регистрирующих логические уровни
	ViUInt32 	chans[2][2];			    // каналы, формирующие/регистрирующие логические уровни  	
	ViUInt16 	userEvent[2];				// события, по которым разрешено прерывание  
	ViAddr 		userCallback;			    // адрес обработчика пользователя     
	ViUInt32	Nsr[0x400];	  				// количество циклов  пакета  
	ViUInt32	ADR[0x400];					// НА пакетов
	ViUInt32	Np[0x400];					// количество периодов в пакете 
	ViUInt16	imm[2];						// признак выполнения программного запуска     
		
	ViAddr 		mUserCallback[2];			// адрес обработчика пользователя 
	ViUInt32	mPacks[2];		            // количество пакетов установленное в модуле на формирование/регистрацию  
	ViUInt32	mCurPacksKF;		        // номер последнего загруженного ПАКЕТА в DDR(режим формирования);
	ViUInt32	mCurPacksKR;		        // количество принятых ПАКЕТОВ в DDR (режим регистрации);           
	ViUInt32	mCurADR;		            // адрес последуюшего загружаемого ПАКЕТА в DDR(режим формирования); 
	ViUInt16	mTypeDate[2];				// тип формата файлов на формирование/регистрацию 
	ViInt32     buffEventHandlREG[32];		// Режим ОК отключен
	ViInt32     buffEventHandlGEN[32];      // Режим ОК отключен
	ViInt32     addrEventHandlREG; //=0;	// Режим ОК отключен
	ViInt32     addrEventHandlGEN; //=0;  	// Режим ОК отключен

	ViUInt32	typeInstr;				    // тип ОЛСа - новый-1/старый-0   
	sRBF rbf[2];
	TST_data  mTST_Data; 
	ViInt32   NN;
}UNOLS_data;

static ViReal64 CalcT(double freq, double _MIN, double _STEP )
{
	return ( (int)((freq - _MIN)/ _STEP) ) * _STEP + _MIN;
}

Chan_group::Chan_group(int _start_chan, int _stop_chan, int n_max, bool _pos) : chan_mask(new VERY_LONG[n_max]), chan_data(new VERY_LONG[n_max]),
	start_chan(_start_chan), end_chan(_stop_chan), max_periods(n_max), cur_periods(n_max), pos(_pos)
{
	mask = form_mask(start_chan, end_chan);

	std::fill(chan_mask.get(), chan_mask.get()+max_periods, mask);
	std::fill(chan_data.get(), chan_data.get()+max_periods, pos?0:mask);
}

void _VI_FUNCH myOLSCallback(ViSession  vi, 
	ViUInt16 stateKR, ViUInt16 stateKF, ViUInt16 stateERR)
{
	SRPCSignalClass::Instance().toLog(QString("raw ols callback, flags kr = %1, kf = %2, state = %3").arg(stateKR).arg(stateKF).arg(stateERR));
	if (stateKF & 0xF)
	{
		OLSModuleDevice::sent = true;
		//SErrorLog::Instance().writeln("ols callback");
		OLSModuleDevice::string_end_mutex.lock();
		//SErrorLog::Instance().writeln("string end mutex locked from ols");
		OLSModuleDevice::string_end = true;
		//SErrorLog::Instance().writeln("string end copy ols");
		OLSModuleDevice::string_end_mutex.unlock();
		//SErrorLog::Instance().writeln("string end mutex unlocked from ols");
	}
		
	if (stateKR & 0xF)
	{
		OLSModuleDevice::received++;
		unsigned int device_slot;
		viGetAttribute(vi, VI_ATTR_SLOT, &device_slot);//0x3FFF00E8
		SRPCSignalClass::Instance().toLog(QString("received %1 %2").arg(OLSModuleDevice::received).arg(device_slot&0xFFF));
	}
}

void _VI_FUNCH myOLSCallback_m(ViSession  vi, 
	ViUInt16 _event)
{
	unsigned int device_slot;
	viGetAttribute(vi, VI_ATTR_SLOT, &device_slot);

	if (_event&0x2)
		SSignalClass::Instance().toProtocol(QString("Выдан очередной кадр %1 ОЛС%2").arg(OLSModuleDevice::m_send_interrupts[device_slot & 0xFFF]++).arg(device_slot & 0xFFF));
	if (_event&0x4)
	{
		SSignalClass::Instance().toProtocol(QString("Начало выдачи последнего кадра ОЛС%1").arg(device_slot & 0xFFF));
		if (OLSModuleDevice::last_m_time.secsTo(QDateTime::currentDateTime()) > 3)
		{
			OLSModuleDevice::last_m_time = QDateTime::currentDateTime();
			OLSModuleDevice::m_sent = true;
		}
		else
			SSignalClass::Instance().toProtocol(QString("Время между сигналами меньше 3 секунд. Игнорирование сигнала."));
	}
}

void _VI_FUNCH myOLSCallback_m_read(ViSession  vi,
	ViUInt16 _event)
{
	if (_event & 0x2)
	{
		SSignalClass::Instance().toProtocol("Принят очередной кадр");
		OLSModuleDevice::m_frames_read++;
		if (OLSModuleDevice::m_frames_read == OLSModuleDevice::frame_count)
		{
			SSignalClass::Instance().toProtocol("Все кадры приняты");
			OLSModuleDevice::m_read = true;
		}
	}
}

void Chan_group::set_mask(VERY_LONG _mask, int n)
{
	if (n == -1)
		std::fill(chan_mask.get(), chan_mask.get()+max_periods, _mask);
	else
	{
		assert(n < max_periods);
		chan_mask[n] = _mask;
	}
}
VERY_LONG Chan_group::form_mask(int _start_chan, int _end_chan)
{
	//VERY_LONG _mask = 0;
	//for (int i = _start_chan; i < _end_chan; i++)
	//{
	//	_mask |= (1i64 << i);
	//}
	//

	return ((1i64 << (_end_chan+1)) - 1) - ((1i64 << _start_chan)-1);
}

bool OLSModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[OLSModuleDevice::max_buf_size] = {0};

	ViInt16 test_res;
	err_msg = device;
	if(unols_self_test((**this)->handler, &test_res, tmp_str))
	{
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg += ": протестирован успешно";

	int stat = unols_reset((**this)->handler);

	if (stat)
		(**this)->format_message("Ошибка сброса: ", stat);

	switch ((**this)->mode)
	{
	case KPRD:
		{
			(**this)->kprd_init((**this)->freq);
			break;
		}
	case KPRM:
		{
			(**this)->kprm_init((**this)->freq);
			break;
		}
	case MPSHR:
		{
			(**this)->mpshr_init();
			break;
		}
	case GSCH:
		{
			(**this)->gsch_init();
			break;
		}
	case FRAME:
		{
			(**this)->frame_init();
			break;
		}
	case BKOI:
		{
			(**this)->bkoi_init((**this)->_rezh);
			break;
		}
	case BKOI_READ:
		{
			(**this)->bkoi_init_read();
			break;
		}
	case USU:
		{
			(**this)->usu_init();
			break;
		}
	case USU_WRITE:
		{
			(**this)->usu_write_init();
			break;
		}

	case MBK04:
		{
			(**this)->mbk04_init();
			break;
		}

	};

	/*
	char* tmp_str = new char[256];
	unols_error_message((**this)->handler, stat, tmp_str);
	printf(tmp_str);
	*/
	(**this)->tested = true;
	return true;
}

void OLSModuleDevice::format_message(const char* msg, int err_code) const
{
	char tmp[max_buf_size] = {0};
	unols_error_message (handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	if ( (err_code & _VI_ERROR) != 0 )
		throw OLS_Err((boost::format(msg) % err_code % 
		codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void OLSModuleDevice::throw_error(int stat, QString _msg)
{
	//if ( (stat & _VI_ERROR) != 0 )
	if (stat)
	{
		if (_msg == "")
			format_message("Ошибка ОЛС 0x%X (%s)", stat);
		else
			format_message((_msg+" 0x%X (%s)").toLatin1().data(), stat);
	}
}

void OLSModuleDevice::wait_ready()
{
	int n =0;
	while (1)
	{
		ViUInt16 flag;
		int stat = unols_status_Q(handler, GENERATOR, &flag, NULL, NULL);
		throw_error(stat);
		if (flag == UNOLS_WAIT)
			return;
		n++;
		if (n>250)
			throw std::exception("Данные не были подготовлены");
		Sleep(20);
	}
}

void OLSModuleDevice::wait_sended(int _cycles)
{
	int n =0;
	while (1)
	{
		QApplication::processEvents();
		if (sent)
			return;
		ViUInt16 flag;
		int stat = unols_status_Q(handler, GENERATOR, &flag, NULL, NULL);
		throw_error(stat);
		if (flag == UNOLS_STOP)
			return;
		if (n++ > (250*_cycles))
			throw std::exception("Данные не были отправлены");
		Sleep(20);
	}
}

void OLSModuleDevice::wait_received(int count)
{
	int n = 0;
	while (1)
	{
		QApplication::processEvents();
		//if (received)
		//	return;
		ViUInt16 flag;
		int stat = unols_status_Q(handler, REGISTER, &flag, NULL, NULL);
		throw_error(stat);
		if (flag == UNOLS_STOP)
			return;
		n++;
		if (n>((float)count*1.1))
			throw std::exception("Данные не были получены");
		Sleep(100);
	}
}

void OLSModuleDevice::set_data(int _periods, const QByteArray& _mask, const QByteArray& _values)
{
	ViStatus stat;
	ViUInt32 periods_form[1];
	periods_form[0] = _periods;
	ViUInt32 cycles_form[1] = { 1 };

	stat = unols_config_mode(handler, GENERATOR | REGISTER, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat, "config_mode");

	stat = unols_write_dataKF(handler, _periods, 0, (void*)(_values.data()),
		(void*)(_mask.data()));//формирование tmp_periods периодов без смещения
	throw_error(stat, "write_data_kf");
	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat, "trigger_gen");
	stat = unols_trigger(handler, REGISTER); //подготовка
	throw_error(stat, "trigger_reg");
	wait_ready();
	received = 0;
}

void OLSModuleDevice::start_gen()
{
	ViStatus stat;
	stat = unols_trigger_ext(handler);
	throw_error(stat, "trigger_ext");
}

void OLSModuleDevice::set_channels(const Chan_group& chan_group,
	bool mask_flag, int _cycles, bool extern_trig, bool sync)
{
	ViUInt32 periods_form[1];
	int tmp_periods = chan_group.get_periods();
	periods_form[0] = tmp_periods;
	ViUInt32 cycles_form[1]={_cycles};
	if (_cycles == -1)
		cycles_form[0]=1;

	boost::shared_array<VERY_LONG> tmp_mask(new VERY_LONG[tmp_periods]);
	std::fill(tmp_mask.get(), tmp_mask.get()+tmp_periods, mask);
	SErrorLog::Instance().writeln("=============================================================");
	SErrorLog::Instance().writeln("ols output");
	SErrorLog::Instance().writeln(QString("%1 periods").arg(tmp_periods));
	if (_cycles != -1)
		SSignalClass::Instance().toLog(QString("%1 периодов записано в ОЛС").\
		arg(tmp_periods), ClientMessage::msgDebugLogging);

	if (tmp_periods ==1)
		SSignalClass::Instance().toLog(QString("данные 0x%1 маска 0x%2")\
			.arg(chan_group.get_data()[0], 32, 16, QChar('0'))\
			.arg(mask_flag ? (chan_group.get_mask()[0]) : (tmp_mask.get()[0]), 32, 16, QChar('0')),
		ClientMessage::msgDebugLogging);
	//for (int i =0 ; i< tmp_periods; i++)
	//	SErrorLog::Instance().writeln(QString::number(chan_group.get_data()[i], 16) +(mask_flag?(" " +QString::number(chan_group.get_mask()[i], 16)):""));

	SErrorLog::Instance().writeln("=============================================================");
	int stat = unols_stop(handler, GENERATOR);
	throw_error(stat);
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);
	stat = unols_write_dataKF(handler, tmp_periods, 0, (void*)(chan_group.get_data()),
		(void*)(mask_flag ? chan_group.get_mask():tmp_mask.get()));//формирование tmp_periods периодов без смещения
	throw_error(stat);
	if ( (_cycles == -1) && (!extern_trig) )
		stat = unols_set_mode(handler, GENERATOR, 1, 1, 0); //формирование однократный БЕсконечный
	else
		stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); //формирование однократный НЕбесконечный
	throw_error(stat);

	if (extern_trig)
	{
		stat = unols_synhro_trigger(handler, GENERATOR, 2); // внешний
		throw_error(stat);
	}
	else
	{
		stat = unols_synhro_trigger(handler, GENERATOR, 0); // программный
		throw_error(stat);
	}

	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	wait_ready();
	sent = false;
	if (!extern_trig && !sync)
	{
		stat = unols_trigger_imm(handler, GENERATOR); //запуск
		throw_error(stat);
	}
	if ((_cycles != -1) && !sync)
		wait_sended(_cycles);

}

void OLSModuleDevice::set_channel(int _chan, int _value)
{
	Chan_group chan_group(_chan, _chan, 1, true);
	chan_group.set_channels(QList<int>() << _value);
	SSignalClass::Instance().toProtocol(QString("Устанавливается канал %1 в состояние %2").arg(_chan).arg(_value));
	set_channels(chan_group);
}

void OLSModuleDevice::kprm_init(float _freq)
{
	kprd_init(_freq);
	mode = KPRM;
}
//------------------------------------------------------------------------------------------
void OLSModuleDevice::mpshr_init()
{
	mode = MPSHR;
	
	// задания источника и параметра частоты устройствам регистрации:
	// внутренний генератор, фронт, 1-ый диапазон
	int stat = unols_synhro_gener(handler, REGISTER, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_1, 
								( (int)(((5*1e-6/*200кГц*/)-UNOLS_T1_MIN)/UNOLS_T1_STEP) )*UNOLS_T1_STEP + UNOLS_T1_MIN); 
	throw_error(stat);

	// задание источника и параметра частоты устройству формирования:
	// внутренний генератор, фронт, 1-ый диапазон
	set_ols_freq(50*1e-6f);

	// программный запуск чтения/записи данных
	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);

	// завершающее событие - не код
	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);
	
	// режим выдачи - однократный, бесконечный, пошаговый режим отключен
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); 
	throw_error(stat);

	// обнуление входных/выходных сигналов
	ViUInt32 form_mask[2] = {0x001F000F, 0x001F000F};
//	ViUInt32 reg_mask[2]  = {0xFF003F00, 0xFF003F00};
	ViUInt32 reg_mask[2]  = {0xFFFFFFFF, 0xFFFFFFFF};
	
	stat = unols_config_channel(handler, GENERATOR, form_mask, form_mask, 0); 
	throw_error(stat);

	stat = unols_config_channel(handler, REGISTER, reg_mask, reg_mask, 1); 
	throw_error(stat);
	
	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);

	// задание уровней формирования сигналов
	ViReal64 u[4] = {5.0, 5.0, 5.0, 5.0};
	stat = unols_config_Uout(handler, u);
	throw_error(stat);	


	form_sost tmp_sost;
	tmp_sost.data[0] = 0x00000000;
	tmp_sost.data[1] = 0x00000000;

	tmp_sost.mask[0] = 0xFFFFFFFF;
	tmp_sost.mask[1] = 0xFFFFFFFF;
	stat = unols_write_dataKF(handler, 1, 0, (void*)(&tmp_sost.data),
		(void*)(&tmp_sost.mask));//формирование 1период без смещения
	throw_error(stat);

	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	wait_ready();
	stat = unols_trigger_imm(handler, GENERATOR); //запуск
	throw_error(stat);
}
//------------------------------------------------------------------------------------------
void OLSModuleDevice::kprd_init(float _freq)
{
	int stat;
	freq = _freq;
	mode = KPRD;
	set_ols_freq(_freq);

	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); // оба программный
	throw_error(stat);

	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); //оба не код
	throw_error(stat);
	//stat = unols_set_mode(handler, 1, 1, 1, 0); //регистрация однократный +бесконечный

	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); //формирование однократный +бесконечный
	throw_error(stat);

	ViUInt32 reg_mask[2] = {0x00000000,0x00000000};
	ViUInt32 form_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	stat = unols_config_channel(handler, REGISTER, reg_mask, form_mask, 0);//регистрация ... после форм-я - тек сост
	throw_error(stat);

	stat = unols_config_channel(handler, GENERATOR, form_mask, form_mask, 0);//формирование ... после форм-я - тек сост
	throw_error(stat);

	ViReal64 u[4] = {5.0, 5.0, 5.0, 5.0};
	stat = unols_config_Uout(handler,u);
	throw_error(stat);

	ViUInt32 periods_form[1]={1};
	ViUInt32 cycles_form[1]={1};
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);
	form_sost tmp_sost;
	tmp_sost.data[0] = 0x00000000;
	tmp_sost.data[1] = 0x00000000;

	tmp_sost.mask[0] = 0xFFFFFFFF;
	tmp_sost.mask[1] = 0xFFFFFFFF;
	stat = unols_write_dataKF(handler, 1, 0, (void*)(&tmp_sost.data),
		(void*)(&tmp_sost.mask));//формирование 1период без смещения
	throw_error(stat);
	
	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	wait_ready();
	stat = unols_trigger_imm(handler, GENERATOR); //запуск
	throw_error(stat);

}

void OLSModuleDevice::set_gen_state(ViUInt32* _mask, int _on)
{
	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	int stat = unols_config_channel(handler, GENERATOR, _mask, 
		both_mask, _on);//формирование ... после форм-я - тек сост
	throw_error(stat);
}

void OLSModuleDevice::gsch_init()
{
	mode = GSCH;
	//регистрация внешний фронт авто ...
	int stat = unols_synhro_gener(handler, REGISTER, UNOLS_INT_GEN, 
		UNOLS_FRONT, UNOLS_DI_1, CalcT((5*1e-6/*200кГц*/), UNOLS_T1_MIN, UNOLS_T1_STEP)); 
	throw_error(stat);

	//stat = unols_config_inpExt(handler, 2, 1);
	//throw_error(stat);

	set_ols_freq(50*1e-6f);

	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); // оба программный
	throw_error(stat);

	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); //оба не код
	throw_error(stat);
	//регистрация однократный +бесконечный
	//stat = unols_set_mode(handler, 1, 1, 1, 0); 

	//формирование однократный 
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); 
	throw_error(stat);

	ViUInt32 reg_mask[2]  = {0x000000FF,0x00000000};
	ViUInt32 form_mask[2] = {0xFFFFFFFC,0xFFFFFFFF};
	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask,0);
	throw_error(stat);

	//формирование ... после форм-я - тек сост
	stat = unols_config_channel(handler, GENERATOR, form_mask, both_mask,1);
	throw_error(stat);

	ViReal64 u[4] = {5.0,5.0,5.0,5.0};
	stat = unols_config_Uout(handler,u);
	throw_error(stat);

	ViUInt32 periods_form[1]={1};
	ViUInt32 cycles_form[1]={1};
	//форм 1пакет 1период 1цикл
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);
	throw_error(stat);
	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);
}

void OLSModuleDevice::mbk02_init(float _freq)
{
	//регистрация внешний фронт авто ...
	int stat = unols_synhro_gener(handler, REGISTER, 0, 1, 0, 30e-3); 
	throw_error(stat);

	set_ols_freq(_freq);

	stat = unols_set_synhro_mode(handler, UNOLS_MODE_SYNCH);
	throw_error(stat);

	// оба программный
	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);

	//оба не код
	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);
	//регистрация однократный +бесконечный
	//stat = unols_set_mode(handler, 1, 1, 1, 0);

	 //формирование однократный 
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0);
	throw_error(stat);

	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, REGISTER, both_mask, both_mask,0);
	throw_error(stat);

	//формирование ... после форм-я - тек сост
	stat = unols_config_channel(handler, GENERATOR, both_mask, both_mask,0);
	throw_error(stat);

	ViReal64 u[4] = { 5.0, 5.0, 5.0, 5.0 };
	stat = unols_config_Uout(handler, u);
	throw_error(stat);

}

void OLSModuleDevice::mbk04_init()
{
	mode = MBK04;
	int stat;
	//stat = unols_config_inpExt(handler, 3, 1);
	//throw_error(stat);

	//регистрация внешний фронт авто ...
	stat = unols_synhro_gener(handler, REGISTER | GENERATOR, UNOLS_EXT_GEN, UNOLS_SREZ, 0, 0);
	throw_error(stat);


	stat = unols_set_synhro_mode(handler, UNOLS_MODE_SYNCH);
	throw_error(stat);

	// оба программный
	stat = unols_synhro_trigger(handler, REGISTER | GENERATOR, 2);
	throw_error(stat);

	//оба не код
	stat = unols_synhro_stop(handler, REGISTER | GENERATOR, 0);
	throw_error(stat);
	//регистрация однократный +бесконечный
	//stat = unols_set_mode(handler, 1, 1, 1, 0);

	//формирование однократный 
	stat = unols_set_mode(handler, REGISTER | GENERATOR, 1, 0, 0);
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);

	ViUInt32 both_mask[2] = { 0xFFFFFFFF, 0xFFFFFFFF };
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, REGISTER | GENERATOR, both_mask, both_mask, 0);
	throw_error(stat);

	ViReal64 u[4] = { 5.0, 5.0, 5.0, 5.0 };
	//ViReal64 u[4] = { 3.3, 3.3, 3.3, 3.3 };
	stat = unols_config_Uout(handler, u);
	throw_error(stat);

}

void OLSModuleDevice::oscilator_init(float _freq)
{
	//stat = unols_config_inpExt(handler, 2, 1);
	//throw_error(stat);

	set_ols_freq(_freq);

	// оба программный
	int stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);

	//оба не код
	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);
	//регистрация однократный +бесконечный
	stat = unols_set_mode(handler, GENERATOR, 1, 1, 0); 

	//формирование однократный 
	//stat = unols_set_mode(handler, GENERATOR, 1, 0, 0);
	throw_error(stat);

	ViUInt32 reg_mask[2] = {0x00000000,0x00000000};
	ViUInt32 form_mask[2] = {0x00000000,0xFFFFFFFF};
	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask,0);
	throw_error(stat);

	//формирование ... после форм-я - тек сост
	stat = unols_config_channel(handler, GENERATOR, form_mask, both_mask,1);
	throw_error(stat);

	ViReal64 u[4] = {5.0, 5.0, 5.0, 5.0};
	stat = unols_config_Uout(handler,u);
	throw_error(stat);

	ViUInt32 periods_form[1]={1};
	ViUInt32 cycles_form[1]={1};
	//форм 1пакет 1период 1цикл
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);
	throw_error(stat);
	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);
}

void OLSModuleDevice::bkoi_init(int rezh)
{
	int stat;
	mode = BKOI;
	ViUInt32 tmp_buf;
	stat = unols_mModuleType_Q(handler, &tmp_buf);
	throw_error(stat, "Type_Q");
	if (tmp_buf==0)
	{
		stat = unols_mPrgPLD(handler,1);
		throw_error(stat);
	}

	stat = unols_mSet_modeKF(handler, rezh);
	throw_error(stat, "Set_modeKF");
	_rezh = rezh;

	stat = unols_mConfig_Uout(handler, 3.3);
	throw_error(stat, "Config_Uout");

	unsigned int device_slot;
	viGetAttribute(handler, VI_ATTR_SLOT, &device_slot);

	SRPCSignalClass::Instance().toLog(QString("install_handler_m ols%1").arg(device_slot & 0xFFF));
	stat = unols_mConfig_handlerKF(handler, &myOLSCallback_m, 0xF);
	throw_error(stat, "Config_handler");
}

void OLSModuleDevice::bkoi_init_read()
{
	int stat;
	mode = BKOI_READ;
	ViUInt32 tmp_buf;
	stat = unols_mModuleType_Q(handler, &tmp_buf);
	throw_error(stat, "Type_Q");
	if (tmp_buf == 0)
	{
		stat = unols_mPrgPLD(handler, 1);
		throw_error(stat);
	}

	stat = unols_mConfig_handlerKR(handler, &myOLSCallback_m_read, 0xF);
	throw_error(stat, "Config_handler");
}

void OLSModuleDevice::usu_init()
{
	mode = USU;
	int stat;
	//stat = unols_config_inpExt(handler, 3, 1);
	//throw_error(stat);

	//регистрация внешний фронт авто ...
	stat = unols_synhro_gener(handler, REGISTER | GENERATOR, UNOLS_EXT_GEN, UNOLS_FRONT, 0, 0);
	throw_error(stat);

	stat = unols_set_synhro_mode(handler, UNOLS_MODE_SYNCH);
	throw_error(stat);

	// оба программный
	stat = unols_synhro_trigger(handler, REGISTER | GENERATOR, 0);
	throw_error(stat);

	//оба не код
	stat = unols_synhro_stop(handler, REGISTER | GENERATOR, 0);
	throw_error(stat);
	//регистрация однократный +бесконечный
	//stat = unols_set_mode(handler, 1, 1, 1, 0);

	//формирование однократный 
	stat = unols_set_mode(handler, REGISTER | GENERATOR, 1, 0, 0);
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);


	ViUInt32 reg_mask[2] = { 0x0000FFFF, 0x0000FFFF };
	ViUInt32 form_mask[2] = { 0x00030000, 0x00030000 };
	ViUInt32 both_mask[2] = { 0xFFFFFFFF, 0xFFFFFFFF };
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask, 0);
	throw_error(stat);

	//формирование ... после форм-я - z сост
	stat = unols_config_channel(handler, GENERATOR, both_mask, both_mask, 1);
	throw_error(stat);

	ViReal64 u[4] = { 3.3, 3.3, 3.3, 3.3 };
	stat = unols_config_Uout(handler, u);
	throw_error(stat);

}

void OLSModuleDevice::usu_write_init()
{
	mode = USU_WRITE;
	int stat;
	//stat = unols_config_inpExt(handler, 3, 1);
	//throw_error(stat);

	//регистрация внешний фронт авто ...
	stat = unols_synhro_gener(handler, GENERATOR, UNOLS_EXT_GEN, UNOLS_FRONT, 0, 0);
	throw_error(stat);


	// оба программный
	stat = unols_synhro_trigger(handler, GENERATOR, 2);
	throw_error(stat);

	//оба не код
	stat = unols_synhro_stop(handler, GENERATOR, 0);
	throw_error(stat);
	//регистрация однократный +бесконечный
	//stat = unols_set_mode(handler, 1, 1, 1, 0);

	//формирование однократный 
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0);
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);

	ViUInt32 both_mask[2] = { 0x0000FFFF, 0x0000FFFF };
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, GENERATOR, both_mask, both_mask, 0);
	throw_error(stat);

	ViReal64 u[4] = { 5.0, 5.0, 5.0, 5.0 };
	stat = unols_config_Uout(handler, u);
	throw_error(stat);

}

void OLSModuleDevice::frame_init()
{
	int stat;
	mode = FRAME;
	
	stat = unols_config_inpExt(handler, 3, 1);
	throw_error(stat);

	stat = unols_synhro_gener(handler, GENERATOR, UNOLS_EXT_GEN, UNOLS_FRONT, 0, 0); 

	// оба программный
	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); 
	throw_error(stat);

	 //оба не код
	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0);
	throw_error(stat);
	//регистрация однократный +бесконечный
	//stat = unols_set_mode(handler, 1, 1, 1, 0); 

	//формирование однократный +бесконечный
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); 
	throw_error(stat);

	ViUInt32 reg_mask[2] = {0x00000000,0x00000000};
	ViUInt32 form_mask[2] = {0x0000000F,0x00000000};
	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	//регистрация ... после форм-я - тек сост
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask, 0);
	throw_error(stat);

	//формирование ... после форм-я - z сост
	stat = unols_config_channel(handler, GENERATOR, both_mask, both_mask, 1);
	throw_error(stat);

	ViReal64 u[4] = { 5.0, 5.0, 5.0, 5.0 };
	stat = unols_config_Uout(handler,u);
	throw_error(stat);

	ViUInt32 periods_form[1]={1};
	ViUInt32 cycles_form[1]={1};
	//форм 1пакет 1период 1цикл
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);

	form_sost tmp_sost;
	tmp_sost.data[0] = 0x000000FF;
	tmp_sost.data[1] = 0x00000000;
	tmp_sost.mask[0] = 0xFFFFFFFF;
	tmp_sost.mask[1] = 0xFFFFFFFF;
	//формирование 1период без смещения
	stat = unols_write_dataKF(handler, 1, 0, (void*)(&tmp_sost.data), (void*)(&tmp_sost.mask));
	throw_error(stat);
	/*
	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	wait_ready();
	stat = unols_trigger_imm(handler, GENERATOR); //запуск
	throw_error(stat);
	*/
}

float OLSModuleDevice::set_ols_freq_ext(float _freq)
{
	int stat = 0;

	ViReal64 freq = CalcT(_freq, UNOLS_T1_MIN, UNOLS_T1_STEP);

	if ((_freq > (50 * 1e-6 - 1e-7)) && (_freq < (50 * 1e-6 + 1e-7)))
	{
		//генератор внутренний фронт авто ...
		stat = unols_synhro_gener_ext(handler, 1, UNOLS_DI_1, freq);
	}
	if ((_freq) < UNOLS_T2_MIN)
	{
		//генератор внутренний фронт авто ...
		stat = unols_synhro_gener_ext(handler, 1, UNOLS_DI_1, freq);
	}
	else
	{
		//генератор внутренний фронт авто ...
		freq = CalcT(_freq, UNOLS_T2_MIN, UNOLS_T2_STEP);
		stat = unols_synhro_gener_ext(handler, 1, UNOLS_DI_2, freq);
	}
	throw_error(stat, "synchro_gener_ext");

	ViInt16 state;
	ViUInt16 diT;
	ViReal64 T;

	stat = unols_synhro_gener_ext_Q(handler, &state, &diT, &T);
	throw_error(stat, "synchro_gener_ext_q");
	return static_cast<float>(T);
}

float OLSModuleDevice::set_ols_freq(float _freq)
{
	int stat = 0;
	ViReal64 freq = CalcT(_freq, UNOLS_T1_MIN, UNOLS_T1_STEP);

	if ((_freq > (50*1e-6 - 1e-7))&&( _freq < (50*1e-6 + 1e-7)))
	{
		//генератор внутренний фронт авто ...
		stat = unols_synhro_gener(handler, GENERATOR, UNOLS_INT_GEN, 
		UNOLS_FRONT, UNOLS_DI_1,  freq); 
	}
	if ((_freq) < UNOLS_T2_MIN)
	{
		//генератор внутренний фронт авто ...
		stat = unols_synhro_gener(handler, GENERATOR, UNOLS_INT_GEN, 
			UNOLS_FRONT, UNOLS_DI_1, freq ); 
	}
	else
	{
		//генератор внутренний фронт авто ...
		stat = unols_synhro_gener(handler, GENERATOR, UNOLS_INT_GEN, 
		UNOLS_FRONT, UNOLS_DI_2,  CalcT (_freq, UNOLS_T2_MIN, UNOLS_T2_STEP)); 
	}
	throw_error(stat);

	ViUInt16 source;
	ViBoolean front;
	ViUInt16 diT;
	ViReal64 T;

	stat = unols_synhro_gener_Q(handler, GENERATOR, &source, &front, &diT, &T);
	throw_error(stat);
	return static_cast<float>(T);
}

float OLSModuleDevice::get_ols_freq()
{
	ViUInt16 source;
	ViBoolean front;
	ViUInt16 diT;
	ViReal64 T;

	int stat = unols_synhro_gener_Q(handler, GENERATOR, &source, &front, &diT, &T);
	throw_error(stat);
	return static_cast<float>(T);
}

void OLSModuleDevice::read_channels(int count, VERY_LONG* tmp_arr, bool _extern)
{
	ViUInt32 periods_form[1];
	periods_form[0] = count;
	ViUInt32 cycles_form[1]={1};
	int stat = unols_config_mode(handler, REGISTER, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);

	stat = unols_trigger(handler, REGISTER); //подготовка
	throw_error(stat);
		
	received = 0;
	if (!_extern)
	{
		stat = unols_trigger_imm(handler, REGISTER); //запуск
		throw_error(stat);
	}

	wait_received(count);
	stat = unols_read_allData(handler, REGISTER, count, 0, tmp_arr);
	throw_error(stat);
}

DWORD* OLSModuleDevice::read_data(int count)
{
	DWORD* tmp_arr = new DWORD[count];

	int stat = unols_read_allData(handler, REGISTER, count, 0, tmp_arr);
	throw_error(stat); // FIXME! Утечка памяти!

	return tmp_arr;
}

QByteArray OLSModuleDevice::read_data_arr(int count)
{
	QByteArray tmp_arr;
	tmp_arr.resize(count*(64 / 8));
	int stat = unols_read_allData(handler, REGISTER, count, 0, tmp_arr.data());
	throw_error(stat, "read_data_arr");

	return std::move(tmp_arr);
}

void Chan_group::set_channels(const QList<int>& chan_list, int n)
{
	if (n > cur_periods)
		throw std::exception("out range period");

	if (pos)
		chan_data[n] = 0;
	else
		chan_data[n] = mask;

	add_channels(chan_list, n);
}

void Chan_group::add_channels(const QList<int>& chan_list, int n)
{
	for (int i = 0; i<chan_list.count(); i++)
	{
		VERY_LONG tmp_bit = 1i64 << chan_list.at(i);
		if (pos)
			chan_data[n] |= tmp_bit;
		else
			chan_data[n] &= (mask-tmp_bit);
	}
}

void Chan_group::set_channels(int _chan, int n)
{
	VERY_LONG tmp_bit = 1i64 << _chan;
	if (pos)
		chan_data[n] = tmp_bit;
	else
		chan_data[n] = mask & (mask-tmp_bit);
}

void Chan_group::add_channels_mask(VERY_LONG chans, int n)
{
	chan_data[n] |= chans;
}
void Chan_group::set_channels_mask(VERY_LONG chans, int n)
{
	chan_data[n] = chans;
}

void OLSModuleDevice::init()
{
	int stat = unols_init(get_rsrc_addr(), 1, 1, &handler);
	if(stat)
	{
		throw std::exception("модуль ОЛС: Ошибка инициализации");
	}
}

void OLSModuleDevice::deinit()
{
	unols_close(handler);
}

OLSModuleDevice::OLSModuleDevice(ViRsrc _addr) : HWDevice(_addr), mode(NONE)
{
	// FIXME: boost::assign
	frame_modes["ШПК"] = UNOLS_mMODE_PRSK;
	frame_modes["УПК"] = UNOLS_mMODE_PRUK;
	frame_modes["ФКПЧ"] = UNOLS_mMODE_FRUK;

	frame_periods["ШПК"] = UNOLS_mPERIODS_RS;
	frame_periods["УПК"] = UNOLS_mPERIODS_RU;
	frame_periods["ФКПЧ"] = UNOLS_mPERIODS_RF;

	init();
}


OLSModuleDevice::~OLSModuleDevice()
{
	deinit();
}

OLSModule::OLSModule()
{
	for (int i = 0 ; i < 8; i++)
		OLSModuleDevice::m_send_interrupts.insert(i, 0);

	RenewDevices();
#ifdef FIRST_SERVER
	add_dep("КПРД");
	add_dep("КПРМ");
	add_dep("ГСЧ");
	add_dep("МПШ МПР");
#elif SECOND_SERVER
	add_dep("кадр1");
	add_dep("кадр2");
	add_dep("ШПК1");
	add_dep("ШПК2");
	add_dep("ШПК3");
	add_dep("ШПК4");
	add_dep("УПК1");
	add_dep("УПК2");
	add_dep("УПК3");
	add_dep("УПК4");
#elif BKOI1_SERVER
	add_dep("БКОИ прием");
#elif BKOI2_SERVER
	add_dep("УСУ_прием");
	add_dep("УСУ_запись");
	add_dep("ШПК");
	add_dep("УПК");
#elif MBK04_SERVER
	add_dep("ОЛС 1");
	add_dep("ОЛС 2");
	add_dep("ОЛС 3");
	add_dep("ОЛС 4");
#endif 
}


void OLSModule::RenewDevices()
{
	SearchDevices<OLSModuleDevice>("ОЛС", UNOLS_MODEL_CODE);
}

void OLSModuleDevice::stop_ols(int _device)
{
	int stat = unols_stop(handler, _device);
	throw_error(stat);
}

void OLSModuleDevice::set_frame_mode(QString _mode)
{
	int stat = unols_mSet_modeKF(handler, frame_modes[_mode]);
	throw_error(stat);
	frame_type = _mode;
}

ViStatus OLSModuleDevice::unols_mWrite_dataKF_remastered(ViSession vi, QString file_name)
{
	UNOLS_data *Data;
	ViStatus stat = 0;
	ViUInt32 ofset = 0;
	boost::shared_array<ViUInt8> data;   
	ViUInt32 periodPacks;
	ViUInt32 refPeriods;
	int block_size = 10000000;

	ViUInt16 value;
	stat = viGetAttribute(vi, VI_ATTR_USER_DATA, (ViPAttrState) &Data);
	throw_error(stat);

	refPeriods = frame_periods[frame_type];
	
	try
	{
		QFile frame_file(file_name);
		frame_file.open(QIODevice::ReadOnly);
		if (frame_file.atEnd())
			throw_error(UNOLS_ERROR_READ_HDL);
		else
			data = boost::shared_array<ViUInt8>(new ViUInt8[block_size]);
		
		(Data->mCurPacksKF==0)? (ofset=0):(ofset=Data->ADR[0]);
		stat = viOut32(vi, VI_A24_SPACE, UNOLS_Rg5KF, ofset);
		throw_error(stat);

		int file_size = 0;
		while(!frame_file.atEnd())
		{
			//SSignalClass::Instance().toProtocol("new_part");
			int bytes_read = frame_file.read((char*)(data.get()), block_size);
			file_size += bytes_read;
			//SSignalClass::Instance().toProtocol("file read");
			stat = viMoveOut32 (vi, VI_A24_SPACE, UNOLS_Rg6KF, bytes_read/4,(ViUInt32*)(data.get()));
			throw_error(stat);
		}

		//SSignalClass::Instance().toProtocol(QString("file_size %1").arg(file_size));
		periodPacks=(file_size*8)/UNOLS_mCHAN_KF;
		frame_file.close(); 		

		frame_count++;
		Data->mCurPacksKF++;
		stat = unols_mConfig_mode_KF2 (vi, frame_count, frame_count, periodPacks);
		throw_error(stat);
		data.reset();	
	}
	catch(std::exception &e)
	{
		data.reset();
		throw e;
	}
	return	0;

}

void OLSModuleDevice::In32(ViSession vi, ViBusAddress offset, ViUInt32& buf32)
{
	int stat = viIn32(vi, VI_A24_SPACE, offset, (ViPUInt32)(&buf32));
	throw_error(stat);
}

void OLSModuleDevice::Out32(ViSession vi, ViBusAddress offset, ViUInt32 buf32)
{
	int stat = viOut32(vi, VI_A24_SPACE, offset, buf32);
	throw_error(stat);
}


ViStatus OLSModuleDevice::unols_mRead_dataKR_remastered(ViSession vi, int packet, QString dir_name)
{
	ViStatus stat = 0;
	UNOLS_data *Data;
	/////
	ViUInt16 devise = 0x1;
	ViUInt32 j = 0, n;
	ViInt32 f_date_hdl;
	ViInt32 size, sizeRead, sizeWrite, sizeReadEnd = 0;
	ViUInt32 ddd;

	ViUInt32  i;   // количество периодов текущего кадра в байтах
	ViInt32 sizePacks = 0;
	//ViUInt32 sizePacks=0, i;   // количество периодов текущего кадра в байтах     
	ViUInt32 sizePacksRead = 0; // объем ОЗУ в байтах выравненный  до кратности 32 байтам те одному адресу
								// и без остатка от предыдущего кадра
	ViUInt32 freq, ofset, periodBegin, periodEnd, curPack = 0;

	QString fileIK15 = ".ik15";
	QString fileIK8 = ".ik8";

	/////////

	stat = viGetAttribute(vi, VI_ATTR_USER_DATA, (ViPAttrState)&Data);
	throw_error(stat);


	In32(vi, UNOLS_Rg27KR, curPack);
	if (packet>curPack)
		return(UNOLS_ERROR_READ_KR);

	freq = Data->mTypeDate[devise - 1];
	//	sprintf(&str[0],"%04d%s", packet, "mbk");  
	//    sprintf(file_name,"%s%c%s%s", directory_name,'\\',&str[0], freq?fileIK15:fileIK8);  
	//        sprintf(&str[0],"%04d%s", packet-1, "mbk"); 
	QString str = QString("%1mbk").arg(packet, 4, 10, QChar('0'));
	QString file_name = QString("%1%2%3").arg(dir_name).arg(str).arg(freq ? fileIK15 : fileIK8);


	//sprintf(&str[0], "%04d%s", packet - 1, "mbk");
	//sprintf(file_name, "%s%s%s", directory_name, &str[0], freq ? fileIK15 : fileIK8);

#ifdef WRITE_DBG  
	// ОТЛАДКА =======================================================
	sizePacks = 0;
	Out32(vi, UNOLS_Rg8KR, sizePacks);  // запись номера пакета -1   
	for (i = 0; i<4; i++) {
		N = PERIOD_RAM[i];
		Out32(vi, UNOLS_Rg28KR, N); // чтение длительности в периодах (конец)   
		Out32(vi, UNOLS_Rg9KR, j);      // пуск записи
	}
	n = 0;
	for (i = 0; i<4; i++) {
		ddd = dataPERIOD[i];
		a = PERIOD[i];
		for (j = 0; j<PERIOD[i]; j++) {
			DATA[n] = ddd; n++;
		}
	}
	status = unols_mWrite_DataOZU(vi, 0x1, 300, 0, &DATA[0]);
	status = unols_mRead_DataOZU(vi, 0x1, 300, 0, &DATA1[0]);

	// ОТЛАДКА ======================================================= 
#endif	  

	std::unique_ptr<unsigned char[]> data(new unsigned char[UNOLS_mBLOCK_SIZE_MAX + 20]);
	//std::array<unsigned char, UNOLS_mBLOCK_SIZE_MAX + 20> data;

	//unsigned char* data = new unsigned char[UNOLS_mBLOCK_SIZE_MAX + 20];

	memset(data.get(), 0, UNOLS_mBLOCK_SIZE_MAX);
	QFile out_file(file_name);
	out_file.open(QIODevice::WriteOnly);

	// Вычисление длины кадра в байтах 
	//(sizePacks - должна читаться из регистров аппаратуры ) 
	ofset = packet - 1;
	// Конец блока
	Out32(vi, UNOLS_Rg8KR, ofset);  // запись номера пакета -1     
	In32(vi, UNOLS_Rg9KR, j);      // пуск записи
	In32(vi, UNOLS_Rg28KR, periodEnd); // чтение длительности в периодах (конец)

	periodBegin = 0;
	if (packet>1) {
		// Начало блока
		ofset = packet - 2;
		Out32(vi, UNOLS_Rg8KR, ofset);  // запись номера пакета -2     
		In32(vi, UNOLS_Rg9KR, j);      // пуск записи
		In32(vi, UNOLS_Rg28KR, periodBegin); // чтение длительности в периодах (начало) 
											 //	sizePacks-=sizeReadEnd; // 
	}

	//	printf("periodEnd= %X \n",periodEnd);  
	//	printf("periodBegin= %X \n",periodBegin);  

	//   Коррекция от 10.04	 15ю57  
	//   if(packet>1)
	//		  periodBegin++;
	//	 periodEnd+=1;   


	//	 if(packet>1){             /*****************/
	//		   periodBegin++;	  /*****************/
	//		   periodBegin++;	  /*****************/ 
	//	 }	   

	if (packet>1){
		periodBegin = periodBegin + packet - 1;
		periodEnd = periodEnd + packet;
		// printf("\n packet=%d", packet);
		//	printf("periodEnd= %X \n",periodEnd);  
		// 	printf("periodBegin= %X \n",periodBegin);  
	}
	else
		periodEnd++;

	sizePacks = periodEnd - periodBegin;   //  Размер пакета в  периодах (байтах)  без выравнивания
	if (sizePacks <= 0)
		throw_error(UNOLS_ERROR_PACKET_KR);
	// -------------------------------------------
	// Вычисление начального адреса кадра  
	ofset = periodBegin / 16;         	//(по одному адресу содержится 16 байта 

	Out32(vi, UNOLS_Rg5KR, ofset);
	//     printf("ofset=%X \n\n",ofset); 

	sizePacksRead = periodEnd / 16;    // конец пакета в адресах
	if (periodEnd % 16)
		sizePacksRead++;		    // АДРЕС КОНЦА БЛОКА
	sizePacksRead -= ofset;		    // количество  читаемых  адресов
	sizePacksRead *= 16;			    // количество читаемых байт  c  выравненными границами нижними !!!

	if (periodBegin % 16) {
		// Чтение начальных данных не кратных 16
		ViUInt32 i = 0, j;
		j = 16 - periodBegin % 16;
		n = periodBegin % 16;

		//		printf("%16 n= %d \n",n); 
		//		printf("количество j= %d \n",j); 
		if (j>sizePacks)
			j = sizePacks;
		stat = viMoveIn32(vi, VI_A24_SPACE, UNOLS_Rg6KR, 4, (ViUInt32*)(data.get()));
		throw_error(stat);
		if (out_file.write((char*)(data.get() + 5), j) != j)
			throw_error(UNOLS_ERROR_WRITE_FILE);

		sizePacksRead -= 16;
		sizePacks -= j;
		if (sizePacks <= 0)
			throw_error(UNOLS_ERROR_READ_KR);
	}
	n = sizePacksRead / UNOLS_mBLOCK_SIZE_MAX;         // количество блоков чтения/записи 
	size = sizePacksRead%UNOLS_mBLOCK_SIZE_MAX;      // размер последнего блока в байтах

	j = 0;
	if (sizePacks % 16) {
		j = 16 - sizePacks % 16;
	}
	(n) ? (sizePacksRead = UNOLS_mBLOCK_SIZE_MAX) : (sizePacksRead = size);
	if (size)
		n++;
	if (n == 1) {
		if (sizeReadEnd == 0)
			sizeReadEnd = sizePacksRead;
		sizeReadEnd -= j;
	}

	do
	{
		memset(data.get(), 0, UNOLS_mBLOCK_SIZE_MAX);
		
		sizeRead = sizePacksRead / 4;
		stat = viMoveIn32(vi, VI_A24_SPACE, UNOLS_Rg6KR, sizeRead, (ViUInt32*)(data.get()));
		throw_error(stat);
		int write_size = (n == 1) ? sizeReadEnd : sizePacksRead;
		if (out_file.write((char*)(data.get()), write_size) != write_size)
			throw_error(UNOLS_ERROR_WRITE_FILE);

		n--;
		if (n == 1) {
			sizePacksRead = size;
			if (sizeReadEnd == 0)
				sizeReadEnd = sizePacksRead;
			sizeReadEnd -= j;
		}
	} while (n);

	out_file.close();
	return	stat;
}

void OLSModuleDevice::load_frame(QString _path, bool remastered)
{
	if (remastered)
		unols_mWrite_dataKF_remastered(handler, _path);
	else
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		std::string path = codec->fromUnicode(_path);
		ViUInt32 tmp_adr = 0;
		int stat = unols_mWrite_dataKF(handler, static_cast<ViChar*>(const_cast<char*>(path.c_str())), &tmp_adr);
		throw_error(stat);
	}
}

void OLSModuleDevice::set_frames_count(int _count)
{
	int stat = unols_mConfig_modeKF(handler, _count);
	throw_error(stat);
}
void OLSModuleDevice::start_frames(int _frame_count)
{
	//int stat = unols_mConfig_modeKF(handler, _frame_count);
	//throw_error(stat);
	unsigned int device_slot;
	viGetAttribute(handler, VI_ATTR_SLOT, &device_slot);
	m_send_interrupts[device_slot & 0xFFF] = 0;
	
	int stat = unols_mStart(handler, 2);
	throw_error(stat);
	SSignalClass::Instance().toProtocol(QString("Запущен ОЛС %1").arg(device_slot & 0xFFF));
}

void OLSModuleDevice::stop_frames()
{
	int stat = unols_mStop(handler, 2);
	throw_error(stat);
}

void OLSModuleDevice::reset_frames()
{
	int stat = unols_mReset_DDR(handler, 2);
	throw_error(stat);
}

void OLSModuleDevice::set_ols_Uout(ViReal64 Uout)
{
	int stat = unols_mConfig_Uout(handler,Uout);
	throw_error(stat);
}

int OLSModuleDevice::get_state()
{
	ViUInt16 flag;
	int stat = unols_status_Q(handler, GENERATOR, &flag, NULL, NULL);
	throw_error(stat);
	return flag;
}

void OLSModuleDevice::config_ols_recieve(ViInt32 freq, ViInt32 count)
{
	
	int stat = unols_reset(handler);
	throw_error(stat);
	bkoi_init_read();
	stat = unols_mSet_freqKR(handler, freq);
	throw_error(stat);
	stat = unols_mConfig_modeKR(handler, count);
	m_read = false;
	m_frames_read = 0;
	frame_count = int(count);
	throw_error(stat);
	stat = unols_mStart(handler, 1);
	throw_error(stat);
}

void OLSModuleDevice::save_from_ols(QString path)
{
	if (m_read)
	{
		framenum = 0;
		for (int i = 1; i <= frame_count; i++)
		{
			//int stat = unols_mRead_dataKR(handler, i, path.toLocal8Bit().data());
			int stat = unols_mRead_dataKR_remastered(handler, i, path);
			++framenum;
			throw_error(stat);
		}
		m_read = false;
	}
	else
		SSignalClass::Instance().toProtocol("Не все кадры приняты");

}

int OLSModuleDevice::getFrameInfo()
{
	return framenum;
}

void OLSModuleDevice::reset_ols()
{
	int stat = unols_reset(handler);
	throw_error(stat);
}


void OLSModuleDevice::usu_config()
{
	int stat = unols_synhro_trigger(handler, GENERATOR, 0); // внешний
	throw_error(stat);
	stat = unols_synhro_trigger(handler, REGISTER, 0); // внешний
	throw_error(stat);
}