#include "MKO_Monitor.h"

void Mko_Monitor::getOnboardTimeStamp( double* time )
{
	*time = onboardTimeStamp();
}

double Mko_Monitor::onboardTimeStamp(QDateTime* utcStamp)
{
	if (latestOnboardTick < 0)
		return -1;

	LARGE_INTEGER current;
	double timeOffset;
	const double TIME_EPSILON = 0.01;
	if (onboardTimeTicking)
	{
		QueryPerformanceCounter(&current);
		timeOffset = (static_cast<double>(current.QuadPart - latestOnboardTimestamp.QuadPart))\
			/(referenceFreq.QuadPart);

		if (timeOffset > 4.0 + TIME_EPSILON)
		{
			/*emit toLogList(QVariantList() <<
				QString("Mko_Monitor::onboardTimeStamp: превышено максимальное время "
				"ожидания синхронизации. Последняя достоверная метка БВ №%1").arg(latestOnboardTick)
				);*/
			timeOffset = 4.0 - TIME_EPSILON;
		}
	}
	else
	{
		timeOffset = static_cast<double>(latestOnboardTimestamp.QuadPart)/referenceFreq.QuadPart;
	}

	if (utcStamp != nullptr)
	{
		*utcStamp = latestOnboardUTC;
		utcStamp->addMSecs(static_cast<qint64>(timeOffset * 1000));
	}

	return static_cast<double>(latestOnboardTick) * 4 + timeOffset;
}

void Mko_Monitor::resetOnboardTimeTracker()
{
	onboardTimeTicking = false;
	latestOnboardTimestamp.QuadPart = 0;
	latestOnboardTick = -1;
	latestOnboardUTC = QDateTime();

	emit OnboardTimeTick(0, latestOnboardUTC);
}

QString Mko_Monitor::tickToTime( int tickId )
{
	return QTime(0,0,0).addSecs(tickId*4).toString("hh:mm:ss ");
}

void Mko_Monitor::onTimeTick( int newTime, QDateTime newUTCTime )
{
	setOnboardTimeTicking(true);

	LARGE_INTEGER prevStamp = latestOnboardTimestamp;
	QueryPerformanceCounter(&latestOnboardTimestamp);
	latestOnboardTick = newTime;
	latestOnboardUTC = newUTCTime;

	BU_Data::MkoOKSnapshot::Ptr currentState = okStates.Current();
	pBU_OKCollector_Listener->newBlock(onboardTimeStamp());

	if (prevStamp.QuadPart != 0)
	{
		double step = (static_cast<double>(latestOnboardTimestamp.QuadPart - prevStamp.QuadPart))\
			/(referenceFreq.QuadPart);
		//toLogList(QVariantList() << QString("Шаг БВ №%1 (%2 мс), UTC %3")\
		//	.arg(newTime).arg(step * 1000.0).arg(newUTCTime.toString("dd.MM.yyyy hh:mm:ss")));
		sendToLog(QVariantList() << QString("Шаг БВ = %1 (№%2, +%3 мс, UTC: %4)")\
			.arg(tickToTime(newTime)).arg(newTime).arg(step * 1000.0)\
			.arg(newUTCTime.isValid() ? newUTCTime.toString("yyyy.MM.dd hh:mm:ss") 
				: QString("некорректная метка")),
				ClientMessage::msgTimestamp);
	}
	else
	{
		sendToLog(QVariantList() << QString("Первый шаг БВ = %1 (№%2)")\
			.arg(tickToTime(newTime)).arg(newTime),
			ClientMessage::msgTimestamp);
	}

	emit OnboardTimeTick(newTime, newUTCTime);

	processMcaOkNKPSnapshot(currentState);
}

void Mko_Monitor::setOnboardTimeTicking( bool active )
{
	onboardTimeTicking = active;
	if (onboardTimeTicking)
		return;

	//save current offset
	LARGE_INTEGER current;
	QueryPerformanceCounter(&current);
	latestOnboardTimestamp.QuadPart = current.QuadPart - latestOnboardTimestamp.QuadPart;
}

