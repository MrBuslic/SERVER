#include "OLSModule.h"
#include "MBK02Module.h"
#pragma warning (push, 0)
#include <QTextCodec>
#include <QApplication>
#include <unols.h>
#pragma warning (pop)

bool OLSModuleDevice::sent = false;
bool OLSModuleDevice::received = false;

Chan_group::Chan_group(int _start_chan, int _stop_chan, int n_max, bool _pos) : chan_mask(new VERY_LONG[n_max]), chan_data(new VERY_LONG[n_max]),
	start_chan(_start_chan), end_chan(_stop_chan), max_periods(n_max), cur_periods(n_max), pos(_pos)
{
	mask = form_mask(start_chan, end_chan);
	std::fill(chan_mask.get(), chan_mask.get()+max_periods, mask);
	std::fill(chan_data.get(), chan_data.get()+max_periods, pos?0:mask);
}

void _VI_FUNCH myOLSCallback(ViSession  vi, ViUInt16 stateKR, ViUInt16 stateKF, ViUInt16 stateERR) {
	if (stateKF & 0xF)
		OLSModuleDevice::sent = true;
	if (stateKR & 0xF)
		OLSModuleDevice::received = true;
}

void OLSModuleDevice::stop_reg() {
	unols_stop(handler, REGISTER);
}

void _VI_FUNCH myOLSCallback_MBK(ViSession  vi, ViUInt16 stateKR, ViUInt16 stateKF, ViUInt16 stateERR) {
	if (stateKF & 0xF) {
		OLSModuleDevice::sent = true;
		(*SMBK02Module::Instance())->ols()->stop_reg();
	}
	if (stateKR & 0xF)
		OLSModuleDevice::received = true;
}

void Chan_group::set_mask(VERY_LONG _mask, int n) {
	if (n == -1)
		std::fill(chan_mask.get(), chan_mask.get()+max_periods, _mask);
	else {
		assert(n < max_periods);
		chan_mask[n] = _mask;
	}
}

VERY_LONG Chan_group::form_mask(int _start_chan, int _end_chan) {
	return ((1i64 << (_end_chan+1)) - 1) - ((1i64 << _start_chan)-1);
}

