#include "omnibus.h"
#include "OMNI_monitor.h"

#include <sstream>
#include <iomanip>
#pragma warning (push, 0)
#include <boost/format.hpp>
#pragma warning (pop)

using std::string;

//#include "../crashlib/Trace.h"

OMNI_Monitor::OMNI_Monitor(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel)
{
	//Trace T("OMNI_Monitor::OMNI_Monitor");

	HCARD hCard = omni_interface->getCardDescriptor();
	card_interface = omni_interface;
	cur_channel = channel;
	cur_core = card_interface->getCurCore();

	//T << QString("cur_core %1 cur_channel %2").arg(cur_core).arg(channel).toStdString() << std::endl;

	int errval = BTI1553_MonConfig(MONCFG1553_DEFAULT, cur_channel, cur_core);

	if (errval < 0)
		throw OMNI_MON_Error((boost::format("Ошибка конфигурирования канала %i ядра %i в режиме монитора (код ошибки %i)") 
																		% cur_channel % cur_core % errval).str().c_str(), errval);

	try
	{
		seq_handler = SEQ_Handler::Factory(omni_interface);
	}
	catch(...)
	{
		BTI1553_MonConfig(MONCFG1553_DEFAULT | BCCFG1553_DISABLE, cur_channel, cur_core);
		throw;
	}
}

OMNI_Monitor::~OMNI_Monitor()
{
	//Trace T("OMNI_Monitor::~OMNI_Monitor");
	//T << QString("cur_core %1 cur_channel %2").arg(cur_core).arg(cur_channel).toStdString() << std::endl;

	BTI1553_MonConfig(MONCFG1553_DEFAULT | BCCFG1553_DISABLE, cur_channel, cur_core);
}

void OMNI_Monitor::read_monitor(SEQ_Handler::MSGLIST& msg_list)
{
	//Trace T("OMNI_Monitor::read_monitor");
	//seq_handler->read_seq();
	//seq_handler->read_list(cur_channel, msg_list);
	throw std::runtime_error("not implemented");
}

void OMNI_Monitor::fetch_all_chans(SEQ_Handler::MSGLIST& msg_list)
{
	seq_handler->read_seq();
	seq_handler->fetch_all(msg_list);
}

SEQ_Handler::SEQ_Handler(OMNIBUS_INTERFACE *omni_interface)
{
	//Trace T("SEQ_Handler::SEQ_Handler");
	timeformat = boost::format("%02i:%02i:%02i.%03i.%03i ");
	HCARD hCard = omni_interface->getCardDescriptor();
	card_interface = omni_interface;
	cur_core = card_interface->getCurCore();
	int errval = BTICard_SeqConfig(SEQCFG_DEFAULT 
#ifdef SEQREAD_DMA
		| SEQCFG_DMA 
#endif
		| SEQCFG_128K, cur_core); //Что если воткнуть SEQCFG_ALLAVAIL?

	if (errval < 0)
		throw OMNI_MON_Error((boost::format("Ошибка настройки последовательных записей %i на ядре %i (%s).") % errval % cur_core % BTICard_ErrDescStr(errval,hCard)).str().c_str(), errval);

/**
*
*  Configure the IRIG timer. (DEFAULT -> bit rate = IRIGB, internal, slave/receiver)
*  Sequential monitor will store IRIG time in sequential records
*
**/

	errval = BTICard_IRIGConfig(IRIGCFG_DEFAULT, cur_core);

	if (errval < 0)
		throw OMNI_MON_Error((boost::format("Ошибка настройки таймера для режима монитора %i на ядре %i (%s).") % errval % cur_core % BTICard_ErrDescStr(errval,cur_core)).str().c_str(), errval);

	timetagIsBCD = (TIMETAG_FORMAT_BCD == BTICard_TimerStatus(cur_core));
	//T << QString("timetagIsBCD %1").arg(timetagIsBCD ? "true" : "false").toStdString() << std::endl;

/**
*
*  Synchronize the on core IRIG timer with the computer local time
*
**/
	struct tm    *curtime;
	BTIIRIGTIME  irigtime;
	time_t       long_time;

	time( &long_time );								/* Get time as long integer.			*/
	curtime = localtime( &long_time );				/* Convert to local time.				*/

	irigtime.days  = (USHORT)curtime->tm_yday;		/* Day of year (0 - 365; January 1 = 0) */
	irigtime.hours = (USHORT)curtime->tm_hour;		/* Hours after midnight (0 - 23)		*/
	irigtime.min   = (USHORT)curtime->tm_min;		/* Minutes after hour (0 - 59)			*/
	irigtime.sec   = (USHORT)curtime->tm_sec;		/* Seconds after minute (0 - 59)		*/
	irigtime.msec  = 0;					/* The tm structure does not include milliseconds.	*/
	irigtime.usec  = 0;					/* The tm structure does not include microseconds.	*/

	errval = BTICard_IRIGWr(&irigtime, cur_core);
	if (errval < 0)
		throw OMNI_MON_Error((boost::format("Ошибка синхронизации таймера %i на ядре %i (%s)") % errval % cur_core % BTICard_ErrDescStr(errval, cur_core)).str().c_str(), errval);
}

