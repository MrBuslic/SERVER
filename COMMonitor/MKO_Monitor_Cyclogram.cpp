#include "MKO_Monitor.h"
#include "ListenersCommitter.h"
#include "Cycle/CycleCore.h"
#include <QCoreApplication>

using namespace BUCycle;

bool Mko_Monitor::startCyclogram( const QString& fname, const QVariantList& stepsToRun) 
{
	QString xmlPath = QCoreApplication::applicationDirPath() + QString("/cyclogram/");
	QString fullPath = xmlPath + fname;

	if (!QFile::exists(fullPath))
	{
		sendToProtocol(QVariantList() << "Файл циклограммы не найден");
		return false;
	}

	if (isRunningCyclogram())
	{
		sendToProtocol(QVariantList() << "Другая циклограмма уже запущена");
		return false;
	}

	pRunningCyclogram = Cyclogram_LoadFromFile(
		QTextCodec::codecForName("CP1251")->fromUnicode(fullPath).data(),
#ifdef MULITHREADED_LISTENERS
		pCommitter.get());
#else
		nullptr);
#endif
	if (!pRunningCyclogram)
	{
		sendToProtocol(QVariantList() << "Не удалось загрузить файл циклограммы");
		return false;
	}

	pRunningCyclogram->SetExternalInterface(pHelper.get());
	if (!stepsToRun.empty())
		pRunningCyclogram->FilterStages(stepsToRun);

	if (!connect(pRunningCyclogram.get(), SIGNAL(EmitStageMessages(QVariantList)),
		this, SIGNAL(toProtocolList(QVariantList)) CORECONNTYPE))
	{
		sendToProtocol(QVariantList() << "Не присоединился сигнал логирования шагов");
		return false;
	}

	qRegisterMetaType<BUCycle::Cyclogram::STEP_TO_RESULT>("BUCycle::Cyclogram::STEP_TO_RESULT");
	qRegisterMetaType<BUCycle::Cyclogram::DEVICE_TO_RESULT>("BUCycle::Cyclogram::DEVICE_TO_RESULT");

	if (!connect(pRunningCyclogram.get(), SIGNAL(Completed(bool, QVariantList,
		BUCycle::Cyclogram::STEP_TO_RESULT, BUCycle::Cyclogram::DEVICE_TO_RESULT)),
		this, SLOT(onCyclogramCompleted(bool, QVariantList,
		BUCycle::Cyclogram::STEP_TO_RESULT, BUCycle::Cyclogram::DEVICE_TO_RESULT)) CORECONNTYPE))
	{
		sendToProtocol(QVariantList() << "Не присоединился сигнал обработки шагов");
		return false;
	}

	if (!connect(this, SIGNAL(InitCyclogramSteps()),
		pRunningCyclogram.get(), SLOT(Setup())))
	{
		sendToProtocol(QVariantList() << "Не присоединился сигнал инициализации");
		return false;
	}

	if (!connect(this, SIGNAL(ForceCyclogramStop()),
		pRunningCyclogram.get(), SLOT(ForceStop())))
	{
		sendToProtocol(QVariantList() << "Не присоединился сигнал остановки");
		return false;
	}

	// Сброс результатов предыдушего запуска
	latestCyclogramResults = false;
	latestCyclogramMessages = QVariantList();
	latestCyclogramStepResults = Cyclogram::STEP_TO_RESULT();

	emit InitCyclogramSteps();
	return true;
}

bool Mko_Monitor::isRunningCyclogram()
{
	return (pRunningCyclogram != nullptr);
}

bool Mko_Monitor::getCyclogramResult(QVariantList& messages)
{
	if (isRunningCyclogram())
	{
		messages = pRunningCyclogram->getMessages();
		return pRunningCyclogram->GetSuccess();
	}

	messages = latestCyclogramMessages;
	return latestCyclogramResults;
}

void Mko_Monitor::onCyclogramCompleted( bool result, QVariantList messages, 
	Cyclogram::STEP_TO_RESULT stepResults, Cyclogram::DEVICE_TO_RESULT deviceResults)
{
	latestCyclogramResults = result;
	latestCyclogramMessages = messages;
	latestCyclogramStepResults = stepResults;
	latestCyclogramDeviceResults = deviceResults;

	pRunningCyclogram.reset();
	//QTimer::singleShot(1000, pRunningCyclogram.get(), SLOT(SafeToDelete()));
	//QTimer::singleShot(2000, this, SLOT(CyclogramCleanedUp()));
}

//void Mko_Monitor::CyclogramCleanedUp()
//{
//	pRunningCyclogram = nullptr;
//}

bool Mko_Monitor::stopCyclogram()
{
	if (!isRunningCyclogram())
		return false;

	//pRunningCyclogram->ForceStop();
	emit ForceCyclogramStop();
	return true;
}

bool Mko_Monitor::getCyclogramStepsState(const QVariantList& steps)
{
	if (isRunningCyclogram())
	{
		return pRunningCyclogram->GetStagesSuccess(steps);
	}

	return Cyclogram::GetStagesSuccess(latestCyclogramStepResults, steps);
}


bool Mko_Monitor::getCyclogramDeviceState(const QString& device)
{
	if (isRunningCyclogram())
	{
		return pRunningCyclogram->GetDeviceSuccess(device);
	}

	return Cyclogram::GetDeviceSuccess(latestCyclogramDeviceResults, device);
}


