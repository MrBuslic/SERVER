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
		: BaseOperation(parent), timeout(OP_TIMEOUT)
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

	void MkoOperation::onExchangeResult(XChgListener* pXChgList)
	{
		assert(pXChgList != nullptr);
		disconnect(pXChgList, SIGNAL(Completed(XChgListener*)),
			this, SLOT(onExchangeResult(XChgListener*)));

		//setupListener(false)

		XChgMon::XChgState state = pXChgList->getCurrentState();
		if (state == XChgMon::XS_Seen)
			emit Completed("");
		else
			emit Completed(QString("Мониторинг обмена: код состояния %1").arg(state));
	}

	bool MkoOperation::Setup()
	{
		if (pExt == nullptr)
			throw std::exception("Call to Setup() without SetExternalInterface()");

		pListener = new XChgListener(-1, true);
		pListener->setParent(this);

		pListener->setup(mkoParms.line, mkoParms.addr, mkoParms.saddr,
			0.0, 0.0, timeout, buildXChgFilter(), true);

		if (!connect(pListener, SIGNAL(Completed(XChgListener*)), 
			this, SLOT(onExchangeResult(XChgListener*))))
				throw std::exception("Ошибка установки операции мониторинга МКО");

		pExt->setupListener(pListener, true);

		return true;
	}

	QVariantList MkoOperation::buildXChgFilter()
	{
		QVariantList innerFilter;
		assert(mkoParms.wordNum == std::distance(values.begin(), values.end()));

		int idx = mkoParms.wordStart;
		auto it = values.begin();
		for (	; it != values.end(); ++it, ++idx)
		{
			innerFilter << (QVariantList() << idx << it->valueLo 
				<< it->mask << it->valueHi);
		}

		return \
			QVariantList() << 
				(QVariantList() <<
					innerFilter
				);
	}

	QString MkoOperation::Description()
	{
		if (mkoParms.wordNum > 1)
			return QString("Контроль МКО (%1/%2/%3/%4-%5)").arg(mkoParms.line)\
			.arg(mkoParms.addr).arg(mkoParms.saddr).arg(mkoParms.wordStart)\
			.arg(mkoParms.wordStart + mkoParms.wordNum);
		else
			return QString("Контроль МКО (%1/%2/%3/%4)").arg(mkoParms.line)\
				.arg(mkoParms.addr).arg(mkoParms.saddr).arg(mkoParms.wordStart);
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
			for (auto resultIt = result.begin(); resultIt != result.end(); ++resultIt)
			{
				int okValue = resultIt->toInt();
				if (!valIt->second.Check(okValue))
				{
					okWrongVals += QString("%1 (=0x%2) ")\
						.arg(-1).arg(okValue, 0, 16);
				}
			}

			//for (auto okIt = valIt->first.begin(); okIt != valIt->first.end(); ++okIt)
			//{
			//	int okValue = pExt->getOkValue(*okIt);
			//	if (!valIt->second.Check(okValue))
			//	{
			//		okWrongVals += QString("%1 (=0x%2) ").arg(*okIt).arg(okValue, 0, 16);
			//	}
			//}
		}

		if (!okWrongVals.isEmpty())
			emit Completed("Неверные значения сигналов ОК: " + okWrongVals);
		else
			emit Completed("");
	}

	QString OkOperation::Description()
	{
		return QString("Контроль ОК");
	}

	void Stage::Setup()
	{
		//currentOp = operations.begin();
		if (!connect(initialOp, SIGNAL(Completed(QString)), 
			this, SLOT(onInitialOpCompleted(QString))))
				throw std::exception("Ошибка установки начальной операции шага циклограммы");

		initialOp->Setup();
	}

	void Stage::onInitialOpCompleted(QString result)
	{
		assert(sender() == initialOp);

		if (result.isEmpty())
		{
			disconnect(initialOp);

			operationResults.append(initialOp->Description() + " OK");

			currentOp = operations.begin();
			if (currentOp == operations.end())
			{
				return reportResult(true);
			}

			if (!connect(*currentOp, SIGNAL(Completed(QString)), 
				this, SLOT(onOperationCompleted(QString))))
				throw std::exception("Ошибка установки первой операции в шаге циклограммы");

		}
		else
		{
			operationResults.append(initialOp->Description() + result);
			return reportResult(false);
		}
	}

	void Stage::onOperationCompleted(QString result)
	{
		assert(sender() == *currentOp);

		disconnect(*currentOp);

		QString opRes = result.isEmpty() ? " OK" : result;
		operationResults.append((*currentOp)->Description() + opRes);

		if (++currentOp == operations.end())
		{
			return reportResult(result.isEmpty());
		}

		if (result.isEmpty())
		{
			
			if ((*currentOp)->Setup())
			{
				if (!connect(*currentOp, SIGNAL(Completed(QString)), 
					this, SLOT(onOperationCompleted(QString))))
						throw std::exception("Ошибка установки очередной операции в шаге циклограммы");

			}
			else
			{
				operationResults.append((*currentOp)->Description() + ": ошибка установки ожидания");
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
		emit StageComplete(id, successFlag, operationResults);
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
		stages.remove_if([&validIDs](const Stage* pStage)
		{
			return (std::find(validIDs.begin(), validIDs.end(), QVariant(pStage->id))\
				== validIDs.end());
		});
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

	}

}
