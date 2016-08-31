#include "CycleCore.h"

#include <cassert>
#include <QTime>
#include <QMap>
#include <algorithm>

namespace BUCycle
{
	Stage::Stage( QObject* pParent ) \
		: QObject(pParent), currentState(ss_Invalid), noFailures(true), 
		pExt(nullptr)
	{};

	void Stage::Setup()
	{
		initialOp->SetStartTime(startTime);
		if (endTime > 0)
		{
			initialOp->SetEndTime(endTime);
			timeLimits = QString("%1-%2")\
				.arg(QTime(0,0,0).addSecs(static_cast<unsigned int>(startTime)).toString("hh:mm:ss"))\
				.arg(QTime(0,0,0).addSecs(static_cast<unsigned int>(endTime)).toString("hh:mm:ss"));
		}
		else if (waitTime > 0)
		{
			initialOp->SetTimeout(waitTime);
			timeLimits = QString("%1+%2c.")\
				.arg(QTime(0,0,0).addSecs(static_cast<unsigned int>(startTime)).toString("hh:mm:ss"))\
				.arg(static_cast<unsigned int>(waitTime));
		}
		
		pExt->addDebugMessages(QVariantList() << QString("Циклограмма, шаг %1: Установка начальной операции: %2")\
			.arg(id).arg(initialOp->Description()));

		if (!initialOp->Setup() ||
			!connect(initialOp, SIGNAL(Completed(QString)), 
			this, SLOT(onInitialOpCompleted(QString))/*, Qt::DirectConnection*/))
				throw CyclogramException(
					QString("Ошибка установки начальной операции шага %1 циклограммы").arg(id).toLocal8Bit()
				);

		currentState = ss_WaitingInitial;
	}

	void Stage::onInitialOpCompleted(QString result)
	{
		SBU_Logger::Instance().write("Stage::onInitialOpCompleted");
		//if (sender() != initialOp)
		//	throw std::logic_error("Ошибка сваязности шагов");

		initialOp->disconnect();

		SBU_Logger::Instance().write("Stage::onInitialOpCompleted" + QString("Циклограмма, шаг %1: Начальная операция завершена: %2 (%3)")\
			.arg(id).arg(initialOp->Description()).arg(result.isEmpty() ? "успех" : result));

		pExt->addDebugMessages(QVariantList() << QString("Циклограмма, шаг %1: Начальная операция завершена: %2 (%3)")\
			.arg(id).arg(initialOp->Description()).arg(result.isEmpty() ? "успех" : result));

		if (result.isEmpty())
		{
			SBU_Logger::Instance().write("Stage::onInitialOpCompleted" + QString(" Начальная операция: %1, %2 - успех")\
				.arg(initialOp->Description()).arg(timeLimits));
			operationResults.append(QString("Начальная операция: %1, %2 - успех")\
				.arg(initialOp->Description()).arg(timeLimits));

			currentOp = operations.begin();
			if (currentOp == operations.end())
			{
				return reportResult(true);
			}

			if ( !(connect(*currentOp, SIGNAL(Completed(QString)), 
						this, SLOT(onOperationCompleted(QString))/*, Qt::DirectConnection*/)
				  && (*currentOp)->Setup()) )
			{
				operationResults.append(QString("Ошибка установки первой операции шага %1 циклограммы")
					.arg(id));
				return reportResult(false);
			}

			currentState = ss_WaitingOperaton;
			SBU_Logger::Instance().write("Stage::onInitialOpCompleted" + QString(" Циклограмма, шаг %1: Ожидание операции: %2")\
				.arg(id).arg((*currentOp)->Description()));

			pExt->addDebugMessages(QVariantList() << QString("Циклограмма, шаг %1: Ожидание операции: %2")\
				.arg(id).arg((*currentOp)->Description()));
		}
		else
		{
			SBU_Logger::Instance().write("Stage::onInitialOpCompleted" + QString(" Начальная операция: %1, %2 - %3")\
				.arg(initialOp->Description()).arg(timeLimits).arg(result));

			operationResults.append(QString("Начальная операция: %1, %2 - %3")\
				.arg(initialOp->Description()).arg(timeLimits).arg(result));
			return reportResult(false);
		}
	}

