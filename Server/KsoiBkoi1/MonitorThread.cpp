#include "MonitorThread.h"

Monitor_Thread::Monitor_Thread()
{
	omnibus = OMNI_PTR(new OMNIBUS_INTERFACE(CARD_1, CORE_1));
	omnibus->addMonitor();
}

void Monitor_Thread::run()
{

	while (1)
	{
		SEQ_Handler::MSGLIST msgs;
		if (omnibus == OMNI_PTR())
		{
			emit toLogsList(QVariantList() << ClientMessage::msgWarning << "Монитор не инициализирован!");
			return;
		}

		OMNI_Monitor* tmp_mon = omnibus->getMonitor();
		tmp_mon->fetch_all_chans(msgs);

		if (!msgs.empty())
		{
			QVariantList tmp_list;
			for (SEQ_Handler::MSGLIST::iterator itr = msgs.begin(); itr != msgs.end(); itr++)
				tmp_list << QVariant(QVariantList() << ClientMessage::msgMkoMessage << itr->receive \
				<< QString(itr->msg.c_str()) \
				<< itr->addr \
				<< itr->saddr \
				<< QVariant(itr->words) \
				<< QString(itr->time_stamp.c_str()) \
				<< itr->chan \
				<< (itr->reserveBus ? 1 : 0) \
				<< itr->cwd \
				<< itr->swd \
				<< (((itr->errProtocol == 1) ? (1 << 0) : 0) \
				+ ((itr->errSync == 1) ? (1 << 1) : 0) \
				+ ((itr->errDatacount == 1) ? (1 << 2) : 0) \
				+ ((itr->errManchester == 1) ? (1 << 3) : 0) \
				+ ((itr->errParity == 1) ? (1 << 4) : 0) \
				+ ((itr->errWord == 1) ? (1 << 5) : 0) \
				+ ((itr->errRetry == 1) ? (1 << 6) : 0) \
				+ ((itr->errSystem == 1) ? (1 << 7) : 0)));
			emit toLogsList(tmp_list);
		}
		Sleep(200);
	}
}
