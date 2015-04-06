#include "Application.h"

int decode_utc(QDateTime _utc);

/*
int MApplication::decode_utc(const QString& utc)
{
	QDateTime tmp = QDateTime::fromString(utc, "yyyy.MM.dd hh:mm:ss");
	QTime& tmp_time = tmp.time();
	QDate& tmp_date = tmp.date();
	return tmp_time.second() + (tmp_time.minute() << 6) + (tmp_time.hour() << 12) + ((tmp_date.day()-1) << 17) + ((tmp_date.month()-1) << 22) + ((tmp_date.year()-2000) << 26);
}
*/

int MApplication::get_bv_seconds( const QString& bv )
{
	if (bv == "сейчас")
		return BV_MAX;
	return QTime::fromString("00:00:00", "hh:mm:ss").secsTo(QTime::fromString(bv, "hh:mm:ss"));
}

double MApplication::get_bv_seconds_double( const QString& bv )
{
	int rawSeconds = get_bv_seconds(bv);
	return (rawSeconds == BV_MAX) ? -1.0 : static_cast<double>(rawSeconds);
}

int MApplication::decode_bv_to_tick(const QString& bv)
{
	int timeRes = get_bv_seconds(bv);
	if (timeRes == BV_MAX)
		return BV_MAX;
	
	return timeRes / 4;
}

int MApplication::form_vk(const QString& NOM_KOM, const QString& BV)
{
	QStringList& tmp_list = NOM_KOM.split("-");
	int tmp = (decode_bv_to_tick(BV) << 10);
	if (tmp_list[1] == "xx")
		tmp += 0x1FF;
	else
		tmp += tmp_list[1].toInt();

	if (tmp_list[0] == "xx")
		tmp += (0x1F << 25);
	else
		tmp += (tmp_list[0].toInt() << 25);
	return  tmp;
}


int MApplication::send_command(unsigned int KS, QList<unsigned int> IS, int receive_words, QString KU_Mode, int wait_time)
{
	if (KU_Mode == "ВЧ") 
	{
		int res = LOGIC_ERROR;
		
		if (vch_mpsh)
		{
			QVariantList tmp_words = QVariantList() << KS;
			for (int i=0; i< IS.count(); i++)
				tmp_words << IS[i];

			emit emitRemoteCall("ВЫДАТЬ_КПИ_МЦА", QVariantList()
												<<0/*ВЧ*/
												<<1/*контроль донесения*/
												<<4/*КПИ2*/
												<<IS.count()+1/*число слов*/
												<<0/*признак РКН*/
												<<0/*признак модификации*/
												<<QVariant(tmp_words/*информация*/)
														, res);
		}
		else
		{
			auto& kprd_handler=getModuleReference<KPRDModule>();
			if (kprd_handler.getRezh())
				(*kprd_handler)->vch_kpi2_new(KS, 1/*КС*/, false);
			else
				(*kprd_handler)->vch_kpi2(KS, 1/*КС*/, false);


			for (int i=0; i< IS.count(); i++)
			{
				Sleep(100);
				if (kprd_handler.getRezh())
					(*kprd_handler)->vch_kpi2_new(IS[i], 0/*ИС*/, false);
				else
					(*kprd_handler)->vch_kpi2(IS[i], 0/*ИС*/, false);
			}

			return SUCCESS;
		}
		return res;
	}
	if (KU_Mode == "МКО") 
	{
		auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
		omni_bu.send_SK(KS, IS, receive_words, wait_time);
		return SUCCESS;
	}
	LOG_AND_RETURN("Передан недопустимый режим выдачи", ARGUMENT_ERROR);
}

int MApplication::VYDAT_SK_impl(QVariantList SLOVO1, QString KANAL)
{
	if (SLOVO1.count() == 0)
		LOG_AND_RETURN("Передан пустой массив слов", ARGUMENT_ERROR);
	unsigned int tmp_KS = SLOVO1.front().toUInt();
	SLOVO1.pop_front();
	QList<unsigned int> tmp_IS;
	for (QVariantList::iterator itr = SLOVO1.begin(); itr != SLOVO1.end(); ++itr)
		tmp_IS << itr->toUInt();
	return send_command(tmp_KS, tmp_IS, 0, KANAL);
}

int MApplication::REZHIM_KOMAND_VCH_impl(QString REZHIM)
{
	vch_mpsh = (REZHIM == "МПШ");
	return SUCCESS;
}

int MApplication::USTANOVIT_FORMAT_KOMAND_impl(QString FORMAT)
{
	new_bu = (FORMAT == "новый");
	return SUCCESS;
}

int MApplication::VYDAT_KU_impl(QString KOMANDA)
{
	int res = LOGIC_ERROR;
	res = VKO_ZAP_impl(KOMANDA, "сейчас");
	return res;
}

