#include "ukp_imit.h"
#include "../../../../../COMMonitor/monitor_rpc.h"
#include <limits>
#include <QApplication>

int decode_utc(QDateTime _utc);

UKP_Imitator::UKP_Imitator() : QThread(), ab_on(false), stop_BV(INT_MAX), start_BV(INT_MAX), time_ignore(false), old_BV(0)
{
	state_KK = 0;
	inf_KK = 0;
	tmci_KK = 0;
	tm_KK = 0;
	mirpk_KK = 0;

	time_KK = 0;
	nav_KK = 0;
	orient_KK = 0;
	korrMCA_KK = 0;
	mci_KK = 0;
	upr_KK = 0;

	utc_arr[0] = 0;
	utc_arr[1] = 0;

	last_inf = UKP_FRAME::form_array(INF_SIZE);
	last_tmci = UKP_FRAME::form_array(TMCI_SIZE);
	last_mirpk = UKP_FRAME::form_array(MIRPK_SIZE);
	last_tm = UKP_FRAME::form_array(TM_SIZE);
	last_state = UKP_FRAME::form_array(STATE_SIZE);

	time_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, TIME_SUBADR, TIME_SIZE, false);
	nav_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, NAV_SUBADR, NAV_SIZE, false);
	orient_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, ORIENT_SUBADR, ORIENT_SIZE, false);
	korrMCA_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, KORRMCA_SUBADR, KORRMCA_SIZE, false);
	mci_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, MCI_SUBADR, MCI_SIZE, false);
	upr_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, UPR_SUBADR, UPR_SIZE, false);
	last_inf_KS = OMNIBUS_INTERFACE::FormCmdWord(UKP_ADDRESS, INF_SUBADR, 28, true);



}

void UKP_Imitator::run()
{
	bku_timer = new QTimer;
	connect(bku_timer, SIGNAL(timeout()), this, SLOT(bku_timer_slot()), Qt::DirectConnection);
	bku_timer->setInterval(200);
	connect(this, SIGNAL(bku_timer_start()), bku_timer, SLOT(start()));
	connect(this, SIGNAL(bku_timer_stop()), bku_timer, SLOT(stop()));

	time_array_timer = new QTimer;
	time_array_timer->setInterval(1000);
	connect(time_array_timer, SIGNAL(timeout()), this, SLOT(time_array_timer_slot()), Qt::DirectConnection);
	connect(this, SIGNAL(time_timer_start()), time_array_timer, SLOT(start()));
	connect(this, SIGNAL(time_timer_stop()), time_array_timer, SLOT(stop()));
	exec();
}

void UKP_Imitator::turn_on(int _bv)
{
	start_BV = _bv;
	stop_BV = INT_MAX;
	last_inf = UKP_FRAME::form_array(INF_SIZE);
	last_tmci = UKP_FRAME::form_array(TMCI_SIZE);
	last_mirpk = UKP_FRAME::form_array(MIRPK_SIZE);
	last_tm = UKP_FRAME::form_array(TM_SIZE);
	last_state = UKP_FRAME::form_array(STATE_SIZE);
}

void UKP_Imitator::turn_off(int _bv)
{
	stop_BV = _bv;
	if (cur_BV > stop_BV)
		emit bku_timer_stop();
}

