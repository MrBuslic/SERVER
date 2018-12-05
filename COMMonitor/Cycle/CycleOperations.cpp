#include "CycleCore.h"

#include "../Listeners/XChg.h"

#include "OKReader.h"

#include <QTimer>
#include <QTime>
#include <boost/assign.hpp>

namespace BUCycle
{
	void BaseOperation::DebugMessages(const QVariantList& msgs)
	{
		if (pExt != nullptr)
			pExt->addDebugMessages(msgs);
	}

	void BaseOperation::SetExternalInterface(ILineAccessor* ptr)
	{
		pExt  = ptr;
		if (ptr != nullptr)
		{
			connect(ptr, SIGNAL(OnboardTimeTick(int, QDateTime)), 
				this, SLOT(OnTimeTick(int, QDateTime)) CORECONNTYPE);
		}
	}

	OkOperation::OkOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent), isWaitingForTick(false)
	{	}

	bool OkOperation::Setup()
	{
		if (pExt == nullptr)
			throw CyclogramException("Call to Setup() without SetExternalInterface()");

		isWaitingForTick = true;
		return true;
	}

	QString OkOperation::Description()
	{
		return QString("Контроль ОК");
	}

	void OkOperation::ForceStop()
	{
		isWaitingForTick = false;
		emit Completed("Операция прервана");
	}

	QString OkOperation::VerifyOKNumbers()
	{
		QString missingOks;
		OKController cntrl;

		for (auto valIt = values.begin(); valIt != values.end(); ++valIt)
		{
			auto& okList = valIt->first;
			okList.erase(std::remove_if(okList.begin(), okList.end(), [&](const int val) -> bool
			{
				bool ret = !cntrl.checkOkNumValid(val);
				if (ret)
				{
					if (missingOks.isEmpty())
						missingOks = QString("%1").arg(val);
					else
						missingOks.append(QString(", %1").arg(val));
				}
				return ret;
			}), okList.end());
		}

		return missingOks;
	}

	void OkOperation::OnTimeTick(int /*tickId*/, QDateTime /*UTC*/)
	{
		if (!isWaitingForTick)
			return;

		QString okWrongVals, missingVals;
		try
		{
			missingVals = VerifyOKNumbers();
			for (auto valIt = values.begin(); valIt != values.end(); ++valIt)
			{
				QVariantList request, result;
				std::copy(valIt->first.begin(), valIt->first.end(), std::back_inserter(request));
				result = pExt->getOkValues(request);

				if (result.length() != request.length())
					throw std::logic_error("Получены не все ОКи");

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
		}
		catch (const std::exception& e)
		{
			emit Completed(QString::fromStdString(e.what()));
			return;
		}

		QString errors;
		if (!missingVals.isEmpty())
			errors.append(QString("Неверные номера сигналов ОК: %1  ").arg(missingVals));
		if (!okWrongVals.isEmpty())
			errors.append(QString("Неверные значения сигналов ОК: %1 ").arg(okWrongVals));

		if (!errors.isEmpty())
			emit Completed(errors);
		else
			emit Completed();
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
		emit Completed();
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

	BaseMkoOperation::BaseMkoOperation( QObject* parent /*= nullptr*/ )\
		: BaseOperation(parent), timeout(static_cast<double>(OP_TIMEOUT)),
		startTime(-1.0)
	{	}

	void BaseMkoOperation::SetTimeout(double tout)
	{
		timeout = tout;
	}

	void BaseMkoOperation::SetStartTime(double stime)
	{
		startTime = stime;

	}

	void BaseMkoOperation::SetEndTime(double etime)
	{
		endTime = etime;

	}

	//////////////////////////////////////////////////////////////////////////

	MkoOperation::MkoOperation( QObject* parent /*= nullptr*/ )\
		: BaseMkoOperation(parent), nCompletedListeners(0)
	{	}

	MkoOperation::~MkoOperation()
	{
		//for (auto it = operations.begin(); it != operations.end(); ++it)
		//{
		//	delete *it;
		//}
	}

	bool MkoOperation::Setup()
	{
		if (pExt == nullptr)
			throw CyclogramException("Call to Setup() without SetExternalInterface()");

		for (auto& operation : operations)
		{
			auto pListener = BuildAndSetupListener(operation.get());
			if (pListener.get() == nullptr)
				return false;

			pListeners.push_back(pListener);
		}

		return true;
	}

	void MkoOperation::onExchangeResult(BaseXChgListener* pListener)
	{
		assert(pListener != nullptr);
		pListener->disconnect();

		auto smartptr = ResolveListenerPtr(pListener);
		pExt->disableListener(smartptr);

		XChgMon::XChgState state = pListener->getCurrentState();
		if (state == XChgMon::XS_Seen)
			++nCompletedListeners;
		else
		{
			for (auto& listener : pListeners)
			{
				listener->disconnect();
				pExt->disableListener(smartptr);
				//listener->deleteLater();
			}

			emit Completed(QString("Контроль обмена: %1")\
				.arg(XChgMon::XChgStateNameResolver::getStateDescr(state)));
			return;
		}

		if (nCompletedListeners == pListeners.count())
		{
			emit Completed();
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

	void MkoOperation::ForceStop()
	{
		for (auto& listener : pListeners)
		{
			listener->disconnect();
			pExt->disableListener(listener);
			//(*it)->deleteLater();
		}
		emit Completed("Операция прервана");
	}

	std::shared_ptr<BaseXChgListener> MkoOperation::BuildAndSetupListener(MkoBaseXchg* op)
	{
		auto pListener = op->MakeAndConfigureListener();

#ifdef MULITHREADED_LISTENERS
		pListener->moveToThread(this->thread());
		pListener->setParent(this);
#endif
		if (startTime > -1.0)
			pListener->setupTimeBoundaries(startTime, endTime, 0);
		else
			pListener->setupTimeBoundaries(0, 0, timeout);

		if (!connect(pListener.get(), SIGNAL(Completed(BaseXChgListener*)), 
			this, SLOT(onExchangeResult(BaseXChgListener*)) CORECONNTYPE))
				//throw CyclogramException("Ошибка установки операции мониторинга МКО");
				return false;

		pExt->enableListener(pListener);

		return pListener;
	}

	std::shared_ptr<BaseXChgListener> MkoOperation::ResolveListenerPtr(BaseXChgListener* pListener) const
	{
		auto itr = std::find_if(pListeners.cbegin(), pListeners.cend(), [=](std::shared_ptr<BaseXChgListener> ptr){
			return (ptr.get() == pListener); // FIXME? ownerBefore?
		});

		if (itr == pListeners.cend())
			throw std::invalid_argument("Listener not found!");

		return *itr;
	}

	//////////////////////////////////////////////////////////////////////////

	ForbiddenMkoOperation::ForbiddenMkoOperation(QObject* parent)
		: BaseMkoOperation(parent), pListener(nullptr)
	{	}

	ForbiddenMkoOperation::~ForbiddenMkoOperation()
	{
	}

	QString ForbiddenMkoOperation::Description()
	{
		return QString("Контроль: ") + opDescr->Description();
	}

	void ForbiddenMkoOperation::ForceStop()
	{
		if (pListener != nullptr)
		{
			pListener->disconnect();
			pExt->disableListener(pListener);
		}
		emit Completed("Операция прервана");
	}

	bool ForbiddenMkoOperation::Setup()
	{
		pListener = opDescr->MakeAndConfigureListener();

#ifdef MULITHREADED_LISTENERS
		pListener->moveToThread(this->thread());
		pListener->setParent(this);
#endif
		pListener->setupTimeBoundaries(startTime, endTime, 0);

		if (!connect(pListener.get(), SIGNAL(Completed(BaseXChgListener*)), 
			this, SLOT(onExchangeResult(BaseXChgListener*)) CORECONNTYPE))
				return false;

		pExt->enableListener(pListener);
		return true;
	}

	void ForbiddenMkoOperation::onExchangeResult(BaseXChgListener* pXChgListener)
	{
		assert(pXChgListener == pListener.get());
		
		XChgMon::XChgState state = pListener->getCurrentState();

		pListener->disconnect();
		pExt->disableListener(pListener);

		if (state == XChgMon::XS_Seen)
			emit Completed(QString("Контроль запрещённых команд: %1")\
				.arg(XChgMon::XChgStateNameResolver::getStateDescr(state)));
		else if ((state == XChgMon::XS_NotSeen) || (state == XChgMon::XS_None))
			emit Completed();
		else
			throw CyclogramException("Unexpected exchange state!");
	}

	//////////////////////////////////////////////////////////////////////////

	OnboardTimeWaitOperation::OnboardTimeWaitOperation(QObject* parent)
		: BaseMkoOperation(parent), pListener(nullptr)
	{	}

	bool OnboardTimeWaitOperation::Setup()
	{

		SBU_Logger::Instance().write("OnboardTimeWaitOperation::Setup");

		if (startTime <= 0.0)
			return false;

		pListener = std::make_shared<DummyXChgListener>();
		pListener->setupTimeBoundaries(startTime, endTime, 0);
#ifdef MULITHREADED_LISTENERS
		pListener->moveToThread(this->thread());
		pListener->setParent(this);
#endif

		if (!connect(pListener.get(), SIGNAL(Completed(BaseXChgListener*)), 
			this, SLOT(onExchangeResult(BaseXChgListener*)) CORECONNTYPE))
			return false;

		pExt->enableListener(pListener);

		return true;
		SBU_Logger::Instance().write("OnboardTimeWaitOperation::Setup return");
	}

	void OnboardTimeWaitOperation::ForceStop()
	{
		if (pListener != nullptr)
		{
			pListener->disconnect();
			pExt->disableListener(pListener);
		}
		emit Completed("Операция прервана");
	}

	QString OnboardTimeWaitOperation::Description()
	{
		return QString("Ожидание БВ (%1-%2)")\
			.arg(QTime(0,0,0,0).addSecs(startTime).toString("hh:mm:ss"))
			.arg(QTime(0,0,0,0).addSecs(endTime).toString("hh:mm:ss"));
	}

	void OnboardTimeWaitOperation::onExchangeResult(BaseXChgListener* pXChgListener)
	{
		assert(pXChgListener == pListener.get());

		SBU_Logger::Instance().write("OnboardTimeWaitOperation::onExchangeResult");
		XChgMon::XChgState state = pListener->getCurrentState();

		pListener->disconnect();
		pExt->disableListener(pListener);

		if (state != XChgMon::XS_Seen)
		{
			SBU_Logger::Instance().write("OnboardTimeWaitOperation::onExchangeResult fail completed");
			emit Completed("Неожиданное состояние обмена (ожидание уже прошедшего отсчёта БВ?)");
			return;
		}

		SBU_Logger::Instance().write("OnboardTimeWaitOperation::onExchangeResult completed");
		emit Completed();
		//pXChgListener->deleteLater();
	}

	//////////////////////////////////////////////////////////////////////////

	DataArrayVerification::DataArrayVerification(QObject* parent)
		: BaseOperation(parent), isWaitingForTick(false)
	{	}

	bool DataArrayVerification::Setup()
	{
		isWaitingForTick = true;
		return true;
	}

	void DataArrayVerification::OnTimeTick(int /*tickId*/, QDateTime /*UTC*/)
	{
		if (!isWaitingForTick)
			return;

		QVariantList data;
		try
		{
			data = pExt->getArray(arrId);
			if (data.empty())
			{
				emit Completed("Получен пустой массив!");
				return;
			}

			QString msgs;
			bool ok = BU_Data::ArrayDescriptionsHolder::VerifyValues(arrId, data, refValues, msgs);
			if (!ok)
			{
				emit Completed(msgs);
				return;
			}
		}
		catch (const std::exception& e)
		{
			emit Completed(e.what());
			return;
		}

		emit Completed();
	}

	void DataArrayVerification::ForceStop()
	{
		isWaitingForTick = false;
		emit Completed("Операция прервана");
	}

	QString DataArrayVerification::Description()
	{
		return QString("Контроль массива %1").arg(mName);
	}

	void DataArrayVerification::SetArrayType(QString sType1)
	{
		mName = sType1;
		arrId = BU_Data::NameResolver::GetId(mName);
	}

	void DataArrayVerification::AddOption(int elemId, QString refValue)
	{
		QVariantList tmp;
		tmp << elemId << refValue;

		refValues.push_back(tmp);
	}
}
