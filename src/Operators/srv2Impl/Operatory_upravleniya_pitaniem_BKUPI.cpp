#include "Application.h"

/**
 * \brief Оператор включения источника бортового питания

 *
\param НАПРЯЖЕНИЕ - напряжение на источнике по включению в вольтах;  

 */
int MApplication::VKLYUCHIT_IBP(double NAPRYAZHENIE, int PRIZNAK_VYKLYUCHENIYA_KP100_30)
{
	PSModule& ps = getModuleReference<PSModule>();
	ps.switchDevice("ИП Sorensen XTR 40-21");
	double tmp_u;
	if (ps.PS_IS_ON())
	{
		tmp_u = ps.PS_GET_VOLT();
		if ((tmp_u>(NAPRYAZHENIE-0.2))&&(tmp_u<(NAPRYAZHENIE+0.2)))
		{
			toProtocol("ИБП уже включен");
			return SUCCESS;
		}
	}
	if (PRIZNAK_VYKLYUCHENIYA_KP100_30)
		SNYAT_BS_BKUPI(QVariantList() << "ВСЕ");
	ps.PS_SET_VOLT(NAPRYAZHENIE);
	ps.PS_SET_CURR(16);
	ps.PS_ON();
	changeStatusFunc("ИБП", "ВКЛЮЧЕН");
	ps.status["ИБП"] = "ВКЛЮЧЕН";
	bool res = false;
	for (int i = 0; i< 10; i++)
	{
		Sleep(1000);
		tmp_u = ps.PS_GET_VOLT();
		if ((tmp_u>(NAPRYAZHENIE - 0.2)) && (tmp_u<(NAPRYAZHENIE + 0.2)))
		{
			res = true;
			break;
		}
	}
	if (!res)
		throw std::exception(QString("Напряжение на выходе ИБП не соответствует требованиям (%1)").arg(tmp_u).toLocal8Bit());

	return SUCCESS;
}

int MApplication::IZMERENIE_NAPRYAZHENIYA_IBP(double& NAPRYAZHENIE)
{
//	PSModule& ps = getModuleReference<PSModule>();
//	ps.switchDevice("ИП Sorensen XTR 40-21");
//	NAPRYAZHENIE = ps.PS_GET_VOLT();
//	return SUCCESS;
	return NOT_IMPLEMENTED;
}


/**
 * \brief Оператор отключения ИБП

 *

 */
int MApplication::OTKL_IBP()
{
	SNYAT_BS_BKUPI(QVariantList() << "ВСЕ");
	PSModule& ps = getModuleReference<PSModule>();

	ps.switchDevice("ИП Sorensen XTR 40-21");
	ps.PS_OFF();
	Sleep(1000);
	if (ps.PS_IS_ON())
	{
		toProtocol("ИБП не выключился");
		return LOGIC_ERROR;
	}
	changeStatusFunc("ИБП", "ВЫКЛЮЧЕН");
	ps.status["ИБП"] = "ВЫКЛЮЧЕН";

	return SUCCESS;
}
/**
 * \brief Оператор подачи питания на БКУПИ

 *
\param Ш1 - мнемоническое обозначение подключаемых шин 

 */