ULONG SEQ_Handler::read_avaliable_data()
{
	seq_counter.clear();
	seq_counter.start("мс");
#ifdef SEQREAD_DMA
	return BTICard_SeqDMARd(seqbuf, BUF_SIZE, cur_core);
#elif defined(SEQREAD_COMM)
	return BTICard_SeqCommRd(seqbuf, BUF_SIZE, cur_core);
#else
	ULONG blkcnt;
	return BTICard_SeqBlkRd(seqbuf, BUF_SIZE, &blkcnt, cur_core)
#endif
}

void SEQ_Handler::seqqueue_watchdog()
{

}

void SEQ_Handler::read_seq()
{
	//Trace T("SEQ_Handler::read_seq");

	LPSEQRECORD1553 pRec1553 = NULL;
	LPSEQRECORDMORE1553 pRecMore = NULL;

	SEQFINDINFO sfinfo;

	/* Empty entire contents of sequential monitor into a buffer. */
	bool check_queue = true;
	while (ULONG seqcount = read_avaliable_data())
	{
		int tt = seq_counter.elapsed();
		check_queue = false;
		BTICard_SeqFindInit(seqbuf, seqcount, &sfinfo);

		//T << QString("seqcount %1").arg(`).toStdString() << std::endl;

		static int i = 0;
		while(!BTICard_SeqFindNext1553(&pRec1553,&sfinfo))
		{
			/* Get extended data for this record. */
			{
				Counter cnstr_cnt;
				cnstr_cnt.start("мкс"); 

				BTICard_SeqFindMore1553(&pRecMore,pRec1553);

				if (!timetagIsBCD)
				{
					//Convert binary timetag to BCD
					BTICard_IRIGTimeBinToBCD(&(pRecMore->timestamph),
											 &(pRec1553->timestamp),
											 pRecMore->timestamph,
											 pRec1553->timestamp);
				}
				qDebug() << "find more: " << cnstr_cnt.elapsed();
			}

			//OMNI_msg tmp_msg(pRec1553, pRecMore);
			//msg_map[static_cast<CHANNELS>(tmp_msg.chan)].push_back(tmp_msg);
			msgs.push_back(OMNI_msg(pRec1553, pRecMore));

			if (i++ % 1000 == 0)
			{
				qDebug() << "1000 msgs: " << seq_counter.elapsed();
			}
		}
		qDebug() << seqcount << " " << tt << " " << seq_counter.elapsed() - tt;
	}
	seq_counter.stop();
	if (check_queue)
	{
		BOOL status = BTICard_SeqStatus(cur_core);
		switch (status)
		{
		case STAT_EMPTY: // всё ок
			break;
		case STAT_PARTIAL: // всё ок
			break;
		case STAT_FULL: // надо перезапустить 
			BTICard_SeqStart(cur_core);
			throw OMNI_MON_Error("У монитора переполнился буфер сообщений!", 0);
			break;
		case STAT_OFF: // не должно быть такого
			BTICard_SeqConfig(SEQCFG_DEFAULT 
#ifdef SEQREAD_DMA
				| SEQCFG_DMA 
#endif
				| SEQCFG_128K, cur_core); //Что если воткнуть SEQCFG_ALLAVAIL?
			BTICard_SeqStart(cur_core); //Воткни сюда вывод результата. Просто функция выполняется несколько раз подряд. Так мы определим, удавалось ли ей запускать ебуффер раньше
			throw OMNI_MON_Error("У монитора выключен буфер сообщений!", 0);
			break;
		default:
			throw OMNI_MON_Error("Недопустимое состояние буфера монитора!!", 0);
		}
	}
}

void SEQ_Handler::read_list(CHANNELS chan, SEQ_Handler::MSGLIST& msg_list)
{
	//Trace T("SEQ_Handler::read_list");
	//T << QString("chan %1").arg(chan).toStdString() << std::endl;

	//auto& chanMsgs = msg_map[chan];
	//std::copy(chanMsgs.cbegin(), chanMsgs.cend(), std::back_inserter(msg_list));
	//chanMsgs.clear();
	throw std::runtime_error("not supported!");
}


void SEQ_Handler::fetch_all(MSGLIST& msg_list)
{
	std::copy(msgs.cbegin(), msgs.cend(), std::back_inserter(msg_list));
	msgs.clear();
}


std::string OMNI_Monitor::timeStamp()
{
	return seq_handler->timeStamp();
}


