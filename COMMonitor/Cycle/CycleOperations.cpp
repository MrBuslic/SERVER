#include "CycleCore.h"

#include "../Listeners/XChg.h"

#include "OKReader.h"

#include <QTimer>

namespace BUCycle
{
	OkOperation::OkOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent)
	{	}

	bool OkOperation::Setup()
	{
		if (pExt == nullptr)
			throw std::exception("Call to Setup() without SetExternalInterface()");

		VerifyOKNumbers();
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

	void OkOperation::VerifyOKNumbers()
	{
		OKController cntrl;
		for (auto valIt = values.begin(); valIt != values.end(); ++valIt)
		{
			auto& okList = valIt->first;
			okList.erase(std::remove_if(okList.begin(), okList.end(), [&](const int val)
			{
				return !cntrl.checkOkNumValid(val);
			}), okList.end());
		}
	}

	//////////////////////////////////////////////////////////////////////////

	WaitOperation::WaitOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent)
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

	//////////////////////////////////////////////////////////////////////////

	MkoOperation::MkoOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent), timeout(OP_TIMEOUT),
		startTime(-1.0), nCompletedListeners(0)
	{	}

	MkoOperation::~MkoOperation()
	{
		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			delete *it;
		}
	}

	bool MkoOperation::Setup()
	{
		if (pExt == nullptr)
			throw std::exception("Call to Setup() without SetExternalInterface()");

		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			BaseXChgListener* pListener = SetupOperation((*it));
			if (pListener == nullptr)
				return false;
			pListeners.push_back(pListener);
		}

		return true;
	}

	void MkoOperation::onExchangeResult(BaseXChgListener* pListener)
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

	QString MkoOperation::Description()
	{
		QString ret = "Контроль МКО ";
		for (auto it = operations.begin(); it != operations.end(); ++it)
		{
			ret += (*it)->Description();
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

	BaseXChgListener* MkoOperation::SetupOperation( MkoBaseXchg* op )
	{
		BaseXChgListener* pListener = op->SetupListener();

		pListener->setParent(this);
		if (startTime > -1.0)
			pListener->setupTimeBoundaries(startTime, startTime + 4.0, 0);
		else
			pListener->setupTimeBoundaries(0, 0, timeout);

		if (!connect(pListener, SIGNAL(Completed(BaseXChgListener*)), 
			this, SLOT(onExchangeResult(BaseXChgListener*))))
				//throw std::exception("Ошибка установки операции мониторинга МКО");
				return false;

		pExt->setupListener(pListener, true);

		return pListener;
	}

}
