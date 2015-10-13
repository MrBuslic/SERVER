#include "Application.h"

#include <tuple>

int MApplication::VKLYUCHIT_NI_impl()
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6700");
	if (ps_handler.PS_IS_ON())
	{
		toProtocol("НИ включен ранее");
	}
	else
	{
		ps_handler.PS_SET_VOLT(27.0);
		ps_handler.PS_SET_CURR(1.2);
		ps_handler.PS_ON();
		changeStatusFunc("НИ", "ВКЛЮЧЕН");
		ps_handler.status["НИ"] = "ВКЛЮЧЕН";
		Sleep(1000);
	}
	double tmp_u = ps_handler.PS_GET_VOLT();
	if ((tmp_u<(27-0.2))||(tmp_u>(27+0.2)))
	{
		lka_handler.switchDevice("ЛКА 14Р732");
		(*lka_handler)->power_off();
		lka_handler.switchDevice("ЛКА 14Р733");
		(*lka_handler)->power_off();
		getModuleReference<STUFFModule>().rbsh_off();
		throw std::exception(QString("Напряжение на выходе НИ не соответствует требованиям (%1)").arg(tmp_u).toLocal8Bit());

	}

	return SUCCESS;
}
int MApplication::VYKLYUCHIT_NI_impl()
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6700");
	if (!ps_handler.PS_IS_ON())
	{
		toProtocol("НИ выключен ранее");
		return SUCCESS;
	}
	lka_handler.switchDevice("ЛКА 14Р732");
	(*lka_handler)->power_off();
	lka_handler.switchDevice("ЛКА 14Р733");
	(*lka_handler)->power_off();
	getModuleReference<STUFFModule>().rbsh_off();
	ps_handler.PS_OFF();
	changeStatusFunc("НИ", "ВЫКЛЮЧЕН");
	ps_handler.status["НИ"] = "ВЫКЛЮЧЕН";

	return SUCCESS;
}


int MApplication::VKLYUCHIT_NI_BKOI_impl()
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6700");
	if (ps_handler.PS_IS_ON())
	{
		toProtocol("НИ включен ранее");
	}
	else
	{
		ps_handler.PS_SET_VOLT(27.0);
		ps_handler.PS_SET_CURR(1.2);
		ps_handler.PS_ON();
		changeStatusFunc("НИ", "ВКЛЮЧЕН");
		ps_handler.status["НИ"] = "ВКЛЮЧЕН";
		Sleep(1000);
	}
	double tmp_u = ps_handler.PS_GET_VOLT();
	if ((tmp_u<(27-0.2))||(tmp_u>(27+0.2)))
	{
		lka_handler.switchDevice("ЛКА 14Р732");
		(*lka_handler)->power_off();
		lka_handler.switchDevice("ЛКА 14Р733");
		(*lka_handler)->power_off();
		getModuleReference<STUFFModule>().rbsh_off();
		throw std::exception(QString("Напряжение на выходе НИ не соответствует требованиям (%1)").arg(tmp_u).toLocal8Bit());

	}

	return SUCCESS;
}
int MApplication::VYKLYUCHIT_NI_BKOI_impl()
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6700");
	if (!ps_handler.PS_IS_ON())
	{
		toProtocol("НИ выключен ранее");
		return SUCCESS;
	}
	lka_handler.switchDevice("ЛКА 14Р732");
	(*lka_handler)->power_off();
	lka_handler.switchDevice("ЛКА 14Р733");
	(*lka_handler)->power_off();
	getModuleReference<STUFFModule>().rbsh_off();
	ps_handler.PS_OFF();
	changeStatusFunc("НИ", "ВЫКЛЮЧЕН");
	ps_handler.status["НИ"] = "ВЫКЛЮЧЕН";

	return SUCCESS;
}

/**
 * \brief Оператор подачи питания 27 В от наземного источника питания на устройства БКУПИ

 *
\param УСТР - индекс устройства на которое подается питание НИ 

 */