std::string SEQ_Handler::timeStamp()
{
	//Trace T("SEQ_Handler::timeStamp");
	//T << QString("cur_core %1").arg(cur_core).toStdString() << std::endl;
	BTIIRIGTIME tmp_time;
	BTICard_IRIGRd(&tmp_time, cur_core);
	timeformat.clear();
	return (timeformat	%  tmp_time.hours
														%  tmp_time.min
														%  tmp_time.sec
														%  tmp_time.msec
														%  tmp_time.usec).str();
}

SEQ_Handler* SEQ_Handler::Factory(OMNIBUS_INTERFACE* omni_interface)
{
	SEQ_Handler* ret = nullptr;

	static std::map<OMNIBUS_INTERFACE*, SEQ_Handler*> cache;
	auto it = cache.find(omni_interface);
	if (it == cache.end())
	{
		ret = new SEQ_Handler(omni_interface);
		cache[omni_interface] = ret;
	}
	else
	{
		ret = it->second;
	}

	return ret;
}

//////////////////////////////////////////////////////////////////////////

#include "Counters.hpp"

OMNI_msg::OMNI_msg(LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore)
	: chan(-1), swd(NO_SWD), swd2(NO_SWD), cwd(INVALID_CWD), cwd2(INVALID_CWD), 
	receive(false), isF4(false), reserveBus(false),
	F4code(-1), addr(-1), saddr(-1),
	noReply(0), abMsgError(0), abServiceRequest(0), abBroadcast(0), abBusy(0),
	abFailure(0), abBusControl(0), abOuFailure(0), 
	haveError(0), errProtocol(0), errSync(0), errDatacount(0), errManchester(0),
	errParity(0), errWord(0), errRetry(0), errSystem(0)
{
	Counter cnstr_cnt;
	cnstr_cnt.start("мкс"); 
	Parse1553(pRec1553, pRecMore);
	auto firstMark = cnstr_cnt.elapsed();
	BuildDescription();
	qDebug() << "msg construct: 1: " << firstMark << " 2 : " << cnstr_cnt.elapsed();
}

inline static std::string formatMsgPart(const std::string& descr, const int value)
{
	static boost::format fmt(" %s 0x%04X");
	fmt.clear();
	return boost::str(fmt % descr % value);
}

void OMNI_msg::Parse1553( LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore )
{
	static boost::format timeformat("%02i:%02i:%02i.%03i.%03i");
	timeformat.clear();

	int days = BTICard_IRIGFieldGetDays	(pRecMore->timestamph, pRec1553->timestamp);
	int hours = BTICard_IRIGFieldGetHours	(pRecMore->timestamph, pRec1553->timestamp);
	int minutes = BTICard_IRIGFieldGetMin		(pRecMore->timestamph, pRec1553->timestamp);
	int seconds = BTICard_IRIGFieldGetSec		(pRecMore->timestamph, pRec1553->timestamp);
	int millisec = BTICard_IRIGFieldGetMillisec	(pRecMore->timestamph, pRec1553->timestamp);
	int microsec = BTICard_IRIGFieldGetMicrosec	(pRecMore->timestamph, pRec1553->timestamp);
	this->time_stamp = (timeformat % hours %  minutes % seconds % millisec % microsec).str();

	this->raw_time_stamp = 0;
		//static_cast<uint64_t>(days) * 24 * 60 * 60 * 1e6 + 
		//static_cast<uint64_t>(hours) * 60 * 60 * 1e6 +
		//static_cast<uint64_t>(minutes) * 60 * 1e6 +
		//static_cast<uint64_t>(seconds) * 1e6 + 
		//static_cast<uint64_t>(millisec) * 1e3 +
		//static_cast<uint64_t>(microsec);

	this->chan			= (pRec1553->activity & MSGACT1553_CHMASK) >> MSGACT1553_CHSHIFT;

	this->haveError		= (pRec1553->error & MSGERR1553_ANYERR)		? 1 : 0;

	this->errProtocol   = (pRec1553->error & MSGERR1553_PROTOCOL)	? 1 : 0;
	this->errSync		= (pRec1553->error & MSGERR1553_SYNC)		? 1 : 0; 
	this->errDatacount  = (pRec1553->error & MSGERR1553_DATACOUNT)	? 1 : 0;
	this->errManchester = (pRec1553->error & MSGERR1553_MANCH)		? 1 : 0;
	this->errParity		= (pRec1553->error & MSGERR1553_PARITY)		? 1 : 0;
	this->errWord		= (pRec1553->error & MSGERR1553_WORD)		? 1 : 0;
	this->errRetry		= (pRec1553->error & MSGERR1553_RETRY)		? 1 : 0;
	this->errSystem		= (pRec1553->error & MSGERR1553_SYSTEM)		? 1 : 0;
	
	this->noReply		= (pRec1553->error & MSGERR1553_NORESP)		? 1 : 0;

	if (pRec1553->activity & MSGACT1553_RCVCWD1) 
	{
		this->cwd = pRec1553->cwd1;

		int msg_rt = 0;
		BTI1553_ValUnpackCWD(this->cwd, &this->addr, &msg_rt, &this->saddr, &this->F4code);
		this->receive = (msg_rt != 0);

		this->isF4 = (this->saddr == 0) || (this->saddr == 31);
		this->reserveBus = (pRec1553->activity & MSGACT1553_BUS);

		// не 0 сд, а 32
		if (!this->isF4 && (this->F4code == 0))
			this->F4code = 32;
	}

	if (pRec1553->activity & MSGACT1553_RCVCWD2)
	{
		this->cwd2 = pRec1553->cwd2;
	}
	
	if (pRec1553->activity & MSGACT1553_RCVSWD1)
	{
		this->swd = pRec1553->swd1;

		this->abMsgError		= (this->swd & SWD1553_ME)    ? 1 : 0;
		this->abServiceRequest	= (this->swd & SWD1553_SRQ)   ? 1 : 0;
		this->abBroadcast		= (this->swd & SWD1553_BCAST) ? 1 : 0;
		this->abBusy			= (this->swd & SWD1553_BUSY)  ? 1 : 0;
		this->abFailure			= (this->swd & SWD1553_SSF)   ? 1 : 0;
		this->abBusControl		= (this->swd & SWD1553_DBC)   ? 1 : 0;
		this->abOuFailure		= (this->swd & SWD1553_TF)    ? 1 : 0; //???
	}
	
	if (pRec1553->activity & MSGACT1553_RCVSWD2) 
	{
		this->swd2 = pRec1553->swd2;
	}

	this->words.reserve(pRec1553->datacount);
	if ( (!this->receive) || (this->receive && (pRec1553->activity & MSGACT1553_RCVSWD1)) )
	{
		std::copy(pRec1553->data, pRec1553->data + pRec1553->datacount, 
			std::back_inserter(this->words));
	}
}