	void Stage::onOperationCompleted(QString result)
	{
		SBU_Logger::Instance().write("Stage::onOperationCompleted");
		//if (sender() != *currentOp)
		//	throw std::logic_error("Ошибка связности шагов");

		(*currentOp)->disconnect();

		noFailures &= result.isEmpty();


		QString opRes = result.isEmpty() ? "успех" : result;
		SBU_Logger::Instance().write("Stage::onOperationCompleted " + QString("Операция %1 - %2")\
			.arg((*currentOp)->Description()).arg(opRes));

		operationResults.append(QString("Операция %1 - %2")\
			.arg((*currentOp)->Description()).arg(opRes));

		SBU_Logger::Instance().write("Stage::onOperationCompleted " + QString("Циклограмма, шаг %1: Операция завершена: %2 (%3)")\
			.arg(id).arg((*currentOp)->Description()).arg(opRes));
		pExt->addDebugMessages(QVariantList() << QString("Циклограмма, шаг %1: Операция завершена: %2 (%3)")\
			.arg(id).arg((*currentOp)->Description()).arg(opRes));

		if (++currentOp == operations.end())
		{
			return reportResult(noFailures);
		}

		if ( !( connect( *currentOp, SIGNAL(Completed(QString)), 
					this, SLOT(onOperationCompleted(QString))/*, Qt::DirectConnection*/
					) 
					&& (*currentOp)->Setup() 
				)
			)
		{
			SBU_Logger::Instance().write("Stage::onOperationCompleted" + (*currentOp)->Description() + ": ошибка установки операции");
			operationResults.append((*currentOp)->Description() + ": ошибка установки операции");
			return reportResult(false);
		}

		SBU_Logger::Instance().write("Stage::onOperationCompleted" + QString("Циклограмма, шаг %1: Выполнение операции: %2")\
			.arg(id).arg((*currentOp)->Description()));
		pExt->addDebugMessages(QVariantList() << QString("Циклограмма, шаг %1: Выполнение операции: %2")\
			.arg(id).arg((*currentOp)->Description()));
	}

	QVariantList Stage::getCurrentOpDescr()
	{
		QVariantList msgs;

		switch(currentState)
		{
		case ss_WaitingInitial:
			msgs << QString("Ожидаемая операция (начальная команда, %1):").arg(timeLimits);
			msgs << initialOp->Description();
			break;
		case ss_WaitingOperaton:
			msgs << "Ожидаемая операция:";
			msgs << (*currentOp)->Description();
			break;
		}
		
		return msgs;
	}