int MApplication::VYDAT_KU_VCH_impl(QString KOMANDA)
{
	int res = LOGIC_ERROR;
	KPI_COMMANDS::iterator kpi_itr = kpi_commands.find(KOMANDA.toStdString());
	if (kpi_itr == kpi_commands.end())
		throw std::exception("Неизвестная команда");
	unsigned int tmp_KS = 0xE0000007;
	tmp_KS += QString(kpi_itr->second.get<4>()[0].c_str()).toInt(NULL, 16) << 3;
	tmp_KS += kpi_itr->second.get<3>() << 19; 
	tmp_KS += kpi_itr->second.get<2>() << 24; 

	emit emitRemoteCall("ВЫДАТЬ_КПИ_МЦА", QVariantList()
											<<0/*ВЧ*/
											<<1/*контроль донесения*/
											<<3/*РКН1*/
											<<1/*число слов*/
											<<1/*признак РКН*/
											<<0/*признак модификации*/
											<<QVariant(QVariantList()<<tmp_KS/*информация*/)
													, res);

	return res;
}

int MApplication::VYDAT_MASSIV_KU_VCH_impl(QVariantList KOMANDA1_BV1)
{
	int res = LOGIC_ERROR;
	QVariantList tmp_words;
	for (int i = 0; i < KOMANDA1_BV1.count(); i++)
		tmp_words << form_vk(KOMANDA1_BV1[i].toList()[0].toString(), KOMANDA1_BV1[i].toList()[1].toString()) + (PREFIX_VKO_ZAP << 30);
	emit emitRemoteCall("ВЫДАТЬ_КПИ_МЦА", QVariantList()
											<<0/*ВЧ*/
											<<1/*контроль донесения*/
											<<4/*КПИ2*/
											<<KOMANDA1_BV1.count()/*число слов*/
											<<0/*признак РКН*/
											<<0/*признак модификации*/
											<<QVariant(tmp_words/*информация*/)
													, res);
	return res;
}

int MApplication::UST_BV_impl(QString BV)
{
	return _UST_BV(BV, false);
}

int MApplication::UST_BV_VCH_impl(QString BV)
{
	return _UST_BV(BV, true);
}


int MApplication::STOP_BV_impl()
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	omni_bu.send_command(BU_STOP);
	getMonitor()->set_spobu_timer_active(false);
	return SUCCESS;
}

int MApplication::PUSK_BV_impl()
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	omni_bu.send_command(BU_START);
	getMonitor()->set_spobu_timer_active(true);
	return SUCCESS;
}

int MApplication::ZAP_M_impl(QString M, int NOMER, QVariantList SD1)
{
	int res = LOGIC_ERROR;
	if (!M.contains("М"))
		LOG_AND_RETURN("Неверное имя массива", ARGUMENT_ERROR);
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_M + (NOMER << 7) + (SD1.count() << 16) + (M.remove("М").toInt() << 25) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	if ((SD1.count() % 2) != 0)
		SD1 << 0;
	for (int i = 0; i < SD1.count()/2; i++)
	{
		// FIXME: BUGBUG: Oleg: сложение побитовое!
		tmp_IS.push_back( SD1[2*i].toInt() + (SD1[2*i+1].toInt() << 8) );
	}
	res = send_command(tmp_KS, tmp_IS);
	return res;
}

int MApplication::UE_M_impl(QString M, int NOMER, int MASKA)
{
	int res = LOGIC_ERROR;
	if (!M.contains("М"))
		LOG_AND_RETURN("Неверное имя массива", ARGUMENT_ERROR);
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_UE_M + (NOMER << 7) + (M.remove("М").toInt() << 25) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>() << MASKA);
	return res;
}

int MApplication::UN_M_impl(QString M, int NOMER, int MASKA)
{
	int res = LOGIC_ERROR;
	if (!M.contains("М"))
		LOG_AND_RETURN("Неверное имя массива", ARGUMENT_ERROR);
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_UN_M + (NOMER << 7) + (M.remove("М").toInt() << 25) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>() << MASKA);
	return res;
}

int MApplication::CHT_PZU_impl(int ADR, QVariantList& IMYA_MASSIVA)
{
	return _CHT_PZU(ADR, IMYA_MASSIVA, false);
}

