#include "application.h"
#include "OMNIBUSModule.h"
#include "OKReader.h"
#include <exception>

static bool VALIDATE_MCA_CMD_NPK_CFG(const QVariantList& values)
{
	for (auto it = values.constBegin(); it != values.constEnd(); ++it)
	{
		if (it->type() != QMetaType::QVariantList)
			return false;

		QVariantList elem = it->toList();
		if (elem.length() != 2)
			return false;

		if (elem.at(0).type() != QMetaType::Int)
			return false;

		if (elem.at(1).type() != QMetaType::QVariantList)
			return false;

		QVariantList elemVals = elem.at(1).toList();
		for (auto it2 = elemVals.constBegin(); it2 != elemVals.constEnd(); ++it2)
		{
			if (it2->type() != QMetaType::Int)
				return false;
		}
	}
	return true;
}

static bool VALIDATE_MCA_OK_NPK_CFG(const QVariantList& values)
{
	for (auto it = values.constBegin(); it != values.constEnd(); ++it)
	{
		if (it->type() != QMetaType::QVariantList)
			return false;

		QVariantList elem = it->toList();
		if (elem.length() != 2)
			return false;

		if (elem.at(0).type() != QMetaType::Int)
			return false;

		if (elem.at(1).type() != QMetaType::Int)
			return false;
	}
	return true;
}

int MApplication::USTANOVIT_NPK_KOMAND_impl(QVariantList NOM1_ZNACH1)
{
	if (!VALIDATE_MCA_CMD_NPK_CFG(NOM1_ZNACH1))
		LOG_AND_RETURN("Неверный формат аргументов", ARGUMENT_ERROR);

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool ret;
	mon->configMCANPK(NOM1_ZNACH1, QVariantList(), ret);

	return ret ? SUCCESS : LOGIC_ERROR;
}

