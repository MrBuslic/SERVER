#include "application.h"

int MApplication::KONTROL_Rvx_RM_MBK07_impl(double& IMYA_PEREM)
{
	auto& dev = getModuleReference<NRPZModule>();

	double _pow = (*dev)->get_power();
	IMYA_PEREM = _pow;
	toProtocol(QString("Мощность на входе РМ МБК07 - %1 Вт").arg(_pow));

	return SUCCESS;
}

int MApplication::KONTROL_Rvyx_KPRD_impl(double& IMYA_PEREM)
{
	auto& dev = getModuleReference<MN8Module>();
	(*dev)->start_measuring(true);
	while( !(*dev)->get_received_flag() && !(*dev)->get_time_ended() )
	{
		Sleep(100);
		QApplication::processEvents();
	}
	double tmp_p = (*dev)->get_chan_val(6);
	IMYA_PEREM = tmp_p;
	toProtocol(QString("Pвых КПРД %1").arg(tmp_p));
	// 7 >=1.5

	return (tmp_p <= -1.5)?SUCCESS:LOGIC_ERROR;
}

int MApplication::VKLYUCHIT_STANDART_impl()
{
	auto& dev = getModuleReference<RBStdModule>();

	(*dev)->SetPowerState(RBStdModuleDevice::Mode_Ch1, RBStdModuleDevice::Op_On);
	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
		(*dev)->SetChannelState(chan, RBStdModuleDevice::Op_On);

	// Проверка реального состояния железа
	if (!(*dev)->GetPowerState(RBStdModuleDevice::Mode_Ch1))
		LOG_AND_RETURN("Ошибка контроля включения и подключения выходов", LOGIC_ERROR);

	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
	{
		if (!(*dev)->GetChannelState(chan))
			LOG_AND_RETURN("Ошибка контроля включения и подключения выходов", LOGIC_ERROR);
	};

	LOG_AND_RETURN("Стандарт частоты включен", SUCCESS);
}

int MApplication::VYKLYUCHIT_STANDART_impl()
{
	auto& dev = getModuleReference<RBStdModule>();

	(*dev)->SetPowerState(RBStdModuleDevice::Mode_Ch1, RBStdModuleDevice::Op_Off);
	if ((*dev)->GetPowerState(RBStdModuleDevice::Mode_Ch1))
		LOG_AND_RETURN("Ошибка отключения выхода", LOGIC_ERROR);

	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
	{
		(*dev)->SetChannelState(chan, RBStdModuleDevice::Op_Off);
		if ((*dev)->GetChannelState(chan))
			LOG_AND_RETURN("Ошибка отключения каналов питания", LOGIC_ERROR);
	};

	LOG_AND_RETURN("Стандарт частоты выключен", SUCCESS);
}