bool OLSModule::selfTest(const QString& device) {
	if(!switchDevice(device))
		return false;

	char tmp_str[OLSModuleDevice::max_buf_size];
	ViInt16 test_res;
	err_msg = device;
	if(unols_self_test((**this)->handler, &test_res, tmp_str)) {
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg += ": протестирован успешно";

	int stat = unols_reset((**this)->handler);

	if (stat)
		(**this)->format_message("Ошибка сброса: ", stat);

	switch ((**this)->mode) {
	case MODES::KPRD: {
			(**this)->kprd_init((**this)->freq);
			break;
		}
	case MODES::KPRM: {
			(**this)->kprm_init((**this)->freq);
			break;
		}
	case MODES::GSCH: {
			(**this)->gsch_init();
			break;
		}
	case MODES::MBK: {
			(**this)->mbk02_init((**this)->freq);
			break;
		}
	};

	(**this)->tested = true;
	return true;
}

void OLSModuleDevice::format_message(const char* msg, int err_code) const {
	char tmp[max_buf_size];
	unols_error_message (handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	if ( (err_code & _VI_ERROR) != 0 )
		throw OLS_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
	else
		ErrorLog::Instance().writeln((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str());
}

void OLSModuleDevice::throw_error(int stat) {
	if (stat) {
		switch (mode) {
		case MODES::KPRD: {
				format_message("Ошибка ОЛС КПРД 0x%X (%s)", stat);
				break;
			}
		case MODES::KPRM: {
				format_message("Ошибка ОЛС КПРМ 0x%X (%s)", stat);
				break;
			}
		case MODES::GSCH: {
				format_message("Ошибка ОЛС ГСЧ 0x%X (%s)", stat);
				break;
			}
		case MODES::MBK: {
				format_message("Ошибка ОЛС МБК 0x%X (%s)", stat);
				break;
			}
		};	
	}
}

//Ожидание готовности устройства формирования к запуску
void OLSModuleDevice::wait_ready() {
	int n =0;
	while (1) {
		ViUInt16 flag;
		int stat = unols_status_Q(handler, GENERATOR, &flag, NULL, NULL);
		throw_error(stat);
		if (flag == UNOLS_WAIT)
			return;
		n++;
		if (n>50)
			throw std::exception("Данные не были подготовлены");
		Sleep(20);
	}
}

//Ожидание готовности устройства регистрации к запуску
void OLSModuleDevice::wait_ready_reg() {
	int n =0;
	while (1) {
		ViUInt16 flag;
		int stat = unols_status_Q(handler, REGISTER, &flag, NULL, NULL);
		throw_error(stat);
		if (flag == UNOLS_WAIT)
			return;
		n++;
		if (n>50)
			throw std::exception("Данные не были подготовлены");
		Sleep(20);
	}
}

void OLSModuleDevice::wait_sended(int _cycles) {
	int n =0;
	while (1) {
		QApplication::processEvents();
		if (sent) {
			if (mode == MBK) {
				int stat = unols_stop(handler, REGISTER);
				throw_error(stat);
			}
			return;
		}
		n++;
		if (n>(250*_cycles))
			throw std::exception("Данные не были отправлены");
		Sleep(20);
	}
}

void OLSModuleDevice::wait_received(int count) {
	int n =0;
	while (1) {
		QApplication::processEvents();
		if (received)
			return;
		n++;
		if (n>(count*1.1))
			throw std::exception("Данные не были получены");
		Sleep(30);
	}
}

void OLSModuleDevice::set_channels(const Chan_group& chan_group, bool mask_flag, int _cycles) {
	int stat;
	//Получаем число периодов формирования
	ViUInt32 periods_form[1];
	int tmp_periods = chan_group.get_periods();
	periods_form[0] = tmp_periods;
	//Задаем число циклов формирования
	ViUInt32 cycles_form[1]={_cycles};
	//Задаем маску по умолчанию
	boost::shared_array<VERY_LONG> tmp_mask(new VERY_LONG[tmp_periods]);
	std::fill(tmp_mask.get(), tmp_mask.get()+tmp_periods, mask);
	//Выводим отладочную информацию
	ErrorLog::Instance().writeln("=============================================================");
	ErrorLog::Instance().writeln("ols output");
	ErrorLog::Instance().writeln(QString("%1 periods").arg(tmp_periods));
	SSignalClass::Instance().toLog(QString("%1 периодов записано в ОЛС").arg(tmp_periods));
	if (tmp_periods < 100) {
		SSignalClass::Instance().toLog("=======================Передано========================");
		for (int i =0 ; i< tmp_periods; i++)
			SSignalClass::Instance().toLog(QString("данные 0x%1 маска 0x%2").arg(chan_group.get_data()[i], 32, 16, QChar('0')).arg(mask_flag?(chan_group.get_mask()[i]):(tmp_mask.get()[i]), 32, 16, QChar('0')));
		SSignalClass::Instance().toLog("=============================================================");
	}
	if (tmp_periods < 100)
		for (int i =0 ; i< tmp_periods; i++)
			ErrorLog::Instance().writeln(QString::number(chan_group.get_data()[i], 16) +(mask_flag?(" " +QString::number(chan_group.get_mask()[i], 16)):""));

	ErrorLog::Instance().writeln("=============================================================");
	//Для формирования задаем число пакетов (1), число периодов и число циклов
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);
	throw_error(stat);
	//Записываем данные для формирования и маску
	stat = unols_write_dataKF(handler, tmp_periods, 0, (void*)(chan_group.get_data()), (void*)(mask_flag?chan_group.get_mask():tmp_mask.get()));
	throw_error(stat);
	//Задаем режим формирования: однократный, бесконечный/непрерывный отключен, пошаговый отключен
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0);
	throw_error(stat);
	//Предварительный запуск устройства формирования
	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	//Ждем готовности устройства формирования к запуску
	wait_ready();
	sent = false;

	//Если обмен с МБК02
	if (mode == MBK) {
		//Задаем число периодов для регистарации
		ViUInt32 periods_reg;
		int tmp_periods = chan_group.get_periods();
		periods_reg = 100;
		//Задаем число циклов для регистрации
		ViUInt32 cycles_reg = 1;
		//Задаем число пакетов(1), периодов и циклов для регистрации
		stat = unols_config_mode(handler, REGISTER, 1, &periods_reg, &cycles_reg);//форм 100пакетов 1период 1цикл
		throw_error(stat);
		//Предварительный запуск устройства регистрации
		stat = unols_trigger(handler, REGISTER); //подготовка
		throw_error(stat);
		//Ждем готовности устройства регистрации к запуску
		wait_ready_reg();
		//Запуск формирования сигналов (и регистрации для синхронного режима)
		stat = unols_trigger_imm(handler, REGISTER); //запуск
		throw_error(stat);
		//Если обмен с любым другим блоком
	} else {
		//Запуск формирования сигналов (и регистрации для синхронного режима)
		stat = unols_trigger_imm(handler, GENERATOR); //запуск
		throw_error(stat);
	}

	//Ожидаем завершения формирования сигналов
	wait_sended(_cycles);
}

/*void OLSModuleDevice::set_channels(const Chan_group& chan_group, bool mask_flag, int _cycles) {
	int stat;

	ViUInt32 periods_form[1];
	int tmp_periods = chan_group.get_periods();
	periods_form[0] = tmp_periods;
	ViUInt32 cycles_form[1] = { _cycles };
	boost::shared_array<VERY_LONG> tmp_mask(new VERY_LONG[tmp_periods]);
	std::fill(tmp_mask.get(), tmp_mask.get() + tmp_periods, mask);
	ErrorLog::Instance().writeln("=============================================================");
	ErrorLog::Instance().writeln("ols output");
	ErrorLog::Instance().writeln(QString("%1 periods").arg(tmp_periods));
	SSignalClass::Instance().toLog(QString("%1 периодов записано в ОЛС").arg(tmp_periods));
	if (tmp_periods < 100) {
		SSignalClass::Instance().toLog("=======================Передано========================");
		for (int i = 0; i< tmp_periods; i++)
			SSignalClass::Instance().toLog(QString("данные 0x%1 маска 0x%2").arg(chan_group.get_data()[i], 32, 16, QChar('0')).arg(mask_flag ? (chan_group.get_mask()[i]) : (tmp_mask.get()[i]), 32, 16, QChar('0')));
		SSignalClass::Instance().toLog("=============================================================");
	}
	if (tmp_periods < 100)
		for (int i = 0; i< tmp_periods; i++)
			ErrorLog::Instance().writeln(QString::number(chan_group.get_data()[i], 16) + (mask_flag ? (" " + QString::number(chan_group.get_mask()[i], 16)) : ""));

	ErrorLog::Instance().writeln("=============================================================");
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);
	stat = unols_write_dataKF(handler, tmp_periods, 0, (void*)(chan_group.get_data()), (void*)(mask_flag ? chan_group.get_mask() : tmp_mask.get()));//формирование tmp_periods периодов без смещения
	throw_error(stat);
	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); //формирование однократный НЕбесконечный
	throw_error(stat);

	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	wait_ready();
	sent = false;

	if (mode == MBK) {
		ViUInt32 periods_reg;
		int tmp_periods = chan_group.get_periods();
		periods_reg = 100000;
		ViUInt32 cycles_reg = 1;

		stat = unols_config_mode(handler, REGISTER, 1, &periods_reg, &cycles_reg);//форм 100пакетов 1период 1цикл
		throw_error(stat);

		stat = unols_set_mode(handler, REGISTER, 1, 0, 0); //формирование однократный НЕбесконечный
		throw_error(stat);

		stat = unols_trigger(handler, REGISTER); //подготовка
		throw_error(stat);

		wait_ready_reg();
	}

	if (mode == MBK) {
		stat = unols_trigger_imm(handler, REGISTER); //запуск
		throw_error(stat);
	}
	stat = unols_trigger_imm(handler, GENERATOR); //запуск
	throw_error(stat);

	wait_sended(_cycles);
}*/

void OLSModuleDevice::set_channel(int _chan, int _value) {
	Chan_group chan_group(_chan, _chan, 1, true);
	chan_group.set_channels(QList<int>() << _value);

	set_channels(chan_group);
}

void OLSModuleDevice::kprm_init(float _freq) {
	kprd_init(_freq);
	mode = KPRM;
}

void OLSModuleDevice::kprd_init(float _freq) {
	int stat;
	freq = _freq;
	mode = KPRD;
	set_ols_freq(_freq);

	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); // оба программный
	throw_error(stat);

	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); //оба не код
	throw_error(stat);

	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); //формирование однократный +бесконечный
	throw_error(stat);

	ViUInt32 reg_mask[2] = {0x00000000,0x00000000};
	ViUInt32 form_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	stat = unols_config_channel(handler, REGISTER, reg_mask, form_mask,0);//регистрация ... после форм-я - тек сост
	throw_error(stat);

	stat = unols_config_channel(handler, GENERATOR, form_mask, form_mask,0);//формирование ... после форм-я - тек сост
	throw_error(stat);

	ViReal64 u[4] = {5.0,5.0,5.0,5.0};
	stat = unols_config_Uout(handler,u);
	throw_error(stat);

	ViUInt32 periods_form[1]={1};
	ViUInt32 cycles_form[1]={1};
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);

	form_sost tmp_sost;
	tmp_sost.data[0] = 0x00000000;
	tmp_sost.data[1] = 0x00000000;

	tmp_sost.mask[0] = 0xFFFFFFFF;
	tmp_sost.mask[1] = 0xFFFFFFFF;
	stat = unols_write_dataKF(handler, 1, 0, (void*)(&tmp_sost.data), (void*)(&tmp_sost.mask));//формирование 1период без смещения
	throw_error(stat);
	
	stat = unols_trigger(handler, GENERATOR); //подготовка
	throw_error(stat);
	wait_ready();
	stat = unols_trigger_imm(handler, GENERATOR); //запуск
	throw_error(stat);
}

