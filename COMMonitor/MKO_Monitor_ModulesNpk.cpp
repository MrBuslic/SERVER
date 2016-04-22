#include "MKO_Monitor.h"

void Mko_Monitor::processMcaOkNKPSnapshot(BU_Data::MkoOKSnapshot::Ptr pState)
{
	if (!pState.get())
		return;

	std::for_each(buOkNPKList.cbegin(), buOkNPKList.cend(), 
		[&pState,this](const OK_KVPAIR& npkPair)
	{
		try
		{
			int okID = std::get<0>(npkPair);
			int okVal = std::get<1>(npkPair);
			if (pState->getOK(okID) == okVal)
			{
				emit NPKError(static_cast<int>(NPKException::OK), 
					QString("НПК ОК: зафиксировано чтение ОК #%1 (%2) с значением 0x%3").\
					arg(okID).
					arg(OKController().getDescByNom(okID)->get<3>().full_comment).
					arg(okVal, 0, 16));
			}
		}
		catch (const BU_Data::OkSnapshotException&)
		{
			// чтение ОКа не зафиксировано, ничего не делаем
		}
	});
}

void Mko_Monitor::sendNPK(const NPKException& err)
{
	emit NPKError(static_cast<int>(err.npkCode()), err.what());
};

void Mko_Monitor::sendTpoDataError(const TpoDataException& err)
{
	emit TpoDataError(err.what());
};

void Mko_Monitor::reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove)
{
	pOKNPKVerifyer->UpdateOKList(oksToAdd, oksToRemove);
}

bool Mko_Monitor::configMCANPK( const QVariantList& cmdToAdd, const QVariantList& cmdToRemove )
{
	try
	{
		pMCANPKListener->UpdateConfiguration(cmdToAdd, cmdToRemove);
		return true;
	}
	catch(const std::exception& e)
	{
		sendToProtocol(QVariantList() <<\
			QString("Ошибка обновления конфигурации НПК КС: %1").arg(e.what()));
		return false;
	}
}

void Mko_Monitor::setupTPOWatcher(bool activeFlag)
{
	pTpoWatcher->SetActive(activeFlag);
}

void Mko_Monitor::setupOKsWatcher(bool activeFlag)
{
	pNPKDataReciever->SetActive(activeFlag);
	pOKNPKVerifyer->SetActive(activeFlag);
}

bool Mko_Monitor::configMCAOkNPK( const QVariantList& oksToAdd, const QVariantList& oksToRemove )
{
	try
	{
		for (auto it = oksToAdd.constBegin(); it != oksToAdd.constEnd(); ++it)
		{
			QVariantList elem = it->toList();
			if (elem.length() != 2)
				throw std::invalid_argument("Неверный формат данных (1)");

			int okId = elem.at(0).toInt();
			int okForbiddenValue = elem.at(1).toInt();

			OK_KVPAIR newOkNPK = OK_KVPAIR(okId, okForbiddenValue);

			auto existOkNPKIt = std::find(buOkNPKList.cbegin(), buOkNPKList.cend(), newOkNPK);
			if (existOkNPKIt == buOkNPKList.cend())
				buOkNPKList.push_back(newOkNPK);
		}

		if (!oksToRemove.empty())
		{
			// неинициализированный QVariant() как единственное значение - флаг очистки списка
			if (!oksToRemove.at(0).isValid())
			{
				buOkNPKList.clear();
				return true;
			}

			for (auto it = oksToRemove.constBegin(); it != oksToRemove.constEnd(); ++it)
			{
				QVariantList elem = it->toList();
				if (elem.length() != 2)
					throw std::invalid_argument("Неверный формат данных (2)");

				int okId = elem.at(0).toInt();
				int okForbiddenValue = elem.at(1).toInt();

				OK_KVPAIR newOkNPK = OK_KVPAIR(okId, okForbiddenValue);

				buOkNPKList.remove(newOkNPK);
			}
		}
		return true;
	}
	catch (const std::exception& e)
	{
		sendToProtocol(QVariantList() <<\
			QString("Ошибка обновления конфигурации НПК ОК: %1").arg(e.what()));
		return false;
	}
}
