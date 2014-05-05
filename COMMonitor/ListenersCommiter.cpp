#include "ListenersCommiter.h"

void ListenersCommiter::run()
{
	while(run_it == 1)
	{
		if(msgs_1.empty())
		{
			Sleep(MSG_POLLING_DELAY);
			//this->yieldCurrentThread();

			continue;
		}
		
		OMNI_msg msg_1 = msgs_1.front(); // FIXME: safe?
		{
			QMutexLocker lock(&list_mutex);
			msgs_1.pop_front();
		}

		for(auto itr = listeners.begin(); itr != listeners.end(); ++itr)//todo Проверить не нужна ли защита
		{
			static QTextCodec* codec = QTextCodec::codecForName("CP1251");
			try
			{
				(*itr)->Commit(msg_1);
			}
			catch (const NPKException& e)
			{
				mmon->sendNPK(e);
			}
			catch (const TpoDataException& e)
			{
				mmon->sendTpoDataError(e);
			}
			catch (const ListenerMessage& msg)
			{
				mmon->sendToLog(QVariantList()\
					<< QString("МОНИТОР МКО: сообщение от обработчика сообщений:")\
					<< QString::fromLocal8Bit(msg.what()));
			}
			catch (const std::exception& other)
			{
				mmon->sendToLog(QVariantList()\
					<< QString("МОНИТОР МКО: ошибка при обработке сообщений:")\
					<< QString::fromLocal8Bit(other.what()));
			}
		}
	}
}

void ListenersCommiter::push_msg(const Mko_Monitor::msg_list::value_type& msg_1)
{
	QMutexLocker lock(&list_mutex);
	msgs_1.push_back(msg_1);
}
