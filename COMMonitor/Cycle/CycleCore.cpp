#include "CycleCore.h"

#include <cassert>

namespace BUCycle
{
	void Stage::Setup()
	{
		//currentOp = operations.begin();
		if (!initialOp->Setup() ||
			!connect(initialOp, SIGNAL(Completed(QString)), 
			this, SLOT(onInitialOpCompleted(QString))))
				throw std::exception(
					QString("Ошибка установки начальной операции шага %1 циклограммы").arg(id).toLocal8Bit()
				);

		currentState = ss_WaitingInitial;
	}

	void Stage::onInitialOpCompleted(QString result)
	{
		assert(sender() == initialOp);

		if (result.isEmpty())
		{
			initialOp->disconnect();

			operationResults.append(initialOp->Description() + " - успех");

			currentOp = operations.begin();
			if (currentOp == operations.end())
			{
				return reportResult(true);
			}

			if (!connect(*currentOp, SIGNAL(Completed(QString)), 
				this, SLOT(onOperationCompleted(QString))))
				throw std::exception(
					QString("Ошибка установки первой операции шага %1 циклограммы").arg(id).toLocal8Bit()
				);
			currentState = ss_WaitingOperaton;
		}
		else
		{
			operationResults.append(initialOp->Description() + " - " + result);
			return reportResult(false);
		}
	}

	void Stage::onOperationCompleted(QString result)
	{
		assert(sender() == *currentOp);

		(*currentOp)->disconnect();

		QString opRes = result.isEmpty() ? " - успех" : result;
		operationResults.append((*currentOp)->Description() + opRes);

		if (++currentOp == operations.end())
		{
			return reportResult(result.isEmpty());
		}

		if (result.isEmpty())
		{
			
			if ( !( (*currentOp)->Setup() && 
					connect(
						*currentOp, SIGNAL(Completed(QString)), 
						this, SLOT(onOperationCompleted(QString))
						) 
					)
				)
			{
				operationResults.append((*currentOp)->Description() + ": ошибка установки операции");
				return reportResult(false);
			}
		}
		else
		{
			return reportResult(false);
		}
	}

	void Stage::SetExternalInterface( ILineAccessor* ptr )
	{
		initialOp->SetExternalInterface(ptr);
		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			(*it)->SetExternalInterface(ptr);
		}
	}

	void Stage::reportResult( bool successFlag )
	{
		currentState = ss_Completed;
		emit StageComplete(id, successFlag, operationResults);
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

	Stage::Stage( QObject* pParent ) \
		: QObject(pParent), currentState(ss_Invalid) 
	{};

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
		if (!connect(ptr, SIGNAL(StageComplete(int, bool, QVariantList)),
			this, SLOT(onStageComplete(int, bool, QVariantList))))
			throw std::exception("Ошибка установки этапа циклограммы");
	}

	void Cyclogram::onStageComplete( int id, bool result, QVariantList messages )
	{
		successFlag &= result;
		QString resStr = result ? "пройден" : "ошибка";
		allMessages << QString("==== Пункт %1 - %2").arg(id).arg(resStr);
		allMessages.append(messages);
		passedStageIDs.push_back(id);
		if (passedStageIDs.size() == stages.size())
		{
			emit Completed(successFlag, allMessages);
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

	bool Cyclogram::getSuccess()
	{
		 return successFlag;
	}

	const QVariantList& Cyclogram::getMessages()
	{
		return allMessages;
	}

	void Cyclogram::ForceStop()
	{
		std::for_each(stages.begin(), stages.end(), [](Stage* pStage)
		{
			pStage->ForceStop();
		});
	}
}
