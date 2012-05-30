#include <QString>
#include "OMNIBUSModuleDevice.h"
#include <qapplication.h>
#include "OmnibusKPI.h"

SINGLETON_DEF(FOIModule);

OMNIBUSModuleDevice::OMNIBUSModuleDevice(char* _corenum) : HWDevice(), OMNIBUS_INTERFACE(CARD_1, static_cast<CORE_NUM>(QString(_corenum).toInt())), reserve_chan(false), waiter(new Waiter)
{
	f4_commands["ИСХ"]		= REINIT;
	f4_commands["БЛКПРД"]	= BLOCK_TRANSMITTER;
	f4_commands["РБЛКПРД"]	= DEBLOCK_TRANSMITTER;
	f4_commands["ПОС"]		= TRANSMIT_BW;

	selected_chan = CHANNEL_2;
}

bool OMNIBUSModuleDevice::self_test()
{
	bool res = OMNIBUS_INTERFACE::self_test();
	clear_objects();
	clear_default_listeners();
	addDefaultAbonent();

	return res;
}

void OMNIBUSModuleDevice::ForceController(CHANNELS chan)
{
	stopCore();

	removeAbonent(chan, MKPA_ADDRESS, false);
	addController(chan, false);

	startCore();
}
void OMNIBUSModuleDevice::ForceAbonent(CHANNELS chan)
{
	stopCore();

	addDefaultAbonent(chan);
	removeController(chan, false);

	startCore();
}



OMNI_Abonent* OMNIBUSModuleDevice::addDefaultAbonent(CHANNELS chan)
{
	OMNI_Abonent* abonent = getDefaultAbonent(chan);
	if(abonent)
		return abonent;
	abonent = addAbonent(chan, MKPA_ADDRESS);

	//todo Сделать фабрику
	if(default_listeners.find(RESPONSE) == default_listeners.end())
		default_listeners[RESPONSE] = boost::shared_ptr<Listener>(new Verifyer);
	if(default_listeners.find(RESPONSE_DATA) == default_listeners.end())
		default_listeners[RESPONSE_DATA] = boost::shared_ptr<Listener>(new Reciever);
	if(default_listeners.find(DYN_STOP) == default_listeners.end())
		default_listeners[DYN_STOP] = boost::shared_ptr<Listener>(new Verifyer);
	if(default_listeners.find(DYN_DATA) == default_listeners.end())
		default_listeners[DYN_DATA] = boost::shared_ptr<Listener>(new Reciever);
	if(default_listeners.find(R732_RESP) == default_listeners.end())
		default_listeners[R732_RESP] = boost::shared_ptr<Listener>(new KPIMonitor);
	if(default_listeners.find(R732_RESP_DATA) == default_listeners.end())
		default_listeners[R732_RESP_DATA] = boost::shared_ptr<Listener>(new Reciever);
	if(default_listeners.find(SCHBK) == default_listeners.end())
		default_listeners[SCHBK] = boost::shared_ptr<Listener>(new Reciever);

	setSourceChannel(chan);
	abonent->add_listener(RESPONSE, default_listeners[RESPONSE]);
	abonent->add_listener(RESPONSE_DATA, default_listeners[RESPONSE_DATA]);
	abonent->add_listener(DYN_STOP, default_listeners[DYN_STOP]);
	abonent->add_listener(DYN_DATA, default_listeners[DYN_DATA]);
	abonent->add_listener(R732_RESP, default_listeners[R732_RESP]);
	abonent->add_listener(R732_RESP_DATA, default_listeners[R732_RESP_DATA]);
	abonent->add_listener(SCHBK, default_listeners[SCHBK]);

	return abonent;
}
OMNI_Abonent* OMNIBUSModuleDevice::getDefaultAbonent(CHANNELS chan) const
{
	return getAbonent(chan, MKPA_ADDRESS);
}

