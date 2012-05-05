#include "Settings.h"

SettingsManager::SettingsManager(const QString& org, const QString& app) : m_storage(org, app)
{

};

QString SettingsManager::GetString(const QString& name, const QString& defaultVal)
{
	return m_storage.value(name, defaultVal).toString();	
};

float   SettingsManager::GetFloat (const QString& name, float defaultVal)
{
	return m_storage.value(name, defaultVal).toFloat();	
};

int     SettingsManager::GetInt   (const QString& name, int defaultVal)
{
	return m_storage.value(name, defaultVal).toInt();	
};

int     SettingsManager::GetBool  (const QString& name, bool defaultVal)
{
	return m_storage.value(name, defaultVal).toBool();	
};

void    SettingsManager::SetString(const QString& name, const QString& value)
{
	m_storage.setValue(name, value);
};

void    SettingsManager::SetFloat (const QString& name, float value)
{
	m_storage.setValue(name, value);
};

void    SettingsManager::SetInt   (const QString& name, int value)
{
	m_storage.setValue(name, value);
};

void    SettingsManager::SetBool  (const QString& name, bool value)
{
	m_storage.setValue(name, value);
};