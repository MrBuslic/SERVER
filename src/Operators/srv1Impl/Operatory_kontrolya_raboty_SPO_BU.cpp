#include "Application.h"
#include "mchi_descriptor.hpp"

#include "MonXChgStates.h"

using namespace XChgMon;

int MApplication::CIKLOGRAMMA_SBROS_BV_impl()
{
	getMonitor()->resetOnboardTimeTracker();
	return SUCCESS;
};

int MApplication::OZHIDANIE_BV_impl(QString BV, int TAJMAUT)
{
	int parsed_bv = get_bv_seconds(BV);

	Counter counter;
	counter.start("с");
	while (counter.elapsed() < TAJMAUT)
	{
		if (latest_bv * 4 > parsed_bv)
		{
			return SUCCESS;
		}
		Sleep(20);
		QApplication::processEvents();
	}
	LOG_AND_RETURN("Превышено максимальное время ожидания", LOGIC_ERROR);
}

static QVariantList stepsFromDescr(const QString& src)
{
	QVariantList ret;
	QStringList parts = src.split(",");
	for (auto it = parts.constBegin(); it != parts.constEnd(); ++it)
	{
		QString part = *it;
		if (part.contains("-"))
		{
			QStringList range = part.split("-");
			if (range.length() != 2)
				return QVariantList();

			int start = range[0].toInt();
			int end   = range[1].toInt();

			if ((start == 0) || (end == 0))
				return QVariantList();

			for (int num = start; num <= end; ++num)
				ret << num;
		}
		else
		{
			int num = part.toInt();

			if (num == 0)
				return QVariantList();

			ret << num;
		}
	}
	return ret;
}

