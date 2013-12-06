#include "CycleCore.h"

#include "../Listeners/XChg.h"

#include <cassert>
#include <QTimer>
#include <algorithm>

namespace BUCycle
{

	bool ValueFilter::Check( int value )
	{
		int maskedValue = (value & mask);
		return ((maskedValue >= (valueLo & mask)) &&
			(maskedValue <= (valueHi & mask)));
	}

	WaitOperation::WaitOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent)
	{	}

	OkOperation::OkOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent)
	{	}

	MkoOperation::MkoOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent), timeout(OP_TIMEOUT),
		startTime(-1.0), nCompletedListeners(0)
	{	}

	bool WaitOperation::Setup()
	{
		QTimer::singleShot(delay * 1000, this, SLOT(onWaitCompleted()));
		return true;
	}

	void WaitOperation::onWaitCompleted()
	{
		emit Completed("");
	}

	QString WaitOperation::Description()
	{
		return QString("Ожидание %1 с.").arg(delay);
	}

	void WaitOperation::ForceStop()
	{
		emit Completed("Операция прервана");
	}

	bool MkoOperation::Setup()
	{
		if (pExt == nullptr)
			throw std::exception("Call to Setup() without SetExternalInterface()");

		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			XChgListener* pListener = new XChgListener(-1, true);
			pListener->setParent(this);

			if (startTime > -1.0)
				pListener->setup(it->mkoParms.line, it->mkoParms.addr, it->mkoParms.saddr,
				startTime, startTime + 4.0, 0, it->buildXChgFilter(), true);
			else
				pListener->setup(it->mkoParms.line, it->mkoParms.addr, it->mkoParms.saddr,
				0, 0, timeout, it->buildXChgFilter(), true);

			if (!connect(pListener, SIGNAL(Completed(XChgListener*)), 
				this, SLOT(onExchangeResult(XChgListener*))))
				//throw std::exception("Ошибка установки операции мониторинга МКО");
				return false;

			pExt->setupListener(pListener, true);
		}

		return true;
	}

	void MkoOperation::onExchangeResult(XChgListener* pListener)
	{
		assert(pListener != nullptr);
		pListener->disconnect();
		pExt->setupListener(pListener, false);

		XChgMon::XChgState state = pListener->getCurrentState();
		if (state == XChgMon::XS_Seen)
			++nCompletedListeners;
		else
		{
			for(auto it = pListeners.begin(); it != pListeners.end(); ++it)
			{
				(*it)->disconnect();
				pExt->setupListener((*it), false);
			}

			emit Completed(QString("Мониторинг обмена: %1")\
				.arg(XChgMon::XChgStateNameResolver::getStateDescr(state)));
		}

		if (nCompletedListeners == pListeners.count())
		{
			emit Completed("");
		}
	}

	QVariantList MkoXchg::buildXChgFilter()
	{
		QVariantList innerFilter, messageFilter, topmostList;
		assert(mkoParms.wordNum == std::distance(values.begin(), values.end()));

		int idx = mkoParms.wordStart;
		auto it = values.begin();
		for (	; it != values.end(); ++it, ++idx)
		{
			innerFilter.push_back(QVariantList() << idx << it->valueLo 
				<< it->mask << it->valueHi);
		}

		messageFilter.push_back(innerFilter);
		return messageFilter;
	}

	QString MkoXchg::Description()
	{
		if (mkoParms.wordNum > 1)
			return QString(" (%1/%2/%3: %4-%5 сл.)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(mkoParms.saddr).arg(mkoParms.wordStart)\
			.arg(mkoParms.wordStart + mkoParms.wordNum);
		else
			return QString(" (%1/%2/%3: %4 сл.)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(mkoParms.saddr).arg(mkoParms.wordStart);
	}

	QString MkoOperation::Description()
	{
		QString ret = "Контроль МКО ";
		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			ret += it->Description();
		}
		return ret;
	}

	void MkoOperation::SetTimeout( int timeoutSeconds )
	{
		timeout = timeoutSeconds;
	}

	void MkoOperation::ForceStop()
	{
		for(auto it = pListeners.begin(); it != pListeners.end(); ++it)
		{
			(*it)->disconnect();
			pExt->setupListener((*it), false);
		}
		emit Completed("Операция прервана");
	}

	void MkoOperation::SetStartTime( double stime )
	{
		startTime = stime;
	}

	bool OkOperation::Setup()
	{
		if (pExt == nullptr)
			throw std::exception("Call to Setup() without SetExternalInterface()");

		QString okWrongVals;
		for (auto valIt = values.begin(); valIt != values.end(); ++valIt)
		{
			QVariantList request, result;
			std::copy(valIt->first.begin(), valIt->first.end(), std::back_inserter(request));
			result = pExt->getOkValues(request);

			assert(result.length() == request.length());

			for (auto resultIt = result.begin(), numIt = request.begin(); 
				resultIt != result.end(); 
				++resultIt, ++numIt)
			{
				if (!resultIt->isValid())
				{
					okWrongVals += QString("%1 (не зафиксирован) ").arg(numIt->toInt());
					continue;
				}
				
				int okValue = resultIt->toInt();
				if (!valIt->second.Check(okValue))
				{
					okWrongVals += QString("%1 (=0x%2) ")\
						.arg(numIt->toInt()).arg(okValue, 0, 16);
				}
			}
		}

		if (!okWrongVals.isEmpty())
			emit Completed("Неверные значения сигналов ОК: " + okWrongVals);
		else
			emit Completed("");

		return true;
	}

	QString OkOperation::Description()
	{
		return QString("Контроль ОК");
	}

	void OkOperation::ForceStop()
	{
		emit Completed("Операция прервана");
	}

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
