#include "application.h"
#include "mkpa.h"
int MApplication::CHTENIE_PARAMETROV_SINXR(QVariantList& IMYA)
{
	auto &kprd_handler = getModuleReference<KPRDModule>();
	IMYA.clear();
	IMYA << kprd_handler.get_nkl();
	IMYA << kprd_handler.get_nkp();
	IMYA << kprd_handler.get_nvs();
	toProtocol(QString("НКЛ = %1").arg(kprd_handler.get_nkl()));
	toProtocol(QString("НКП = %1").arg(kprd_handler.get_nkp()));
	toProtocol(QString("НВС = %1").arg(kprd_handler.get_nvs()));
	return SUCCESS;
}

int MApplication::USTANOVIT_REZHIM_KPI(QString REZH)
{
	if (REZH == "НОВЫЙ")
		getModuleReference<KPRDModule>().set_mode(true);
	else
		if (REZH == "СТАРЫЙ")
			getModuleReference<KPRDModule>().set_mode(false);
		else
			LOG_AND_RETURN("Несуществующий режим выдачи.", ARGUMENT_ERROR);

	return SUCCESS;
}

int MApplication::CHTENIE_NK(int& IMYA)
{
	auto &kprd_handler = getModuleReference<KPRDModule>();
	IMYA = kprd_handler.get_nk();
	toProtocol(QString("НК = %1").arg(kprd_handler.get_nk()));
	return SUCCESS;
}

int MApplication::CHTENIE_PARAMETROV_KPI(QVariantList& IMYA)
{
	auto &kprd_handler = getModuleReference<KPRDModule>();
	IMYA.clear();
	IMYA << kprd_handler.get_speed();
	IMYA << kprd_handler.get_len();
	IMYA << kprd_handler.get_nr();
	toProtocol(QString("Скорость = %1").arg(kprd_handler.get_speed()));
	toProtocol(QString("Длина = %1").arg(kprd_handler.get_len()));
	if (kprd_handler.get_nr() == 0xFF)
		toProtocol("Без искажений");
	else
		toProtocol(QString("Искажаемый разряд = %1").arg(kprd_handler.get_nr()));
	return SUCCESS;
}

int MApplication::VYDAT_KPRD(QString znach)
{
	if (ustr_kpi == "КПРД")
	{
		if (znach == "НОЛЬ")
			(*getModuleReference<KPRDModule>())->vydat_kprd(KPI_0);
		if (znach == "ОДИН")
			(*getModuleReference<KPRDModule>())->vydat_kprd(KPI_1);
		if (znach == "ПАУЗА")
			(*getModuleReference<KPRDModule>())->vydat_kprd(KPI_P);
		if (znach == "ВЫКЛ")
			(*getModuleReference<KPRDModule>())->vydat_kprd(KPI_R);
	}
	else
	{
		if (znach == "НОЛЬ")
			getModuleReference<SCHWARZModule>().set_signal(SCHWARZ_0);
		if (znach == "ОДИН")
			getModuleReference<SCHWARZModule>().set_signal(SCHWARZ_1);
		if (znach == "ПАУЗА")
			getModuleReference<SCHWARZModule>().set_signal(SCHWARZ_P);
		if (znach == "ВЫКЛ")
			(*getModuleReference<SCHWARZModule>())->set_chan_off();
		else
			(*getModuleReference<SCHWARZModule>())->set_chan_on();

	}
	return SUCCESS;
}