int MApplication::SNYAT_NPK_KOMAND_impl(QVariantList NOM1_ZNACH1)
{
	if (!VALIDATE_MCA_CMD_NPK_CFG(NOM1_ZNACH1))
		LOG_AND_RETURN("Неверный формат аргументов", ARGUMENT_ERROR);

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool ret;
	if (NOM1_ZNACH1.empty())
		mon->configMCANPK(QVariantList(), QVariantList() << QVariant(), ret);
	else
		mon->configMCANPK(QVariantList(), NOM1_ZNACH1, ret);

	return ret ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_NPK_OK_MON_impl(QVariantList NOM1_ZNACH1)
{
	if (!VALIDATE_MCA_OK_NPK_CFG(NOM1_ZNACH1))
		LOG_AND_RETURN("Неверный формат аргументов", ARGUMENT_ERROR);
	
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool ret;

	mon->reconfigMCAOkNPK(NOM1_ZNACH1, QVariantList(), ret);

	return ret ? SUCCESS : LOGIC_ERROR;
}

int MApplication::SNYAT_NPK_OK_MON_impl(QVariantList NOM1_ZNACH1)
{
	if (!VALIDATE_MCA_OK_NPK_CFG(NOM1_ZNACH1))
		LOG_AND_RETURN("Неверный формат аргументов", ARGUMENT_ERROR);

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool ret;
	if (NOM1_ZNACH1.empty())
		mon->reconfigMCAOkNPK(QVariantList(), QVariantList() << QVariant(), ret);
	else
		mon->reconfigMCAOkNPK(QVariantList(), NOM1_ZNACH1, ret);

	return ret ? SUCCESS : LOGIC_ERROR;
}

int MApplication::VKLYUCHIT_CIKLICHESKIJ_OPROS_impl(QString IMYA)
{
	//OMNIBUSModule::RemoveMKOControl rmk(getModuleReference<OMNIBUSModule>()); - не так
	IMYA = IMYA.replace("_", "-");
	OMNIBUSModule& omni	= getModuleReference<OMNIBUSModule>();
	auto device_num = OKController::dev_names.find(IMYA);
	if(device_num == OKController::dev_names.end())
		throw std::exception((QString("Не найдено описание устройства %1").arg(IMYA)).toLocal8Bit());
	//Передаем директиву 2 с параметрами ТТПО
	omni.SendDir(QVariantList() << 0x02 << (0x8000 | device_num->second), QVariantList(), 3000);
	omni.stop_command_control();
	
	return SUCCESS;
}
int MApplication::VYKLYUCHIT_CIKLICHESKIJ_OPROS_impl(QString IMYA)
{
	IMYA = IMYA.replace("_", "-");
	OMNIBUSModule& omni	= getModuleReference<OMNIBUSModule>();
	omni.start_command_control();
	
	auto device_num = OKController::dev_names.find(IMYA);
	if(device_num == OKController::dev_names.end())
		throw std::exception((QString("Не найдено описание устройства %1").arg(IMYA)).toLocal8Bit());
	//Передаем директиву 2 с параметрами ТТПО
	omni.SendDir(QVariantList() << 0x02 << device_num->second, QVariantList(), 3000);

	return SUCCESS;
}

void prepare_devs_nums(const QList<int>& ok_nums, std::set<int>* devs)
{
	for(auto nums = ok_nums.begin(); nums != ok_nums.end(); ++nums)
	{
		auto device_num = OKController::ok_devs.find(*nums);
		if(device_num != OKController::ok_devs.end())
			devs->insert(device_num->second);
	}
}

int MApplication::USTANOVIT_NPK_OK_impl(QVariantList N1)
{
	//Выставляем два неблокирующих Listener на 4 и 5й подадреса
	OMNIBUSModule& omni	= getModuleReference<OMNIBUSModule>();
	omni.WatchForOKs(N1);
	std::transform(N1.begin(), N1.end(), std::back_inserter(oks_on_npk), [](const QVariant& val)
	{
		return val.toInt();
	});

	std::set<int> devs;
	prepare_devs_nums(oks_on_npk, &devs);
	//Передаем директиву 2 с параметрами ТТПО
	std::for_each(devs.begin(), devs.end(), [&omni](int device_num)
	{
		omni.SendDir(QVariantList() << 0x02 << (0x8000 | device_num), QVariantList(), 3000);
	});
	omni.stop_command_control();
	return SUCCESS;
}
int MApplication::SNYAT_NPK_OK_impl(QVariantList N1)
{
	OMNIBUSModule& omni	= getModuleReference<OMNIBUSModule>();
	omni.ResetOKsWatch();
	
	QList<int> oks_left;
	std::set_difference(oks_on_npk.begin(), oks_on_npk.end(), N1.begin(), N1.end(), std::back_inserter(oks_left), [](const QVariant& val1, const QVariant& val2)
	{
		return val1.toInt() < val2.toInt();
	});
	oks_on_npk = oks_left;
	std::set<int> devs;
	prepare_devs_nums(oks_left, &devs);

	//Передаем директиву 2 с параметрами ТТПО
	std::for_each(devs.begin(), devs.end(), [&omni](int device_num)
	{
		omni.SendDir(QVariantList() << 0x02 << device_num, QVariantList(), 3000);
	});

	omni.start_command_control();

	return SUCCESS;
}

int MApplication::USTANOVIT_NPK_CBK_impl()
{
	return NOT_IMPLEMENTED;
}
int MApplication::SNYAT_NPK_CBK_impl()
{
	return NOT_IMPLEMENTED;
}

//Пока заблокированы
int MApplication::USTANOVIT_NPK_PR_impl(QVariantList N1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::SNYAT_NPK_PR_impl(QVariantList N1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_NPK_ZAMYK_impl()
{
	return NOT_IMPLEMENTED;
}
int MApplication::SNYAT_NPK_ZAMYK_impl()
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_NPK_MKO1_impl(QVariantList ADR1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::SNYAT_NPK_MKO1_impl(QVariantList ADR1)
{
	return NOT_IMPLEMENTED;
}
