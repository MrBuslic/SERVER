#pragma warning (push, 0)
#include "MBASEModule.h"
#include <QTextCodec>
#pragma warning (pop)

bool MBASEModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[max_buf_size];

	ViInt16 test_res;
	ViStatus self_status = unmbase_self_test((**this)->handler, &test_res, tmp_str);
	err_msg = device;
	if(self_status)
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}
	err_msg += ": протестирован успешно";
	(**this)->tested = true;
	return true;
}

void MBASEModule::RenewDevices()
{
	SearchDevices<MBASEModuleDevice>("НМ", UNMBASE_MODEL_CODE);
	SearchDevices<MBASEModuleDevice>("НМ-АРМ", UNMBASE_MODEL_ARMVXI);
	SearchDevices<MBASEModuleDevice>("НМУ", UNMBASEU_MODEL_CODE);
//#ifdef YOTA
//	AddDevice<MBASEModuleDevice>("YOTA", "USB0::0x19BB::0x1004::12001::0::INSTR");
//#endif
}

MBASEModuleDevice::MBASEModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	mezonines.clear();
	init();
	for (ViInt16 i = 1; i<= MAX_MEZONINS; i++)
	{
		ViInt16 model_type;
		ViInt16 present;
		int stat = unmbase_m_type_q (handler, i, &present, &model_type);
		if (!stat && present)
			mezonines[model_type & 0x0FFF].push_back(i);
	}
}

void MBASEModuleDevice::init()
{
	int err = unmbase_init(get_rsrc_addr(), 1, 1, &handler);
	if(err&_VI_ERROR)
		throw MBASE_Err(QString("модуль Носитель Мезонинов: инициализация завершилась с ошибкой %1").arg(err, 10, 16).toLocal8Bit(), err);
}

void MBASEModuleDevice::deinit()
{
	for (MEZONINE_POINTERS::iterator itr = mez_pointers.begin(); itr != mez_pointers.end(); itr++)
		itr->get()->deinit();
	unmbase_close(handler);
}

void MBASEModuleDevice::init_mez()
{
	init();
	for (MEZONINE_POINTERS::iterator itr = mez_pointers.begin(); itr != mez_pointers.end(); itr++)
	{
		itr->get()->init();
		itr->get()->set_host(handler, get_rsrc_addr());
	}
}