int MApplication::VYDAT_KPI(int p1, int p2, int p3, int p4)
{
	boost::shared_ptr<BYTE> tmp(new BYTE[16]);
	BYTE* tmp_p1 = (BYTE*)&p1;
	BYTE* tmp_p2 = (BYTE*)&p2;
	BYTE* tmp_p3 = (BYTE*)&p3;
	BYTE* tmp_p4 = (BYTE*)&p4;
	std::copy(tmp_p1, tmp_p1+4, tmp.get());
	std::copy(tmp_p2, tmp_p2+4, tmp.get()+4);
	std::copy(tmp_p3, tmp_p3+4, tmp.get()+8);
	std::copy(tmp_p4, tmp_p4+4, tmp.get()+12);

	//так было до трансивера TRX:
/*
	(*getModuleReference<KPRDModule>())->vch_message(tmp.get());
	sync_frames.startReceiveFrame(); 
	emit kpiSend(); 
	return SUCCESS;

*/

	//вариант 1
	if ((*getModuleReference<KPRDModule>())->vch_message(tmp.get()) == true)
	{
		sync_frames.startReceiveFrame();
		emit kpiSend();
		return SUCCESS;
	}
	else
	{
		return OTHER_ERROR;
	}
	
	//вариант 2
/*
	sync_frames.startReceiveFrame();
	emit kpiSend();
	if ((*getModuleReference<KPRDModule>())->vch_message(tmp.get()) == true)
		return SUCCESS;
	else
		return OTHER_ERROR;
*/

}

int MApplication::VYDAT_KPI_NEPRER(int S1, int Tv)
{
	boost::shared_ptr<BYTE> tmp(new BYTE[16]);
	std::fill_n(tmp.get(), 16, (BYTE)S1);
	/*
	BYTE* tmp_s1 = (BYTE*)&S1;
	std::copy(tmp_s1, tmp_s1+4, tmp.get());
	std::copy(tmp_s1, tmp_s1+4, tmp.get()+4);
	std::copy(tmp_s1, tmp_s1+4, tmp.get()+8);
	std::copy(tmp_s1, tmp_s1+4, tmp.get()+12);
	*/
	(*getModuleReference<KPRDModule>())->vch_message_timer(tmp.get(), Tv);

	return SUCCESS;
}


int MApplication::VYDAT_KPI_TEXN(int CHISLO, int Tz, QString SIMV, int Tv)
{
	(*getModuleReference<KPRDModule>())->vch_message_tech(CHISLO, Tz, SIMV, Tv);
	return SUCCESS;
}

int MApplication::KONFIG_PAUZA_KPRD(int CHISLO)
{
	getModuleReference<KPRDModule>().set_pause_cycles(CHISLO);
	return SUCCESS;
}
/**
 * \brief Оператор установки скорости передачи КПИ по ВЧ

 *
\param СК - устанавливаемая скорость передачи КПИ 

 */
int MApplication::USTANOVIT_SKOROST_KPI(QString SK)
{
	getModuleReference<KPRDModule>().set_kpi_freq(SK);

	return SUCCESS;
}
/**
 * \brief Оператор установки длины посылки КПИ

 *
\param Д - устанавливаемая скорость 

 */
int MApplication::USTANOVIT_DLINA_KPI(QString D)
{
	(*getModuleReference<KPRDModule>())->set_kpi_length(D);
	return SUCCESS;
}
/**
 * \brief Оператор установки искажений КПИ

* 
\param НР - номер искажаемого разряда( 0 хFF -  отсутствие искажений) 

 */
int MApplication::USTANOVIT_ISKAZHENIE_KPI(int NR)
{
	getModuleReference<KPRDModule>().set_nr(static_cast<unsigned char>(NR));
	return SUCCESS;
}
/**
 * \brief Оператор установки нормальных параметров передачи КПИ

 *

 */
int MApplication::USTANOVIT_NORMA_KPI()
{
	return USTANOVIT_SKOROST_KPI("Н")||USTANOVIT_DLINA_KPI("Н")||\
		USTANOVIT_ISKAZHENIE_KPI(0xFF); // FIXME - проверить итоговое значение 
}
/**
 * \brief Оператор установки НКЛ синхропосылки КПИ

 *
\param НКЛ - значение поля 4 синхропосылки 

 */