bool OMNIBUSModuleDevice::WriteToAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - ОУ");

	int cnt = SDN.count();
	if(cnt > 32)
		throw std::exception("Превышение числа СД");
	if(adr > 31)
		throw std::exception("Недопустимый адрес команды");

	boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
	for (int i = 0; i < cnt; i++)
		words[i] = SDN[i].toInt();
	ctrl->set_bus(reserve_chan);
	if(!ctrl->send_data(adr, sub_adr, cnt, words.get()))
	{
		exchange_flag = true;
		throw std::exception("Нет соединения с абонентом");
	}
	last_cwd = ctrl->get_last_cwd();
	return true;
}

bool OMNIBUSModuleDevice::ReadFromAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN_)
{
	val.clear();

	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - ОУ");

	unsigned short words[32];
	ctrl->set_bus(reserve_chan);
	if(!ctrl->query_data(adr, sub_adr, SDN_.at(0).toInt(), words))
	{
		exchange_flag = true;
		throw std::exception("Нет соединения с абонентом");
	}
	std::copy(words, words + SDN_.at(0).toInt(), std::back_inserter(val));
	last_cwd = ctrl->get_last_cwd();
	return true;
}
bool OMNIBUSModuleDevice::F4Command(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_)
{
	val.clear();

	OMNI_Controller* ctrl = getController(chan);
	if (ctrl == NULL)
		throw std::exception("Выполнение невозможно. МКПА - ОУ");

	USHORT data;
	if (SDN_.count())
		data = SDN_.front().toInt();
	ctrl->set_bus(reserve_chan);
	bool res = ctrl->send_command(adr, F4_COMMAND(cmd), &data);
	val.push_back(data);	
	last_cwd = ctrl->get_last_cwd();
	return res;
}

bool OMNIBUSModuleDevice::TransferCommand(CHANNELS chan, const QList<QVariant>* SDN, unsigned short command[], int wait_time)
{
	val.clear();

	OMNI_Abonent* abonent = getDefaultAbonent(chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");


	if(SDN)
	{
		boost::scoped_array<unsigned short> words_to_sendb(new unsigned short[SDN->size()]);
		for (int i=0; i < SDN->size();i++)
			words_to_sendb[i] = (*SDN)[i].toInt();
		if (!SDN->isEmpty())
			command[7] = CalcCrc16(words_to_sendb.get(), 2*SDN->size());
		abonent->send_data_async(COMMAND_PARAMS, SDN->size(), words_to_sendb.get()); //подготовка
	}

	command[6] = CalcCrc16(command, 6*sizeof(command[0]));

	abonent->send_data_async(COMMAND_OUT,8, command); //подготовка

	abonent->clear_msg_list(RESPONSE);
	abonent->clear_msg_list(RESPONSE_DATA);
	abonent->clear_msg_list(DYN_STOP);
	abonent->clear_msg_list(DYN_DATA);
	getDefaultListener<Verifyer>(RESPONSE)->clearAll();
	getDefaultListener<Verifyer>(DYN_STOP)->clearAll();
	
	SFOIModule::Instance().CBK_interupt();

	if (waiting_messages)
	{
		time_ended = false;

		QTimer resp_timeout;
		connect(&resp_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));
		resp_timeout.start(wait_time);
		PORTS verifyer_port;
		PORTS receiver_port;
		std::vector<int> tmp_ports;
		tmp_ports.push_back(RESPONSE);
		tmp_ports.push_back(DYN_STOP);
		//while ( (abonent->read_data(DYN_STOP) == false) && (abonent->read_data(RESPONSE) == false) )
		while( !getDefaultListener<Verifyer>(RESPONSE)->getGotSmthng() && !getDefaultListener<Verifyer>(DYN_STOP)->getGotSmthng())
		{
			abonent->read_data(tmp_ports);
			QApplication::processEvents();

			if(time_ended)
			{
				resp_timeout.stop();
				throw std::exception(QString("Ответ не получен за заданный промежуток времени: %1").arg(wait_time).toStdString().c_str());
			}
		}
		resp_timeout.stop();

		if (getDefaultListener<Verifyer>(RESPONSE)->getGotSmthng())
		{
			verifyer_port = RESPONSE;
			receiver_port = RESPONSE_DATA;
		}
		if (getDefaultListener<Verifyer>(DYN_STOP)->getGotSmthng())
		{
			verifyer_port = DYN_STOP;
			receiver_port = DYN_DATA;
		}

		boost::shared_ptr<Verifyer> ver = getDefaultListener<Verifyer>(verifyer_port);
		boost::shared_ptr<Reciever> rec = getDefaultListener<Reciever>(receiver_port);
		rec->clear_counter();
		if(ver->data_expected())
		{
			time_ended = false;
			QTimer data_timeout;
			connect(&data_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));//todo передавать время ожидания ответа
			data_timeout.start(4000);
			while (rec->get_msgs_received() < ver->msgs_expected())
			{
				while(abonent->read_data(receiver_port) == false)
				{
					QApplication::processEvents();

					if(time_ended)
						break;
				}
				if(time_ended)
					break;
			}
			data_timeout.stop();
			if (!rec->get_msgs_received())
				throw std::exception("Данные не получены");
		}

		op_result = ver->form_error(rec->get_data(), rec->data_crc());

		val = rec->get_data();
	}
	else
		if (!wait_for_messages(RESPONSE, wait_time, true))
		{
			throw std::exception("Были ошибки");
		}
	return true;
}

