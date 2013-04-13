#include "application.h"
#include "OMNIBUSModule.h"
#include "OKReader.h"
#include <exception>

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
int MApplication::USTANOVIT_NPK_AI_impl(QVariantList UN1)
{
	ADSModule& ads = getModuleReference<ADSModule>();
	connect(&ads, SIGNAL(AIchanged()), this, SLOT(SetAIError()));
	ads.switch_to_device(1);
	(*ads)->startNPKControl();
	ads.switch_to_device(2);
	(*ads)->startNPKControl();

	return SUCCESS;
}
int MApplication::SNYAT_NPK_AI_impl(QVariantList UN1)
{
	ADSModule& ads = getModuleReference<ADSModule>();
	ads.switch_to_device(1);
	(*ads)->stopNPKControl();
	ads.switch_to_device(2);
	(*ads)->stopNPKControl();
	return SUCCESS;
}

int MApplication::USTANOVIT_NPK_MOSHH_impl(int N, QString PR)
{
	npk_power_thread.reset();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Sorensen XTR 40-21");
	npk_power_thread = boost::shared_ptr<NPK_Power_Thread>(new NPK_Power_Thread(*ps_handler));
	connect(npk_power_thread.get(), SIGNAL(overPower()), this, SLOT(SetOverPowerError()));
	npk_power_thread->setMaxPower(N);
	npk_power_thread->start();
	return SUCCESS;
}
int MApplication::SNYAT_NPK_MOSHH_impl()
{
	if (npk_power_thread != boost::shared_ptr<NPK_Power_Thread>())
	{
		npk_power_thread->stopThread();
		npk_power_thread.reset();
	}
	else
		LOG_AND_RETURN("Непрерывный контроль мощности не установлен", LOGIC_ERROR);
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
