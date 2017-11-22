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
		SBKOIOLSModule::Instance().reset_imitator(false);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), false);
		for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра УПК " + *itr);
			SBKOIOLSModule::Instance().load_frame_upk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	return SUCCESS;;
}
int MApplication::ZAGRUZKA_VYDACHA_BKOI_PARAL(QString IMYA_SHPK, QString IMYA_UPK, QString VYX_NAPR_SHPK, QString VYX_NAPR_UPK)
{
	return NOT_IMPLEMENTED;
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
