#pragma once

#pragma warning (push, 0)
#include <QString>
#include <QSettings>
#pragma warning (pop)

/**
* \class SettingsManager
* Менеджер настроек
*/
class SettingsManager
{
public:

	SettingsManager(const QString& org, const QString& app);
	QString GetString(const QString& name, const QString& defaultVal = "");
	float   GetFloat(const QString& name, float defaultVal = 0.0f);
	int     GetInt   (const QString& name, int defaultVal = 0);
	int     GetBool  (const QString& name, bool defaultVal = false);
	QByteArray GetBytes(const QString& name);

	void    SetString(const QString& name, const QString& value);
	void    SetFloat (const QString& name, float value);
	void    SetInt   (const QString& name, int value);
	void    SetBool  (const QString& name, bool value);
	void    SetBytes(const QString& name, const QByteArray& value);

	template<typename T>
	T GetValue(const QString& name)
	{
		QByteArray tmp_bytes = GetBytes(name);
		if (tmp_bytes.isEmpty())
			return T();

		QDataStream tmp_stream(&tmp_bytes, QIODevice::ReadOnly);
		T tmp_val;
		tmp_stream >> tmp_val;
		return tmp_val;
	};

	template<typename T>
	void SetValue(const QString& name, const T& value)
	{
		QByteArray tmp_arr;
		QDataStream tmp_stream(&tmp_arr, QIODevice::WriteOnly);

		tmp_stream << value;
		SetBytes(name, tmp_arr);
	};

protected:
	QSettings m_storage;
};