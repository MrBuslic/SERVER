#include "omnibus.h"
#include "OMNI_monitor.h"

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
	
	USHORT seqbuf[BUF_SIZE];

	ULONG  blkcnt = 0;
	ULONG  seqcount = 0;

	LPSEQRECORD1553 pRec1553 = NULL;
	LPSEQRECORDMORE1553 pRecMore = NULL;

	SEQFINDINFO sfinfo;

	/* Empty entire contents of sequential monitor into a buffer. */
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

void OMNI_msg::Parse1553( LPSEQRECORD1553 pRec1553, LPSEQRECORDMORE1553 pRecMore )
{
	int msg_rt = 0;
	int msg_chan = (pRec1553->activity & MSGACT1553_CHMASK) >> MSGACT1553_CHSHIFT;

	string tmpMsg = (boost::format("%02i:%02i:%02i.%03i.%03i МКО %i")	%  BTICard_IRIGFieldGetHours(   pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetMin(     pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetSec(     pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetMillisec(pRecMore->timestamph, pRec1553->timestamp)
		%  BTICard_IRIGFieldGetMicrosec(pRecMore->timestamph, pRec1553->timestamp)
		%  msg_chan).str();

	this->chan = msg_chan;
	this->time_stamp = tmpMsg;
	if (pRec1553->activity & MSGACT1553_RCVCWD1) 
	{
		if (pRec1553->activity & MSGACT1553_BUS)
			tmpMsg += " линия Р";
		else
			tmpMsg += " линия О";

		boost::format fmt(" КС 0x%04X %s %i подадресом %i  %i сл.");

		int wcval;
		int rt;

		this->cwd = pRec1553->cwd1;
		BTI1553_ValUnpackCWD(this->cwd, &this->addr, &rt, &this->saddr, &this->F4code);
		this->receive = (rt != 0);
		this->isF4 = (this->saddr == 0) || (this->saddr = 31);

		//T << QString("cwd1 %1 taval %2 rt %3 saval %4 wcval %5").arg(pRec1553->cwd1).arg(taval).arg(rt).arg(saval).arg(wcval).toStdString() << std::endl;

		msg_rt = rt;

		tmpMsg += (fmt % pRec1553->cwd1 % (rt ? " прием с терминала с адресом " : " передача на терминал с адресом ") % this->addr % this->saddr % wcval).str();
	}
	boost::format fmt(" %s 0x%04X");

	if (pRec1553->activity & MSGACT1553_RCVCWD2) 
	{
		fmt % "КС2" % pRec1553->cwd2;
		tmpMsg += fmt.str();
	}
	if (pRec1553->activity & MSGACT1553_RCVSWD1)
	{
		fmt % "ОС"  % pRec1553->swd1;
		if (pRec1553->swd1 & SWD1553_BUSY)
			tmpMsg += " абонент занят";
		if (pRec1553->swd1 & SWD1553_SSF)
			tmpMsg += " неисправность абонента";
		tmpMsg += fmt.str();
		this->swd = pRec1553->swd1;
	}
	if (pRec1553->activity & MSGACT1553_RCVSWD2) 
	{
		fmt % "ОС2" % pRec1553->swd2;
		tmpMsg += fmt.str();
	}
	if (pRec1553->error & MSGERR1553_NORESP)
	{
		fmt % " нет ответа" % MSGERR1553_NORESP;
		tmpMsg += fmt.str();
	}
	if (pRec1553->error & MSGERR1553_ANYERR)
	{
		fmt % " ошибка" % pRec1553->error;

		if (pRec1553->error & MSGERR1553_PROTOCOL)
			tmpMsg += " ошибка протокола";
		if (pRec1553->error & MSGERR1553_SYNC)
			tmpMsg += " ошибка синхронизации";
		if (pRec1553->error & MSGERR1553_DATACOUNT)
			tmpMsg += " ошибка в числе слов";
		if (pRec1553->error & MSGERR1553_MANCH)
			tmpMsg += " ошибка манчестера";
		if (pRec1553->error & MSGERR1553_PARITY)
			tmpMsg += " ошибка контроля четности";
		if (pRec1553->error & MSGERR1553_WORD)
			tmpMsg += " ошибка в словах";
		if (pRec1553->error & MSGERR1553_RETRY)
			tmpMsg += " все попытки провалились";
		if (pRec1553->error & MSGERR1553_SYSTEM)
			tmpMsg += " системная ошибка";

		tmpMsg += fmt.str();
	}

	if ((!msg_rt)||(msg_rt&&(pRec1553->activity & MSGACT1553_RCVSWD1)))
	{
		tmpMsg += "\n";
		for (int i = 0; i<pRec1553->datacount; i++)
		{
			this->words << pRec1553->data[i];
		}
	}
	this->msg = tmpMsg;
}