void UKP_Imitator::bku_timer_slot()
{
	//////////////////////////////////////////
	//for breakpad debugging

	//int* a = 0;
	//*a = 5;
	//////////////////////////////////////////
	SRPCSignalClass::Instance().toLog("bku_timer_slot");
	try
	{
		state_KK++;
		//SSignalClass::Instance().toLog(QString("bku slot %1 pre").arg(state_KK), ClientMessage::msgDebugLogging);
		if ((state_KK % 5) == 1)
		{
			inf_KK++;
			tmci_KK++;
			ARRAY_DATA tmp_data;
			cur_UTC = cur_UTC.addSecs(1);
			cur_BV++;
			SRPCSignalClass::Instance().toLog(QString("bku_timer_slot new second %1 pre").arg(cur_BV));
			//utc_arr = (unsigned short*)decode_utc(cur_UTC); // FIXME: BUGBUG: что это за хрень вообще?
			if ((cur_UTC.date().year() > 2000) && (cur_UTC.date().year() < 2063))
			{
				int tmp = decode_utc(cur_UTC);

				utc_arr[0] = (tmp >> 16) & 0xFFFF;
				utc_arr[1] = tmp & 0xFFFF;			// FIXME: поправил вслепую, проверить!
			}

			UKP_DATA::iterator ukp_itr = imit_data.find(cur_BV);
			if (ukp_itr != imit_data.end())
			{
				tmp_data = ukp_itr.value();

				ARRAY_DATA::iterator inf_itr = tmp_data.find(INF_SUBADR);
				if (inf_itr->new_array)
				{
					SRPCSignalClass::Instance().toLog("new inf arr pre");
					//	ClientMessage::msgDebugLogging);
					last_inf = inf_itr->array_data;
					SRPCSignalClass::Instance().toLog("new inf arr post");
					//	ClientMessage::msgDebugLogging);
				}
				
				ARRAY_DATA::iterator tm_itr = tmp_data.find(TM_SUBADR);
				if (tm_itr->new_array)
				{
					SRPCSignalClass::Instance().toLog("new tm arr pre");
					//	ClientMessage::msgDebugLogging);
					last_tm = tm_itr->array_data;
					SRPCSignalClass::Instance().toLog("new tm arr post");
					//	ClientMessage::msgDebugLogging);
				}
			
				ARRAY_DATA::iterator sm_itr = tmp_data.find(STATE_SUBADR);
				if (sm_itr->new_array)
				{
					SRPCSignalClass::Instance().toLog("new sm arr pre");
					//	ClientMessage::msgDebugLogging);
					last_state = sm_itr->array_data;
					SRPCSignalClass::Instance().toLog("new sm arr post");
					//	ClientMessage::msgDebugLogging);
				}

				ARRAY_DATA::iterator tmci_itr = tmp_data.find(TMCI_SUBADR);
				if (tmci_itr->new_array)
				{
					SRPCSignalClass::Instance().toLog("new tmci arr pre");
					//	ClientMessage::msgDebugLogging);
					last_tmci = tmci_itr->array_data;
					SRPCSignalClass::Instance().toLog("new tmci arr post");
					//	ClientMessage::msgDebugLogging);
				}

				ARRAY_DATA::iterator mirpk_itr = tmp_data.find(MIRPK_SUBADR);
				if (mirpk_itr->new_array)
				{
					SRPCSignalClass::Instance().toLog("new mirpk arr pre");
					//	ClientMessage::msgDebugLogging);
					last_mirpk = mirpk_itr->array_data;
					mirpk_KK++;
					last_mirpk[0] = mirpk_KK;
					last_mirpk[MIRPK_SIZE-1] = UKP_FRAME::eval_crc(last_mirpk, MIRPK_SIZE-1);

					ab->send_data_async(MIRPK_SUBADR, MIRPK_SIZE, last_mirpk.get());
					SRPCSignalClass::Instance().toLog("new mirpk arr post");
					//	ClientMessage::msgDebugLogging);
				}
			}
			SRPCSignalClass::Instance().toLog(QString("inf arr %1 pre").arg(inf_KK));
			//	ClientMessage::msgDebugLogging);
			last_inf[0] = inf_KK;
			last_inf[1] = utc_arr[0];
			last_inf[2] = utc_arr[1];
			last_inf[INF_SIZE-1] = UKP_FRAME::eval_crc(last_inf, INF_SIZE-1);
			ab->send_data_packet_async(INF_SUBADR, INF_SIZE, last_inf.get());
			SRPCSignalClass::Instance().toLog(QString("inf arr %1 post").arg(inf_KK));
			//	ClientMessage::msgDebugLogging);

			SRPCSignalClass::Instance().toLog(QString("tmci arr %1 pre").arg(inf_KK));
			//	ClientMessage::msgDebugLogging);
			last_tmci[0] = tmci_KK;
			last_tmci[127] = UKP_FRAME::eval_crc(last_tmci, 127);//только 1-й такт
			ab->send_data_packet_async(TMCI_SUBADR, TMCI_SIZE, last_tmci.get());
			SRPCSignalClass::Instance().toLog(QString("tmci arr %1 post").arg(inf_KK));
			//	ClientMessage::msgDebugLogging);
			SRPCSignalClass::Instance().toLog(QString("new second %1 post").arg(cur_BV));
			//	ClientMessage::msgDebugLogging);
		}
	
		tm_KK++;
		last_tm[0] = tm_KK;
		last_tm[1] = utc_arr[0];
		last_tm[2] = utc_arr[1];
		last_tm[TM_SIZE-1] = UKP_FRAME::eval_crc(last_tm, TM_SIZE-1);
		ab->send_data_async(TM_SUBADR, TM_SIZE, last_tm.get());

		last_state[0] = state_KK;
		last_state[5] = utc_arr[0];
		last_state[6] = utc_arr[1];
		last_state[10] = inf_KK;
		last_state[11] = tmci_KK;
		last_state[12] = mirpk_KK;
		last_state[13] = mci_KK;
		last_state[14] = upr_KK;
		last_state[15] = time_KK;
		last_state[16] = nav_KK;
		last_state[17] = orient_KK;
		last_state[18] = korrMCA_KK;
		ab->send_data_async(STATE_SUBADR, STATE_SIZE, last_state.get());
		SRPCSignalClass::Instance().toLog(QString("bku slot %1 post").arg(state_KK));
		//SSignalClass::Instance().toLog(QString("bku slot %1 post").arg(state_KK),
		//	ClientMessage::msgDebugLogging);

	}
	catch (std::exception &e)
	{
		//SErrorLog::Instance().writeln(e.what());
		SSignalClass::Instance().toProtocol(QString("Исключение в имитаторе УКП: %1").arg(e.what()));
		bku_timer->stop();
	}
	catch(...)
	{
		//SErrorLog::Instance().writeln("Неизвестное исключение в имитаторе УКП");
		SSignalClass::Instance().toProtocol("Неизвестное исключение в имитаторе УКП");
		bku_timer->stop();
	}
}