int MApplication::USTANOVIT_NKL_SINXR(int NKL)
{
	getModuleReference<KPRDModule>().set_nkl(static_cast<unsigned char>(NKL));
	return SUCCESS;
}
/**
 * \brief Оператор установки НКП синхропосылки КПИ

 *
\param НКП - значение поля 3 синхропосылки 

 */
int MApplication::USTANOVIT_NKP_SINXR(int NKP)
{
	getModuleReference<KPRDModule>().set_nkp(static_cast<unsigned char>(NKP));
	return SUCCESS;
}
/**
 * \brief Оператор установки НВС синхропосылки КПИ

 *
\param НВС - тридцатидвухразрядное слово( используется 22 разряда),  значение поля 4 синхропосылки.  

 */
int MApplication::USTANOVIT_NVS_SINXR(int NVS)
{
	getModuleReference<KPRDModule>().set_nvs(static_cast<unsigned char>(NVS));
	return SUCCESS;
}
/**
 * \brief Оператор установки СЧЗК для синхропосылок

 *
\param S1 - шестнадцатиразрядное слово 
\param S2 - шестнадцатиразрядное слово 
\param S3 - шестнадцатиразрядное слово 
\param S4 - шестнадцатиразрядное слово 
\param S5 - шестнадцатиразрядное слово 

 */
int MApplication::USTANOVIT_SCHZK_SINXR(int S1, int S2, int S3, int S4, int S5)
{
	getModuleReference<KPRDModule>().set_schzk(S1,S2,S3,S4,S5);
	return SUCCESS;
}
/**
 * \brief Оператор установки НК для КПИ

 *
\param НК - тридцатидвухразрядное слово( используется 28 разрядов),  значение поля 4 в сформированной КПИ128 

 */
int MApplication::USTANOVIT_NK_KPI(int NK)
{
	getModuleReference<KPRDModule>().set_nk(NK);
	return SUCCESS;
}

int MApplication::AVTO_SINXR(QString PK, int K)
{
	bool res = getModuleReference<KPRDModule>().vch_autosync(PK, K);
	return res ? SUCCESS : LOGIC_ERROR;
}
/**
 * \brief Оператор установки режима командного канала ПК1

 *

 */
int MApplication::USTANOVIT_PK1()
{
	return AVTO_SINXR("ПК1",1);
}
/**
 * \brief Оператор установки режима командного канала ПК2

 *
\param К - признак использования информации с 14 Р732 

 */
int MApplication::USTANOVIT_PK2(int K)
{
	return AVTO_SINXR("ПК2",K);
}

/**
 * \brief Оператор установки режима ПК -  1

 *

 */
int MApplication::PEREDAT_PK1()
{
	bool res = false;
	getModuleReference<KPRDModule>().vch_sync("ПК1", vch_mpsh);
	if (vch_mpsh)
	{
		res = (KPRDModule::Instance().getPUPS() == 1);
		toProtocols(QString("Получен ПУПС %1").arg(KPRDModule::Instance().getPUPS()));
	}
	else
		res = true;

	return res?SUCCESS:LOGIC_ERROR;
}
/**
 * \brief Оператор установки режима ПК -  2

 *

 */
int MApplication::PEREDAT_PK2()
{
	bool res = false;
	getModuleReference<KPRDModule>().vch_sync("ПК2", vch_mpsh);
	if (vch_mpsh)
	{
		res = (KPRDModule::Instance().getPUPS() == 2);
		toProtocols(QString("Получен ПУПС %1").arg(KPRDModule::Instance().getPUPS()));
	}
	else
		res = true;

	return res?SUCCESS:LOGIC_ERROR;
}
/**
 * \brief Оператор контроля КПИ1

 *
\param СИ - признак специального искажения 

 */