int MApplication::CHT_OZU_impl(int ADR, QVariantList& IMYA_MASSIVA)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_CHT_OZU + (ADR << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 32, "МКО");
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	IMYA_MASSIVA = (*getModuleReference<OMNIBUSModule>())->Data_Received();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< 32; i++)
		tmp_str += QString(" 0x%1").arg(IMYA_MASSIVA[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return res;
}

int MApplication::CHT_M_impl(QString M, int NOMER, QVariantList& SOOBSHHENIE)
{

	return _CHT_M(M, NOMER, SOOBSHHENIE, false);
}

int MApplication::KU_F4_impl(int ADR, QString KOMANDA)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	auto& omni = getModuleReference<OMNIBUSModule>();
	F4_COMMAND f4_code;
	(*omni)->f4_flag(KOMANDA, f4_code);
	int res = LOGIC_ERROR;
	int read_ks_31 = OMNIBUS_INTERFACE::FormCmdWord(ADR/*adr*/, 31, f4_code, true);
	int read_ks_0 = OMNIBUS_INTERFACE::FormCmdWord(ADR/*adr*/, 0, f4_code, true);
	omni_bu.set_awaited_ks(read_ks_31, omni_bu.getLine(ADR));
	omni_bu.set_awaited_ks(read_ks_0, omni_bu.getLine(ADR));
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_KU_F4 + (ADR << 25) + (1 << 24) + (f4_code << 14) + (omni_bu.getLine(ADR) << 13) + ((*omni)->getReserveChan() << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	QVariantList tmp_list;

	int data_res_0 = omni_bu.get_awaited_msg(read_ks_0, tmp_list);
	int data_res_31 = omni_bu.get_awaited_msg(read_ks_31, tmp_list);

	omni_bu.clear_awaited_ks(read_ks_31);
	omni_bu.clear_awaited_ks(read_ks_0);

	if (data_res_0 != 0)
		(*getModuleReference<OMNIBUSModule>())->set_os(tmp_list.last().toInt());
	else if (data_res_31 != 0)
		(*getModuleReference<OMNIBUSModule>())->set_os(tmp_list.last().toInt());
	else
		LOG_AND_RETURN("Ожидаемое чтение не было зафиксировано", LOGIC_ERROR);

	return res;
}

int MApplication::VS_MCA_impl()
{
	return _VS_MCA(false);
}

int MApplication::REAL_MIP_impl()
{
	return _REAL_MIP(false);
}

int MApplication::ZAP_CHKU_impl(int NOMER_CHKU, int UPR_SLOVO)
{
	return _ZAP_CHKU(NOMER_CHKU, UPR_SLOVO, false);
}

int MApplication::UE_CHKU_impl(int NOMER_CHKU, int MASKA)
{
	return _UE_CHKU(NOMER_CHKU, MASKA, false);
}

int MApplication::UN_CHKU_impl(int NOMER_CHKU, int MASKA)
{
	return _UN_CHKU(NOMER_CHKU, MASKA, false);
}

int MApplication::ZAP_ABN_impl(int ADR, int PADR, int BAJT_DANNYX)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_ABN + (ADR << 25) + (PADR << 19) + (omni_bu.getLine(ADR) << 18) + (BAJT_DANNYX << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

int MApplication::ZAP_CHIS_impl(int NOMER_CHIS, int INFORMACIYA)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHIS + (NOMER_CHIS << 7) + (INFORMACIYA << 12) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

int MApplication::ZAP_CHKO_impl(int NOMER_CHKO, double SLOVO_CHKO)
{
	int res = LOGIC_ERROR;
	float tmp_val = SLOVO_CHKO;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHKO + (NOMER_CHKO << 7) + (PREFIX_SK << 30);
	int* tmp_arr = (int*)(&tmp_val);
	res = send_command(tmp_KS, QList<unsigned int>() << *tmp_arr);
	return res;
}

int MApplication::ZAP_CHKD_impl(int NOMER_CHKD, double CHISLO)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHKD + (NOMER_CHKD << 7) + (PREFIX_SK << 30);
	int* tmp_arr = (int*)(&CHISLO);
	res = send_command(tmp_KS, QList<unsigned int>() << tmp_arr[0] << tmp_arr[1]);
	return res;
}

int MApplication::MIP_impl(int ADR_PPZU, QVariantList SLOVO1)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_MIP + (ADR_PPZU << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	tmp_IS << SLOVO1.count();
	for (int i = 0; i< SLOVO1.count(); i++)
		tmp_IS << SLOVO1[i].toInt();
	res = send_command(tmp_KS, tmp_IS);
	return res;
}

int MApplication::ZAP_CHMP_impl(int NOMER_CHMP, QVariantList SLOVO1)
{
	return _ZAP_CHMP(NOMER_CHMP, SLOVO1, false);
}

int MApplication::UST_0_BV_impl(QString VREMYA_UTC)
{
	return _UST_0_BV(VREMYA_UTC, false);
}

int MApplication::UST_UTC_impl(QString VREMYA_UTC)
{
	return _UST_UTC(VREMYA_UTC, false);
}

int MApplication::ISX_VV_VS_impl()
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_ISHVVS + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "МКО", 120000);
	return res;
}

