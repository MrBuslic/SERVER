#include "ListenersCommitter.h"
#include <QApplication>

#include <algorithm>
#include "log_message.hpp"

ListenersCommitter::ListenersCommitter(Mko_Monitor* mon) : mmon(mon),
	file_prof(QString("c:/%1_committer_profiler.txt")
	.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss")))
{
//#ifdef MULITHREADED_LISTENERS
	// Таймер в однопоточном режиме нужен, чтобы прибить листенеры 
	// до смерти объектов циклограммы.
	startTimer(TIMER_DELAY);
//#endif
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

bool ListenersCommitter::haveListener(BaseXChgListener::SPtr pListener)
{
	//if (pListener.expired())
	//	return false;

	QMutexLocker listener_lock(&listener_mutex);

	auto rec = std::find_if(listeners.begin(), listeners.end(), [&pListener](MonitorListenerInterface::WPtr itr){
		return !pListener.owner_before(itr) && !itr.owner_before(pListener); // умные указатели можно сравнивать только так.
	});
	return (rec != listeners.end());
}

bool ListenersCommitter::addListener(BaseXChgListener::SPtr pListener)
{
	//if (haveListener(pListener) || pListener.expired())
	//	return false;

	//if (auto ptr = pListener.lock())
	//{
	auto ptr = pListener;
		if (ptr->IsFinished())
			return false;

		QMutexLocker listener_lock(&listener_mutex);
		listeners.push_back(pListener);
		ptr->SetMonitorService(mmon->getListenerService());
		return true;
	//}
}

bool ListenersCommitter::disableListener(BaseXChgListener::SPtr pListener)
{
	//if (!haveListener(pListener))
	//	return false;

	//if (auto ptr = pListener.lock())
	auto ptr = pListener;
	{
		ptr->EnforceFinalization();
		return true;
	}

	//return false;
}

void ListenersCommitter::push_msg(const Mko_Monitor::msg_list::value_type& msg_1)
{
	CallProfiler pf_timer(&file_prof, "push_msg", 200);
	QMutexLocker msg_lock(&messages_mutex);
	msgs_1.push_back(msg_1);
}

void ListenersCommitter::push_msgs(const SEQ_Handler::MSGLIST& msgs)
{
	CallProfiler pf_timer(&file_prof, "push_msgs", 400);
	QMutexLocker msg_lock(&messages_mutex);
	std::copy(msgs.begin(), msgs.end(), std::back_inserter(msgs_1));
}

void ListenersCommitter::CleanupListeners()
{
	CallProfiler pf_timer(&file_prof, "CleanupListeners", 2000);
	try
	{
		// прибиваем отработавшие листенеры
		QMutexLocker listener_lock(&listener_mutex);
		auto lastListener =
			std::remove_if(listeners.begin(), listeners.end(), [](const MonitorListenerInterface::WPtr& pList)
		{
			if (auto ptr = pList.lock())
				return ptr->IsFinished();
			return true;
		});

		// FIXME: hedger: здесь подтекает память! 
		// часть листенеров надо убивать тут, часть убивается владельцем. Надо унифицировать
		//std::for_each(lastListener, listeners.end(),  [](const Mko_Monitor::ListenerPtr& pList)
		//{
		//	delete pList;
		//});
		listeners.erase(lastListener, listeners.end());
	}
	catch (const std::exception& other)
	{
		mmon->sendToLog(QVariantList()\
			<< QString("МОНИТОР МКО: ошибка при очистке обработчиков: %1")
			.arg(QString::fromLocal8Bit(other.what())), ClientMessage::msgWarning);
	}
	catch (...)
	{
		mmon->sendToLog(QVariantList()\
			<< QString("МОНИТОР МКО: очистка обработчиков: всё очень плохо (3)!"), ClientMessage::msgWarning);
	}
}

void ListenersCommitter::ProcessMessages()
{
	CallProfiler pf_timer(&file_prof, "ProcessMessages", 15000);
	try
	{
		while (!msgs_1.empty())
		{
			OMNI_msg msg_1(nullptr, nullptr, 0);
			{
				QMutexLocker msg_lock(&messages_mutex);
				if (msgs_1.empty())
					break;

				msg_1 = msgs_1.takeFirst();
			}

			QApplication::processEvents();
			QMutexLocker listener_lock(&listener_mutex);
			for (auto itr(listeners.begin()), end_itr(listeners.end()); itr != end_itr; ++itr)
			{
				try
				{
					if (auto ptr = itr->lock())
					{
						if (ptr->IsFinished())
							continue;

						ptr->Commit(msg_1);
					}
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

void ListenersCommitter::timerEvent(QTimerEvent *event)
{
	//ProcessMessages();
	CleanupListeners();
}
