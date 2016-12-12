// kpa_mch_settings.h - заголовочный файл класса KpaMchSettings

#ifndef KPA_MCH_SETTINGS_H_
#define KPA_MCH_SETTINGS_H_

#include <QSettings>


class KpaMchSettings
{
public:
	KpaMchSettings(const QString &filename);
	void checkFile(const QMap<QString, QVariant> &default_values);
	void setSetting(const QString &key, const QVariant &value) { settings_.setValue(key, value); }
	QVariant getSetting(const QString &key, QVariant default = QVariant()) { return settings_.value(key, default); }

private:
	QSettings settings_;
};

#endif