unsigned short UKP_Imitator::UKP_FRAME::eval_crc(SHORT_ARRAY _array, int _size)
{
	unsigned int tmp = 0;
	for (int i = 0; i<_size; i++)
	{
		tmp += _array[i];
		if (tmp > 0xFFFF)
		{
			++tmp;
			tmp &= 0xFFFF;
		}
	}
	assert(tmp <= 0xFFFF);
	return static_cast<unsigned short>(tmp);
}

UKP_Imitator::UKP_FRAME::UKP_FRAME(int _size) : new_array(false)
{
	array_data = UKP_FRAME::form_array(_size);
}

UKP_Imitator::SHORT_ARRAY UKP_Imitator::UKP_FRAME::form_array(int _size)
{
	SHORT_ARRAY tmp_array = SHORT_ARRAY(new unsigned short[_size]);
	std::fill(tmp_array.get(), tmp_array.get() + _size, 0);
	return tmp_array;
}

/*
UKP_Imitator::SHORT_ARRAY UKP_Imitator::decode_utc(QDateTime _utc)
{
	SHORT_ARRAY tmp_arr = UKP_FRAME::form_array(2);
	QTime& tmp_time = _utc.time();
	QDate& tmp_date = _utc.date();
	tmp_arr[0] = tmp_time.second() + (tmp_time.minute() << 6) + ((tmp_time.hour() << 12) & 0xFFFF);
	tmp_arr[1] = ((tmp_time.hour() & 0x10) >> 4) + (tmp_date.day() << 1) + (tmp_date.month() << 6) + ((tmp_date.year()-2000) << 10);
	return tmp_arr;
}
*/

void UKP_Imitator::add_data(int subadr, int BV, QVariantList _data)
{
	UKP_DATA::iterator ukp_itr = imit_data.find(BV);
	if (ukp_itr == imit_data.end())
		ukp_itr = imit_data.insert(BV, form_arrays());
	ARRAY_DATA::iterator array_itr = ukp_itr->find(subadr);
	if (array_itr == ukp_itr->end())
		throw std::exception("Недопустимый подадрес для имитатора УКП");
	array_itr.value().new_array = true;
	for (QVariantList::iterator itr = _data.begin(); itr != _data.end(); ++itr)
	{
		array_itr.value().array_data[itr->toList().at(0).toInt()-1] =  itr->toList().at(1).toInt();
	}
}

void UKP_Imitator::add_data(QString file_name)
{
	QFile ukp_file(file_name);
	if (!ukp_file.exists())
		throw std::exception("Передано имя несуществующего файла");
	ukp_file.open(QIODevice::ReadOnly);
	QDataStream ukp_stream(&ukp_file);
	int BV;
	QVariantList tmp_data_list;

	while (!ukp_stream.atEnd())
	{
		ukp_stream >> BV;
		ukp_stream >> tmp_data_list;

		UKP_DATA::iterator ukp_itr = imit_data.find(BV);
		if (ukp_itr == imit_data.end())
			ukp_itr = imit_data.insert(BV, form_arrays());
		ARRAY_DATA::iterator array_itr = ukp_itr->find(INF_SUBADR);
		if (array_itr == ukp_itr->end())
			throw std::exception("Недопустимый подадрес для имитатора УКП");
		array_itr.value().new_array = true;
		for (int i = 0; i < tmp_data_list.count(); ++ i)
		{
			array_itr.value().array_data[i+3] = tmp_data_list.at(i).toInt();
		}
		QApplication::processEvents();
	}
}

UKP_Imitator::ARRAY_DATA UKP_Imitator::form_arrays()
{
	ARRAY_DATA tmp_arrays;
	tmp_arrays.insert(STATE_SUBADR, UKP_FRAME(STATE_SIZE));
	tmp_arrays.insert(INF_SUBADR, UKP_FRAME(INF_SIZE));
	tmp_arrays.insert(TMCI_SUBADR, UKP_FRAME(TMCI_SIZE));
	tmp_arrays.insert(TM_SUBADR, UKP_FRAME(TM_SIZE));
	tmp_arrays.insert(MIRPK_SUBADR, UKP_FRAME(MIRPK_SIZE));
	return tmp_arrays;
}