bool OMNIBUSModuleDevice::SendDir(CHANNELS chan, const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{

	OMNI_Abonent* abonent = getDefaultAbonent(chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	int cnt_k = SKN_.count();
	if(cnt_k > 32)
		throw std::exception("Превышение числа СД для первого подадреса");

	int cnt_d= SDN_.count();
	if(cnt_d > 32)
		throw std::exception("Превышение числа СД для второго подадреса");

	unsigned short words_k[8];
	std::fill(words_k, words_k+8,0);
	for (int i = 0; i < cnt_k; i++)
		words_k[i] = SKN_[i].toInt();
	return TransferCommand(chan, &SDN_, words_k, _timeout);
}
bool OMNIBUSModuleDevice::SendKsSd(CHANNELS chan, int KS, const QList<QVariant>& SDN_)
{
	OMNI_Controller* controller = getController(chan);
	if(!controller)
		throw std::exception("Не настроен режим КШ МКПА");
	int cnt_d= SDN_.count();
	if(cnt_d > 32)
		throw std::exception("Превышение числа СД");
	boost::scoped_array<unsigned short> words_d(new unsigned short[cnt_d]);
	for (int i = 0; i < cnt_d; i++)
		words_d[i] = SDN_[i].toInt();
	return controller->send_nep(KS, cnt_d, words_d.get());
}
bool OMNIBUSModuleDevice::SendKsSdTPO(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN)
{
	unsigned short res[8];
	std::fill(res, res+8,0);
	res[0] = SEND_CMD;
	res[1] = cmd;
	res[2] = target_chan | (reserve_chan << 1);
	getDefaultListener<Verifyer>(RESPONSE)->set_command_flag(true);
	return TransferCommand(chan, &SDN, res);
}
bool OMNIBUSModuleDevice::WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	unsigned short res[8];
	FormCommand(WRITE_AB, adr, sub_adr, SDN.size(), res);
	return TransferCommand(chan, &SDN, res);
}
bool OMNIBUSModuleDevice::ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN)
{
	unsigned short res[8];
	FormCommand(READ_AB, adr, sub_adr, SDN[0].toInt(), res);
	return TransferCommand(chan, NULL, res);
}
bool OMNIBUSModuleDevice::F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN)
{
	unsigned short res[8];
	std::fill(res, res+8,0);
	int tmp_cwd = BTI1553_ValPackCWD(adr,1,31,cmd);
	res[0] = SEND_CMD;
	res[1] = tmp_cwd;
	res[2] = target_chan | (reserve_chan << 1);
	getDefaultListener<Verifyer>(RESPONSE)->set_command_flag(true);
	return TransferCommand(chan, &SDN, res);
}

bool OMNIBUSModuleDevice::sendTPODirective(CHANNELS chan, int code, int timeout, const QList<QVariant>& SDN_)
{
	unsigned short res[8];
	std::fill(res, res+8,0);
	res[0] = code;
	res[1] = SDN_.at(0).toInt();
	return TransferCommand(chan, NULL, res, timeout*1000);
}