int MApplication::CHT_AB_impl(int ADR, int PADR, int CHISLO_SLOV)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_CHT_AB + (ADR << 25) + (1 << 24) + (PADR << 19) + (CHISLO_SLOV << 14) + (omni_bu.getLine(ADR) << 13) + (PREFIX_SK << 30);
	
	int read_ks = OMNIBUS_INTERFACE::FormCmdWord(ADR, PADR, CHISLO_SLOV, true);
	omni_bu.clear_awaited_ks(read_ks);
	omni_bu.set_awaited_ks(read_ks, omni_bu.getLine(ADR));

	res = send_command(tmp_KS, QList<unsigned int>()/*, CHISLO_SLOV*/);

	QVariantList tmp_list;

	int data_res = omni_bu.get_awaited_msg(read_ks, tmp_list);
	if (data_res == 0)
	{
		toProtocol("Ожидаемое чтение не было зафиксировано");
		omni_bu.clear_awaited_ks(read_ks);
		return LOGIC_ERROR;
	}
	(*getModuleReference<OMNIBUSModule>())->set_exchange_flag(false);
	(*getModuleReference<OMNIBUSModule>())->set_os(OMNIBUS_INTERFACE::NO_SWD);
	int tmp_os = tmp_list.last().toInt();
	if (tmp_os & SWD1553_BUSY)
		throw std::exception("Абонент занят");

	if (tmp_os & SWD1553_SSF)
		throw std::exception("Неисправность абонента");
	(*getModuleReference<OMNIBUSModule>())->set_exchange_flag(false);
	(*getModuleReference<OMNIBUSModule>())->set_os(tmp_os);
	tmp_list.pop_back();
	(*getModuleReference<OMNIBUSModule>())->val = tmp_list;

	omni_bu.clear_awaited_ks(read_ks);

	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< CHISLO_SLOV; i++)
		tmp_str += QString(" 0x%1").arg(tmp_list[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);

	(*getModuleReference<OMNIBUSModule>())->set_exchange_flag(true);
	return res;
}

int MApplication::ZAP_AB_impl(int ADR, int PADR, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;

	unsigned int tmp_KS = \
		(SK_ZAP_AB & 0x7F) | 
		((omni_bu.getLine(ADR) & 0x1) << 13) | 
		((SLOVO1.count() & 0x1F) << 14) | 
		((PADR & 0x1F) << 19) | 
		((ADR & 0x1F) << 25) | 
		((PREFIX_SK & 0x3) << 30);

	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;

	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS);
	return res;
}

int MApplication::MCHT_AB_impl(int ADR, int PADR, int CHISLO_SLOV, int CIKL)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	auto& omni = getModuleReference<OMNIBUSModule>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_MCHT_AB + ((*omni)->getReserveChan() << 7) + ( (CIKL == 1) ? (1 << 8) : 0) + (ADR << 25) + (1 << 24) + (PADR << 19) + (CHISLO_SLOV << 14) + (omni_bu.getLine(ADR) << 13) + (PREFIX_SK << 30);
	
	int read_ks = OMNIBUS_INTERFACE::FormCmdWord(ADR, PADR, CHISLO_SLOV, true);
	omni_bu.clear_awaited_ks(read_ks);
	omni_bu.set_awaited_ks(read_ks, omni_bu.getLine(ADR));

	res = send_command(tmp_KS, QList<unsigned int>()/*, CHISLO_SLOV*/);

	QVariantList tmp_list;

	int data_res = omni_bu.get_awaited_msg(read_ks, tmp_list);
	if (data_res == 0)
	{
		toProtocol("Ожидаемое чтение не было зафиксировано");
		omni_bu.clear_awaited_ks(read_ks);
		return LOGIC_ERROR;
	}
	(*getModuleReference<OMNIBUSModule>())->set_os(tmp_list.last().toInt());
	tmp_list.pop_back();
	(*getModuleReference<OMNIBUSModule>())->val = tmp_list;

	omni_bu.clear_awaited_ks(read_ks);

	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< CHISLO_SLOV; i++)
		tmp_str += QString(" 0x%1").arg(tmp_list[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);

	return res;
}

int MApplication::MZAP_AB_impl(int ADR, int PADR, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	auto& omni = getModuleReference<OMNIBUSModule>();
	int res = LOGIC_ERROR;

	unsigned int tmp_KS = \
		(SK_MZAP_AB & 0x7F) | 
		((*omni)->getReserveChan() << 7) |
		((omni_bu.getLine(ADR) & 0x1) << 13) | 
		((SLOVO1.count() & 0x1F) << 14) | 
		((PADR & 0x1F) << 19) | 
		((ADR & 0x1F) << 25) | 
		((PREFIX_SK & 0x3) << 30);

	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;

	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		// FIXME: BUGBUG: Oleg: сложение побитовое!
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS);
	return res;
}