int MApplication::USTANOVIT_RM_MBK07_VXOD_impl(QString ANTENNA)
{
/*	
	bool res = false;
	res = getModuleReference<KPRMModule>().toggle_ant(ANTENNA);
	return ((res) ? SUCCESS : OTHER_ERROR);
*/
	bool res;
	res = mbk07_obj->set_channel(ANTENNA);
	if (res)
		changeStatusFunc("РМ МБК07/Антенна",ANTENNA);
	return  res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_RM_MBK07_PI15_impl()
{
	/*
	bool res = false;
	res = getModuleReference<KPRMModule>().toggle_rezh("ПИ15");
	return ((res) ? SUCCESS : OTHER_ERROR);
	*/
	bool res;
	res = mbk07_obj->set_mode("ПИ15", false, false);
	if (res)
		changeStatusFunc("РМ МБК07/Режим","ПИ15");
	return  res ? SUCCESS : LOGIC_ERROR;
}
int MApplication::USTANOVIT_RM_MBK07_VTF_impl()
{
	/*
	bool res = false;
	res = getModuleReference<KPRMModule>().toggle_rezh("ВТФ");
	return ((res) ? SUCCESS : OTHER_ERROR);
	*/
	bool res;
	res = mbk07_obj->set_mode("ВТФ", false, false);
	if (res)
		changeStatusFunc("РМ МБК07/Режим","ВТФ");
	return  res ? SUCCESS : LOGIC_ERROR;
}
int MApplication::USTANOVIT_RM_MBK07_PI8_impl(int FM, int PSP)
{
/*	bool res = false;
		res = getModuleReference<KPRMModule>().toggle_rezh(QString("ПИ8_%1_%2").arg(FM).arg(PSP));
		return ((res) ? SUCCESS : OTHER_ERROR);
*/
	bool res;
	res = (mbk07_obj->set_mode("ПИ8", false, (FM==2)) & mbk07_obj->set_psp(PSP));
	if (res)
	{
		changeStatusFunc("РМ МБК07/Режим","ПИ8");
		changeStatusFunc("РМ МБК07/ПСП",QString::number(PSP));
	}
	return  res ? SUCCESS : LOGIC_ERROR;
	

}
int MApplication::USTANOVIT_RM_MBK07_IM_impl()
{
	/*
	bool res = false;
	res = getModuleReference<KPRMModule>().toggle_rezh("ИМ");
	return ((res) ? SUCCESS : OTHER_ERROR);
	*/
	return mbk07_obj->set_mode(QString(), true, false) ? SUCCESS : LOGIC_ERROR;

}
/*
 * \brief Оператор установки литеры КПРМ

 *
\param НОМЕР - номер литеры КПРМ 

 */
int MApplication::USTANOVIT_KPRM_LIT_impl(int NOMER, int REZHIM)
{

	/////////////////////////////////
	const int ZERO_LIT = 0x4319DE;  ///////
	const int STEP_LIT = 0x28;      ///////
	const int REZH_DEV = 0x6EE;     ///////   1 - 2.53     1 = 0 - 0.2 - 0.1
	/////////////////////////////////
	double code_0 = ZERO_LIT - NOMER * STEP_LIT - REZHIM*REZH_DEV;
	if ((NOMER == 1) || (NOMER == 8))
		code_0 -= 0x014;
	
	if (REZHIM)
	{
		if (!getModuleReference<KPRMModule>().set_kprm_freq(0x4300FF))
			return LOGIC_ERROR;
		Sleep(2000);
	}
	if(!getModuleReference<KPRMModule>().set_kprm_freq(code_0))
		return LOGIC_ERROR;

	return SUCCESS;
}

int MApplication::USTANOVIT_RM_MBK07_LIT_impl(int NOMER, int REZHIM)
{

	/////////////////////////////////
	//const int ZERO_LIT = 0x4319DE;  ///////
	//const int STEP_LIT = 0x28;      ///////
	//const int REZH_DEV = 0x6EE;     ///////   1 - 2.53     1 = 0 - 0.2 - 0.1
	/////////////////////////////////
	const double ZERO_LIT = 2.56;
	const double STEP_LIT = 0.02;
	double code_0 = ZERO_LIT - NOMER * STEP_LIT;// - REZHIM*REZH_DEV;
	if ((NOMER == 1) || (NOMER == 8))
		code_0 -= 0.01;//0x014;
/*	
	if (REZHIM)
	{
		if (!getModuleReference<KPRMModule>().set_kprm_freq(0x4300FF))
			return LOGIC_ERROR;
		Sleep(2000);
	}
	if(!getModuleReference<KPRMModule>().set_kprm_freq(code_0))
		return LOGIC_ERROR;

	return SUCCESS;
	*/
	/*
	printf("ID: %s\n",charBuf);
	commandInstrument(instSock, "FREQ 2.5 GHz\n");
	printf("\n");
	bufBytes = queryInstrument(instSock, "FREQ:CW?\n", charBuf, INPUT_BUF_SIZE);
	printf("Frequency: %s\n",charBuf);
	commandInstrument(instSock, "POW:AMPL -5 dBm\n");
	bufBytes = queryInstrument(instSock, "POW:AMPL?\n", charBuf, INPUT_BUF_SIZE);
	printf("Power Level: %s\n",charBuf);

	*/
	bool res;
	res = mbk07_obj->set_lit(code_0);
	if (res)
	{
		changeStatusFunc("РМ МБК07/Литера",QString::number(NOMER));
	}
	return  res ? SUCCESS : LOGIC_ERROR;

}


int MApplication::SBROS_KOD_DEKOD_RM_MBK07_impl()
{
	return mbk07_obj->reset_decoder() ? SUCCESS : LOGIC_ERROR;
}

/**

/*
 * \brief Установить выходную мощность КПРД

 *
\param МОЩ - устанавливаемая мощность в дБВт.  

 */
int MApplication::USTANOVIT_MOSHHNOST_KPRD_impl(int MOSHH)
{
	bool res = false;
	res = getModuleReference<KPRDModule>().set_kprd_power(MOSHH);

	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

/**
 * \brief Оператор подключения КПРД к антенне МБК02

 *
\param АНТ - мнемоника подключаемой антенны 

 */
int MApplication::PODKLYUCHIT_KPRD_VXOD_impl(QString ANT)
{
	bool res = getModuleReference<KPRDModule>().toggle_ant(ANT);
	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

int MApplication::SFORMIROVAT_LITERY_KPRD_impl(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1)
{
	if (lit_disc_name.isEmpty())
		LOG_AND_RETURN("Не установлен путь к носителю", LOGIC_ERROR);
	QFileInfo disc_info(lit_disc_name+":/");
	if (!disc_info.exists())
		LOG_AND_RETURN(QString("Носитель с именем %1 не обнаружен").arg(lit_disc_name), LOGIC_ERROR);
	QFile lit_out_file(lit_disc_name+":/kprd.lit");
	lit_out_file.open(QIODevice::WriteOnly);
	QTextStream lit_out(&lit_out_file);
	lit_out << SDVIG_0 << "\n";
	lit_out << SDVIG_1 << "\n";
	for (int i = 0; i < 20; ++i)
	{
		lit_out << KOD_0 + i * SHAG << "\n";
	}
	lit_out_file.close();
	return SUCCESS;
}
int MApplication::IMYA_DISKA_KPRD_impl(QString IMYA_DISKA)
{
	QFileInfo disc_info(IMYA_DISKA+":/");
	if (!disc_info.exists())
		LOG_AND_RETURN(QString("Носитель с именем %1 не обнаружен").arg(lit_disc_name), LOGIC_ERROR);
	lit_disc_name = IMYA_DISKA;
	return SUCCESS;
}

/**
 * \brief Установить литеру и расстройку КПРД

 *
\param НОМЕР_ЛИТЕРЫ - номер устанавливаемой частоты( от 1 до 20) 
\param РАССТРОЙКА - расстройка кпрд 

 */
int MApplication::USTANOVIT_KPRD_CHASTOTA_impl(int NOMER_LITERY, QString RASSTROJKA)
{
	///////////////////////////////////
	//int ZERO_LIT = 0x138CE20; ///////
	//int STEP_LIT = 0x27100;   ///////
	///////////////////////////////////
	//int code_p = ZERO_LIT + (NOMER_LITERY-1) * STEP_LIT;
	//if (RASSTROJKA == "больше")
	//	code_p += 6;
	//if (RASSTROJKA == "меньше")
	//	code_p -= 6;

	//int code_0 = code_p + 0xBB8;
	//int code_1 = code_p + 0xFA0;


	if (lit_disc_name.isEmpty())
	LOG_AND_RETURN("Не установлен путь к носителю", LOGIC_ERROR);
	QFileInfo disc_info(lit_disc_name+":/");
	if (!disc_info.exists())
		LOG_AND_RETURN(QString("Носитель с именем %1 не обнаружен").arg(lit_disc_name), LOGIC_ERROR);
	QFile lit_in_file(lit_disc_name+":/kprd.lit");
	if (!lit_in_file.exists())
		LOG_AND_RETURN("Файл с литерами не обнаружен", LOGIC_ERROR);
	lit_in_file.open(QIODevice::ReadOnly);
	QTextStream lit_in(&lit_in_file);
	QStringList tmp_list = lit_in.readAll().split(QRegExp("\\s+"), QString::SkipEmptyParts);
	if ( (tmp_list.count()+2) < NOMER_LITERY)
		LOG_AND_RETURN("В файле хранится недостаточно литер", LOGIC_ERROR);
	bool suc_flag = false;
	int code_p = tmp_list[NOMER_LITERY+1].toInt(&suc_flag);

	if (RASSTROJKA == "больше")
		code_p += 6;
	if (RASSTROJKA == "меньше")
		code_p -= 6;

	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. Повторите генерацию файла.", LOGIC_ERROR);
	int code_0 = code_p + tmp_list[0].toInt(&suc_flag);
	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. Повторите генерацию файла.", LOGIC_ERROR);
	int code_1 = code_p + tmp_list[1].toInt(&suc_flag);
	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. Повторите генерацию файла.", LOGIC_ERROR);

	if (getModuleReference<KPRDModule>().set_kprd_freq(code_0, code_1, code_p))
		return SUCCESS;

	return OTHER_ERROR;
}

int MApplication::MKPA_KSH_impl(int NOM)//+
{
	MDSModule* mds_handler = NULL;
	try
	{
		mds_handler = &getModuleReference<MDSModule>();
	}
	catch(std::exception&)//если МДС не обнаружен, спросить у пользователя
	{
		if (!ask_user("ЦБК выключен?"))
			return LOGIC_ERROR;
	}
	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

		if((*tmp_handler)->getController(CHANNELS(NOM)) != NULL)
		{
			toProtocol(tr("Перевод не требуется"));
			return SUCCESS;
		}

		CBKModule& cbk_handler = getModuleReference<CBKModule>();
		if(mds_handler && ( ((*cbk_handler)->getTele() & 0xFE) != 0xFE) )
		{
			if (!ask_user("ЦБК включен. Продолжить переключение режима?"))
				return LOGIC_ERROR;
		}

		(*tmp_handler)->ForceController(CHANNELS(NOM));

		QString stat = QString("МКО/МКО-%1").arg(NOM);
	
		toProtocol(stat + " КШ");
		changeStatusFunc(stat, "КШ");
		tmp_handler.status[stat] = "КШ";
	}
	catch(std::exception& err)
	{
		toProtocol(QString("Ошибка установки режима КШ. %1").arg(QString(typeid(err).name()) + ". " + err.what()));
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка установки режима КШ. %1:%2").arg(__FILE__).arg(__LINE__));
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

int MApplication::MKPA_OU_impl(int NOM)//+
{
	try
	{
	
		MDSModule* mds_handler = NULL;
		try
		{
			mds_handler = &getModuleReference<MDSModule>();
		}
		catch(std::exception&)
		{
			if (!ask_user("ЦБК включен?"))
				return LOGIC_ERROR;
		}
		try
		{
			OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	
			if(tmp_handler.hasTPOConnected(CHANNELS(NOM)))
			{
				toProtocol(tr("Перевод не требуется"));
				return SUCCESS;
			}

			CBKModule& cbk_handler = getModuleReference<CBKModule>();
			if(mds_handler && ( ((*cbk_handler)->getTele() & 0xFE) == 0xFE) )
			{
				//toProtocol(QString("%1 %2").arg(mds_handler->GetTelemetry(0xFF)).arg(mds_handler->GetTelemetry(0xFE)));
				if (!ask_user("ЦБК выключен. Продолжить переключение режима?"))
					return LOGIC_ERROR;
			}

			tmp_handler.ForceTPOAbonent(CHANNELS(NOM));

			QString stat = QString("МКО/МКО-%1").arg(NOM);
			toProtocol(stat + " ОУ");
			changeStatusFunc(stat, "ОУ");
			tmp_handler.status[stat] = "ОУ";
		}
		catch(std::exception& err)
		{
			toProtocol(QString("Ошибка установки режима ОУ %1").arg(err.what()).toLocal8Bit());
			changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
			return DRIVER_ERROR;
		}
	}
	catch(...)
	{
		this->reportError(2, "сервер1", "МКО_ОУ", "ошибка");
	}
	return SUCCESS;
}

int MApplication::MKPA_AB_impl(int ADR, int NOM)//+
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->addAbonent(CHANNELS(NOM), ADR);

	toProtocol(QString("МКПА - абонент на МКО%1 с адресом %2").arg(NOM).arg(ADR));

	return SUCCESS;
}

int MApplication::MKPA_UDAL_AB_impl(int ADR, int NOM)//+
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->removeAbonent(CHANNELS(NOM), ADR);

	toProtocol(QString("абонент на МКО%1 с адресом %2 удален").arg(NOM).arg(ADR));

	return SUCCESS;
}

int MApplication::PODKLYUCHIT_NAGRUZKI_KU_impl(QString TIP)
{
	bool res = true;

	getModuleReference<STUFFModule>().switchDevice("КУ и МКУ");
	STUFFModuleDevice* stuff_device = (*getModuleReference<STUFFModule>());
	bool work_flag = TIP == "Р";
	if (stuff_device->mfsk()->PollChannels(work_flag?stuff_device->work_mask:stuff_device->control_mask))
	{
		toProtocol("Нагрузки включены ранее");
		return SUCCESS;
	}
	stuff_device->mfsk()->SetChannels(work_flag?stuff_device->work_mask:stuff_device->control_mask);

	res = stuff_device->mfsk()->PollChannels(work_flag?stuff_device->work_mask:stuff_device->control_mask);
	if (stuff_device->mfsk()->PollChannels(stuff_device->work_mask))
		changeStatusFunc("Нагрузки 38 Ом", "ПОДКЛЮЧЕНЫ");

	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

int MApplication::OTKLYUCHIT_NAG_KU_impl()
{
	bool res = true;

	getModuleReference<STUFFModule>().switchDevice("КУ и МКУ");
	STUFFModuleDevice* stuff_device = (*getModuleReference<STUFFModule>());
	stuff_device->mfsk()->UnsetChannels(stuff_device->control_mask|stuff_device->work_mask);
	if (!stuff_device->mfsk()->PollChannels2(stuff_device->work_mask))
		changeStatusFunc("Нагрузки 38 Ом", "ОТКЛЮЧЕНЫ");
	res = true;

	return ((res) ? SUCCESS : OTHER_ERROR);	   // TODO: check
}

int MApplication::USTANOVIT_POROG_AI_impl(double L0P, double L1P, double L0M, double L1M)
{
	bool res = true;

	(*getModuleReference<MN8Module>())->set_voltage_level(L1P);
	res = getModuleReference<ADSModule>().set_levels(L0P, L1P, L0M, L1M);
	
	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

