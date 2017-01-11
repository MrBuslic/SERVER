#include "KP50Module.h"

#pragma warning (push, 0) 
#include <unkp50.h>
#include <QTextCodec>
#pragma warning (pop) 

bool KP50Module::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[256];
	ViInt16 test_res;
	ViStatus self_status = unkp50_self_test((**this)->handler, &test_res, tmp_str);

	if (test_res == 0)
	{
		err_msg = device+": протестирован успешно";
		status["БКУПИ"] = "ВЫКЛЮЧЕНО";
		(**this)->tested = true;
		return true;
	}
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	err_msg = QString("%1: Ошибка тестирования: %2").arg(device).arg(codec->toUnicode(tmp_str));
	return false;
}

/**
 * \return true - если хотя бы один параметр канала после проверки вернул true
 */
template <class StatusFormer, class Comp>
bool KP50Module::checker(KP50_CHANNELS chan, Comp comp)
{
	bool res = false;

	KP50_CHANNELS start = chan;
	KP50_CHANNELS end = KPLAST;
	
	if(chan != KPALL_CHANNELS)
		end = ++chan;

	int i = 0;
	bool s[KPLAST - 1];

	QString msg = "";
	for (; start != end; ++start, ++i)
	{
		res |= s[i] = comp.check(start);
		msg += StatusFormer().status(start, s[i]);
	}
	
	sts.push_back(msg);

	return res;
}

bool KP50Module::check_I_on_channel(KP50_CHANNELS chan)
{
	return checker<I_Status>(chan, I_Comp(**this));
}

bool KP50Module::check_Uin_on_channel(KP50_CHANNELS chan, double MIN, double MAX)
{
	return checker<UI_Status>(chan, UI_Comp(**this, MIN, MAX, &KP50ModuleDevice::get_uin));
}

bool KP50Module::check_Uout_on_channel(KP50_CHANNELS chan, double MIN, double MAX)
{
	return checker<UI_Status>(chan, UI_Comp(**this, MIN, MAX, &KP50ModuleDevice::get_uout));
}

QString KP50Module::getStatus()
{
	QString msg = "";
	for(QStringList::const_iterator itr = sts.begin(); itr != sts.end(); ++itr)
		msg += *itr;
	
	DropStatus();

	return msg;
}

void KP50Module::DropStatus()
{
	sts.clear();
}

KP50Module::KP50Module()
{
	RenewDevices();
}

void KP50Module::RenewDevices()
{
	SearchDevices<KP50ModuleDevice>("КП100-30", UNKP100_MODEL_CODE);
}