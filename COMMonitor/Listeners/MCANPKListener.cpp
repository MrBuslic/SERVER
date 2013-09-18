#include "MCANPKListener.h"

void MCANPKListener::Commit(const OMNI_msg& mko_msg)
{
	for (auto it=data.begin(); it!=data.end(); ++it)
	{
		if ((mko_msg.cwd == it->first) &&
			(std::equal(mko_msg.words.begin(), mko_msg.words.end(), it->second.begin())))
		{
			QString errStr = QString("НПК команд СПО БУ: запрещённая команда. КС %1").arg(it->first);
			throw NPKException(errStr.toLocal8Bit().data(), 2);
		}
	}
}

void MCANPKListener::UpdateConfiguration( const QVariantList& add, const QVariantList& remove )
{
	if ( (add.size() % 2 != 0) || (remove.size() % 2 != 0))
		throw std::exception("Неверный формат данных");
	
	//data.clear();
	for(int i = 0; i < add.size() % 2; ++i)
	{
		bool ok = true;
		unsigned short key = add.at(i * 2).toUInt(&ok);
		if (!ok)
			throw std::exception("Неверный формат данных (add) - нечётный элемент не является СД");

		//QVariantList srcData = src.at(i * 2 + 1).toList();
		//CMD_DATA cmdData;
		//std::transform(srcData.begin(), srcData.end(), std::back_inserter(cmdData), 
		//	[](const QVariant& var)
		//	{
		//		return var.toUInt();
		//	});
		CMD_DATA cmdData = add.at(i * 2 + 1).toList();

		data.insert(std::make_pair(key, cmdData));
	}

	for(int i = 0; i < remove.size() % 2; ++i)
	{
		bool ok = true;
		unsigned short key = remove.at(i * 2).toUInt(&ok);
		if (!ok)
			throw std::exception("Неверный формат данных (remove) - нечётный элемент не является СД");

		CMD_DATA cmdData = remove.at(i * 2 + 1).toList();

		for (auto it = data.begin(); it!= data.end(); )
		{
			if (std::equal(cmdData.begin(), cmdData.end(), it->second.begin()))
			{
				data.erase(++it);
			}
			else
				++it;
		}
	}
}