void OLSModuleDevice::gsch_init() {
	mode = GSCH;
	int stat = unols_synhro_gener(handler, REGISTER, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_1, ( (int)(((5*1e-6/*200кГц*/)-UNOLS_T1_MIN)/UNOLS_T1_STEP) )*UNOLS_T1_STEP + UNOLS_T1_MIN); //регистрация внешний фронт авто ...
	throw_error(stat);

	set_ols_freq(50*1e-6f);

	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0); // оба программный
	throw_error(stat);

	stat = unols_synhro_stop(handler, REGISTER|GENERATOR, 0); //оба не код
	throw_error(stat);
	//stat = unols_set_mode(handler, 1, 1, 1, 0); //регистрация однократный +бесконечный

	stat = unols_set_mode(handler, GENERATOR, 1, 0, 0); //формирование однократный 
	throw_error(stat);

	ViUInt32 reg_mask[2] = {0x000000FF,0x00000000};
	ViUInt32 form_mask[2] = {0xFFFFFFFC,0xFFFFFFFF};
	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF};
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask,0);//регистрация ... после форм-я - тек сост
	throw_error(stat);

	stat = unols_config_channel(handler, GENERATOR, form_mask, both_mask,0);//формирование ... после форм-я - тек сост
	throw_error(stat);

	ViReal64 u[4] = {5.0,5.0,5.0,5.0};
	stat = unols_config_Uout(handler,u);
	throw_error(stat);

	ViUInt32 periods_form[1]={1};
	ViUInt32 cycles_form[1]={1};
	stat = unols_config_mode(handler, GENERATOR, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);
	stat = unols_config_handler(handler, &myOLSCallback, 0x1F, 0xF, 3);
	throw_error(stat);
}

