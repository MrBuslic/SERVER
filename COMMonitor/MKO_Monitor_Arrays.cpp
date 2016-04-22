#include "MKO_Monitor.h"

QVariantList Mko_Monitor::getMArray_MBK04( const int arrayID, const double timeAt )
{
	return getMArray<BU_Data::MBK04MArraySnapshot>(&mbk04ArrayStates, 
		arrayID, timeAt, &BU_Data::MBK04MArraySnapshot::getStrippedArrayData);
}

QVariantList Mko_Monitor::getMArray_MBK04_Full( const int arrayID, const double timeAt )
{
	return getMArray<BU_Data::MBK04MArraySnapshot>(&mbk04ArrayStates, 
		arrayID, timeAt, &BU_Data::MBK04MArraySnapshot::getFullMessageData);
}

QVariantList Mko_Monitor::getMArray_MKO( const int arrayID, const double timeAt )
{
	return getMArray<BU_Data::MkoMArraySnapshot>(&mkoArrayStates,
		arrayID, timeAt, &BU_Data::MkoMArraySnapshot::getData);
}

int Mko_Monitor::getOKRawWord(const int okId)
{
	BU_Data::MkoOKSnapshot::Ptr sshot = okStates->Current();
	if (sshot == nullptr)
		throw std::runtime_error("Массив ОК с заданной отметкой времени не зарегистрирован");

	try
	{
		return sshot->getOKRawWord(okId);
	}
	catch (const BU_Data::OkSnapshotException&)
	{
		return -1;
	}
}

QVariantList Mko_Monitor::getOKs_MKO( const QVariantList& okIDs, const double timeAt )
{
	BU_Data::MkoOKSnapshot::Ptr sshot = (timeAt < 0) ? okStates->Current() : okStates->Get(timeAt);

	if (sshot == nullptr)
		throw std::runtime_error("Массив ОК с заданной отметкой времени не зарегистрирован");

	QVariantList ret;
	std::transform(okIDs.constBegin(), okIDs.constEnd(), std::back_inserter(ret),
		[&sshot](const QVariant& okID) -> QVariant
	{
		try
		{
			return sshot->getOK(okID.toUInt());
		}
		catch (const BU_Data::OkSnapshotException&)
		{
			return QVariant();
		}
	});

	return ret;
}

 