int MApplication::KONTROL_KPI1(QString VID, int KPI, int KOD_DON)
{
	bool res = false;
	auto& kprd_handler=getModuleReference<KPRDModule>();
	kprd_handler.vch_kpi1(KPI, VID, KOD_DON == 1, vch_mpsh&&(!VID.contains("РКН2")));
	int pups_code = kprd_handler.get_mode() ? KOD_DON : (1-KOD_DON)*3+KOD_DON*0xB;///////формула указана в прил 1
	res = (kprd_handler.getPUPS() == pups_code);
	toProtocols(QString("Получен ПУПС %1").arg(kprd_handler.getPUPS()));

	return res?SUCCESS:LOGIC_ERROR;
}
/**
 * \brief Контроль КПИ2

 *
\param ВС - признак слова КПИ 
\param СЛОВО - тридцатидвухразрядное слово КПИ 

 */
int MApplication::KONTROL_KPI2(QString VS, int SLOVO)
{
	bool res = false;
	auto& kprd_handler=getModuleReference<KPRDModule>();
	kprd_handler.vch_kpi2(SLOVO, (VS.contains("КС"))?1:0, false, vch_mpsh);
	if (!vch_mpsh)
		return SUCCESS;
	int pups_code = (VS=="КС")?4:0xF;
	res = ((kprd_handler.getPUPS() == pups_code)&&((kprd_handler.getKPI()[0].toInt() + \
		(kprd_handler.getKPI()[1].toInt() << 16)) == SLOVO));
	toProtocols(QString("Получен ПУПС %1").arg(kprd_handler.getPUPS()));
	if (!kprd_handler.getKPI().isEmpty())
		toProtocols(QString("Получено КПИ 0x%1").arg((kprd_handler.getKPI()[0].toInt() + \
		(kprd_handler.getKPI()[1].toInt() << 16)), 4, 16, QChar('0')));

	return res?SUCCESS:LOGIC_ERROR;
}

/**
 * \brief Оператор контроля квитанции НЕТ СЧЗК

 *
\param СОБ - имя события,  вызвавшего отрицательную квитанцию 

 */