//Инициализация ОЛС для работы с МБК02
void OLSModuleDevice::mbk02_init(float _freq) {
	SSignalClass::Instance().toProtocol(QString("Частота заданная извне %1").arg(_freq));
	//Установка частоты работы формирования и регистрации ОЛС
	int stat = unols_synhro_gener(handler, REGISTER|GENERATOR, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_AUTO, 1.25e-6); //регистрация внешний фронт авто ...
	SSignalClass::Instance().toProtocol(QString("Установленная частота %1").arg(1.25e-6));
	throw_error(stat);

	freq = _freq;
	mode = MBK;
//	set_ols_freq(_freq);

	//Устанавливаем программный запуск
	stat = unols_synhro_trigger(handler, REGISTER|GENERATOR, 0);
	throw_error(stat);

	//Устанавливаем программный останов
	stat = unols_synhro_stop(handler, REGISTER | GENERATOR, 0); //оба не код
	throw_error(stat);

	//Синхронная работа чтения и записи
	stat = unols_set_synhro_mode(handler, UNOLS_MODE_SYNCH);
	throw_error(stat);

	//Установка режима работы ОЛС: однократный, непрерывный/бесконечный отключен, пошаговый отключен
	stat = unols_set_mode(handler, REGISTER|GENERATOR, 1, 0, 0);
	throw_error(stat);

	//Настройка состояния каналов
	ViUInt32 reg_mask[2] = {0x0FFFFFFF,0x0FFFFFFF}; //Задаем каналы регистрации
	ViUInt32 form_mask[2] = {0xFE1FFFFF,0xFE1FFFFF}; //Задаем каналы формирования
	ViUInt32 both_mask[2] = {0xFFFFFFFF,0xFFFFFFFF}; //Задаем маски установок каналов регистрации/формирования
	//Включаем/отключаем каналы регистрации
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask,0);
	throw_error(stat);
	//Включаем/отключаем каналы формирования
	stat = unols_config_channel(handler, GENERATOR, form_mask, both_mask,0);
	throw_error(stat);
	//Задаем уровни формирования сигналов
	ViReal64 u[4] = {5.0,5.0,5.0,5.0};
	stat = unols_config_Uout(handler,u);
	throw_error(stat);
	//Задаем процедуру обработки событий ОЛС: разрешены прерывания для всех событий устройства регистрации: 0x1F, разрешены прерывания всех событий устройства формирования: 0xF
	stat = unols_config_handler(handler, &myOLSCallback_MBK, 0x1F, 0xF, 3);
	throw_error(stat);
}