int MApplication::CIKLOGRAMMA_KONTROL_impl(QString IMYA, QString SHAGI)
{
	QVariantList steps = stepsFromDescr(SHAGI);
	if (steps.empty())
		LOG_AND_RETURN("Неверный формат списка шагов", ARGUMENT_ERROR);

	return getMonitor()->startCyclogram(IMYA, steps) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_STOP_impl()
{
	return getMonitor()->stopCyclogram() ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_OPROS_impl()
{
	return getMonitor()->isRunningCyclogram() ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_SHAGI_OPROS_impl(QString SHAGI)
{
	QVariantList steps = stepsFromDescr(SHAGI);
	if (steps.empty())
		LOG_AND_RETURN("Неверный формат списка шагов", ARGUMENT_ERROR);

	return getMonitor()->getCyclogramStepsState(steps) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_BLOK_OPROS_impl(QVariantList SHAGI)
{
	auto mon = getMonitor();
	for (auto it = SHAGI.constBegin(); it != SHAGI.constEnd(); ++it)
	{
		if (it->type() != QVariant::String)
			LOG_AND_RETURN("Элементы списка блоков должны быть строками!", ARGUMENT_ERROR);

		if (!mon->getCyclogramDeviceState(it->toString()))
			return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::CIKLOGRAMMA_SOOBSHHENIYA_impl()
{
	QVariantList msgs;
	bool ok = getMonitor()->getCyclogramResult(msgs);
	/*for (auto it = msgs.begin(); it != msgs.end(); ++it)
	{
		toProtocol((*it).toString());
	}*/
	return ok ? SUCCESS : LOGIC_ERROR;
}

static QString CheckMkoMsgDescr(const QVariantList& data)
{
	for (auto messageIt = data.begin(); messageIt != data.end(); ++messageIt)
	{
		if (messageIt->type() != QVariant::List)
			return "Аргумент не является списком!";

		QVariantList rawMessageMatchData = messageIt->toList();

		for (auto dataIt = rawMessageMatchData.begin(); dataIt != rawMessageMatchData.end(); ++dataIt)
		{
			if (dataIt->type() != QVariant::List)
				return "Элемент корневого списка не является списком!";

			QVariantList rawWordMatchData = dataIt->toList();
			switch (rawWordMatchData.size())
			{
			case 4:
				if (rawWordMatchData.at(3).type() != QVariant::Int)
					return "Элемент №4 в описании СД не является целым числом";
			case 3:
				if (rawWordMatchData.at(2).type() != QVariant::Int)
					return "Элемент №3 в описании СД не является целым числом";
			case 2:
				if (rawWordMatchData.at(1).type() != QVariant::Int)
					return "Элемент №2 в описании СД не является целым числом";
				if (rawWordMatchData.at(0).type() != QVariant::Int)
					return "Элемент №1 в описании СД не является целым числом";
				break;
			default:
				throw std::invalid_argument("Неверное описание слова данных");
			}
		}
	}
	
	return "";
}

int MApplication::USTANOVIT_NPK_MKO_impl(int& ID, int LINIYA, 
	int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, 
	int DLIT, QVariantList MASS1)
{
	static const int SWD_VALID_ZEROFLAGS = 0x0FFF0000; // из монитора
	
	return USTANOVIT_NPK_MKO_OS_impl(ID, LINIYA, ADR, PADR, NAPR,
		BV_NACHALO, BV_KONEC, DLIT, MASS1, SWD_VALID_ZEROFLAGS);
}

int MApplication::USTANOVIT_NPK_MKO_OS_impl(int& ID, int LINIYA, 
	int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, 
	int DLIT, QVariantList MASS1, int OS)
{
	QString err = CheckMkoMsgDescr(MASS1);
	if (!err.isEmpty())
	{
		LOG_AND_RETURN(QString("Неверный формат массива слов: %1").arg(err), 
			ARGUMENT_ERROR);
	}

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	ID = -1;
	mon->setupMkoXChgWatch(LINIYA, ADR, PADR,
		get_bv_seconds_double(BV_NACHALO), get_bv_seconds_double(BV_KONEC), 
		static_cast<double>(DLIT), MASS1, NAPR, OS, ID);

	if (ID == -1)
	{
		LOG_AND_RETURN("Ошибка монитора МКО при установке НПК", ARGUMENT_ERROR);
	}

	toProtocol(QString("Идентификатор операции контроля: %1").arg(ID));
	return SUCCESS;
}

int MApplication::SNYAT_NPK_MKO_impl(int ID)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool res;
	int state; 
	mon->terminateMkoXChgWatch(ID, res, state);

	XChgState xs_state = static_cast<XChgState>(state);
	toProtocol(QString("Состояние обмена %1 на момент снятия контроля: %2")\
		.arg(ID).arg(XChgStateNameResolver::getStateDescr(xs_state)));

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::DA_NPK_MKO_impl(int ID)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int state;

	mon->getXChgState(ID, state);

	XChgState xs_state = static_cast<XChgState>(state);
	toProtocol(QString("Состояние обмена %1: %2")\
		.arg(ID).arg(XChgStateNameResolver::getStateDescr(xs_state)));

	return (xs_state == XS_Seen) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::NET_NPK_MKO_impl(int ID)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int state;

	mon->getXChgState(ID, state);

	XChgState xs_state = static_cast<XChgState>(state);
	toProtocol(QString("Состояние обмена %1: %2")\
		.arg(ID).arg(XChgStateNameResolver::getStateDescr(xs_state)));

	return ((xs_state == XS_NotSeen) || (xs_state == XS_None)) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::POLUCHIT_SD_NPK_MKO_impl(int ID, QVariant& DANNYE)
{
	//OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	//commonLib::MonAppl* mon = omni.get_Monitor();
	toProtocol("Оператор устарел. Для получения слов данных выполните оператор ПОЛУЧИТЬ_ВСЕ_СД_НПК_МКО");
	return NOT_IMPLEMENTED;
}


int MApplication::POLUCHIT_VSE_SD_NPK_MKO_impl(int ID, QVariantList& DANNYE)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool res;

	DANNYE.clear();

	mon->getMkoXChgMatchedMessages(ID, res, DANNYE);
	return res ? SUCCESS : LOGIC_ERROR;
}