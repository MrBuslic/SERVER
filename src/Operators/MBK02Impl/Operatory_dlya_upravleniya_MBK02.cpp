#include "application.h"
int MApplication::VKLYUCHIT_PIT_MBK02()
{
	auto& kp50_handler = getModuleReference<KP50Module>();
	(*kp50_handler)->switch_chan(KPCHANNEL_1, true);
	Sleep(1000);
	double u_out = (*kp50_handler)->get_uout(KPCHANNEL_1);
	if ( (u_out < 25) || (u_out > 29) )
		LOG_AND_RETURN(QString("Напряжение на выходе КП100-30 выходит за рамки нормы (%1 В)").arg(u_out), LOGIC_ERROR);
	changeStatusFunc("ПИТАНИЕ","ВКЛ");
	return SUCCESS;
}
int MApplication::VYKLYUCHIT_PIT_MBK02()
{
	auto& kp50_handler = getModuleReference<KP50Module>();
	(*kp50_handler)->switch_chan(KPCHANNEL_1, false);
	changeStatusFunc("ПИТАНИЕ","ВЫКЛ");
	return SUCCESS;
}

int MApplication::VKLYUCHIT_MBK02(int NOMER, QString LIN)
{
	MFSKModuleDevice* mfsk_handler = getModuleReference<STUFFModule>().getMFSK("КУ");
	int tmp_mask = 0;
	if (LIN.contains("О"))
		tmp_mask |= (1 << NOMER);
	if (LIN.contains("Р"))
		tmp_mask |= (1 << (NOMER + 3));
	(*getModuleReference<MBK02Module>())->set_PK( (NOMER == 1) ? "О" : "Р" );
	mfsk_handler->PulseChannels(tmp_mask, 200/*время выдачи КУ*/);
	changeStatusFunc("МБК02/ПК",QString::number(NOMER));
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_MBK02(QString LIN)
{
	MFSKModuleDevice* mfsk_handler = getModuleReference<STUFFModule>().getMFSK("КУ");
	int tmp_mask = 0;
	if (LIN.contains("О"))
		tmp_mask |= (1 << MBK02_OFF_O);
	if (LIN.contains("Р"))
		tmp_mask |= (1 << MBK02_OFF_R);
	mfsk_handler->PulseChannels(tmp_mask, 200/*время выдачи КУ*/);
	return SUCCESS;
}


int MApplication::IZMERIT_TOK(double& TOK)
{
	auto& kp50_handler = getModuleReference<KP50Module>();
	TOK = (*kp50_handler)->get_i(KPCHANNEL_1);
	toProtocol(QString("Измеренный ток - %1А").arg(TOK));
	return SUCCESS;
}

int MApplication::USTANOVIT_LITERU_MBK02(int NOM, QString LIN)
{
	int lit_code;
	switch (NOM)
	{
		case 1: lit_code = 0x1818; break;
		case 2: lit_code = 0x2020; break;
		case 3: lit_code = 0x2828; break;
		case 4: lit_code = 0x3030; break;
		case 5: lit_code = 0x3838; break;
		case 6: lit_code = 0x4040; break;
		case 7: lit_code = 0x4848; break;
		case 8: lit_code = 0x5050; break;
	};
	(*getModuleReference<MBK02Module>())->set_PK(LIN);
	(*getModuleReference<MBK02Module>())->send_data(2, lit_code);
	return SUCCESS;
}

int MApplication::USTANOVIT_LITERU_MBK02_KOD(int KOD, QString LIN)
{
	(*getModuleReference<MBK02Module>())->set_PK(LIN);
	(*getModuleReference<MBK02Module>())->send_data(2, KOD);
	return SUCCESS;
}

int MApplication::SMENIT_ANTENNU_MBK02()
{
	(*getModuleReference<MBK02Module>())->send_data(3, 0);
	return SUCCESS;
}

int MApplication::CHTENIE_LITERY_MBK02(int& NOM, QString LIN)
{
	int lit_nom = 0;
	(*getModuleReference<MBK02Module>())->set_PK(LIN);
	int lit_code = (*getModuleReference<MBK02Module>())->receive_data(4);
	switch (lit_code)
	{
		case 0x1818: lit_nom = 1; break;
		case 0x2020: lit_nom = 2; break;
		case 0x2828: lit_nom = 3; break;
		case 0x3030: lit_nom = 4; break;
		case 0x3838: lit_nom = 5; break;
		case 0x4040: lit_nom = 6; break;
		case 0x4848: lit_nom = 7; break;
		case 0x5050: lit_nom = 8; break;
	};
	if (lit_code == 0)
		toProtocol(QString("Код литеры не распознан (0x%1)").arg(lit_code, 4, 16, QChar('0')));
	toProtocol(QString("Номер установленной литеры МБК02 - %1").arg(lit_nom));
	changeStatusFunc("МБК02/ЛИТ",QString::number(lit_nom));
	NOM = lit_nom;
	return SUCCESS;
}

int MApplication::CHTENIE_LITERY_MBK02_KOD(int& KOD, QString LIN)
{
	(*getModuleReference<MBK02Module>())->set_PK(LIN);
	KOD = (*getModuleReference<MBK02Module>())->receive_data(4);
	toProtocol(QString("Код установленной литеры МБК02 - 0x%1").arg(KOD, 4, 16, QChar('0')));
	changeStatusFunc("МБК02/ЛИТ",QString("0x%1").arg(KOD, 4, 16, QChar('0')));
	return SUCCESS;
}


int MApplication::CHTENIE_OK_MBK02(int& OK, QString LIN)
{
	toProtocol(QString("Запущен оператор чтения ОК МБК02"));
	(*getModuleReference<MBK02Module>())->set_PK(LIN);
	int tmp_ok = (*getModuleReference<MBK02Module>())->receive_data(1);
	toProtocol(QString("ОК МБК02 - 0x%1").arg(tmp_ok, 4, 16, QChar('0')));
	OK = tmp_ok;
	return SUCCESS;
}


int MApplication::START_REG_MBK02()
{
	(*getModuleReference<MBK02Module>())->start_register();
	return SUCCESS;
}
int MApplication::STOP_REG_MBK02()
{
	(*getModuleReference<MBK02Module>())->stop_register();
	return SUCCESS;
}
int MApplication::STAT_MBK02(int& NULI, int& EDINICY)
{
	(*getModuleReference<MBK02Module>())->get_stat(NULI, EDINICY);
	toProtocol(QString("Принято %1 нулей и %2 единиц").arg(NULI).arg(EDINICY));
	return SUCCESS;
}
int MApplication::SLOVO_MBK02(QString& SLOVO)
{
	SLOVO = (*getModuleReference<MBK02Module>())->get_word();
	toProtocol(QString("Принято слово %1").arg(SLOVO));
	return SUCCESS;
}


int MApplication::OZHIDANIE(int VREMYA)
{
	Sleep(VREMYA);
	return SUCCESS;
}

int MApplication::CHTENIE_ARU_MBK02(QVariantList& ARU)
{
	auto& dev = getModuleReference<MN8Module>();
	//toProtocol(QString("Обьект ммн8и создан"));
	(*dev)->start_measuring(0);
	//toProtocol(QString("Запуск измерения"));
	/*while( !(*dev)->get_received_flag() && !(*dev)->get_time_ended() )
	{*/
		Sleep(1000);
		QApplication::processEvents();
	//}
	//toProtocol(QString("Флаг принятых данных = %1").arg((*dev)->get_received_flag()));
	//toProtocol(QString("Флаг окончания времени = %1").arg((*dev)->get_time_ended()));
	boost::shared_array<ViReal64> tmp_p = (*dev)->get_chan_val();
	ARU.clear();
//	toProtocol(QString("Получение данных с канала"));
	for (int i = 0; i < 4; i++)
	{
		toProtocol(QString("АРУ%1 %2").arg(i + 1).arg(tmp_p[i]));
		ARU.append(tmp_p[i]);
	}

	toProtocol(QString("Мощность КПРД %2").arg(tmp_p[4]));
	
	return SUCCESS;
}