/*void OLSModuleDevice::mbk02_init(float _freq) {
	int stat = unols_synhro_gener(handler, REGISTER, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_AUTO, 1.25e-6); //регистрация внешний фронт авто ...
	throw_error(stat);

	freq = _freq;
	mode = MBK;
	set_ols_freq(_freq);

	stat = unols_synhro_trigger(handler, REGISTER | GENERATOR, 0); // оба программный
	throw_error(stat);

	stat = unols_set_synhro_mode(handler, UNOLS_MODE_ASYNCH);
	throw_error(stat);

	stat = unols_synhro_stop(handler, REGISTER | GENERATOR, 0); //оба не код
	throw_error(stat);

	stat = unols_set_mode(handler, REGISTER | GENERATOR, 1, 0, 0); //формирование однократный +бесконечный
	throw_error(stat);

	ViUInt32 reg_mask[2] = { 0x0FFFFFFF,0x0FFFFFFF };
	ViUInt32 form_mask[2] = { 0xFE1FFFFF,0xFE1FFFFF };
	ViUInt32 both_mask[2] = { 0xFFFFFFFF,0xFFFFFFFF };
	stat = unols_config_channel(handler, REGISTER, reg_mask, both_mask, 0);//регистрация ... после форм-я - тек сост
	throw_error(stat);

	stat = unols_config_channel(handler, GENERATOR, form_mask, both_mask, 0);//формирование ... после форм-я - тек сост
	throw_error(stat);

	ViReal64 u[4] = { 5.0,5.0,5.0,5.0 };
	stat = unols_config_Uout(handler, u);
	throw_error(stat);

	stat = unols_config_handler(handler, &myOLSCallback_MBK, 0x1F, 0xF, 3);
	throw_error(stat);
}*/