int MApplication::PODKLYUCHIT_NI_impl(QString USTR)
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6700");
	if (!ps_handler.PS_IS_ON())
	{
		lka_handler.switchDevice("ЛКА 14Р732");
		(*lka_handler)->power_off();
		lka_handler.switchDevice("ЛКА 14Р733");
		(*lka_handler)->power_off();
		getModuleReference<STUFFModule>().rbsh_off();
		if (!ask_user("НИ выключен. Проводить включение?"))
			return LOGIC_ERROR;
		ps_handler.PS_ON();
	}
	lka_handler.switchDevice("ЛКА 14Р73" + USTR.right(1));
	(*lka_handler)->power_on();

	return SUCCESS;
}
/**
 * \brief Оператор отключения питания 27 В наземного источника питания от устройств БКУПИ

 *

 */
int MApplication::OTKLYUCHIT_NI_impl()
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	lka_handler.switchDevice("ЛКА 14Р732");
	(*lka_handler)->power_off();
	lka_handler.switchDevice("ЛКА 14Р733");
	(*lka_handler)->power_off();

	return SUCCESS;
}
/**
 * \brief Оператор сервисного включения 14 Р732

 *
\param К - включаемый МУ устройства 

 */
int MApplication::VKLYUCHIT_S_14R732_impl(QString K)
{
	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р732");
	(*lka)->switch_on(K);

	return SUCCESS;
}
/**
 * \brief Оператор сервисного включения ЛКА устройства 14 Р733

 *
\param К - включаемый МУ устройства.  

 */
int MApplication::VKLYUCHIT_S_LKA_14R733_impl(QString K)
{
	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р733");
	(*lka)->switch_on(K);

	return SUCCESS;
}
/**
 * \brief Оператор сервисного выключения 14 Р732

 *

 */
int MApplication::OTKLYUCHIT_S_14R732_impl()
{
	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р732");
	(*lka)->switch_off();

	return SUCCESS;
}
/**
 * \brief Оператор сервисного выключения ЛКА устройства 14 Р733

 *

 */
int MApplication::OTKLYUCHIT_S_LKA_14R733_impl()
{
	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р733");
	(*lka)->switch_off();

	return SUCCESS;
}
/**
 * \brief Оператор включения режима РБШ устройства 14 Р733

 *

 */
int MApplication::VKLYUCHIT_RBSH_14R733_impl()
{
	LKAModule& lka_handler = getModuleReference<LKAModule>();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6700");
	if (!ps_handler.PS_IS_ON())
	{
		lka_handler.switchDevice("ЛКА 14Р732");
		(*lka_handler)->power_off();
		lka_handler.switchDevice("ЛКА 14Р733");
		(*lka_handler)->power_off();
		getModuleReference<STUFFModule>().rbsh_off();
		ps_handler.PS_ON();
		if (ps_handler.PS_GET_VOLT() > 25.5)
			if (!ask_user("Напряжение на НИ не соответствует норме. Проводить включение РБШ?"))
				return LOGIC_ERROR;
	}
	getModuleReference<STUFFModule>().rbsh_on();

	return SUCCESS;
}
/**
 * \brief Оператор отключения режима РБШ устройства 14 Р733

 *

 */
int MApplication::OTKLYUCHIT_RBSH_14R733_impl()
{
	getModuleReference<STUFFModule>().rbsh_off();

	return SUCCESS;
}
/**
 * \brief Оператор сервисного включения вычислительных модулей ЦБК

 *
\param ВМ1 - имя включаемого ВМ ЦБК 

 */