int MApplication::KONTROL_NET_SCHZK(QString PR, QString SOB)
{
	bool res = false;
	try
	{
		int test_pups = getModuleReference<KPRDModule>().getKPI_SYNC_code(SOB);
		if(SOB != "ОТС")
		{
			getModuleReference<KPRDModule>().vch_sync(PR);
			int res_pups = getModuleReference<KPRDModule>().getPUPS();
			toProtocol(QString("Получен ПУПС %1 (ожидался %2)").arg(res_pups).arg(test_pups));
			res = (res_pups == test_pups);
		}
		else
		{
			getModuleReference<KPRDModule>().vch_sync_without_KPI(PR);
			res = true;
		}
	}
	catch(std::exception& err)
	{
		if ((SOB == "ОТС") && (!strcmp(err.what(), "ПУПС не получен")))
			LOG_AND_RETURN("ПУПС не получен", SUCCESS);
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return res?SUCCESS:LOGIC_ERROR;
}
/**
 * \brief Оператор контроля квитанции НЕТ КПИ

 *
\param КПИ - вид контролируемой КПИ 
\param СОБ - имя события,  вызвавшего отрицательную квитанцию 

 */
int MApplication::KONTROL_NET_KPI(QString KPI, QString SOB)
{
	bool res = false;
	int test_pups = getModuleReference<KPRDModule>().getKPI_kpi_code(SOB);
	if (KPI == "КПИ1")
		getModuleReference<KPRDModule>().vch_kpi1(0x12344321, "", 0);
	else
		getModuleReference<KPRDModule>().vch_kpi2(0x12344321, 1, SOB == "НПР");
	int res_pups = getModuleReference<KPRDModule>().getPUPS();
	toProtocol(QString("Получен ПУПС %1 (ожидался %2)").arg(res_pups).arg(test_pups));
	res = (res_pups == test_pups);

	return res?SUCCESS:LOGIC_ERROR;
}
/**
 * \brief Оператор контроль КПИ2 при динамическом изменении выходной мощности

 *
\param НАПР - направление изменения мощности 
\param ВС - признак слова КПИ 
\param СЛОВО - тридцатидвухразрядное слово КПИ 

 */
int MApplication::KONTROL_KPI2_DINAMIKA(QString NAPR, QString VS, int SLOVO)
{
	bool res = false;
	getModuleReference<KPRDModule>().vch_kpi2_din(NAPR=="уменьшение", SLOVO, (VS=="КС")?1:0);
	int pups_code = (VS=="КС")?4:0xF;
	int res_pups = getModuleReference<KPRDModule>().getPUPS();
	toProtocol(QString("Получен ПУПС %1 (ожидался %2)").arg(res_pups).arg(pups_code));
	res = (res_pups == pups_code);

	return res?SUCCESS:LOGIC_ERROR;
}
/**
 * \brief Оператор контроля разовых команд непосредственного исполнения

 *
\param ИМЯ - выражение со значением строка( имя команды) или со значением целое число( условный номер команды) 
\param ПР - признак возможности выдачи в виде РКН внутренних команд БКУПИ 

 */
int MApplication::KONTROL_RKN(QString IMYA, QString PR)
{
	class TPOWatchLocker
	{
		OMNIBUSModule* pModule;
	public:
		TPOWatchLocker(OMNIBUSModule* _pModule) : pModule(_pModule)
		{
			pModule->WatchForTPO();
		}

		~TPOWatchLocker()
		{
			pModule->ResetTPOWatch();
		}
	};

	int flag = SUCCESS;
	bool in3rdpril = true;
	KPI_COMMANDS::iterator kpi_itr = kpi_commands.find(IMYA.toStdString());
	if (kpi_itr == kpi_commands.end())
	{
		toProtocol(tr("Выполнение невозможно. Команда не найдена"));
		return ARGUMENT_ERROR;
	}

	KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(IMYA));
	if (itr == kiak_commands.end())
	{
		in3rdpril = false;
	}

	if (kpi_itr->second.get<1>() == 0)
	{
		toProtocol(tr("Выполнение невозможно. Команда не может быть выдана в режиме РКН"));
		return ARGUMENT_ERROR;
	}

	if (in3rdpril&&PR.contains("не") && (itr->second.get<8>()	& 4/*внутр*/))
	{
		toProtocol(tr("Выполнение невозможно. Внутренняя команда БКУПИ, выдача запрещена"));
		return ARGUMENT_ERROR;
	}
	/*
	int _word = 7 + (QString(kpi_itr->second.get<4>()[0].c_str()).toInt(NULL, 16) << 3) + (itr->second.get<2>() << 19) + (itr->second.get<1>() << 24) + (7 << 29);
	*/
	int _word = MApplication::FormRKNKPI32(kpi_itr->second.get<2>(), 
										   kpi_itr->second.get<3>(), 
										   (QString(kpi_itr->second.get<4>()[0].c_str()/*СЛОВО ДАННЫХ*/).toInt(NULL, 16)));

	RAZRESHIT_PRERYV(QVariantList() << 2);

	TPOWatchLocker locker(&(getModuleReference<OMNIBUSModule>()));

	emit emitRemoteCall("ПОДКЛЮЧИТЬ_НАГРУЗКИ_КУ", QVariantList() << QVariant("К"), flag);
	if (flag != SUCCESS)
		return LOGIC_ERROR;
	
	bool needs_ai_control = in3rdpril&&((itr->second.get<8>() & 2) != 0);
	if(needs_ai_control)
	{
		emit emitRemoteCall("НАЧАТЬ_КОНТРОЛЬ_АИ", QVariantList(), flag);
		if (flag != SUCCESS)
			return LOGIC_ERROR;
	}

	int rkn_code = RKN1;
	if (kpi_itr->second.get<2>() == 4)
		rkn_code = RKN2;

	getModuleReference<KPRDModule>().vch_rkn(_word, rkn_code);

	if(needs_ai_control)
	{
		emit emitRemoteCall("КОНТРОЛЬ_АИ", QVariantList() << QVariant(QVariantList() << itr->first), flag);

		Sleep(500);
		flag |= KONTROL_KIAK(QString::number(itr->first));
	}

	Counter counter;
	counter.start("мс");

	auto res = MsgWaitForMultipleObjects(1, &TPOErrorEvent, FALSE, 3000, QS_ALLEVENTS);
	while(res == 1)
	{
		if(counter.elapsed() >= 3000)
			break;
		res = MsgWaitForMultipleObjects(1, &TPOErrorEvent, FALSE, 3000, QS_ALLEVENTS);
	}

	ResetEvent(TPOErrorEvent);

	if(res == 0)
		flag = LOGIC_ERROR;
	else
		flag = (res == WAIT_TIMEOUT ? SUCCESS : DRIVER_ERROR);

	return flag;
}
/**
 * \brief Оператор выдачи РКН по входу 1

 *
\param ИМЯ - имя или выражение с целочисленным значением,  допускающее модификацию из информационного обеспечения( внутренний номер РКН);  
\param НК - тридцатидвухразрядное слово значение поля 4( используется 28 разрядов),  по умолчанию –  при загрузке СПО –  1,  при последующей выдаче НК= НК 1( учесть отслеживание оператором ВЫДАТЬ_ВХ1_КПИ) 
\param ПР_ВНУТР - признак,  указывающий на возможность выдачи внутренней команды БКУПИ 

 */