float OLSModuleDevice::set_ols_freq(float _freq) {
	int stat = 0;
	if ((_freq > (50*1e-6 - 1e-7))&&( _freq < (50*1e-6 + 1e-7)))
		stat = unols_synhro_gener(handler, GENERATOR, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_1, ( (int)(((_freq)-UNOLS_T1_MIN)/UNOLS_T1_STEP) )*UNOLS_T1_STEP + UNOLS_T1_MIN ); //генератор внутренний фронт авто ...
	if ((_freq) < UNOLS_T2_MIN) {
		if (mode == KPRD)
			SSignalClass::Instance().toProtocol("не должно быть такого");
		else
			stat = unols_synhro_gener(handler, GENERATOR, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_1, ( (int)(((_freq)-UNOLS_T1_MIN)/UNOLS_T1_STEP) )*UNOLS_T1_STEP + UNOLS_T1_MIN ); //генератор внутренний фронт авто ...
	}
	else
		stat = unols_synhro_gener(handler, GENERATOR, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_2, ( (int)(((_freq)-UNOLS_T2_MIN)/UNOLS_T2_STEP) )*UNOLS_T2_STEP + UNOLS_T2_MIN ); //генератор внутренний фронт авто ...
	throw_error(stat);

	ViUInt16 source;
	ViBoolean front;
	ViUInt16 diT;
	ViReal64 T;

	stat = unols_synhro_gener_Q(handler, GENERATOR, &source, &front, &diT, &T);
	throw_error(stat);
	return static_cast<float>(T);
}

float OLSModuleDevice::get_ols_freq() {
	ViUInt16 source;
	ViBoolean front;
	ViUInt16 diT;
	ViReal64 T;

	int stat = unols_synhro_gener_Q(handler, GENERATOR, &source, &front, &diT, &T);
	throw_error(stat);
	return static_cast<float>(T);
}

void OLSModuleDevice::set_mask(VERY_LONG _mask) {
	mask = _mask;
}

void OLSModuleDevice::read_channels(int count, VERY_LONG* tmp_arr) {
	ViUInt32 periods_form[1];
	periods_form[0] = count;
	ViUInt32 cycles_form[1]={1};
	int stat = unols_config_mode(handler, REGISTER, 1, periods_form, cycles_form);//форм 1пакет 1период 1цикл
	throw_error(stat);

	stat = unols_trigger(handler, REGISTER); //подготовка
	throw_error(stat);
		
	wait_ready_reg();

	stat = unols_trigger_imm(handler, REGISTER); //запуск
	throw_error(stat);
	received = false;

	wait_received(count);
	stat = unols_read_allData(handler, REGISTER, count, 0, tmp_arr);
	throw_error(stat);
}

void OLSModuleDevice::start_register(double _mbk_speed, uint periods_count) {
	ViUInt32 periods_reg = periods_count;
	ViUInt32 cycles_reg = 1;
	int stat = unols_config_mode(handler, REGISTER, 1, &periods_reg, &cycles_reg);//форм 100пакетов 1период 1цикл
	throw_error(stat);
	SignalClass::Instance().toProtocols(QString("Задано периодов опроса ОЛС %1").arg(periods_reg));

	stat = unols_set_mode(handler, REGISTER, 1, 0, 0); //формирование однократный +небесконечный
	throw_error(stat);

	stat = unols_synhro_gener(handler, REGISTER, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_AUTO, _mbk_speed*1e-6); //регистрация внешний фронт авто ...
	throw_error(stat);


	stat = unols_trigger(handler, REGISTER); //подготовка
	throw_error(stat);
		
	stat = unols_trigger_imm(handler, REGISTER); //запуск
	throw_error(stat);
}