int MApplication::VKLYUCHIT_S_CBK_impl(QVariantList VM1)
{
	bool res = true;
	tele_bitset tele_before_list = form_list_for_tele();
	tele_bitset expected_tele_list = tele_before_list;
	tele_bitset on_mask = 0;
	for (int i=0; i<VM1.count(); i++)
	{
		int vm_num = VM1.at(i).toString().right(1).toInt();
		if ( !tele_before_list[vm_num] )
			toProtocol(QString("ВМ%1 уже включен").arg(vm_num));
		else
		{
			expected_tele_list[vm_num] = false;
			on_mask[vm_num-1] = true;
		}
	}

	(*getModuleReference<CBKModule>())->VMMaskOn(on_mask.to_ulong());
	tele_bitset tele_after_list = form_list_for_tele();
	
	res = (expected_tele_list == tele_after_list);
	if (!res)
	{
		toProtocol(QString("Ожидаемая телеметрия: ВМ1 - %1, ВМ2 - %2, ВМ3 - %3, ВМ4 - %4").arg(expected_tele_list[1]).arg(expected_tele_list[2]).arg(expected_tele_list[3]).arg(expected_tele_list[4]));
		toProtocol(QString("Фактическая телеметрия: ВМ1 - %1, ВМ2 - %2, ВМ3 - %3, ВМ4 - %4").arg(tele_after_list[1]).arg(tele_after_list[2]).arg(tele_after_list[3]).arg(tele_after_list[4]));
	}

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::ZAZHAT_CBK_impl(int MASKA)
{
	if ((MASKA < 0) || (MASKA > 0xF))
		LOG_AND_RETURN("Неверная маска ВМ ЦБК", ARGUMENT_ERROR)

	(*getModuleReference<CBKModule>())->SetHold(MASKA);
	return SUCCESS;
}

int MApplication::ZAZHAT_CBK_VM_impl(QVariantList VM1)
{
	int vmmask = 0;

	if (VM1.indexOf(QString("ВМ1")) != -1)
		vmmask |= 0x1;
	if (VM1.indexOf(QString("ВМ2")) != -1)
		vmmask |= 0x2;
	if (VM1.indexOf(QString("ВМ3")) != -1)
		vmmask |= 0x4;
	if (VM1.indexOf(QString("ВМ4")) != -1)
		vmmask |= 0x8;

	return ZAZHAT_CBK_impl(vmmask);
}

/**
 * \brief Оператор сервисного выключения вычислительных модулей ЦБК

 *
\param ВМ1 - имя включаемого ВМ ЦБК 

 */
int MApplication::OTKLYUCHIT_S_CBK_impl(QVariantList VM1)
{
	bool res = true;
	
	tele_bitset tele_before_list = form_list_for_tele();
	tele_bitset expected_tele_list = tele_before_list;
	tele_bitset off_mask = 0;
	for (int i=0; i<VM1.count(); i++)
	{
		int vm_num = VM1.at(i).toString().right(1).toInt();
		if ( tele_before_list[vm_num] )
			toProtocol(QString("ВМ%1 уже выключен").arg(vm_num));
		else
		{
			expected_tele_list[vm_num] = true;
			off_mask[vm_num-1] = true;
		}
	} 
	(*getModuleReference<CBKModule>())->VMMaskOff(off_mask.to_ulong());

	tele_bitset tele_after_list = form_list_for_tele();

	res = (expected_tele_list == tele_after_list);

	if (!res)
	{
		toProtocol(QString("Ожидаемая телеметрия: ВМ1 - %1, ВМ2 - %2, ВМ3 - %3, ВМ4 - %4").arg(expected_tele_list[1]).arg(expected_tele_list[2]).arg(expected_tele_list[3]).arg(expected_tele_list[4]));
		toProtocol(QString("Фактическая телеметрия: ВМ1 - %1, ВМ2 - %2, ВМ3 - %3, ВМ4 - %4").arg(tele_after_list[1]).arg(tele_after_list[2]).arg(tele_after_list[3]).arg(tele_after_list[4]));
	}

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::VYDAT_KU_S_MCA_impl(QString IMYA, QString VYX)
{
	KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(IMYA));
	if (itr == kiak_commands.end())
	{
		LOG_AND_RETURN("Отсутствие команды в таблице", LOGIC_ERROR);
	}
	INT_VECT chans = itr->second.get<4>();
	INT_VECT chans_mn8 = itr->second.get<5>();
	bool matrix_command = false;
	if (chans_mn8.size()==2)
		matrix_command = true;
	if (matrix_command)
	{
		int flag;
		emit emitRemoteCall("ВЫДАТЬ_КУ_С_МЦА_Ш", QVariantList() << (chans[1]-1) << (chans[0]-33) << VYX, flag);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка выдачи команды.", LOGIC_ERROR);
		flag = ZAPIS_AB_NEP(4, 17, QVariantList() << 0x3001 << 0x3101 << 0x3201);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка выдачи команды опроса состояний МВКУ/МВМК 1.", LOGIC_ERROR);

		Sleep(10);
		flag = ZAPIS_AB_NEP(4, 17, QVariantList() << 0x3002 << 0x3102 << 0x3202);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка выдачи команды опроса состояний МВКУ/МВМК 2.", LOGIC_ERROR);

		Sleep(150);
		flag = CHTENIE_AB_NEP(4, 28, 6);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка чтения контрольных слов состояний МВКУ/МВМК.", LOGIC_ERROR);

		QVariantList reply = QueryMKOBuf();

		INT_VECT check_words = itr->second.get<3>();
		INT_VECT empty_words = boost::assign::list_of(0x0000)(0x0100)(0x0200);
		for (int i = 0; i< 3; i++)
		{
			int check_word;
			if (VYX.contains("О") && (check_words[i] != empty_words[i]))
				check_word = check_words[i];
			else
				check_word = empty_words[i];
			if (reply.at(2*i).toInt() != check_word)
			{
				flag = LOGIC_ERROR;
				toProtocol(QString("Несоответствие выходов МВКУ/МВМК выдаваемой команде. Слово %1: ожидалось 0x%2, считано 0x%3").arg(2*i).arg(check_word).arg(reply.at(2*i).toInt()));
			}
			if (VYX.contains("Р") && (check_words[i] != empty_words[i]))
				check_word = check_words[i];
			else
				check_word = empty_words[i];
			if (reply.at(2*i+1).toInt() != check_word)
			{
				flag = LOGIC_ERROR;
				toProtocol(QString("Несоответствие выходов МВКУ/МВМК выдаваемой команде. Слово %1: ожидалось 0x%2, считано 0x%3").arg(2*i+1).arg(check_word).arg(reply.at(2*i+1).toInt()));
			}
		}

	}
	else
	{
		int flag;
		emit emitRemoteCall("ВЫДАТЬ_РКУ_С_МЦА_Ш", QVariantList() << (chans[0]-65) << VYX, flag);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка выдачи команды.", LOGIC_ERROR);
		flag = ZAPIS_AB_NEP(2, 17, QVariantList() << 0x2001);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка выдачи команды опроса состояний МВКУ/МВМК 1.", LOGIC_ERROR);

		Sleep(10);
		flag = ZAPIS_AB_NEP(2, 17, QVariantList() << 0x2002);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка выдачи команды опроса состояний МВКУ/МВМК 2.", LOGIC_ERROR);

		Sleep(150);
		flag = CHTENIE_AB_NEP(2, 29, 2);
		if (flag != SUCCESS)
			LOG_AND_RETURN("ВЫДАТЬ_КУ_С_МЦА: Ошибка чтения контрольных слов состояний МВКУ/МВМК.", LOGIC_ERROR);

		QVariantList reply = QueryMKOBuf();

		INT_VECT check_words = itr->second.get<3>();
		int check_word = 0;
		if (VYX.contains("О"))
			check_word = check_words[0];

		if (reply.at(0).toInt() != check_word)
		{
			flag = LOGIC_ERROR;
			toProtocol(QString("Несоответствие выходов МВКУ/МВМК выдаваемой команде. Слово %1: ожидалось 0x%2, считано 0x%3").arg(0).arg(check_word).arg(reply.at(0).toInt()));
		}

		check_word = 0;
		if (VYX.contains("Р"))
			check_word = check_words[0];
		if (reply.at(1).toInt() != check_word)
		{
			flag = LOGIC_ERROR;
			toProtocol(QString("Несоответствие выходов МВКУ/МВМК выдаваемой команде. Слово %1: ожидалось 0x%2, считано 0x%3").arg(1).arg(check_word).arg(reply.at(1).toInt()));
		}
	}

	return SUCCESS;
}

/**
 * \brief Оператор выдачи КУ и МКУ средствами МКПА( сервисные команды)

 *
\param ИМЯ - имя выдаваемой команды 
\param ВЫХ - мнемоника выхода 

 */
int MApplication::VYDAT_KU_S_impl(QString IMYA, QString VYX)
{
	struct cmdData
	{
		int m_iMFSKDev;
		int m_iMFSK_ch1_O, m_iMFSK_ch2_O;
		int m_iMFSK_ch1_P, m_iMFSK_ch2_P;
		int m_iPoll_KS;
		
		QVariantList m_vPollData; 

		int m_iReply_KS;
		QVariantList m_vReply_OutO, m_vReply_OutP, m_vReply_OutOP;
		
		
		cmdData(int MFSKDev, int MFSK_ch1_O, int MFSK_ch2_O, 
				int MFSK_ch1_P, int MFSK_ch2_P, int Poll_KS, 
				const QVector<int>& PollData, 
				int Reply_KS, 
				const QVector<int>& Reply_OutO, const QVector<int>& Reply_OutP) :	m_iMFSKDev(MFSKDev), m_iMFSK_ch1_O(MFSK_ch1_O), m_iMFSK_ch2_O(MFSK_ch2_O), 
																					m_iMFSK_ch1_P(MFSK_ch1_P), m_iMFSK_ch2_P(MFSK_ch2_P), 
																					m_iPoll_KS(Poll_KS), m_iReply_KS(Reply_KS)
		{
			assert(PollData.size() == 3);
			assert(Reply_OutO.size() == 6);
			assert(Reply_OutP.size() == 6);

			std::copy(PollData.begin(), PollData.end(), std::back_inserter(m_vPollData));
			std::copy(Reply_OutO.begin(), Reply_OutO.end(), std::back_inserter(m_vReply_OutO));
			std::copy(Reply_OutP.begin(), Reply_OutP.end(), std::back_inserter(m_vReply_OutP));
			
			for (int i = 0; i < 6; ++i)
				m_vReply_OutOP.push_back(Reply_OutO[i] | Reply_OutP[i]);
		};
	};

	static const std::map<QString, cmdData> cmdModes = boost::assign::map_list_of\
		("В1Л-03", cmdData(1,  10, 13,  18, 21,  0x2223,\
			QVector<int>() << 0x300F << 0x310F << 0x320F,\
			0x2786,\
			QVector<int>() << 0x0021 << 0x0000 << 0x0100 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0021 << 0x0100 << 0x0100 << 0x0200 << 0x0200\
		))
		("В2Л-03", cmdData(1,  10, 14,  18, 22,  0x2223,\
			QVector<int>() << 0x300F << 0x310F << 0x320F,\
			0x2786,\
			QVector<int>() << 0x0022 << 0x0000 << 0x0100 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0022 << 0x0100 << 0x0100 << 0x0200 << 0x0200\
		))
		("Х-03", cmdData(1,  10, 15,  18, 23,  0x2223,\
			QVector<int>() << 0x300F << 0x310F << 0x320F,\
			0x2786,\
			QVector<int>() << 0x0024 << 0x0000 << 0x0100 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0024 << 0x0100 << 0x0100 << 0x0200 << 0x0200\
		))
		("ВЗАЩ-03", cmdData(1,  9, 13,  17, 21,  0x2223,\
			QVector<int>() << 0x300F << 0x310F << 0x320F,\
			0x2786,\
			QVector<int>() << 0x0011 << 0x0000 << 0x0100 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0011 << 0x0100 << 0x0100 << 0x0200 << 0x0200\
		))
		("ХЗАЩ-03", cmdData(1,  9, 16,  17, 24,  0x2223,\
			QVector<int>() << 0x300F << 0x310F << 0x320F,\
			0x2786,\
			QVector<int>() << 0x0010 << 0x0000 << 0x0108 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0010 << 0x0100 << 0x0108 << 0x0200 << 0x0200\
		))

		("ВЦБК-00", cmdData(2,  21, 0,  23, 0,  0x1223,\
			QVector<int>() << 0x200F << 0x210F << 0x220F,\
			0x17A6,\
			QVector<int>() << 0x0020 << 0x0000 << 0x0100 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0020 << 0x0100 << 0x0100 << 0x0200 << 0x0200\
		))
		("ХЦБК-00", cmdData(2,  22, 0,  24, 0,  0x1223,\
			QVector<int>() << 0x200F << 0x210F << 0x220F,\
			0x17A6,\
			QVector<int>() << 0x0040 << 0x0000 << 0x0100 << 0x0100 << 0x0200 << 0x0200,\
			QVector<int>() << 0x0000 << 0x0040 << 0x0100 << 0x0100 << 0x0200 << 0x0200\
		));

	/*O_0*/
	enum chanMode 
	{
		chanInvalid = 0,
		chanO       = 1 << 0,
		chanP       = 1 << 1,
		chanOP      = chanO | chanP
	};              

	static const std::map<QString, chanMode> map_chans = boost::assign::map_list_of("О", chanO)("Р", chanP)("ОР", chanOP);
      int chan = chanInvalid;

      auto chan_itr = map_chans.find(VYX);
      if (chan_itr == map_chans.end())
        LOG_AND_RETURN("Выдать_КУ_С: Неверный режим канала", ARGUMENT_ERROR);

      chan = chan_itr->second;

      auto cmd = cmdModes.find(IMYA);
      if (cmd == cmdModes.end())
          LOG_AND_RETURN("Выдать_КУ_С: Неверная команда", ARGUMENT_ERROR);

      cmdData data = cmd->second;
      auto& stuffMod = getModuleReference<STUFFModule>();
      switch(data.m_iMFSKDev)
      {
      case 1:
          stuffMod.switchDevice("РБШ");
          break;
      case 2:
          stuffMod.switchDevice("АИ"); // TODO: validate
          break;
      default:
        LOG_AND_RETURN("Выдать_КУ_С: Внутренняя ошибка", LOGIC_ERROR);
      }

      auto MFSKdev = (*stuffMod)->mfsk();

      int chanMask = 0;
      if (chan & chanO)
      {
        chanMask |= 1 << data.m_iMFSK_ch1_O;
        if (data.m_iMFSK_ch2_O)
          chanMask |= 1 << data.m_iMFSK_ch2_O;
      };
      if (chan & chanP)
      {
        chanMask |= 1 << data.m_iMFSK_ch1_P;
        if (data.m_iMFSK_ch2_P)
          chanMask |= 1 << data.m_iMFSK_ch2_P;
      };

	
	MFSKdev->PulseChannelsAsync(chanMask, 240);

	int sleepDelay = 5;
	Sleep(sleepDelay); // TODO: уточнить, необходимо ли это
	QTime old_time = QTime::currentTime();
	if (SUCCESS != VYDAT_TPO_KOM(data.m_iPoll_KS, data.m_vPollData))
        LOG_AND_RETURN("Выдать_КУ_С: Ошибки выдачи директивы ТПО ЦБК", DRIVER_ERROR);

	int mko_msec = old_time.msecsTo(QTime::currentTime());
	if (mko_msec > 190)
		toLog("Слишком долго выполнялось чтение");
	else
		Sleep(240 - sleepDelay - mko_msec);

      if (SUCCESS != VYDAT_TPO_KOM(data.m_iReply_KS, QVariantList()))
        LOG_AND_RETURN("Выдать_КУ_С: Ошибки выдачи директивы ТПО ЦБК", DRIVER_ERROR);
	toLog(QString("time mko %1").arg(mko_msec));

    QVariantList reply = QueryMKOBuf();

	if (SUCCESS != VYDAT_TPO_KOM(data.m_iPoll_KS, data.m_vPollData))
	    LOG_AND_RETURN("Выдать_КУ_С: Ошибки выдачи директивы ТПО ЦБК", DRIVER_ERROR);

	bool compareRes = false;
      auto cmpFunc = [](QVariant arg1, QVariant arg2)
			{ 
				return arg2.toInt() == arg1.toInt(); 
			}; //INCOMPATIBLE: vs2008 
      switch(chan)
      {
      case chanO:
          compareRes = std::equal(reply.begin(), reply.end(), 
						data.m_vReply_OutO.begin(), cmpFunc); 
          break;
      case chanP:
          compareRes = std::equal(reply.begin(), reply.end(), 
						data.m_vReply_OutP.begin(), cmpFunc);
          break;
      case chanOP:
          compareRes = std::equal(reply.begin(), reply.end(), 
						data.m_vReply_OutOP.begin(), cmpFunc);
          break;
      default:
          LOG_AND_RETURN("Выдать_КУ_С: Unexpected switch case", LOGIC_ERROR);
      };

      if (!compareRes)
      {
          QString replyData = "Ошибки выдачи директивы ТПО ЦБК. Данные: ";
          for (int i = 0; i < reply.size(); ++i)
              replyData += QString(" 0x%1").arg(reply[i].toInt(), 0, 16);

          LOG_AND_RETURN(replyData, LOGIC_ERROR);
      }
    return SUCCESS;
}