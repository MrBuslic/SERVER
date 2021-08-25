#include "application.h"

int MApplication::PODKLYUCHIT_IMIT_AB(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (ab_imitator->is_on())
	{
		toProtocol("Имитатор уже включен");
		return SUCCESS;
	}
	ab_imitator->turn_on();
	ab_imitator->reset_all_data();
	if (!ab_imitator->isRunning())
		ab_imitator->start();
	emit AbImitatorsListUpdate(getAbImitatorsList());
	return SUCCESS;
}

int MApplication::OTKLYUCHIT_IMIT_AB(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
	{
		toProtocol("Имитатор уже выключен");
		return SUCCESS;
	}
	ab_imitator->reset_all_data();
	ab_imitator->turn_off();
	ab_imitators[MKO].remove(ADR);
	emit AbImitatorsListUpdate(getAbImitatorsList());
	return SUCCESS;
}

int MApplication::ZAPUSTIT_IMIT_AB(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->start_program();
	emit AbImitatorsListUpdate(getAbImitatorsList());
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_AB_BV(int MKO, int ADR, int PODADR, QVariantList SD1, QString VREMYA)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	QVariantList before_list = getAbImitatorsList();
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->add_data_bv(VREMYA.contains(":") ? decode_bv_to_tick(VREMYA) : VREMYA.toInt(), PODADR, SD1);
	QVariantList after_list = getAbImitatorsList();
	if (after_list != before_list)
		emit AbImitatorsListUpdate(after_list);
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_AB(int MKO, int ADR, int PODADR, QVariantList SD1)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->add_data(Imit(1, PODADR, SD1));
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_AB_OS(int MKO, int ADR, int PODADR, QVariantList SD1, int OS){
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	unsigned short OS_short;
	if (OS <= 65535)
		OS_short = static_cast<unsigned short>(OS & 0xFFFF);
	else
	{

		if (OS == 0xFFFF00)
			OS_short = 0;
		else
		{
			throw std::exception("OS bad value");
			return ARGUMENT_ERROR;
		}
	}
	ab_imitator->add_data(Imit(1, PODADR, SD1, OS_short));
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_AB_OS_BV(int MKO, int ADR, int PODADR, QVariantList SD1, int OS, QString VREMYA)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	unsigned short OS_short;
	if (OS <= 65535)
		OS_short = static_cast<unsigned short>(OS & 0xFFFF);
	else
	{

		if (OS == 0xFFFF00)
			OS_short = 0;
		else
		{
			throw std::exception("OS bad value");
			return ARGUMENT_ERROR;
		}
	}
	ab_imitator->add_data_bv(VREMYA.contains(":") ? decode_bv_to_tick(VREMYA) : VREMYA.toInt(), PODADR, SD1, OS_short);
	return SUCCESS;
}

int MApplication::ZADAT_PAUZA_IMIT_AB(int MKO, int ADR, int PAUZA)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->add_data(Imit(0, 0, QVariantList() << PAUZA));
	return SUCCESS;
}

int MApplication::OCHISTIT_IMIT_AB(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->clear_data();
	emit AbImitatorsListUpdate(getAbImitatorsList());
	return SUCCESS;
}