void OLSModuleDevice::stop_register(VERY_LONG* arr, int periods) {
	int stat = unols_stop(handler, REGISTER);
	throw_error(stat);

	read_data_long(periods, arr);

	stat = unols_set_mode(handler, REGISTER, 1, 0, 0); //формирование однократный +бесконечный
	throw_error(stat);

	stat = unols_synhro_gener(handler, REGISTER, UNOLS_INT_GEN, UNOLS_FRONT, UNOLS_DI_AUTO, 1.25e-6); //регистрация внешний фронт авто ...
	throw_error(stat);
}

int OLSModuleDevice::get_count() {
	ViUInt32 periods = 0;
	int stat = unols_countData(handler, REGISTER, &periods);
	throw_error(stat);
	SSignalClass::Instance().toLog(QString("Принято %1 периодов").arg(periods));
	return periods;
}

void OLSModuleDevice::read_data(int& count, DWORD* arr) {
	int stat = unols_read_allData(handler, REGISTER, count, 0, arr);
	throw_error(stat);
}

void OLSModuleDevice::read_data_long(int& count, VERY_LONG* arr) {
	int stat = unols_read_allData(handler, REGISTER, count, 0, arr);
	throw_error(stat);
}


void Chan_group::set_channels(const QList<int>& chan_list, int n) {
	if (pos)
		chan_data[n] = 0;
	else
		chan_data[n] = mask;
	for (int i = 0; i<chan_list.count(); i++) {
		VERY_LONG tmp_bit = 1i64 << chan_list.at(i);
		if (pos)
			chan_data[n] |= tmp_bit;
		else
			chan_data[n] &= (mask-tmp_bit);
	}
}

void Chan_group::set_channels(int _chan, int n) {
	VERY_LONG tmp_bit = 1i64 << _chan;
	if (pos)
		chan_data[n] = tmp_bit;
	else
		chan_data[n] = mask & (mask-tmp_bit);
}

void Chan_group::add_channels_mask(VERY_LONG chans, int n) {
	chan_data[n] |= chans;
}

void Chan_group::clear_channels() {
	std::fill(chan_data.get(), chan_data.get() + max_periods, pos ? 0 : mask);
}

int Chan_group::get_periods() const {
	return cur_periods;
}

void Chan_group::set_periods(int _periods) {
	cur_periods = _periods;
}

VERY_LONG* Chan_group::get_data() const {
	return chan_data.get();
}

VERY_LONG* Chan_group::get_mask() const {
	return chan_mask.get();
}

void Chan_group::set_channels_mask(VERY_LONG chans, int n)
{
	chan_data[n] = chans;
}

void OLSModuleDevice::init() {
	int stat = unols_init(get_rsrc_addr(), 1, 1, &handler);
	if(stat)
		throw std::exception("модуль ОЛС: Ошибка инициализации");
}

void OLSModuleDevice::deinit() {
	unols_close(handler);
}

OLSModuleDevice::OLSModuleDevice(ViRsrc _addr) : HWDevice(_addr), mode(NONE) {
	init();
}

OLSModuleDevice::~OLSModuleDevice() {
	deinit();
}

OLSModule::OLSModule() {
	RenewDevices();
	add_dep("КПРД");
	add_dep("МБК02");
}

void OLSModule::RenewDevices() {
	SearchDevices<OLSModuleDevice>("ОЛС", UNOLS_MODEL_CODE);
}

QString OLSModule::getNamePrefix() {
	return "ОЛС";
}

OLSModule& OLSModule::Instance() {
	static OLSModule inst;
	return inst;
}