	void Stage::SetExternalInterface( ILineAccessor* ptr )
	{
		pExt = ptr;

		initialOp->SetExternalInterface(ptr);
		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			(*it)->SetExternalInterface(ptr);
		}
	}

	void Stage::reportResult( bool successFlag )
	{
		currentState = ss_Completed;
		emit StageComplete(id, successFlag, 
			QString("%1 (%2)").arg(descr).arg(kuName),
			operationResults);
	}

	QVariantList Stage::GetCurrentMessages()
	{
		QVariantList msgs = operationResults;
		msgs.append(getCurrentOpDescr());
		return msgs;
	}

	void Stage::ForceStop()
	{
		switch(currentState)
		{
		case ss_WaitingInitial:
			initialOp->ForceStop();
			break;
		case ss_WaitingOperaton:
			(*currentOp)->ForceStop();
			break;
		}

		currentState = ss_WaitingStop;

	}

	void Cyclogram::SetExternalInterface( ILineAccessor* ptr )
	{
		for (auto it = stages.begin(); it != stages.end(); ++it)
		{
			(*it)->SetExternalInterface(ptr);
		}
	}

	void Cyclogram::FilterStages( const QVariantList& validIDs )
	{
		stages.erase(std::remove_if(stages.begin(), stages.end(), [&validIDs](const Stage* pStage)
		{
			return (std::find(validIDs.begin(), validIDs.end(), QVariant(pStage->id))\
				== validIDs.end());
		}), stages.end());
	}

	void Cyclogram::RegisterStage( Stage* ptr )
	{
		ptr->setParent(this);
		stages.push_back(ptr);

		if (!connect(ptr, SIGNAL(StageComplete(int, bool, QString, QVariantList)),
			this, SLOT(onStageComplete(int, bool, QString, QVariantList))/*, Qt::DirectConnection*/))
				throw CyclogramException("Ошибка установки этапа циклограммы");
	}

	void Cyclogram::onStageComplete( int id, bool result, QString extraInfo, QVariantList messages )
	{
		if (stageResults.find(id) != stageResults.end())
			throw std::logic_error("Зафиксирован повторный результат шага");

		Stage* pStage = *std::find_if(stages.constBegin(), stages.constEnd(), 
			[id](Stage* pS)
			{
				return (pS->id == id);
			});
		QString devGroup = pStage->deviceGroup;
		if (devGroup.length() != 0)
		{
			if (deviceResults.find(devGroup) == deviceResults.end())
				deviceResults[devGroup] = true;

			deviceResults[devGroup] &= result;
		}

		stageResults[id] = result;

		successFlag &= result;

		QVariantList stageResult;
		stageResult << QString("*** КОНТРОЛЬ ЦИКЛОГРАММЫ ***");
		QString resStr = result ? "пройден" : "ошибка";
		stageResult << QString("==== Пункт %1 (%2) - %3").arg(id).arg(extraInfo).arg(resStr);
		stageResult.append(messages);
		emit EmitStageMessages(stageResult);

		stageResult.pop_front();

		allMessages.append(stageResult);

		passedStageIDs.push_back(id);
		if (passedStageIDs.size() == stages.size())
		{
			emit Completed(successFlag, allMessages, stageResults, deviceResults);
		}
	}

	void Cyclogram::Setup()
	{
		allMessages.clear();
		successFlag = true;

		std::for_each(stages.begin(), stages.end(), [](Stage* pStage)
			{
				pStage->Setup();
			});
	}

	bool Cyclogram::GetSuccess()
	{
		 return successFlag;
	}

	QVariantList Cyclogram::getMessages()
	{
		QVariantList msgs;
		if (!passedStageIDs.empty())
		{
			msgs << "************** Завершённые операции **************";
			msgs.append(allMessages);
		}
		else
			msgs << "************** Нет завершённых операций **************";

		msgs << "************** Выполняемые операции **************";

		for (auto it = stages.constBegin(); it != stages.constEnd(); ++it)
		{
			if (passedStageIDs.indexOf((*it)->id) != -1)
				continue;

			msgs << QString("===== Пункт %1 (%2 (%3))").arg((*it)->id)\
				.arg((*it)->descr).arg((*it)->kuName) ;
			msgs.append((*it)->GetCurrentMessages());
			msgs << "======================";
		}

		return msgs;
	}

	void Cyclogram::ForceStop()
	{
		std::for_each(stages.begin(), stages.end(), [](Stage* pStage)
		{
			pStage->ForceStop();
		});
	}

	bool Cyclogram::GetStagesSuccess(const STEP_TO_RESULT& source, const QVariantList& stepIDs)
	{
		for (auto it=stepIDs.begin(); it!=stepIDs.end(); ++it)
		{
			if (it->type() != QMetaType::Int)
				return false;

			int stepId = it->toInt();
			auto res = source.find(stepId);
			if (res == source.end())
				return false;

			if (!*res)
				return false;
		}
		return true;
	}

	bool Cyclogram::GetStagesSuccess(const QVariantList& stepIDs)
	{
		return GetStagesSuccess(stageResults, stepIDs);
	}

	bool Cyclogram::GetDeviceSuccess(const DEVICE_TO_RESULT& source, const QString& device)
	{
		auto itr = source.find(device);
		if (itr == source.end())
			return false;

		return *itr;
	}

	bool Cyclogram::GetDeviceSuccess(const QString& device)
	{
		return GetDeviceSuccess(deviceResults, device);
	}

	void Cyclogram::SafeToDelete()
	{
		this->deleteLater();
	}

}