int MApplication::ZAP_CHMBR_impl(int NOMER, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHMBR + (NOMER << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	for (int i = 0; i< SLOVO1.count(); i++)
		tmp_IS << SLOVO1[i].toInt();
	res = send_command(tmp_KS, tmp_IS);
	return res;
}

int MApplication::ZAP_CHMBO_impl(int NOMER, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHMBO + (NOMER << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	for (int i = 0; i< SLOVO1.count(); i++)
		tmp_IS << SLOVO1[i].toInt();
	res = send_command(tmp_KS, tmp_IS);

	return res;
}

int MApplication::VK_ZAP_impl(QString NOM_KOM, QString BV)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VK_ZAP << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

int MApplication::VKO_ZAP_impl(QString NOM_KOM, QString BV)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VKO_ZAP << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

int MApplication::VK_STIR_impl(QString NOM_KOM, QString BV)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}


int MApplication::VK_STIR_ADR_impl(int ADR)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(QString::number(ADR)+"-xx", "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

int MApplication::VK_STIR_KMD_impl(QString NOM_KOM)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

int MApplication::VK_STIR_VSE_impl()
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk("xx-xx", "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>());
	return res;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int MApplication::CHT_PZU_VCH_impl(int ADR, QVariantList& IMYA_MASSIVA)
{
	return _CHT_PZU(ADR, IMYA_MASSIVA, true);
}

int MApplication::CHT_OZU_VCH_impl(int ADR, QVariantList& IMYA_MASSIVA)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_CHT_OZU + (ADR << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 32, "ВЧ");
	return res;
}

int MApplication::CHT_M_VCH_impl(QString M, int NOMER, QVariantList& SOOBSHHENIE)
{
	int res = LOGIC_ERROR;
	if (!M.contains("М"))
		LOG_AND_RETURN("Неверное имя массива", ARGUMENT_ERROR);
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_CHT_M + (NOMER << 13) + (M.remove("М").toInt() << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 32, "ВЧ");
	return res;
}

int MApplication::KU_F4_VCH_impl(int ADR, QString KOMANDA)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	auto& omni = getModuleReference<OMNIBUSModule>();
	F4_COMMAND f4_code;
	(*omni)->f4_flag(KOMANDA, f4_code);
	int res = LOGIC_ERROR;
	int read_ks_31 = OMNIBUS_INTERFACE::FormCmdWord(ADR/*adr*/, 31, f4_code, true);
	int read_ks_0 = OMNIBUS_INTERFACE::FormCmdWord(ADR/*adr*/, 0, f4_code, true);
	omni_bu.set_awaited_ks(read_ks_31, omni_bu.getLine(ADR));
	omni_bu.set_awaited_ks(read_ks_0, omni_bu.getLine(ADR));
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_KU_F4 + (ADR << 25) + (1 << 24) + (f4_code << 14) + (omni_bu.getLine(ADR) << 13) + ((*omni)->getReserveChan() << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	/*QVariantList tmp_list;//Олег в get_awaited_msg дата пустая, и когда запрашивается last() вылетает неизвестная ошибка в этом операторе

	int data_res_0 = omni_bu.get_awaited_msg(read_ks_0, tmp_list);
	int data_res_31 = omni_bu.get_awaited_msg(read_ks_31, tmp_list);

	omni_bu.clear_awaited_ks(read_ks_31);
	omni_bu.clear_awaited_ks(read_ks_0);

	if (data_res_0 != 0)
		(*getModuleReference<OMNIBUSModule>())->set_os(tmp_list.last().toInt());
	else if (data_res_31 != 0)
		(*getModuleReference<OMNIBUSModule>())->set_os(tmp_list.last().toInt());
	else
		LOG_AND_RETURN("Ожидаемое чтение не было зафиксировано", LOGIC_ERROR);
		*/
	return res;
}

int MApplication::VS_MCA_VCH_impl()
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_VS_MCA + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ", 90000);
	return res;
}

int MApplication::REAL_MIP_VCH_impl()
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_REAL_MIP + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::ZAP_CHKU_VCH_impl(int NOMER_CHKU, int UPR_SLOVO)
{
	return _ZAP_CHKU(NOMER_CHKU, UPR_SLOVO, true);
}

int MApplication::UE_CHKU_VCH_impl(int NOMER_CHKU, int MASKA)
{
	return _UE_CHKU(NOMER_CHKU, MASKA, true);
}

int MApplication::UN_CHKU_VCH_impl(int NOMER_CHKU, int MASKA)
{
	return _UN_CHKU(NOMER_CHKU, MASKA, true);
}

int MApplication::ZAP_ABN_VCH_impl(int ADR, int PADR, int BAJT_DANNYX)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_ABN + (ADR << 25) + (PADR << 19) + (omni_bu.getLine(ADR) << 18) + (BAJT_DANNYX << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::ZAP_CHIS_VCH_impl(int NOMER_CHIS, int INFORMACIYA)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHIS + (NOMER_CHIS << 7) + (INFORMACIYA << 12) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::ZAP_CHKO_VCH_impl(int NOMER_CHKO, double SLOVO_CHKO)
{
	int res = LOGIC_ERROR;
	float tmp_val = SLOVO_CHKO;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHKO + (NOMER_CHKO << 7) + (PREFIX_SK << 30);
	int* tmp_arr = (int*)(&tmp_val);
	res = send_command(tmp_KS, QList<unsigned int>() << *tmp_arr, 0, "ВЧ");
	return res;
}

int MApplication::ZAP_CHKD_VCH_impl(int NOMER_CHKD, double CHISLO)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHKD + (NOMER_CHKD << 7) + (PREFIX_SK << 30);
	int* tmp_arr = (int*)(&CHISLO);
	res = send_command(tmp_KS, QList<unsigned int>() << tmp_arr[0] << tmp_arr[1], 0, "ВЧ");
	return res;
}

int MApplication::MIP_VCH_impl(int ADR_PPZU, QVariantList SLOVO1)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_MIP + (ADR_PPZU << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	for (int i = 0; i< SLOVO1.count(); i++)
		tmp_IS << SLOVO1[i].toInt();
	res = send_command(tmp_KS, tmp_IS, 0, "ВЧ");
	return res;
}

int MApplication::ZAP_CHMP_VCH_impl(int NOMER_CHMP, QVariantList SLOVO1)
{
	return _ZAP_CHMP(NOMER_CHMP, SLOVO1, true);
}

int MApplication::UST_0_BV_VCH_impl(QString VREMYA_UTC)
{
	return _UST_0_BV(VREMYA_UTC, true);
}

int MApplication::UST_UTC_VCH_impl(QString VREMYA_UTC)
{
	return _UST_UTC(VREMYA_UTC, true);
}


int MApplication::CHT_AB_VCH_impl(int ADR, int PADR, int CHISLO_SLOV)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_CHT_AB + (ADR << 25) + (1 << 24) + (PADR << 19) + (CHISLO_SLOV << 14) + (omni_bu.getLine(ADR) << 13) + (PREFIX_SK << 30);
	
	int read_ks = OMNIBUS_INTERFACE::FormCmdWord(ADR, PADR, CHISLO_SLOV, true);
	omni_bu.clear_awaited_ks(read_ks);

	omni_bu.set_awaited_ks(read_ks, omni_bu.getLine(ADR));

	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");

	QVariantList tmp_list;

	int data_res;
	for (int i = 0; i< 10; ++i)
	{
		data_res = omni_bu.get_awaited_msg(read_ks, tmp_list);
		if (data_res != 0)
			break;
		Sleep(500);
	}
	if (data_res == 0)
	{
		toProtocol("Ожидаемое чтение не было зафиксировано");
		omni_bu.clear_awaited_ks(read_ks);
		return LOGIC_ERROR;
	}
	(*getModuleReference<OMNIBUSModule>())->set_exchange_flag(false);
	(*getModuleReference<OMNIBUSModule>())->set_os(OMNIBUS_INTERFACE::NO_SWD);
	int tmp_os = tmp_list.last().toInt();
	if (tmp_os & SWD1553_BUSY)
		throw std::exception("Абонент занят");

	if (tmp_os & SWD1553_SSF)
		throw std::exception("Неисправность абонента");
	(*getModuleReference<OMNIBUSModule>())->set_exchange_flag(false);
	(*getModuleReference<OMNIBUSModule>())->set_os(tmp_os);
	tmp_list.pop_back();
	(*getModuleReference<OMNIBUSModule>())->val = tmp_list;

	omni_bu.clear_awaited_ks(read_ks);

	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< CHISLO_SLOV; i++)
		tmp_str += QString(" 0x%1").arg(tmp_list[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	
	(*getModuleReference<OMNIBUSModule>())->set_exchange_flag(true);
	return res;
}

int MApplication::ZAP_AB_VCH_impl(int ADR, int PADR, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = \
		(SK_ZAP_AB & 0x7F) | 
		((omni_bu.getLine(ADR) & 0x1) << 13) | 
		((SLOVO1.count() & 0x1F) << 14) | 
		((PADR & 0x1F) << 19) | 
		((ADR & 0x1F) << 25) | 
		((PREFIX_SK & 0x3) << 30);

	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;

	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS, 0, "ВЧ");
	return res;
}

