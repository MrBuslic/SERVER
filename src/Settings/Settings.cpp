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

QByteArray SettingsManager::GetBytes(const QString& name)
{
	QString b64_data = GetString(name);
	if (b64_data.isEmpty())
		return QByteArray();
	return QByteArray::fromBase64(b64_data.toLocal8Bit());
};

void    SettingsManager::SetBytes(const QString& name, const QByteArray& value)
{
	SetString(name, QString(value.toBase64().data()));
};
