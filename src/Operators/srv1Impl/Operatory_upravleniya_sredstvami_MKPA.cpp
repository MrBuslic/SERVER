#include "application.h"


int MApplication::VYDAT_KOMANDU_V_MBK07(QString BLOK, QString KOMANDA, QString REZHIM)
{
	bool res = mbk07_obj->send_command(BLOK, KOMANDA, REZHIM=="вкл");
	return  res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_USTROJSTVO_KPI(QString USTR)
{
	ustr_kpi = USTR;
/*04.06.22
	SCHWARZModuleDevice* sch = (*getModuleReference<SCHWARZModule>());
	KPRDModuleDevice* kprd_dev = (*getModuleReference<KPRDModule>());
	if (USTR == "КПРД")
	{
		kprd_dev->set_kpi_device_kprd(true);
		if (schwarz_found)
			sch->set_chan_off();
	}
	else
	{
		if (!schwarz_found)
			LOG_AND_RETURN("ШВАРЦ не найден. Невозможно переключить режим", LOGIC_ERROR);
		kprd_dev->set_kpi_device_kprd(false);
		VYDAT_KPRD("ВЫКЛ");
	}
*/ //04.06.22
	/*
	sch->set_power(20);
	sch->set_freq(2800000000);
	sch->set_chan_on();
	sch->config_list(QList<double>() << 2.8 << 2.0 << 2.5 << 2.8 << 2.4);
	sch->start_list();
	sch->config_list(QList<double>() << 2.8 << 3.0 << 3.5 << 3.2 << 3.5);
	sch->start_list();
	*/

	KPRDModuleDevice* kprd_dev = (*getModuleReference<KPRDModule>());
	if (USTR == "КПРД")
		kprd_dev->set_kpi_device_kprd(true);

	if (USTR == "TRX6G") 
		kprd_dev->set_kpi_device_kprd(false);

	return SUCCESS;
}

int MApplication::USTANOVIT_USTROJSTVO_IK(QString USTR)
{
	if (USTR != "РМ_МБК07")
	{
		toProtocol(QString("Выбрано неизвестное устройство для приема кадра"));
		return OTHER_ERROR;
	}

	ustr_ik = USTR;
	return SUCCESS;
}

int MApplication::USTANOVIT_RM_MBK07_VXOD(QString ANTENNA)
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

int MApplication::USTANOVIT_RM_MBK07_PI15()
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
int MApplication::USTANOVIT_RM_MBK07_VTF()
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
int MApplication::USTANOVIT_RM_MBK07_PI8BRTK(int PRIZNAK)
{
	bool res;
	res = mbk07_obj->set_brtk((PRIZNAK==1) ? true : false);
	if (res)
		changeStatusFunc("РМ МБК07/Вход БРТК",(PRIZNAK==1) ? "подключен" : "отключен");
	return  res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_RM_MBK07_PI8(int FM, int PSP)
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
int MApplication::USTANOVIT_RM_MBK07_IM()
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
int MApplication::USTANOVIT_KPRM_LIT(int NOMER, int REZHIM)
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

int MApplication::USTANOVIT_RM_MBK07_LIT(int NOMER, int REZHIM)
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


int MApplication::SBROS_KOD_DEKOD_RM_MBK07()
{
	return mbk07_obj->reset_decoder() ? SUCCESS : LOGIC_ERROR;
}

/**

/*
 * \brief Установить выходную мощность КПРД

 *
\param МОЩ - устанавливаемая мощность в дБВт.  

 */
int MApplication::USTANOVIT_MOSHHNOST_KPRD(int MOSHH)
{
	bool res = false;
	if (schwarz_found)
		getModuleReference<SCHWARZModule>().set_power(MOSHH);
	res = getModuleReference<KPRDModule>().set_kprd_power(MOSHH);

	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

/**
 * \brief Оператор подключения КПРД к антенне МБК02

 *
\param АНТ - мнемоника подключаемой антенны 

 */
int MApplication::PODKLYUCHIT_KPRD_VXOD(QString ANT)
{
	bool res = getModuleReference<KPRDModule>().toggle_ant(ANT);
	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

int MApplication::SFORMIROVAT_LITERY_KPRD(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1)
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
int MApplication::IMYA_DISKA_KPRD(QString IMYA_DISKA)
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
int MApplication::USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA)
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
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. "
		"Повторите генерацию файла.", LOGIC_ERROR);
	int code_0 = code_p + tmp_list[0].toInt(&suc_flag);
	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. "
		"Повторите генерацию файла.", LOGIC_ERROR);
	int code_1 = code_p + tmp_list[1].toInt(&suc_flag);
	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. "
		"Повторите генерацию файла.", LOGIC_ERROR);

	if (schwarz_found)
		getModuleReference<SCHWARZModule>().set_freq(code_0, code_1, code_p);

	if (getModuleReference<KPRDModule>().set_kprd_freq(code_0, code_1, code_p)==true)
		return SUCCESS;

	return OTHER_ERROR;
}

