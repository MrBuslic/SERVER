// kpa_mch_settings.cpp - реализация функций класса Pkmt

#include <QApplication>
#include <QFile>

#include "kpa_mch_settings.h"

KpaMchSettings::KpaMchSettings(const QString &filename) :
	settings_(QCoreApplication::applicationDirPath() + QString("/%1.ini").arg(filename), QSettings::IniFormat)
{

}

void KpaMchSettings::checkFile(const QMap<QString, QVariant> &default_values)
{
	if(!QFile::exists(settings_.fileName()))
	{
		QMap<QString, QVariant>::const_iterator i = default_values.constEnd();
		while(i != default_values.constBegin())
		{
			--i;
			settings_.setValue(i.key(), i.value());
		}
	}
}