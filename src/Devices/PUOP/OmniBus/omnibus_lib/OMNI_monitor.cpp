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
		seq_handler = &SEQ_Handler::Instance(omni_interface);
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

void OMNI_Monitor::read_monitor(std::list<OMNI_msg>& msg_list)
{
	//Trace T("OMNI_Monitor::read_monitor");
	seq_handler->read_seq();
	seq_handler->read_list(cur_channel, msg_list);
}


SEQ_Handler::SEQ_Handler(OMNIBUS_INTERFACE *omni_interface) : msgs_in_row(4)
{
	//Trace T("SEQ_Handler::SEQ_Handler");

	HCARD hCard = omni_interface->getCardDescriptor();
	card_interface = omni_interface;
	cur_core = card_interface->getCurCore();
	int errval = BTICard_SeqConfig(SEQCFG_DEFAULT, cur_core);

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

void SEQ_Handler::read_seq()
{
	//Trace T("SEQ_Handler::read_seq");
	

	// FIXME: не выделять это на стеке, а положить в пул
	USHORT seqbuf[BUF_SIZE];

	ULONG  blkcnt = 0;
	ULONG  seqcount = 0;

	LPSEQRECORD1553 pRec1553 = NULL;
	LPSEQRECORDMORE1553 pRecMore = NULL;

	SEQFINDINFO sfinfo;

	/* Empty entire contents of sequential monitor into a buffer. */
	// FIXME: воспользоваться SeqCommRead?
	if(!(seqcount = BTICard_SeqBlkRd(seqbuf, BUF_SIZE, &blkcnt, cur_core)))
		return;

	BTICard_SeqFindInit(seqbuf, seqcount, &sfinfo);

	//T << QString("seqcount %1").arg(seqcount).toStdString() << std::endl;

	while(!BTICard_SeqFindNext1553(&pRec1553,&sfinfo))
	{
		/* Get extended data for this record. */
		BTICard_SeqFindMore1553(&pRecMore,pRec1553);

		if (!timetagIsBCD)
		{
			//Convert binary timetag to BCD
			BTICard_IRIGTimeBinToBCD(&(pRecMore->timestamph),
									 &(pRec1553->timestamp),
									 pRecMore->timestamph,
									 pRec1553->timestamp);
		}

		OMNI_msg tmp_msg(pRec1553, pRecMore);

		msg_map[static_cast<CHANNELS>(tmp_msg.chan)].push_back(tmp_msg);
	}
}

void SEQ_Handler::read_list(CHANNELS chan, std::list<OMNI_msg>& msg_list)
{
	//Trace T("SEQ_Handler::read_list");
	//T << QString("chan %1").arg(chan).toStdString() << std::endl;

	std::copy(msg_map[chan].begin(), msg_map[chan].end(), std::back_inserter(msg_list));
	msg_map[chan].clear();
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
	return (boost::format("%02i:%02i:%02i.%03i.%03i ")	%  tmp_time.hours
														%  tmp_time.min
														%  tmp_time.sec
														%  tmp_time.msec
														%  tmp_time.usec).str();
}

inline static std::string formatMsgPart(const std::string& descr, const int value)
{
	return boost::str(boost::format(" %s 0x%04X") % descr % value);
}

void OMNI_msg::Parse1553( LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore )
{
	int msg_rt = 0;
	int msg_chan = (pRec1553->activity & MSGACT1553_CHMASK) >> MSGACT1553_CHSHIFT;

	this->time_stamp = (boost::format("%02i:%02i:%02i.%03i.%03i МКО %i")	
		%  BTICard_IRIGFieldGetHours(   pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetMin(     pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetSec(     pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetMillisec(pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetMicrosec(pRecMore->timestamph, pRec1553->timestamp)
		%  msg_chan).str();

	std::stringstream msgDescr;
	msgDescr << this->time_stamp;

	this->chan			= msg_chan;
	this->swd2			= pRec1553->cwd2;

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

	this->abMsgError		= 0;
	this->abServiceRequest	= 0;
	this->abBroadcast		= 0;
	this->abBusy			= 0;
	this->abFailure			= 0;
	this->abBusControl		= 0;
	this->abOuFailure		= 0;

	if (pRec1553->activity & MSGACT1553_RCVCWD1) 
	{
		this->cwd = pRec1553->cwd1;
		BTI1553_ValUnpackCWD(this->cwd, &this->addr, &msg_rt, &this->saddr, &this->F4code);
		this->receive = (msg_rt != 0);
		this->isF4 = (this->saddr == 0) || (this->saddr == 31);

		msgDescr << ((pRec1553->activity & MSGACT1553_BUS) ? ".Р" : ".О");

		msgDescr << " КС 0x" <<  std::hex << std::setfill('0')
			<< std::setw(4) << pRec1553->cwd1 << std::setfill(' ') << std::dec;
		msgDescr << (msg_rt ? " прием с адреса " : " передача на адрес ");
		msgDescr << this->addr << "/" << this->saddr << " " << this->F4code << " сл.";
	}

	if (pRec1553->activity & MSGACT1553_RCVSWD1)
	{
		this->swd = pRec1553->swd1;

		msgDescr << formatMsgPart("ОС", this->swd);

		this->abMsgError		= (this->swd & SWD1553_ME)    ? 1 : 0;
		this->abServiceRequest	= (this->swd & SWD1553_SRQ)   ? 1 : 0;
		this->abBroadcast		= (this->swd & SWD1553_BCAST) ? 1 : 0;
		this->abBusy			= (this->swd & SWD1553_BUSY)  ? 1 : 0;
		this->abFailure			= (this->swd & SWD1553_SSF)   ? 1 : 0;
		this->abBusControl		= (this->swd & SWD1553_DBC)   ? 1 : 0;
		this->abOuFailure		= (this->swd & SWD1553_TF)    ? 1 : 0; //???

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
	else
		this->swd = 0xFF;
	
	if (pRec1553->activity & MSGACT1553_RCVSWD2) 
	{
		msgDescr << formatMsgPart("ОС2", pRec1553->swd2);
	}
	
	else if (this->noReply)
	{
		msgDescr << " нет ответа";
	}
	else if (this->haveError)
	{
		msgDescr << formatMsgPart(" ошибка: ", pRec1553->error);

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

	if ( (!msg_rt) || (msg_rt && (pRec1553->activity & MSGACT1553_RCVSWD1)) )
	{
		msgDescr << "\n";
		std::copy(pRec1553->data, pRec1553->data + pRec1553->datacount, std::back_inserter(this->words));
	}
	this->msg = msgDescr.str();
}
