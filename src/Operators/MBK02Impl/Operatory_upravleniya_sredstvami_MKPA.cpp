#include "application.h"

/**

/*
 * \brief Установить выходную мощность КПРД

 *
\param МОЩ - устанавливаемая мощность в дБВт.  

 */
int MApplication::USTANOVIT_MOSHHNOST_KPRD(int MOSHH)
{
	bool res = false;
	res = getModuleReference<KPRDModule>().set_kprd_power(MOSHH);
	if (res)
		changeStatusFunc("КПРД/МОЩ",QString::number(MOSHH));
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
	if (res)
		changeStatusFunc("КПРД/АНТ",ANT);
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
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. Повторите генерацию файла.", LOGIC_ERROR);
	int code_0 = code_p + tmp_list[0].toInt(&suc_flag);
	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. Повторите генерацию файла.", LOGIC_ERROR);
	int code_1 = code_p + tmp_list[1].toInt(&suc_flag);
	if (!suc_flag)
		LOG_AND_RETURN("Ошибка при преобразовании данных файла в число. Повторите генерацию файла.", LOGIC_ERROR);

	if (getModuleReference<KPRDModule>().set_kprd_freq(code_0, code_1, code_p))
	{
		changeStatusFunc("КПРД/ЛИТ",QString::number(NOMER_LITERY));
		changeStatusFunc("КПРД/РАССТ",RASSTROJKA);
		return SUCCESS;
	}

	return OTHER_ERROR;
}