void UKP_Imitator::BV_Slot(int bv, QDateTime UTC)
{
	SRPCSignalClass::Instance().toLog(QString("ukp_imitator bv_slot bv: %1, start_BV: %2, stop_BV: %3").arg(bv).arg(start_BV).arg(stop_BV));
	cur_BV = bv*4-1;
	if (cur_BV == old_BV)
	{
		SRPCSignalClass::Instance().toLog("ukp_imitator BV ERROR");
		return;
	}
	old_BV = cur_BV;
	cur_UTC = UTC;

	if (cur_BV > stop_BV)
	{
		if (ab_on)
		{
			SRPCSignalClass::Instance().toLog("ukp_imitator TRY TURN OFF");
			ab = omni_handler->getAbonent(CHANNEL_1, 27);
			if (ab != NULL)
			{
				SRPCSignalClass::Instance().toLog("ukp_imitator ab kill");
				ab->set_state(false);
			}
			ab_on = false;

			std::shared_ptr<RPC_monitor_SLOT_Object> monitor = std::static_pointer_cast<RPC_monitor_SLOT_Object, RPC_SLOT_Object>(monitor_slot);
			monitor->clear_awaited_ks(time_KS);
			monitor->clear_awaited_ks(nav_KS);
			monitor->clear_awaited_ks(orient_KS);
			monitor->clear_awaited_ks(korrMCA_KS);
			monitor->clear_awaited_ks(mci_KS);
			monitor->clear_awaited_ks(upr_KS);
			monitor->clear_awaited_ks(last_inf_KS);

			SRPCSignalClass::Instance().toLog("bku_timer_stop");
			emit bku_timer_stop();

		}
		return;
	}


	if (cur_BV < start_BV)
		return;
	else
	{
		if (!ab_on)
		{
			SRPCSignalClass::Instance().toLog("ukp_imitator TRY TURN ON");
			ab = omni_handler->getAbonent(CHANNEL_1, 27);
			if (ab == NULL)
			{
				SRPCSignalClass::Instance().toLog("ukp_imitator ab create");
				ab = omni_handler->addAbonent(CHANNEL_1, 27, true);
			}
			else
				ab->set_state(true);
			ab_on = true;
	
			std::shared_ptr<RPC_monitor_SLOT_Object> monitor = std::static_pointer_cast<RPC_monitor_SLOT_Object, RPC_SLOT_Object>(monitor_slot);
			monitor->set_awaited_ks(time_KS);
			monitor->set_awaited_ks(nav_KS);
			monitor->set_awaited_ks(orient_KS);
			monitor->set_awaited_ks(korrMCA_KS);
			monitor->set_awaited_ks(mci_KS);
			monitor->set_awaited_ks(upr_KS);
			monitor->set_awaited_ks(last_inf_KS);
		}
		SRPCSignalClass::Instance().toLog("bku_timer_start");
		emit bku_timer_start();
		state_KK = ((int)(state_KK / 5) + 1) * 5;//выравнивание секундной метки
	}
}

void UKP_Imitator::KSFound(int _KS, int chan, QVariantList _data, int os)
{
	if (chan == CHANNEL_1)
	{
		if (_KS == time_KS)
		{
			if (time_ignore)
			{
				time_ignore = false;
				SSignalClass::Instance().toProtocol("Массив времени был принят, но проигнорирован по требованию оператора");
			}
			else
			{
				tmp_time_KK = _data[0].toInt();
				emit time_timer_start();
			}
		}
		if (_KS == nav_KS)
			nav_KK = _data[0].toInt();
		if (_KS == orient_KS)
			orient_KK = _data[0].toInt();
		if (_KS == korrMCA_KS)
			korrMCA_KK = _data[0].toInt();
		if (_KS == mci_KS)
			mci_KK = _data[0].toInt();
		if (_KS == upr_KS)
		{
			upr_KK = _data[0].toInt();
			if ((_data[1].toInt() & 0x10) != 0)
			{
				ab->reset_list(INF_SUBADR);
				SRPCSignalClass::Instance().toLog("inf list reset");
			}
		}

		if (_KS == last_inf_KS)
		{
			last_inf_time = QDateTime::currentDateTime();
		}
	}
}

void UKP_Imitator::time_array_timer_slot()
{
	time_KK = tmp_time_KK;
	time_array_timer->stop();
}

bool UKP_Imitator::isEmpty()
{
	return imit_data.empty();
}

bool UKP_Imitator::is_ab_on()
{
	return ab_on;
}

int UKP_Imitator::Sost_imit_ukp()

{
	
	if (is_ab_on())
	{
		return 2;
	}
	else
		if(imit_data.isEmpty())
		{
			return 0;
		}
		else
		{
			return 1;
		}
}
void UKP_Imitator::set_time_ignore()
{
	time_ignore = true;
}