#pragma once

#pragma warning (push, 0)
#include <QString>
#include <QSettings>
#pragma warning (pop)

// FIXME: hedger: отнаследоваться от этого класса, вхардкодив в одном месте 
// параметры конструктора
class SettingsManager
{
public:
	SettingsManager(const QString& org, const QString& app);
	
	QString GetString(const QString& name, const QString& defaultVal = "");
	float   GetFloat (const QString& name, float defaultVal = 0.0f);
	int     GetInt   (const QString& name, int defaultVal = 0);
	int     GetBool  (const QString& name, bool defaultVal = false);

	void    SetString(const QString& name, const QString& value);
	void    SetFloat (const QString& name, float value);
	void    SetInt   (const QString& name, int value);
	void    SetBool  (const QString& name, bool value);

protected:
	QSettings m_storage;
};