bool OMNIBUSModuleDevice::readOK(CHANNELS chan, int code, int timeout, const QList<QVariant>& SDN_)
{
	unsigned short res[8];
	std::fill(res, res+8,0);
	res[0] = code;

	return TransferCommand(chan, &SDN_, res, timeout);
}

bool OMNIBUSModuleDevice::BTPOTest(CHANNELS chan, int type, int n_test, const QList<QVariant>& SDN)
{
	unsigned short res[8];
	std::fill(res, res+8,0);
	res[0] = BTPO_TEST;
	res[1] = type;
	res[2] = n_test;
	return TransferCommand(chan, NULL, res, 300000);
}

bool OMNIBUSModuleDevice::f4_flag(const QString& cmd, F4_COMMAND& f4_code)
{
	bool res = false;
	FCOMMNADS::iterator itr = f4_commands.find(cmd);

	if(res = (itr != f4_commands.end()))
		f4_code = itr->second;

	return res;
}

bool OMNIBUSModuleDevice::wait_for_messages(int sub_addr, int wait_time, bool only_errors, int _code)
{
	OMNI_Abonent* abonent = getDefaultAbonent(source_chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	abonent->add_listener(sub_addr, boost::shared_dynamic_cast<Listener, Waiter>(waiter));
	waiter->clearGotSmthng();
	waiter->clearHasError();
	waiter->setCode(_code);
	abonent->clear_msg_list(sub_addr);
	time_ended = false;
	QTimer resp_timeout;
	connect(&resp_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));
	resp_timeout.start(wait_time);
	while( (only_errors || !waiter->getGotSmthng()) && !waiter->getHasError() )
	{
		abonent->read_data(sub_addr);
		QApplication::processEvents();
		if(time_ended)
		{
			break;
		}
	}
	resp_timeout.stop();
	abonent->clear_listeners(sub_addr);
	if(default_listeners.find(sub_addr) != default_listeners.end())
		abonent->add_listener(sub_addr, default_listeners[sub_addr]);
	bool was_data = waiter->getGotSmthng();
	if (!only_errors)
		return was_data;
	else 
		return !waiter->getHasError();
}

bool OMNIBUSModuleDevice::waitSPO(CHANNELS chan)
{
	OMNI_Abonent* abonent = getDefaultAbonent(chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	boost::shared_ptr<Verifyer> cbk_mon = getDefaultListener<Verifyer>(DYN_STOP);
	cbk_mon->clearSpoStarted();
	time_ended = false;

	QTimer SPO_timeout;
	connect(&SPO_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));//todo передавать время ожидания ответа
	SPO_timeout.start(300000);

	while((abonent->read_data(DYN_STOP) == false)&&(!cbk_mon->getSpoStarted()))
	{
		QApplication::processEvents();

		if(time_ended)
			break;
	}
	SPO_timeout.stop();
	return cbk_mon->getSpoStarted();
}


int OMNIBUSModuleDevice::FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, unsigned short param, unsigned short res[])
{
	res[0] = cmd | (param   << 8);
	res[1] = static_cast<unsigned short>(adr | (sub_adr << 5) | (target_chan << 10) | (reserve_chan << 11));
	res[2] = 0;
	res[3] = 0;
	res[4] = 0;
	res[5] = 0;
	res[6] = 0;
	res[7] = 0;

	return 0;
}

const QVariantList& OMNIBUSModuleDevice::Data_Received() const
{
	return val;
}

