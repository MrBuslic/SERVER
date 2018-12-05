#include "ListenersCommitter.h"
#include <QApplication>

#include <algorithm>
#include "log_message.hpp"

ListenersCommitter::ListenersCommitter(Mko_Monitor* mon) : mmon(mon),
	file_prof(QString("c:/%1_committer_profiler.txt")
		.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss")))
{
}

void ListenersCommitter::pushListener(MonitorListenerInterface::WPtr pListener)
{
	QMutexLocker listener_lock(&listener_mutex);
	listeners.push_back(pListener);
}

void ListenersCommitter::run()
{
	connect(mmon, SIGNAL(ProcessMessages()),
		this, SLOT(ProcessMessages()));

	exec();
}

bool ListenersCommitter::addListener(BaseXChgListener::SPtr pListener)
{
	if (pListener->IsFinished())
		return false;

	pListener->SetMonitorService(mmon->getListenerService());

	{
		QMutexLocker listener_lock(&listener_mutex);
		listeners.push_back(pListener);
	}
	return true;
}

void ListenersCommitter::push_msgs(const SEQ_Handler::MSGLIST& in_msgs)
{
	CallProfiler pf_timer(&file_prof, "push_msgs", 400);
	QMutexLocker msg_lock(&messages_mutex);
	std::copy(in_msgs.begin(), in_msgs.end(), std::back_inserter(msgs));
}

void ListenersCommitter::ProcessMessages()
{
	CallProfiler pf_timer(&file_prof, "ProcessMessages", 15000);
	try
	{
		while (!msgs.empty())
		{
			OMNI_msg msg(nullptr, nullptr, 0);
			{
				QMutexLocker msg_lock(&messages_mutex);
				if (msgs.empty())
					break;

				msg = msgs.takeFirst();
			}

			QApplication::processEvents();
			QMutexLocker listener_lock(&listener_mutex);
			for (auto itr(listeners.begin()), end_itr(listeners.end()); itr != end_itr; )
			{
				try
				{
					if (auto ptr = itr->lock())
					{
						if (!ptr->IsFinished())
						{
							ptr->Commit(msg);
							itr++;
							continue;
						}
					}
					itr = listeners.erase(itr);
				}
				catch (const NPKException& e)
				{
					mmon->sendNPK(e);
				}
				catch (const TpoDataException& e)
				{
					mmon->sendTpoDataError(e);
				}
				catch (const ListenerError& le)
				{
					mmon->sendToLog(QVariantList()\
						<< QString("МОНИТОР МКО: исключение от обработчика сообщений: %1")
						.arg(QString::fromLocal8Bit(le.what())), ClientMessage::msgWarning);
				}
				catch (const std::exception& other)
				{
					mmon->sendToLog(QVariantList()\
						<< QString("МОНИТОР МКО: ошибка при обработке сообщений: %1")
						.arg(QString::fromLocal8Bit(other.what())), ClientMessage::msgWarning);
				}
				catch (...)
				{
					mmon->sendToLog(QVariantList()\
						<< QString("МОНИТОР МКО: всё очень плохо!"), ClientMessage::msgWarning);
				}
			}
		}
	}
	catch (const std::exception& other)
	{
		mmon->sendToLog(QVariantList()\
			<< QString("МОНИТОР МКО: ошибка вне цикла обработки сообщений: %1")
			.arg(QString::fromLocal8Bit(other.what())), ClientMessage::msgWarning);
	}
	catch (...)
	{
		mmon->sendToLog(QVariantList()\
			<< QString("МОНИТОР МКО: всё очень плохо (2)!"), ClientMessage::msgWarning);
	}
}
