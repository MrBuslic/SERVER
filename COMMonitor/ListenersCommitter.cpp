#include "ListenersCommitter.h"
#include <QApplication>

#include <algorithm>
#include "log_message.hpp"
#include <typeinfo>

ListenersCommitter::ListenersCommitter(Mko_Monitor* mon) : mmon(mon),
	listener_mutex(QMutex::Recursive), messages_mutex(QMutex::Recursive),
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

	msgs += msg_list_t::fromStdList(in_msgs);
}

void ListenersCommitter::ProcessMessages()
{
	CallProfiler pf_timer(&file_prof, "ProcessMessages", 15000);
	try
	{
		while (!msgs.empty())
		{
			OMNI_msg::SPtr pMsg;
			{
				CallProfiler pf_timer(&file_prof, "ProcessMessages::takeFirst()", 3000);
				QMutexLocker msg_lock(&messages_mutex);
				if (msgs.empty())
					break;

				pMsg = msgs.takeFirst();
			}

			{
				CallProfiler pf_timer(&file_prof, "ProcessMessages::processEvents()", 3000);
				QApplication::processEvents();
			}

			QMutexLocker listener_lock(&listener_mutex);
			for (auto itr = listeners.begin(); itr != listeners.end(); )
			{
				try
				{
					if (auto pListener = itr->lock())
					{
						if (!pListener->IsFinished())
						{
							itr++;
							auto& tmp_type = typeid(*pListener.get());
							CallProfiler pf_timer(&file_prof, tmp_type.name(), 1000);
							pListener->Commit(pMsg);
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