int MApplication::PODAT_BS_BKUPI(QVariantList SH1)
{

	/////из прил. 1 странно.. раньше даже дельта точности передавалась в оператор...
	int MIN_U = 24;
	int MAKS_U = 31;
	///////////////////////////////////

	KP50Module& kp50_handler = getModuleReference<KP50Module>();
	double _u_in = (*kp50_handler)->get_uin(KPCHANNEL_1);
	if (_u_in < 2)
	{
		toProtocol("На входе КП100-30 не обнаружено напряжение. Возможно выключен ИБЭП");
		return LOGIC_ERROR;
	}
	if ((_u_in < MIN_U) || (_u_in > MAKS_U))
	{
		toProtocol(QString("На входе КП100-30 обнаружено напряжение, не соответствующее пределам нормы. Норма %1В - %2В. Реальное значение %3В").arg(MIN_U).arg(MAKS_U).arg(_u_in));
		return LOGIC_ERROR;
	}


	QStringList tmp_sh1_ready;
	QStringList tmp_sh1;

	if ((SH1.count() == 1) && (SH1.at(0).toString() == "ВСЕ"))
	{
		for (KP50_CHANNELS chan_i = KPCHANNEL_1; chan_i<KPLAST; chan_i++)
			if ((*kp50_handler)->get_chan_state(chan_i))
				tmp_sh1_ready << (*kp50_handler)->get_chan_memo(chan_i);

		if (tmp_sh1_ready.count() == (KPLAST - KPCHANNEL_1))
		{
			toProtocol("Все заданные шины подключены, включение не требуется");
			return SUCCESS;
		}
		else
		{
			if (tmp_sh1_ready.count() != 0)
				toProtocol(QString("Шины %1 запитаны, подключение недостающих шин").arg(tmp_sh1_ready.join(", ")));
			tmp_sh1 << "ВСЕ";
		}
	}
	else
	{
		for (int i = 0; i< SH1.count(); i++)
		{
			if (SH1.at(i).toString() == "ВСЕ")
			{
				toProtocol("Недопустимое сочетание шин");
				return ARGUMENT_ERROR;
			}
			KP50_CHANNELS tmp_chan = (*kp50_handler)->get_chan_nom(SH1.at(i).toString().toLocal8Bit());
			if ((*kp50_handler)->get_chan_state(tmp_chan))
				tmp_sh1_ready << SH1.at(i).toString();
			else
				tmp_sh1 << SH1.at(i).toString();
		}

		if (SH1.count() == tmp_sh1_ready.count())
		{
			toProtocol("Все заданные шины подключены, включение не требуется");
			return SUCCESS;
		}
		if (tmp_sh1_ready.count())
			toProtocol(QString("Шины %1 запитаны, подключение недостающих шин").arg(tmp_sh1_ready.join(", ")));
	}

	//MN3Module& tmp_mn3 = getModuleReference<MN3Module>();
	//(*tmp_mn3)->start_measuring();

	for (QStringList::Iterator itr = tmp_sh1.begin(); itr != tmp_sh1.end(); itr++)
	{
		KP50_CHANNELS cur_chan = (*kp50_handler)->get_chan_nom(itr->toLocal8Bit());
		(*kp50_handler)->ThrowExceptions(false);
		(*kp50_handler)->switch_chan(cur_chan, true);
		Sleep(100);
		(*kp50_handler)->FormExceptionOnErrors();
		bool is_over = false;
		if (*itr == "ВСЕ")
		{
			startCurrents.clear();
			startCurrents << 0 << 0 << 0;
			for (KP50_CHANNELS chan_i = KPCHANNEL_1; chan_i<KPLAST; chan_i++)
				is_over |= kp50_handler.check_Uout_on_channel(chan_i, MIN_U, MAKS_U);
		}
		else
		{
			startCurrents[cur_chan-1] = 0;
			is_over |= kp50_handler.check_Uout_on_channel(cur_chan, MIN_U, MAKS_U);
		}
		(*kp50_handler)->FormExceptionOnErrors();

		if(is_over)
		{
			toProtocol(kp50_handler.getStatus());
			return false;
		}
	}

	//while(!( (*tmp_mn3)->get_received_flag() || (*tmp_mn3)->get_time_ended() ) )
	//{
	//	Sleep(100);
	//	QApplication::processEvents();
	//}
	//(*tmp_mn3)->stop_measuring();
	//(*tmp_mn3)->get_currents(startCurrents);
	changeStatusFunc("БКУПИ", "ВКЛЮЧЕНО");
	kp50_handler.status["БКУПИ"] = "ВКЛЮЧЕНО";

	//toProtocol(QString("Пусковые токи НК: %1 К1: %2 К2: %3").arg(startCurrents.at(0).toDouble()).arg(startCurrents.at(1).toDouble()).arg(startCurrents.at(2).toDouble()));

	//changeStatusFunc("БКУПИ/U НК", QString::number((*kp50_handler)->get_uout(KP50_CHANNELS::KPCHANNEL_1)));
	//kp50_handler.status["БКУПИ/U НК"] = QString::number((*kp50_handler)->get_uout(KP50_CHANNELS::KPCHANNEL_1));
	//changeStatusFunc("БКУПИ/U К1", QString::number((*kp50_handler)->get_uout(KP50_CHANNELS::KPCHANNEL_2)));
	//kp50_handler.status["БКУПИ/U К1"] = QString::number((*kp50_handler)->get_uout(KP50_CHANNELS::KPCHANNEL_2));
	//changeStatusFunc("БКУПИ/U К2", QString::number((*kp50_handler)->get_uout(KP50_CHANNELS::KPCHANNEL_3)));
	//kp50_handler.status["БКУПИ/U К2"] = QString::number((*kp50_handler)->get_uout(KP50_CHANNELS::KPCHANNEL_3));
	if (need_I_ctrl)
	{
		VKL_KONTROL_SOPR_UTECHKI();
	}

	if (need_U_ctrl)
	{
		VKL_KONTROL_NAPR_UTECHKI();
	}

	return SUCCESS;
}
/**
 * \brief Оператор снятия питания с БКУПИ

 *
\param Ш1 - мнемоническое обозначение отключаемых шин 

 */