int MApplication::STARAYA_IMITACIYA_UKP(int VKL)
{

	
	if (VKL == 1)
	{
		if (!ukp_serv)
			ukp_serv = true;
		try
		{
			connect_ukp();
		}
		catch(std::exception& err)
		{
			toLog(QString("Критическая ошибка при соединении с монитором МКО: %1").arg(err.what()).toLocal8Bit());

			return true;
		}
	}
	else
	{
		if (ukp_serv)
			ukp_serv = false;
		try
		{
			ukp_obj.reset();
			disconnect_ukp();
			if (!ukp_imitator)
			{
				
				ukp_imitator = boost::shared_ptr<UKP_Imitator>(new UKP_Imitator);
				ukp_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
				ukp_imitator->start();
				ukp_imitator->setMonitorSignal(signalObj->get_Signal_obj());
				ukp_imitator->setMonitorSlot(signalObj->get_Slot_obj());
				QObject::connect(signalObj->get_Signal_obj().get(), SIGNAL(OnboardTimeTick(int, QDateTime)), ukp_imitator.get(), SLOT(BV_Slot(int, QDateTime)), Qt::DirectConnection);
				QObject::connect(signalObj->get_Signal_obj().get(), SIGNAL(KSFound(int, int, QVariantList, int)), ukp_imitator.get(), SLOT(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
			}
		}
		catch (std::exception& err)
		{
			toLog(QString("Критическая ошибка при соединении с монитором МКО: %1").arg(err.what()).toLocal8Bit());

			return true;
		}
		
	}
	m_config.SetBool("ukp_serv", ukp_serv);
	return SUCCESS;
}

int MApplication::IMITACIYA_UKP(int VKL, QString BV)
{
	if (ukp_serv)
		return ukp_obj->IMITACIYA_UKP(VKL, BV);
	if (VKL == 1)
		ukp_imitator->turn_on(get_bv_seconds(BV));
	else
		ukp_imitator->turn_off(get_bv_seconds(BV));
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_UKP(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1)
{
	if (ukp_serv)
		return ukp_obj->ZADAT_DANNYE_IMIT_UKP(MASSIV, BV, NOM1_ZNACH1);

	QMap<QString, int>::iterator itr = ukp_map.find(MASSIV);
	if (itr == ukp_map.end())
		LOG_AND_RETURN("Передано имя несуществующего массива", ARGUMENT_ERROR);
	ukp_imitator->add_data(itr.value(), get_bv_seconds(BV), NOM1_ZNACH1);
	return SUCCESS;
	
}

int MApplication::ZADAT_DANNYE_IMIT_UKP_FAJL(QString FAJL)
{
	if (ukp_serv)
		return ukp_obj->ZADAT_DANNYE_IMIT_UKP_FAJL(FAJL);
	ukp_imitator->add_data(FAJL);
	return SUCCESS;
	
}

int MApplication::OPROS_IMIT_UKP(int& SOST)
{
	if (ukp_serv)
		return ukp_obj->OPROS_IMIT_UKP(SOST);
	if (ukp_imitator != boost::shared_ptr<UKP_Imitator>())
	{
		SOST = ukp_imitator->Sost_imit_ukp();
		return SUCCESS;
	}
	return LOGIC_ERROR;
	
}

int MApplication::IGNOR_VREMYA_UKP()
{
	if (ukp_serv)
		return ukp_obj->IGNOR_VREMYA_UKP();

	if (ukp_imitator != boost::shared_ptr<UKP_Imitator>())
	{
		ukp_imitator->set_time_ignore();
		return SUCCESS;
	}
	return LOGIC_ERROR;
	

}

int MApplication::OBNARUZHIT_AB(int MKO, int ADR, int& REZ)
{
	AB_MAP::iterator itr = ab_imitators[MKO].find(ADR);
	if (itr != ab_imitators[MKO].end())
	{
		toProtocol("Существует имитатор абонента");
		REZ = 1;
		return SUCCESS;
	}
	else
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		int old_chan = (*tmp_handler)->getSelectedChannel();
		bool old_auto = (old_chan == 2);
		(*tmp_handler)->setSelectedChannel(CHANNELS(MKO));
		KU_F4(ADR, "ПОС");
		(*tmp_handler)->setSelectedChannel(CHANNELS(old_chan));
		(*tmp_handler)->set_auto_bus(old_auto);
		if ((*tmp_handler)->get_os() == 0xFF)
		{
			toProtocol("Абонент не обнаружен");
			REZ = 0;
			return SUCCESS;
		}
		else
		{
			toProtocol("Существует реальный абонент");
			REZ = 2;
			return SUCCESS;
		}
	}
	
}