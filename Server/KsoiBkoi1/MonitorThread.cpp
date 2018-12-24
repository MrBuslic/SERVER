#include "MonitorThread.h"

Monitor_Thread::Monitor_Thread(OMNIBUS_INTERFACE* _omni_ptr)
{
	omnibus = OMNI_PTR(_omni_ptr);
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
			for (SEQ_Handler::MSGLIST::iterator itr{ msgs.begin() }, end{ msgs.end() }; itr != end; itr++)
			{
				auto& msg = *itr->get();
				tmp_list << QVariant(QVariantList() << ClientMessage::msgMkoMessage << msg.receive \
					<< QString(msg.msg.c_str()) \
					<< msg.addr \
					<< msg.saddr \
					<< QVariant(msg.words) \
					<< QString(msg.time_stamp.c_str()) \
					<< msg.chan \
					<< (msg.reserveBus ? 1 : 0) \
					<< msg.cwd \
					<< msg.swd \
					<< (((msg.errProtocol == 1) ? (1 << 0) : 0) \
					+ ((msg.errSync == 1) ? (1 << 1) : 0) \
					+ ((msg.errDatacount == 1) ? (1 << 2) : 0) \
					+ ((msg.errManchester == 1) ? (1 << 3) : 0) \
					+ ((msg.errParity == 1) ? (1 << 4) : 0) \
					+ ((msg.errWord == 1) ? (1 << 5) : 0) \
					+ ((msg.errRetry == 1) ? (1 << 6) : 0) \
					+ ((msg.errSystem == 1) ? (1 << 7) : 0)));
			}
			emit toLogsList(tmp_list);
		}
		Sleep(200);
	}
}