int MApplication::MKPA_KSH(int NOM)//+
{
	MDSModule* mds_handler = NULL;
	try
	{
		mds_handler = &getModuleReference<MDSModule>();
	}
	catch(std::exception&)//если МДС не обнаружен, спросить у пользователя
	{
		if (!ask_user("ЦБК выключен?", 0))
			return LOGIC_ERROR;
	}
	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

		if(((*tmp_handler)->getController(CHANNELS(NOM)) != NULL) && !tmp_handler.hasTPOConnected())
		{
			toProtocol(tr("Перевод не требуется"));
			return SUCCESS;
		}

		CBKModule& cbk_handler = getModuleReference<CBKModule>();
		if(mds_handler && ( ((*cbk_handler)->getTele() & 0xFE) != 0xFE) )
		{
			if (!ask_user("ЦБК включен. Продолжить переключение режима?", 0))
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
		toProtocol(QString("Ошибка установки режима КШ. %1").\
			arg(QString(typeid(err).name()) + ". " + err.what()));
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка установки режима КШ. %1:%2")\
			.arg(__FILE__).arg(__LINE__));
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

int MApplication::MKPA_OU(int NOM)//+
{

	
	MDSModule* mds_handler = NULL;
	try
	{
		mds_handler = &getModuleReference<MDSModule>();
	}
	catch(std::exception&)
	{
		if (!ask_user("ЦБК включен?", 0))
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
			if (!ask_user("ЦБК выключен. Продолжить переключение режима?", 0))
				return LOGIC_ERROR;
		}

		//tmp_handler.selfTest("МКО");  Было добавлено давно. Видимо с целью борьбы с переключениями оу в кш и обратно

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
	return SUCCESS;
}

int MApplication::MKPA_AB(int ADR, int NOM)//+
{
	OMNIBUSModuleDevice* tmp_handler = (*getModuleReference<OMNIBUSModule>());

	OMNI_Abonent* ab = tmp_handler->getAbonent(CHANNELS(NOM), ADR);
	if (ab == NULL)
		tmp_handler->addAbonent(CHANNELS(NOM), ADR);
	else
		ab->set_state(true);

	toProtocol(QString("МКПА - абонент на МКО%1 с адресом %2").arg(NOM).arg(ADR));

	return SUCCESS;
}

int MApplication::MKPA_UDAL_AB(int ADR, int NOM)//+
{
	OMNIBUSModuleDevice* tmp_handler = (*getModuleReference<OMNIBUSModule>());
	
	OMNI_Abonent* ab = tmp_handler->getAbonent(CHANNELS(NOM), ADR);

	if (ukp_imitator.get() && ukp_imitator->is_ab_on())
	{
		int i = 0;
		for (;i<5;i++)
		{
			int msecs = ukp_imitator->get_last_inf_time().msecsTo(QDateTime::currentDateTime());

			if (msecs < 600)
				break;
			if (msecs > 1000)
			{
				Sleep(100);
				QApplication::processEvents();
			}
			else
			{
				Sleep(1000 - msecs + 100);
				QApplication::processEvents();
			}
		}
		if (i == 5)
			LOG_AND_RETURN("Пять попыток попасть между чтениями ЦБК провалились. Отключите имитацию УКП перед удалением абонента.", LOGIC_ERROR);
	}

	if (ab != NULL)
		ab->set_state(false);

	toProtocol(QString("абонент на МКО%1 с адресом %2 удален").arg(NOM).arg(ADR));

	return SUCCESS;
}


int MApplication::SAMOKONTROL_MKPA_RK1()
{
	int flag;
	bool all_flag = true;
	emit emitRemoteCall("ПОДКЛЮЧИТЬ_НАГРУЗКИ_КУ", QVariantList() << QVariant("Р"), flag);
	if (flag != SUCCESS)
		return LOGIC_ERROR;
	
	QList<int>  mfsk1_chans;
	mfsk1_chans << 13 << 14 << 15 << 16 << 21 << 22 << 23 << 24;
	QList<int>  mfsk3_chans;
	mfsk3_chans << 17 << 18 << 19 << 20 << 21 << 22 << 23 << 24;
	int ads1_shift = 401;
	int ads2_shift = 409;
	
	auto& stuffMod = getModuleReference<STUFFModule>();
    stuffMod.switchDevice("РБШ");
    auto MFSKdev = (*stuffMod)->mfsk();
	QString line_char = "О";
	for(int i = 0; i< 8; i++)
	{
		emit emitRemoteCall("НАЧАТЬ_КОНТРОЛЬ_АИ", QVariantList() << 3, flag);
		if (flag != SUCCESS)
			return LOGIC_ERROR;
		MFSKdev->PulseChannelsAsync(1 << mfsk1_chans[i], 200);
		emit emitRemoteCall("КОНТРОЛЬ_АИ_ЛИНИЯ", QVariantList() << line_char\
			<< QVariant(QVariantList() << (ads1_shift + i)), flag);
		all_flag &= (flag == SUCCESS);
		//if (flag != SUCCESS)
		//	return LOGIC_ERROR;
	}

	for (int j=0; j<8; j++)
	{
		emit emitRemoteCall("НАЧАТЬ_КОНТРОЛЬ_АИ", QVariantList() << 3, flag);
		if (flag != SUCCESS)
			return LOGIC_ERROR;		
		(*getModuleReference<CBKModule>())->power_mfsk()->PulseChannelsAsync(1 << mfsk3_chans[j], 200);
		//(*getModuleReference<CBKModule>())->VMMaskOn(1 << mfsk3_chans[j]);
		emit emitRemoteCall("КОНТРОЛЬ_АИ_ЛИНИЯ", QVariantList() << line_char\
			<< QVariant(QVariantList() << (ads2_shift + j)), flag);
		all_flag &= (flag == SUCCESS);
		//if (flag != SUCCESS)
		//	return LOGIC_ERROR;
	}
	return all_flag ? SUCCESS : LOGIC_ERROR;
}

int MApplication::SAMOKONTROL_MKPA_RK2()
{
	int flag;
	bool all_flag = true;
	emit emitRemoteCall("ПОДКЛЮЧИТЬ_НАГРУЗКИ_КУ", QVariantList() << QVariant("Р"), flag);
	if (flag != SUCCESS)
		return LOGIC_ERROR;

	QList<int>  mfsk1_chans;
	mfsk1_chans << 13 << 14 << 15 << 16 << 21 << 22 << 23 << 24;
	QList<int>  mfsk3_chans;
	mfsk3_chans << 17 << 18 << 19 << 20 << 21 << 22 << 23 << 24;
	int ads1_shift = 401;
	int ads2_shift = 409;
	
	auto& stuffMod = getModuleReference<STUFFModule>();
    stuffMod.switchDevice("РБШ");
    auto MFSKdev = (*stuffMod)->mfsk();
	for(int i = 0; i< 8; i++)
	{
		emit emitRemoteCall("НАЧАТЬ_КОНТРОЛЬ_АИ", QVariantList() << 3, flag);
		if (flag != SUCCESS)
			return LOGIC_ERROR;
		MFSKdev->PulseChannelsAsync(1 << mfsk1_chans[i], 200);
		emit emitRemoteCall("КОНТРОЛЬ_АИ_ЛИНИЯ", QVariantList() << "Р" \
			<< QVariant(QVariantList() << (ads1_shift + i)), flag);
		all_flag &= (flag == SUCCESS);
		//if (flag != SUCCESS)
		//	return LOGIC_ERROR;
	}
	for (int j=0; j<8; j++)
	{
		emit emitRemoteCall("НАЧАТЬ_КОНТРОЛЬ_АИ", QVariantList() << 3, flag);
		if (flag != SUCCESS)
			return LOGIC_ERROR;		
		(*getModuleReference<CBKModule>())->power_mfsk()->PulseChannelsAsync(1 << mfsk3_chans[j], 200);
		//(*getModuleReference<CBKModule>())->VMMaskOn(1 << mfsk3_chans[j]);
		emit emitRemoteCall("КОНТРОЛЬ_АИ_ЛИНИЯ", QVariantList() << "Р" \
			<< QVariant(QVariantList() << (ads2_shift + j)), flag);
		all_flag &= (flag == SUCCESS);
		//if (flag != SUCCESS)
		//	return LOGIC_ERROR;
	}
	return all_flag ? SUCCESS : LOGIC_ERROR;
}


int MApplication::PODKL_ATTEN_VXOD(QString NAPR, QString RAZ)
{
	if (NAPR == "РИУС_БКУПИ")
	{
		if (RAZ != "ОТКЛ")
			(*getModuleReference<MVI102Module>())->switch_bkupi(1, RAZ.right(2).toInt());
		else
			(*getModuleReference<MVI102Module>())->switch_bkupi(0, 0);
		changeStatusFunc("РИУС_БКУПИ/АНТ",RAZ);
		return SUCCESS;
	}
	if (NAPR == "БКУПИ_РИУС")
	{
		if (RAZ != "ОТКЛ")
			(*getModuleReference<MVI102Module>())->switch_rius(1, RAZ.right(2).toInt());
		else
			(*getModuleReference<MVI102Module>())->switch_rius(0, 0);
		changeStatusFunc("БКУПИ_РИУС/АНТ",RAZ);
		return SUCCESS;
	}
	LOG_AND_RETURN("Неверное имя направления. Ожидается БКУПИ_РИУС или РИУС_БКУПИ.", LOGIC_ERROR);
}
int MApplication::UST_ATTEN_OSL(QString NAPR, double OSL)
{
	if (NAPR == "РИУС_БКУПИ")
	{
		(*getModuleReference<MVI102Module>())->set_att_bkupi(OSL);
		changeStatusFunc("РИУС_БКУПИ/ОСЛ",QString("%1").arg(OSL, 0, 'g',3));
		return SUCCESS;
	}
	if (NAPR == "БКУПИ_РИУС")
	{
		(*getModuleReference<MVI102Module>())->set_att_rius(OSL);
		changeStatusFunc("БКУПИ_РИУС/ОСЛ",QString("%1").arg(OSL, 0, 'g',3));
		return SUCCESS;
	}
	LOG_AND_RETURN("Неверное имя направления. Ожидается БКУПИ_РИУС или РИУС_БКУПИ.", LOGIC_ERROR);
}
int MApplication::UST_PRED_MOSHH(QString NAPR, double NIZH, double VERX)
{
	if (NAPR == "РИУС_БКУПИ")
	{
		(*getModuleReference<MVI102Module>())->set_range_bkupi(NIZH, VERX);
		return SUCCESS;
	}
	if (NAPR == "БКУПИ_РИУС")
	{
		(*getModuleReference<MVI102Module>())->set_range_bkupi(NIZH, VERX);
		return SUCCESS;
	}
	LOG_AND_RETURN("Неверное имя направления. Ожидается БКУПИ_РИУС или РИУС_БКУПИ.", LOGIC_ERROR);
}
int MApplication::IZMER_MOSHH_MVI(QString NAPR, double& MOSHH)
{
	if (NAPR == "РИУС_БКУПИ")
	{
		(*getModuleReference<MVI102Module>())->get_power_bkupi(MOSHH);
		toProtocol(QString("Измеренная мощность %1").arg(MOSHH, 0, 'g',3));
		return SUCCESS;
	}
	if (NAPR == "БКУПИ_РИУС")
	{
		(*getModuleReference<MVI102Module>())->get_power_rius(MOSHH);
		toProtocol(QString("Измеренная мощность %1").arg(MOSHH, 0, 'g',3));
		return SUCCESS;
	}
	LOG_AND_RETURN("Неверное имя направления. Ожидается БКУПИ_РИУС или РИУС_БКУПИ.", LOGIC_ERROR);
}