void OMNIBUSModuleDevice::setTargetChannel(CHANNELS _chan)
{
	target_chan = _chan;
}
CHANNELS OMNIBUSModuleDevice::getTargetChannel()
{
	return target_chan;
}
void OMNIBUSModuleDevice::setSourceChannel(CHANNELS _chan)
{
	source_chan = _chan;
}
CHANNELS OMNIBUSModuleDevice::getSourceChannel()
{
	return source_chan;
}
void OMNIBUSModuleDevice::setSelectedChannel(CHANNELS _chan)
{
	selected_chan = _chan;
	target_chan = selected_chan;//на данный момент выбранный в клиенте канал является целевым
}
CHANNELS OMNIBUSModuleDevice::getSelectedChannel()
{
	return selected_chan;
}
void OMNIBUSModuleDevice::clear_default_listeners()
{
	default_listeners.clear();
}
int OMNIBUSModuleDevice::get_os()
{
	return exchange_OS;
}
int OMNIBUSModuleDevice::get_cwd()
{
	return last_cwd;
}
bool OMNIBUSModuleDevice::get_exchange_flag()
{
	return exchange_flag;
}
void OMNIBUSModuleDevice::set_os(int _os)
{
	exchange_OS = _os;
}
void OMNIBUSModuleDevice::set_exchange_flag(bool _flag)
{
	exchange_flag = _flag;
}
void OMNIBUSModuleDevice::setLineC(bool _line)
{
	reserve_chan = !_line;
	setLine(_line);
}

void OMNIBUSModuleDevice::setDeviationC(bool _dev)
{
	dev_flag = !_dev;
	setDeviation(_dev);
}

bool OMNIBUSModuleDevice::waitIRQ(int n, int timeout)
{
	OMNI_Abonent* abonent = getDefaultAbonent(def_channel);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	boost::shared_ptr<Verifyer> cbk_mon = getDefaultListener<Verifyer>(DYN_STOP);
	cbk_mon->clearInterrupt();
	time_ended = false;


	QTimer interrupt_timeout;
	QObject::connect(&interrupt_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));//todo передавать время ожидания ответа
	interrupt_timeout.start(3000);

	while((abonent->read_data(DYN_STOP) == false)&&(!cbk_mon->getInterrupt())&& !time_ended)//ожидание спец кода
		QApplication::processEvents();

	interrupt_timeout.stop();
	if (cbk_mon->getInterrupt())
	{
		boost::shared_ptr<Reciever> rec = getDefaultListener<Reciever>(DYN_DATA);
		rec->clear_counter();
		time_ended = false;
		QTimer data_timeout;
		connect(&data_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));//todo передавать время ожидания ответа
		data_timeout.start(2000);

		while(abonent->read_data(DYN_DATA) == false && !time_ended)
			QApplication::processEvents();

		data_timeout.stop();

		return (rec->get_data().at(0).toInt()&0xFFFD)/*кроме первого прерывания*/ == (1<<n);
	}
	return false;
}

bool OMNIBUSModuleDevice::hasTPOConnected(CHANNELS chan) const
{
	return (getController(chan) == NULL) && (getDefaultAbonent(chan) != NULL);
}


void OMNIBUSModuleDevice::setVoltage(int voltage)
{
	OMNI_Controller* contr1 = getController(CHANNEL_1);
	if (contr1)
		contr1->setAmplitude(voltage);

	OMNI_Controller* contr2 = getController(CHANNEL_2);
	if (contr2)
		contr2->setAmplitude(voltage);

	OMNI_Abonent* ab1 = getDefaultAbonent(CHANNEL_1);
	if (ab1)
		ab1->setAmplitude(voltage);

	OMNI_Abonent* ab2 = getDefaultAbonent(CHANNEL_2);
	if (ab2)
		ab2->setAmplitude(voltage);

	int a = ab1->getAmplitude();
	int b = 0;
}

