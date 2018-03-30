#include "application.h"
#include <QDir>
#include "BKOIOLSModule.h"
int MApplication::ZAGRUZKA_VYDACHA_BKOI(QString IMYA, QString REZHIM, QString VYX_NAPR)
{
	double DVYX_NAPR = QString(VYX_NAPR).toDouble();
	if ((DVYX_NAPR != 2.5) && (DVYX_NAPR != 3.3) && (DVYX_NAPR != 5.0))
		LOG_AND_RETURN(QString("Недопустимое значение напряжения %1. "\
		"Допустимые значения: 2.5, 3.3, 5.0").arg(VYX_NAPR), LOGIC_ERROR);
	SBKOIOLSModule::Instance().setUout(DVYX_NAPR, REZHIM);

	if (!QFileInfo(IMYA).isDir())
	{
		LOG_AND_RETURN("Теперь поддерживается только запись папки", LOGIC_ERROR);
		//toProtocol("Запись кадра ШПК");
		//SBKOIOLSModule::Instance().load_frame_shpk(IMYA, REZHIM.contains("Р"));
	}

	QDir tmp_dir(IMYA);
	if (!tmp_dir.exists())
		LOG_AND_RETURN(QString("Отсутствует директория %1").arg(IMYA), LOGIC_ERROR);

	IMYA.replace(QString("/"), QString("\\"));

	QStringList tmp_list = tmp_dir.entryList(QStringList() << "*.q10");

	if (tmp_list.isEmpty())
		LOG_AND_RETURN("Не найдены файлы q10", LOGIC_ERROR);

	if (REZHIM.contains("ШПК"))
	{
		SBKOIOLSModule::Instance().reset_imitator(true);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), true);
		for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра ШПК " + *itr);
			SBKOIOLSModule::Instance().load_frame_shpk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	if (REZHIM.contains("УПК"))
	{
		SBKOIOLSModule::Instance().set_upk_mode(UPK_REZH);
		SBKOIOLSModule::Instance().reset_imitator(false);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), false);
		for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра УПК " + *itr);
			SBKOIOLSModule::Instance().load_frame_upk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	if (REZHIM.contains("ФКПЧ"))
	{
		SBKOIOLSModule::Instance().set_upk_mode(FKPCH_REZH);
		SBKOIOLSModule::Instance().reset_imitator(false);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), false);
		for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра ФКПЧ " + *itr);
			SBKOIOLSModule::Instance().load_frame_upk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	return SUCCESS;;
}
int MApplication::ZAGRUZKA_VYDACHA_BKOI_PARAL(QString IMYA_SHPK, QString IMYA_UPK, QString VYX_NAPR_SHPK, QString VYX_NAPR_UPK)
{
	double DVYX_NAPR_SHPK = QString(VYX_NAPR_SHPK).toDouble();
	if ((DVYX_NAPR_SHPK != 2.5) && (DVYX_NAPR_SHPK != 3.3) && (DVYX_NAPR_SHPK != 5.0))
		LOG_AND_RETURN(QString("Недопустимое значение напряжения ШПК %1. "\
		"Допустимые значения: 2.5, 3.3, 5.0").arg(VYX_NAPR_SHPK), LOGIC_ERROR);
	SBKOIOLSModule::Instance().setUout(DVYX_NAPR_SHPK, "ШПК");

	if (!QFileInfo(IMYA_SHPK).isDir())
	{
		LOG_AND_RETURN("Теперь поддерживается только запись папки", LOGIC_ERROR);
		//toProtocol("Запись кадра ШПК");
		//SBKOIOLSModule::Instance().load_frame_shpk(IMYA, REZHIM.contains("Р"));
	}

	QDir tmp_dir_shpk(IMYA_SHPK);
	if (!tmp_dir_shpk.exists())
		LOG_AND_RETURN(QString("Отсутствует директория %1").arg(IMYA_SHPK), LOGIC_ERROR);

	IMYA_SHPK.replace(QString("/"), QString("\\"));

	QStringList tmp_list_shpk = tmp_dir_shpk.entryList(QStringList() << "*.q10");

	if (tmp_list_shpk.isEmpty())
		LOG_AND_RETURN("Не найдены файлы q10 ШПК", LOGIC_ERROR);

	double DVYX_NAPR_UPK = QString(VYX_NAPR_UPK).toDouble();
	if ((DVYX_NAPR_UPK != 2.5) && (DVYX_NAPR_UPK != 3.3) && (DVYX_NAPR_UPK != 5.0))
		LOG_AND_RETURN(QString("Недопустимое значение напряжения УПК %1. "\
		"Допустимые значения: 2.5, 3.3, 5.0").arg(VYX_NAPR_UPK), LOGIC_ERROR);
	SBKOIOLSModule::Instance().setUout(DVYX_NAPR_UPK, "УПК");

	if (!QFileInfo(IMYA_UPK).isDir())
	{
		LOG_AND_RETURN("Теперь поддерживается только запись папки", LOGIC_ERROR);
		//toProtocol("Запись кадра ШПК");
		//SBKOIOLSModule::Instance().load_frame_shpk(IMYA, REZHIM.contains("Р"));
	}

	QDir tmp_dir_upk(IMYA_UPK);
	if (!tmp_dir_upk.exists())
		LOG_AND_RETURN(QString("Отсутствует директория %1").arg(IMYA_UPK), LOGIC_ERROR);

	IMYA_UPK.replace(QString("/"), QString("\\"));

	QStringList tmp_list_upk = tmp_dir_upk.entryList(QStringList() << "*.q10");

	if (tmp_list_shpk.isEmpty())
		LOG_AND_RETURN("Не найдены файлы q10 УПК", LOGIC_ERROR);

	if (tmp_list_shpk.count() != tmp_list_upk.count())
		LOG_AND_RETURN("Число кадров ШПК и УПК не совпадает", LOGIC_ERROR);

	SBKOIOLSModule::Instance().reset_imitator(true);
	SBKOIOLSModule::Instance().set_frames_count(tmp_list_shpk.count(), true);
	SBKOIOLSModule::Instance().reset_imitator(false);
	SBKOIOLSModule::Instance().set_frames_count(tmp_list_upk.count(), false);

	QStringList shpk_full_list;
	QStringList upk_full_list;

	for (int i = 0; i < tmp_list_shpk.count(); i++)\
	{
		shpk_full_list << IMYA_SHPK + "\\" + tmp_list_shpk.at(i);
		upk_full_list << IMYA_UPK + "\\" + tmp_list_upk.at(i);
	}

	SBKOIOLSModule::Instance().load_frames_shpk(shpk_full_list);
	SBKOIOLSModule::Instance().load_frames_upk(upk_full_list);
	SBKOIOLSModule::Instance().wait_threads();
	return SUCCESS;
}

int MApplication::ZAPUSK_VYDACHA_BKOI()
{
	SBKOIOLSModule::Instance().start_imit();
	return SUCCESS;
}
int MApplication::SBROS_VYDACHA_BKOI()
{
	SBKOIOLSModule::Instance().reset_imitator(true);
	SBKOIOLSModule::Instance().reset_imitator(false);
	return SUCCESS;
}
