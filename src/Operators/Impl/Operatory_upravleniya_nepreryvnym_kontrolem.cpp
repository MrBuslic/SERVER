#include "application.h"

int MApplication::VKLYUCHIT_CIKLICHESKIJ_OPROS_impl(QString IMYA)
{
	return NOT_IMPLEMENTED;
}
int MApplication::VYKLYUCHIT_CIKLICHESKIJ_OPROS_impl(QString IMYA)
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_NPK_AI_impl(QVariantList UN1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::SNYAT_NPK_AI_impl(QVariantList UN1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_NPK_PR_impl(QVariantList N1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::SNYAT_NPK_PR_impl(QVariantList N1)
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_NPK_MOSHH_impl(int N, QString PR)
{
	npk_power_thread.reset();
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Sorensen XTR 40-21");
	npk_power_thread = boost::shared_ptr<NPK_Power_Thread>(new NPK_Power_Thread(*ps_handler));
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
int MApplication::USTANOVIT_NPK_OK_impl(QVariantList N1)
{
	//Выставляем два неблокирующих Listener на 4 и 5й подадреса
	OMNIBUSModule& omni	= getModuleReference<OMNIBUSModule>();
	omni.WatchForOKs(N1);
	//Передаем директиву 2 с параметрами ТТПО
	
	for(unsigned short i = 0; i < 9; ++i)
		omni.SendDir(QVariantList() << 0x02 << (0x8000 | i), QVariantList(), 3000);

	return SUCCESS;
}
int MApplication::SNYAT_NPK_OK_impl(QVariantList N1)
{
	OMNIBUSModule& omni	= getModuleReference<OMNIBUSModule>();
	omni.ResetOKsWatch();
	if(N1.empty())
	{
		for(unsigned short i = 0; i < 9; ++i)
			omni.SendDir(QVariantList() << 0x02 << i, QVariantList(), 3000);
	}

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