int MApplication::ZAP_CHMBR_VCH_impl(int NOMER, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHMBR + (NOMER << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;
	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS, 0 , "ВЧ");
	return res;
}

int MApplication::ZAP_CHMBO_VCH_impl(int NOMER, QVariantList SLOVO1)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHMBO + (NOMER << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;
	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS, 0 , "ВЧ");
	return res;
}

int MApplication::VK_ZAP_VCH_impl(QString NOM_KOM, QString BV)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VK_ZAP << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::VKO_ZAP_VCH_impl(QString NOM_KOM, QString BV)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VKO_ZAP << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::VK_STIR_VCH_impl(QString NOM_KOM, QString BV)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}


int MApplication::VK_STIR_ADR_VCH_impl(int ADR)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(QString::number(ADR)+"-xx", "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::VK_STIR_KMD_VCH_impl(QString NOM_KOM)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}

int MApplication::VK_STIR_VSE_VCH_impl()
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk("xx-xx", "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, "ВЧ");
	return res;
}




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int MApplication::_UST_BV(QString BV, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_UST_BV + (decode_bv_to_tick(BV) <<  7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_CHT_PZU(int ADR, QVariantList& IMYA_MASSIVA, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_CHT_PZU + (ADR << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 32, VCH ? "ВЧ" : "МКО");
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	IMYA_MASSIVA = (*getModuleReference<OMNIBUSModule>())->Data_Received();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< 32; i++)
		tmp_str += QString(" 0x%1").arg(IMYA_MASSIVA[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return res;
}

int MApplication::_CHT_OZU(int ADR, QVariantList& IMYA_MASSIVA, bool VCH)
{
	return NOT_IMPLEMENTED;
}

int MApplication::_CHT_M(QString M, int NOMER, QVariantList& SOOBSHHENIE, bool VCH)
{
	int res = LOGIC_ERROR;
	if (!M.contains("М"))
		LOG_AND_RETURN("Неверное имя массива", ARGUMENT_ERROR);
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_CHT_M + (NOMER << 13) + (M.remove("М").toInt() << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 32, VCH ? "ВЧ" : "МКО");
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	SOOBSHHENIE = (*getModuleReference<OMNIBUSModule>())->Data_Received();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< 32; i++)
		tmp_str += QString(" 0x%1").arg(SOOBSHHENIE[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return res;
}

int MApplication::_KU_F4(int ADR, QString KOMANDA, bool VCH)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	auto& omni = getModuleReference<OMNIBUSModule>();
	F4_COMMAND f4_code;
	(*omni)->f4_flag(KOMANDA, f4_code);
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_KU_F4 + (ADR << 25) + (1 << 24) + (f4_code << 14) + (omni_bu.getLine(ADR) << 13) + ((*omni)->getReserveChan() << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_VS_MCA(bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_VS_MCA + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО", 90000);
	return res;
}

int MApplication::_REAL_MIP(bool VCH)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = SK_REAL_MIP + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHKU(int NOMER_CHKU, int UPR_SLOVO, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS  = SK_ZAP_CHKU + (NOMER_CHKU <<(new_bu ? 6 : 7)) + (UPR_SLOVO << 14) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_UE_CHKU(int NOMER_CHKU, int MASKA, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_UE_CHKU + (NOMER_CHKU <<(new_bu ? 6 : 7)) + (MASKA << 14) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_UN_CHKU(int NOMER_CHKU, int MASKA, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS	= SK_UN_CHKU + (NOMER_CHKU << (new_bu ? 6 : 7)) + (MASKA << 14) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_ABN(int ADR, int PADR, int BAJT_DANNYX, bool VCH)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_ABN + (ADR << 25) + (PADR << 19) + (omni_bu.getLine(ADR) << 18) + (BAJT_DANNYX << 7) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHIS(int NOMER_CHIS, int INFORMACIYA, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHIS + (NOMER_CHIS << 7) + (INFORMACIYA << 12) + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHKO(int NOMER_CHKO, double SLOVO_CHKO, bool VCH)
{
	int res = LOGIC_ERROR;
	float tmp_val = SLOVO_CHKO;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHKO + (NOMER_CHKO << 7) + (PREFIX_SK << 30);
	int* tmp_arr = (int*)(&tmp_val);
	res = send_command(tmp_KS, QList<unsigned int>() << *tmp_arr, 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHKD(int NOMER_CHKD, double CHISLO, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
unsigned int tmp_KS = SK_ZAP_CHKD + (NOMER_CHKD << 7) + (PREFIX_SK << 30);
	int* tmp_arr = (int*)(&CHISLO);
	res = send_command(tmp_KS, QList<unsigned int>() << tmp_arr[0] << tmp_arr[1], 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_MIP(int ADR_PPZU, QVariantList SLOVO1, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_MIP + (ADR_PPZU << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	for (int i = 0; i< SLOVO1.count(); i++)
		tmp_IS << SLOVO1[i].toInt();
	res = send_command(tmp_KS, tmp_IS, 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHMP(int NOMER_CHMP, QVariantList SLOVO1, bool VCH)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	if (new_bu)
		tmp_KS = SK_ZAP_CHMP_NEW + (NOMER_CHMP << 7) + (PREFIX_SK << 30);
	else
		tmp_KS = SK_ZAP_CHMP + (NOMER_CHMP << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	for (int i = 0; i< SLOVO1.count(); i++)
		tmp_IS << SLOVO1[i].toInt();
	res = send_command(tmp_KS, tmp_IS, 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_UST_0_BV(QString VREMYA_UTC, bool VCH)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	if (new_bu)
		tmp_KS = SK_UST_0_BV_NEW + (PREFIX_SK << 30);
	else
		tmp_KS = SK_UST_0_BV + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>() << decode_utc(QDateTime::fromString(VREMYA_UTC, "yyyy.MM.dd hh:mm:ss")), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_UST_UTC(QString VREMYA_UTC, bool VCH)
{
	int res = LOGIC_ERROR;
	unsigned int tmp_KS;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	if (new_bu)
		tmp_KS = SK_UST_UTC_NEW + (PREFIX_SK << 30);
	else
		tmp_KS = SK_UST_UTC + (PREFIX_SK << 30);
	res = send_command(tmp_KS, QList<unsigned int>() << decode_utc(QDateTime::fromString(VREMYA_UTC, "yyyy.MM.dd hh:mm:ss")), 0, VCH ? "ВЧ" : "МКО");
	return res;
}


int MApplication::_CHT_AB(int ADR, int PADR, int CHISLO_SLOV, bool VCH)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_CHT_AB + (ADR << 25) + (1 << 24) + (PADR << 19) + (CHISLO_SLOV << 14) + (omni_bu.getLine(ADR) << 13) + (PREFIX_SK << 30);
	
	/*int read_ks = OMNIBUS_INTERFACE::FormCmdWord(ADR, PADR, CHISLO_SLOV, true);
	omni_bu.clear_awaited_ks(read_ks);

	omni_bu.set_awaited_ks(read_ks, omni_bu.getLine(ADR));*/

	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");

	/*QVariantList tmp_list;

	int data_res = omni_bu.get_awaited_msg(read_ks, tmp_list);

	if (data_res == 0)
	{
		toProtocol("Ожидаемое чтение не было зафиксировано");
		omni_bu.clear_awaited_ks(read_ks);
		return LOGIC_ERROR;
	}

	(*getModuleReference<OMNIBUSModule>())->val = tmp_list;

	omni_bu.clear_awaited_ks(read_ks);

	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< CHISLO_SLOV; i++)
		tmp_str += QString(" 0x%1").arg(tmp_list[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);

	*/
	return res;
}

int MApplication::_ZAP_AB(int ADR, int PADR, QVariantList SLOVO1, bool VCH)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	unsigned int tmp_KS = \
		(SK_ZAP_AB & 0x7F) | 
		((omni_bu.getLine(ADR) & 0x1) << 13) | 
		((SLOVO1.count() & 0x1F) << 14) | 
		((PADR & 0x1F) << 19) | 
		((ADR & 0x1F) << 25) | 
		((PREFIX_SK & 0x3) << 30);

	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;

	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS, 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHMBR(int NOMER, QVariantList SLOVO1, bool VCH)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHMBR + (NOMER << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;
	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS, 0 , VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_ZAP_CHMBO(int NOMER, QVariantList SLOVO1, bool VCH)
{
	auto& omni_bu = getModuleReference<OMNIBUSModuleBU>();
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = SK_ZAP_CHMBO + (NOMER << 7) + (PREFIX_SK << 30);
	QList<unsigned int> tmp_IS;
	if ((SLOVO1.count() % 2) != 0)
		SLOVO1 << 0;
	for (int i = 0; i < SLOVO1.count()/2; i++)
	{
		tmp_IS.push_back( SLOVO1[2*i].toInt() + (SLOVO1[2*i+1].toInt() << 16) );
	}
	res = send_command(tmp_KS, tmp_IS, 0 , VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_VK_ZAP(QString NOM_KOM, QString BV, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VK_ZAP << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_VKO_ZAP(QString NOM_KOM, QString BV, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VKO_ZAP << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_VK_STIR(QString NOM_KOM, QString BV, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, BV) + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}


int MApplication::_VK_STIR_ADR(int ADR, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(QString::number(ADR)+"-xx", "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_VK_STIR_KMD(QString NOM_KOM, bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk(NOM_KOM, "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

int MApplication::_VK_STIR_VSE(bool VCH)
{
	int res = LOGIC_ERROR;
	// FIXME: BUGBUG: Oleg: битовые маски! сложение побитовое!
	unsigned int tmp_KS = form_vk("xx-xx", "сейчас") + (PREFIX_VK_STIR << 30);
	res = send_command(tmp_KS, QList<unsigned int>(), 0, VCH ? "ВЧ" : "МКО");
	return res;
}