Verifyer::Verifyer() : has_data(false), error(false), crc(0), msg_count(0), command_flag(false)
{
	msgs = boost::assign::map_list_of
		(SPO_START, "Передано управление ТПП")
		(CBK_POST, "Передача результатов выполнения тестов БТПО")
		(CBK_PDO, "Выполняется программа динамического останова")
		(CBK_CONFIG, "Конфигурация ЦБК")
		(SCHBK_ERR, "Ошибка записи СЧБК")
		(CMD_UNDEFINED, "Несуществующая директива")
		(CMD_DONE_ERROR, "Ошибки ОПО при запуске теста")
		(CMD_PARAM_ERROR, "Ошибка в параметрах директивы")
		(CMD_CRC_ERROR, "Ошибка контрольной суммы команды")
		(DATA_CRC_ERROR, "Ошибка контрольной суммы данных")
		(MKO_INT_ERROR, "Ошибка при связи по МКО, внутренние ошибки ОПО")
		(MKO_NO_OS_ERROR, "Ошибка при связи по МКО, нет ответного слова")
		(MKO_LINK_ERROR, "Ошибка при связи по МКО, нет связи с устройством")
		(MKO_DATA_ERROR, "Ошибка при связи по МКО, нет слов данных")
		(MKO_DEVICE_BUSY, "Ошибка при связи по МКО, устройство занято")
		(INTERNAL_ERROR, "Ошибка во внутренних данных (таблицы, ets)")
		(MISS_OK_NUMBER, "Данный номер ОК не найден в таблицах СПО")
		(CMD_DONE, "Команда выполнена успешно")
		(OU_WR_ERR, "Ошибка записи в абонент")
		(OU_RD_ERR, "Ошибка чтения абонента")
		(RAM_WR_ERR, "Ошибка при выполнении записи в ОЗУ ЦБК")
		(RAM_DATA, "Выдача запрошенной информации ОЗУ ЦБК")
		(MBK02_ERROR, "Нет выключения МБК02")
		(MBK04_ERROR, "Нет выключения МБК04")
		(CONFIG_SET, "Установлена заданная директивой конфигурация заданного устройства")
		(TEST_DONE, "Передача результатов тестирования, проведенного по директиве")
		(VM_ERROR, "Наличие ошибок функций ОПО при выполнении директив включения/выключения ВМ")
		(MKO_CHNG, "Результат выполнения директив замены ведущего ВМ на МКО не соответствует ожидаемому")
		(OS_MISS, "При обмене с абонентом отсутствует ответное слово")
		(BUP_OFF_ERR, "БУП-Е проводит обмен по МКО1 после выполнения его выключения")
		(MBK02_OK, "Проведено включение/выключение резервируемых единиц МБК02")
		(R732_OK, "Проведено включение/выключение резервируемых единиц 14Р732")
		(ASN_OK, "Проведено включение/выключение резервируемых единиц АСН")
		(BECH_OK, "Проведено включение/выключение резервируемых единиц БЭЧ")
		(R733_OK, "Проведено включение/выключение резервируемых единиц 14Р733")
		(MBK07_OK, "Проведено включение/выключение резервируемых единиц МБК07")
		(BUP_OK, "Проведено включение/выключение резервируемых единиц БУП-Е")
		(REQUEST_FINIK, "Наличие запроса на обслуживание от формирователя импульса начала кадра БЭЧ-Е")
		(REQUEST_FHV, "Наличие запроса на обслуживание от формирователя шкалы времени БЭЧ-Е")
		(VM_ON_ERR, "Ошибка включения ВМ")
		(VM_OFF_ERR, "Ошибка выключения ВМ");

}

void Verifyer::receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
{
	if(word_count < 1)
		throw std::exception((boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str().c_str());

	int tmp = command_flag ? 1 : 0;
	msg_count = 1;
	if(word_count == 3)
	{
		crc = words[2];
		msg_count = (int)(words[1]/64+1.0f);
		has_crc = true;
	}else if(word_count == 2)
	{
		crc = words[1];
		has_crc = true;
	}
	if (words[0] != CBK_PDO)
		got_smthng = true;

	if (words[0] == CBK_POST)
		spo_started = true;

	if (words[0] == INTERRUPT_SUC)
		interrupt_received = true;
	if (words[0] == CBK_CONFIG)
		cbk_config = true;

	VERDATA::iterator itr = msgs.find(words[0]);//Проверяем результат выполнения директивы
	if(itr == msgs.end())
		throw std::exception((boost::format("Неожиданный ответ от ТППО 0x%X") % words[0]).str().c_str());
	has_data = (interrupt_received || cbk_config || ((words[0]==CMD_DONE)&&(!command_flag)&&(word_count > 1)));
	error = (itr->first & 0x8000) != 0;
	m = itr->second;
	command_flag = false;
}

void Waiter::receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
{
	if(word_count < 1)
		throw std::exception((boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str().c_str());
	
	if ((code == -1) || (words[0] == code))
		got_smthng = true;
	has_error = (words[0] & 0x8000) != 0;

}