void OMNI_msg::BuildDescription()
{
	std::stringstream msgDescr;
	msgDescr << this->time_stamp;
	msgDescr << " МКО " << this->chan;
	msgDescr << (this->reserveBus ? ".Р" : ".О");

	if (this->cwd != INVALID_CWD)
	{
		msgDescr << " КС 0x" <<  std::hex << std::setfill('0')
			<< std::setw(4) << this->cwd << std::setfill(' ') << std::dec;

		if (this->isF4)
		{
			msgDescr << " адрес " << this->addr << "/" << this->saddr <<
				" команда Ф4 = " << this->F4code;
		}
		else
		{
			msgDescr << (this->receive ? " прием с адреса " : " передача на адрес ");
			msgDescr << this->addr << "/" << this->saddr << " " << this->F4code << " сл.";
		}
	}

	if (this->cwd2 != INVALID_CWD)
	{
		msgDescr << formatMsgPart("КС2", this->cwd2);
	}

	if (this->swd != NO_SWD)
	{
		msgDescr << formatMsgPart("ОС", this->swd);
		msgDescr << " (" << ((this->swd & SWD1553_TAMASK) >> 11) << " адр.";

		if (this->abMsgError)
			msgDescr << " 'ошибка в сообщении'";
		if (this->abServiceRequest)
			msgDescr << " 'запрос на обслуживание'";
		if (this->abBroadcast)
			msgDescr << " 'признак широковещания'";
		if (this->abBusy)
			msgDescr << " 'абонент занят'";
		if (this->abFailure)
			msgDescr << " 'неисправность абонента'";
		if (this->abBusControl)
			msgDescr << " 'принято управление интерфейсом'";
		if (this->abOuFailure)
			msgDescr << " 'неисправность ОУ'";
		msgDescr << ")";
	}

	if (this->swd2 != NO_SWD)
	{
		msgDescr << formatMsgPart("ОС2", this->swd2);
	}

	if (this->noReply)
	{
		msgDescr << " нет ответа";
	}

	if (this->haveError)
	{
		msgDescr << " ошибка: ";

		if (this->errProtocol)
			msgDescr << " 'ошибка протокола'";
		if (this->errSync)
			msgDescr << " 'ошибка синхронизации'";
		if (this->errDatacount)
			msgDescr << " 'ошибка в числе слов'";
		if (this->errManchester)
			msgDescr << " 'ошибка манчестера'";
		if (this->errParity)
			msgDescr << " 'ошибка контроля четности'";
		if (this->errWord)
			msgDescr << " 'ошибка в словах'";
		if (this->errRetry)
			msgDescr << " 'все попытки провалились'";
		if (this->errSystem)
			msgDescr << " 'системная ошибка'";
	}

	this->msg = msgDescr.str();
}