int MApplication::VYDAT_VX1_RKN(QString IMYA, int NK, QString PR_VNUTR)
{
	KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(IMYA));
	if (itr == kiak_commands.end())
	{
		toProtocol(tr("Выполнение невозможно. Команда не найдена"));
		return ARGUMENT_ERROR;
	}

	if (!(itr->second.get<8>()	& 1/*РКН*/))
	{
		toProtocol(tr("Выполнение невозможно. Команда не может быть выдана в режиме РКН"));
		return ARGUMENT_ERROR;
	}

	if (PR_VNUTR.contains("не") && (itr->second.get<8>()	& 4/*внутр*/))
	{
		toProtocol(tr("Выполнение невозможно. Внутренняя команда БКУПИ, выдача запрещена"));
		return ARGUMENT_ERROR;
	}

	KPI_COMMANDS::iterator kpi_itr = kpi_commands.find(itr->second.get<0>());
	if (kpi_itr == kpi_commands.end())
	{
		toProtocol(tr("Выполнение невозможно. Команда не найдена"));
		return ARGUMENT_ERROR;
	}
	
	//int _word = 7 + (QString(kpi_itr->second.get<4>()[0].c_str()/*СЛОВО ДАННЫХ*/).toInt(NULL, 16) << 3)
	//			  + (itr->second.get<2>()/*ПОДАДР*/ << 19) 
	//			  + (itr->second.get<1>()/*АДР*/    << 24) 
	//			  + (7 << 29);

	int _word = MApplication::FormRKNKPI32(itr->second.get<1>(), 
										   itr->second.get<2>(), 
										   (QString(kpi_itr->second.get<4>()[0].c_str()/*СЛОВО ДАННЫХ*/).toInt(NULL, 16)));


	RAZRESHIT_PRERYV(QVariantList() << 2);

	if(NK)//есть внутренний счетчик нк, но можно задать значение принудительно
		USTANOVIT_NK_KPI(NK);

	int rkn_code = RKN1;
	if (itr->second.get<1>() == 4)
		rkn_code = RKN2;

	if (getModuleReference<KPRDModule>().vch_rkn(_word, rkn_code))
		return SUCCESS;
	else
		return DRIVER_ERROR;
}