int MApplication::SNYAT_BS_BKUPI(QVariantList SH1)
{
	int res = 0;
	if (SH1.count() == 3)
		res |= OTKL_BKUPI("ВСЕ");
	else
		for (int i = 0; i< SH1.count(); i++)
			res |= OTKL_BKUPI(SH1.at(i).toString());

	bool flag = false;
	KP50Module& kp50_handler = getModuleReference<KP50Module>();
	for (KP50_CHANNELS chan_i = KPCHANNEL_1; chan_i<KPLAST; chan_i++)
		if ((*kp50_handler)->get_chan_state(chan_i))
			flag = true;
	if (!flag)
	{
		changeStatusFunc("БКУПИ", "ВЫКЛЮЧЕНО");
		kp50_handler.status["БКУПИ"] = "ВЫКЛЮЧЕНО";
	}

	OTKL_KONTROL_SOPR_UTECHKI();
	OTKL_KONTROL_NAPR_UTECHKI();

	return res;
}
/**
 * \brief Оператор контроля потребляемой БКУПИ мощности

 *
\param МОЩ1 - значение мощности в ваттах 
\param МОЩ2 - значение мощности в ваттах 

 */
int MApplication::KONTROL_MOSHHNOSTI_BKUPI(int MOSHH1, int MOSHH2)
{
	PSModule& psmodule_handler = getModuleReference<PSModule>();
	KP50Module& kp50_handler = getModuleReference<KP50Module>();
	psmodule_handler.switchDevice("ИП Sorensen XTR 40-21");
	double curr = (*psmodule_handler)->PS_GET_CURR();
	double u1 = (*kp50_handler)->get_uout(KPCHANNEL_1);
	double u2 = (*kp50_handler)->get_uout(KPCHANNEL_2);
	double u3 = (*kp50_handler)->get_uout(KPCHANNEL_3);
	double P = qMax(qMax(u1, u2), u3) * curr;
	toProtocol(QString("Мощность потребления БКУПИ %1Вт").arg(P, 5));

	return ((MOSHH1<=P) && (P<=MOSHH2)) ? SUCCESS : LOGIC_ERROR;
}
/**
 * \brief Оператор контроля сопротивления изоляции шин питания БКУПИ

 *
\param МНК - минимальное допускаемое сопротивление изоляции для плюсовой и минусовой цепей некоммутируемой шины питания в кОм 
\param МК1 - минимальное допускаемое сопротивление изоляции для плюсовой и минусовой цепей коммутируемой шины питания 1 в кОм 
\param МК2 - минимальное допускаемое сопротивление изоляции для плюсовой и минусовой цепей коммутируемой шины питания 2 в кОм 

 */
