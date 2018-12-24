/*!
 * <File comment goes here!!>
 * 
 * Copyright (c) 2008 by <your name/ organization here>
 */
#include "MCANPK.h"

void MCANPKListener::Commit(const OMNI_msg::SPtr& mko_msg)
{
	auto it = std::find(m_current_cfg.cbegin(), m_current_cfg.cend(),
		CONTROL_DATA(mko_msg->cwd, mko_msg->words));

	if (it != m_current_cfg.cend())
	{
		QString errStr = QString("НПК команд СПО БУ: запрещённая команда. КС = 0x%1").arg(it->first, 4, 16);
		throw NPKException(errStr.toLocal8Bit().data(), NPKException::MCA);
	}
}

void MCANPKListener::UpdateConfiguration( const QVariantList& add, const QVariantList& remove )
{
	for (auto it = add.constBegin(); it != add.constEnd(); ++it)
	{
		QVariantList elem = it->toList();
		if (elem.length() != 2)
			throw std::invalid_argument("Неверный формат данных (1)");

		int cmdWord = elem.at(0).toInt();
		QVariantList elemVals = elem.at(1).toList();

		CONTROL_DATA newCmd = CONTROL_DATA(cmdWord, elemVals);

		auto existCmdIt = std::find(m_current_cfg.cbegin(), m_current_cfg.cend(), newCmd);
		if (existCmdIt == m_current_cfg.cend())
			m_current_cfg.push_back(newCmd);
	}

	if (!remove.empty())
	{
		// неинициализированный QVariant() как единственное значение - флаг очистки списка
		if (!remove.at(0).isValid())
		{
			m_current_cfg.clear();
			return;
		}

		for (auto it = remove.constBegin(); it != remove.constEnd(); ++it)
		{
			QVariantList elem = it->toList();
			if (elem.length() != 2)
				throw std::invalid_argument("Неверный формат данных (2)");

			int cmdWord = elem.at(0).toInt();
			QVariantList elemVals = elem.at(1).toList();

			CONTROL_DATA cmdData = CONTROL_DATA(cmdWord, elemVals);

			m_current_cfg.remove(cmdData);
		}
	}
}