int MApplication::KONTROL_IZOLYACII_BKUPI(int MSI, double& IMYA_PEREM)
{
	KP50Module& kp50_handler = getModuleReference<KP50Module>();
	if ((*kp50_handler)->check_allchan_state(true) != 0)
		LOG_AND_RETURN("Выполнение прекращено, к БКУПИ подключены шины питания", LOGIC_ERROR);
	bool res = true;
	static QList <int> tmp_list = QList<int>() << 101 << 102 << 103 << 104 << 105 << 106;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();

	(*vvk_handler)->config_r_is();
	(*vvk_handler)->switch_chan_on(SUM, 110/*корпус БКУПИ*/);
	for (int i =0; i<tmp_list.count(); i++)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
	}
	(*is4_handler)->prepare_for_r_is();

	toProtocol("Ожидание 5 минут");
	int wait_time = (5*60*1000)/*5 минут*/;
	QTime end_time = QTime::currentTime().addMSecs(wait_time);
	while(QTime::currentTime() < end_time)
	{
		QApplication::processEvents();
		Sleep(200);
	}
	double measured_res = 0;
	for (int i = 0; i < 10; i++)
	{
		double tmp = (*is4_handler)->get_value();
		measured_res += tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("сопротивление изоляции %1 Ом").arg(tmp));
	}
	measured_res /= 10;
	IMYA_PEREM = measured_res;
	if ((measured_res > 0)&&( measured_res <= MSI*1000))
	{
		toProtocol(QString("Сопротивление изоляции меньше нормы (%1 Ом)").arg(measured_res));
		res = false;
	}

	(*is4_handler)->stop_process();
	for (int i =0; i<tmp_list.count(); i++)
	{
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
	}
	(*vvk_handler)->switch_chan_off(SUM, 110/*корпус БКУПИ*/);
	return res ? SUCCESS : LOGIC_ERROR;
}
/**
 * \brief Оператор контроля замыкания шин питания БКУПИ на корпус БКУПИ

 *

 */
int MApplication::KONTROL_ZAMYKANIYA_BS(){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор чтения состояния устройств и узлов подачи бортового питания

 *
\param ИМЯ - имя массива для записи параметров 

 */
int MApplication::CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList& IMYA)
{
	auto& ps_handler = getModuleReference<PSModule>();
	IMYA.clear();
	bool tmp_ps_is_on = ps_handler.PS_IS_ON();
	IMYA << (tmp_ps_is_on ? "ВКЛЮЧЕНО" : "ВЫКЛЮЧЕНО");
	toProtocol(QString("ИБП %1").arg(tmp_ps_is_on ? "включен" : "выключен"));

	double tmp_ps_volt = ps_handler.PS_GET_VOLT();
	IMYA << tmp_ps_volt;
	toProtocol(QString("Напряжение, установленное в ИБП - %1В").arg(tmp_ps_volt));

	auto kp50_handler = (*getModuleReference<KP50Module>());

	for (KP50_CHANNELS chan = KPCHANNEL_1; chan < KPLAST; chan++)
	{
		double tmp_kp50_volt = kp50_handler->get_uout(chan);
		bool tmp_kp50_is_on = kp50_handler->get_chan_state(chan);
		double tmp_kp50_curr = kp50_handler->get_i(chan);

		toProtocol(QString("Канал %1 %2").arg(kp50_handler->get_chan_memo(chan)).arg(tmp_kp50_is_on ? "включен" : "выключен"));
		toProtocol(QString("Напряжение на канале %1 - %2В").arg(kp50_handler->get_chan_memo(chan)).arg(tmp_kp50_volt));
		toProtocol(QString("Ток на канале %1 - %2А").arg(kp50_handler->get_chan_memo(chan)).arg(tmp_kp50_curr));
		toProtocol(QString("Мощность на канале %1 - %2Вт").arg(kp50_handler->get_chan_memo(chan)).arg(tmp_kp50_volt*tmp_kp50_curr));

		IMYA << (tmp_kp50_is_on ? "ВКЛЮЧЕН" : "ВЫКЛЮЧЕН");
		IMYA << tmp_kp50_volt;
		IMYA << tmp_kp50_curr;
		IMYA << tmp_kp50_volt*tmp_kp50_curr;
	}

	return SUCCESS;
}


int MApplication::VKL_OPROS_KP100()
{
	kp100_thread.start();
	return SUCCESS;
}


int MApplication::VYKL_OPROS_KP100()
{
	kp100_thread.stop_thread();
	return SUCCESS;
}

void KP100_thread::run()
{
	running = true;
	while(running)
	{
		double u = kp50_handler->get_uin(KP50_CHANNELS::KPCHANNEL_1);
		emit kp100_u(u);
		Sleep(2000);
	}
}

