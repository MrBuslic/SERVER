#include "hwmodule.h"

#include "OMNIBUSModule.h"
#include "table.h"

#pragma warning (push, 0) 
#include <QApplication>
#include <QSettings>
#pragma warning (pop)

#include <exception>
#include <boost\bind.hpp>
void OMNIBUSModule::dataReceivedSlot(int subaddr)
{
	SetEvent(dataReceivedMutex);
}

OMNIBUSModule::OMNIBUSModule(): dataReceivedMutex(CreateEvent(0,true, false, NULL))
{
	AddDevice<OMNIBUSModuleDevice>("МКО", "0");

	commands["ЗАПАБ"]		  = &OMNIBUSModuleDevice::WriteToAbonent;
	commands["ЧТАБ"]		  = &OMNIBUSModuleDevice::ReadFromAbonent;
	commands["Ф4"]			  = &OMNIBUSModuleDevice::F4Command;

	tpo_commands["АБЗАПАБ"]		  = &OMNIBUSModule::WriteToAbonentAsAbonent;
	tpo_commands["АБЧТАБ"]		  = &OMNIBUSModule::ReadFromAbonentAsAbonent;
	tpo_commands["АБФ4"]		  = &OMNIBUSModule::F4CommandAsAbonent;

	directives["PRERYV"]	 = DIRECTIVE_PAIR(PRERYV, 3000);
	directives["VKL_MBK02"]  = DIRECTIVE_PAIR(VKL_MBK02, 15000);
	directives["VKL_14P732"] = DIRECTIVE_PAIR(VKL_14P732, 120000);
	directives["VKL_MBK04"]  = DIRECTIVE_PAIR(VKL_MBK04, 30000);
	directives["VKL_BECH"]   = DIRECTIVE_PAIR(VKL_BECH, 10000);
	directives["VKL_14P733"] = DIRECTIVE_PAIR(VKL_14P733, 120000);
	directives["VKL_MBK07"]  = DIRECTIVE_PAIR(VKL_MBK07, 30000);
	directives["VKL_LKA05"]  = DIRECTIVE_PAIR(VKL_LKA05, 30000);
	directives["VKL_ASN"]	 = DIRECTIVE_PAIR(VKL_ASN, 40000);
	directives["VKL_AFS"]	 = DIRECTIVE_PAIR(VKL_AFS, 30000);
	directives["SEND_MKO"]	 = DIRECTIVE_PAIR(SEND_MKO, 30000);
	directives["VKL_ВМ1"]	 = DIRECTIVE_PAIR(VKL_VM1, 30000);
	directives["VKL_ВМ2"]	 = DIRECTIVE_PAIR(VKL_VM2, 30000);
	directives["VKL_ВМ3"]	 = DIRECTIVE_PAIR(VKL_VM3, 30000);
	directives["VKL_ВМ4"]	 = DIRECTIVE_PAIR(VKL_VM4, 30000);
	directives["VYKL_ВМ1"]	 = DIRECTIVE_PAIR(VYKL_VM1, 30000);
	directives["VYKL_ВМ2"]	 = DIRECTIVE_PAIR(VYKL_VM2, 30000);
	directives["VYKL_ВМ3"]	 = DIRECTIVE_PAIR(VYKL_VM3, 30000);
	directives["VYKL_ВМ4"]	 = DIRECTIVE_PAIR(VYKL_VM4, 30000);
	directives["MKO_VED_0"]	 = DIRECTIVE_PAIR(MKO_VED_0, 30000);
	directives["MKO_VED_1"]	 = DIRECTIVE_PAIR(MKO_VED_1, 30000);
	directives["ZAPROS_0"]   = DIRECTIVE_PAIR(ZAPROS_0, 2000);
	directives["CBK_RECONFIG"]	 = DIRECTIVE_PAIR(CBK_RECONFIG, 5000);

	QSettings timeout_settings(QString("command_timeouts.ini"), QSettings::IniFormat, NULL);
	QStringList keys = timeout_settings.allKeys();
	for (int i=0; i<keys.count(); i++)
		if (directives.find(keys.at(i))!=directives.end())
			directives[keys.at(i)].second/*timeout*/ = timeout_settings.value(keys.at(i)).toInt();
}

bool OMNIBUSModule::Init(const QString& param)
{
	SErrorLog::Instance().writeln(param);
	monitor.clear();
	monitor.setControl(param);
	if (monitor.isNull())
	{
		SErrorLog::Instance().writeln("no connect");
	}
	else
	{
		SErrorLog::Instance().writeln("yes connect");
		int tmp;
		monitor.retrieve(tmp);
		SErrorLog::Instance().writeln(QString("num %1").arg(tmp));
	}
	return !monitor.isNull();
}

bool OMNIBUSModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return false;
	try
	{
		(**this)->self_test();
		status.clear();
		res = true;
		err_msg = "OmniBusBox: протестирован успешно";
	}
	catch(OMNI_AB_Error& err)
	{
		err_msg = QString(typeid(err).name()) + ". " + err.what();
		err_msg+= QString(" ") + (**this)->getErrMsg(err.code).c_str();

		res = false;
	}
	catch(std::exception& err)
	{
		err_msg = QString(typeid(err).name()) + ". " + err.what(); 
		res = false;
	}
	
	return res;
}

void protocol_listener::receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
{
	QString tmp_str = QString("получено сообщение на МКО%1 адрес имитатора %2 подадрес %3. %4 слова").arg(chan).arg(addr).arg(subaddr).arg(word_count);
	for (int i=0;i<word_count;i++)
		tmp_str+= QString(" 0x%1").arg(words[i], 0, 16);
	emit toProtocol(tmp_str);
}
void OMNIBUSModule::ExecuteFromList(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool tpo)
{
	/*SDN_ZNACHENIEN_ - <СДi, ЗНАЧ>*/
	KPI_COMMANDS::const_iterator cmd = kpi_commands.find(IMYA.toStdString());
	if(cmd == kpi_commands.end())
		throw std::exception("Вызов неизвестной команды");

	QMap<int, QString> tmp_map;
	QVector<QVariant> vec = SDN_ZNACHENIEN_.toVector();

	//Получаем map со славами переданными пользователем
	for(int i = 0; i < vec.size(); ++i)
		tmp_map[vec[i].toList().at(0).toInt()] = QString("%1").arg(vec[i].toList().at(1).toInt(), 4, 16, QChar('0'));

	//Пройти по всем эталонам и проверить заданные константы и заполнение Хов
	const DATA_WORDS& words = cmd->second.get<4>();
	QString err_msg = "";
	for(DATA_WORDS::size_type i = 0; i < words.size(); ++i)
	{
		bool contains = tmp_map.contains(i);
		if((words.at(i).find_first_of('X') != std::string::npos) && !contains)//Если в строке есть Х, а пользователь слово не предоставил
		{
			err_msg += QString("Выдача %1. Слово данных %2 не задано. Требуется слово вида %3\n").arg(IMYA).arg(i + 1).arg(words.at(i).c_str());
			continue;
		}

		if(!contains)//Если пользователь не заменил слово, берем из таблицы
			tmp_map[i] = QString(words.at(i).c_str());
		else//Иначе проверяем, что он нам понаписал
		{
			for(DATA_WORDS::value_type::size_type j = 0; j < words.at(i).size(); ++j)
			{
					if(words.at(i).find_first_of('X') != std::string::npos)
						if(words.at(i).at(j) != 'X' && tmp_map[i].at(j) != words.at(i).at(j))
							err_msg += QString("Выдача %1. Нарушен шаблон ввода 0x%1 в %2 слове в %3 символе\n").arg(IMYA).arg(words.at(i).c_str()).arg(i).arg(j);
			}
		}
	}

	if(err_msg != "")
		throw std::exception(err_msg.toLocal8Bit());

	QVariantList data;
	for(int i = 0; i < tmp_map.size(); ++i)
		data.append(tmp_map[i].toInt(NULL, 16));

	QString command_name = QString(cmd->second.get<0>().c_str());

	if (tpo)//Выдать через ТПО
		command_name.insert(0,"АБ");

	ExecuteCmd(boost::bind(&OMNIBUSModule::Apply_commandImpl, this, command_name, cmd->second.get<2>(), cmd->second.get<3>(), data), cmd->second.get<2>(), tpo);
}

void OMNIBUSModule::Apply_command(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_)
{
	return ExecuteCmd(boost::bind(&OMNIBUSModule::Apply_commandImpl, this, IMYA, A, P_A, SDN_), A, IMYA.startsWith("АБ"));
}

void OMNIBUSModule::SendDir(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendDirImpl, this, SKN_, SDN_, _timeout), 1, true);
}

void OMNIBUSModule::send_directive(const QString& IMYA, const QList<QVariant>& konf)
{
	if (directives.find(IMYA) == directives.end())
		throw std::exception((QString("Директива %1 не найдена").arg(IMYA)).toLocal8Bit());

	DIRECTIVE_PAIR tmp_data = directives[IMYA];
	int tmp_plus_timeout = 0;
	if (konf.count() > 1)
		tmp_plus_timeout = konf.at(1).toInt();
	if (IMYA == "ZAPROS_0")
		tmp_plus_timeout*=1000;
	if (IMYA == "VKL_14P733")
		tmp_plus_timeout = konf.at(2).toInt();
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendDirImpl, this, 
								 /*командные слова*/QList<QVariant>() << tmp_data.first << konf, 
								 /*слова данных*/QList<QVariant>(), 
								 /*таймаут*/tmp_data.second+tmp_plus_timeout), 
						/*адрес МКПА*/1, /*передавать через ТТПО*/true);
}

void OMNIBUSModule::BTPOTest(int type, int n_test)
{
	const int BTPO_TIMEOUT = 300000;
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendDirImpl, this, 
								  QVariantList(), QVariantList() << OMNIBUSModuleDevice::BTPO_TEST << type << n_test, BTPO_TIMEOUT), 
					   /*адрес МКПА*/1, /*передавать через ТТПО*/true);
}

void OMNIBUSModule::SendKsSdTPO(int cmd, const QList<QVariant>& SDN)
{
	const int DEF_TIMEOUT = 3000;
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendDirImpl, this, 
								 QVariantList() << OMNIBUSModuleDevice::SEND_CMD << cmd << ((**this)->getTargetChannel() | ((**this)->isOnReserveLine() << 1)), 
								 SDN, DEF_TIMEOUT), 
					   /*адрес МКПА*/1, /*передавать через ТТПО*/true);

}

template<typename F>
void OMNIBUSModule::ExecuteCmd(F func, int A, bool tpo)//+
{
	if (tpo)//Выдать через ТПО
	{
		(**this)->setTargetChannel((**this)->getSourceChannel());//запоминание целевого канала для передачи его в ТПО
		monitor.set_awaited_msg((int)(**this)->getSelectedChannel(), A);//задать монитору ожидание по выбранному каналу и заданному адресу
	}
	else
		monitor.want_to_get();

	(**this)->set_exchange_flag(false);
	func();
	(**this)->set_exchange_flag(true);

	if (tpo)
		(**this)->set_os(monitor.retrieve_awaited() );
	else
	{
		int cwd = 0;
		(**this)->set_os( monitor.retrieve(cwd) );
		if (cwd != (**this)->get_cwd() )
			throw std::exception(QString("Командное слово (0x%1) не совпадает с ожидаемым (0x%2).").arg(cwd, 4, 16, QChar('0')).arg((**this)->get_cwd(), 4, 16, QChar('0')).toLocal8Bit());
	}

	if ((**this)->get_os() == SWD1553_BUSY)
		throw std::exception("Абонент занят");

	if ((**this)->get_os() == SWD1553_SSF)
		throw std::exception("Неисправность абонента");
}

void OMNIBUSModule::Apply_commandImpl(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_)
{
	QString tmp(IMYA);
	if (IMYA.startsWith("АБ"))
	{
		TPO_COMMAND::const_iterator cmd = tpo_commands.find(IMYA);
		CHANNELS chan = (**this)->getSelectedChannel();
		if(cmd == tpo_commands.end())//если команда не найдена, то это скорее всего Ф4
		{
			F4_COMMAND f4_code;
			tmp.remove(0,2);
			cmd = tpo_commands.find("АБФ4");
			chan = (**this)->getSourceChannel();

			
			if((**this)->f4_flag(tmp, f4_code))
			{
				P_A = f4_code;//получение кода команды
			}
			else
				throw std::exception((QString("Команда %1 не найдена").arg(IMYA)).toLocal8Bit());
		}
		(this->*cmd.value())(chan, A, P_A, SDN_);//Вызываем функции объекта OMNIBUSModuleDevice
	}
	else
	{
		OMNI_COMMAND::const_iterator cmd = commands.find(IMYA);
		CHANNELS chan = (**this)->getSourceChannel();
		if(cmd == commands.end())//если команда не найдена, то это скорее всего Ф4
		{
			F4_COMMAND f4_code;
			cmd = commands.find("Ф4");

			if((**this)->f4_flag(tmp, f4_code))
			{
				P_A = f4_code;//получение кода команды
			}
			else
				throw std::exception((QString("Команда %1 не найдена").arg(IMYA)).toLocal8Bit());
		}
	
		((**this)->*cmd.value())(chan, A, P_A, SDN_);//Вызываем функции объекта OMNIBUSModuleDevice

	}
}

void OMNIBUSModule::SendDirImpl(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{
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

	TransferCommand((**this)->getSourceChannel(), &SDN_, words_k, _timeout);
}

bool OMNIBUSModule::wait_event(int wait_time)
{
	DWORD result;
	while(true)
	{
		result = MsgWaitForMultipleObjectsEx(1, &dataReceivedMutex, 
			     wait_time, QS_ALLINPUT,0);
		if ((result == WAIT_TIMEOUT) || (result == WAIT_OBJECT_0))
			break;
		QApplication::processEvents();
	}
	ResetEvent(dataReceivedMutex);
	return (result == WAIT_OBJECT_0);
}
bool OMNIBUSModule::TransferCommand(CHANNELS chan, const QList<QVariant>* SDN, unsigned short command[], int wait_time)
{
	OMNIBUSModuleDevice* dev_handler = (**this);
	dev_handler->val.clear();
	OMNI_Abonent* abonent = dev_handler->getDefaultAbonent(chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	if(SDN)
	{
		boost::scoped_array<unsigned short> words_to_sendb(new unsigned short[SDN->size()]);
		for (int i=0; i < SDN->size();i++)
			words_to_sendb[i] = (*SDN)[i].toInt();

		if (!SDN->isEmpty())
			command[7] = CalcCrc16(words_to_sendb.get(), 2*SDN->size());

		abonent->send_data_async(OMNIBUSModuleDevice::COMMAND_PARAMS, SDN->size(), words_to_sendb.get()); //подготовка
	}

	command[6] = CalcCrc16(command, 6*sizeof(command[0]));

	abonent->send_data_async(OMNIBUSModuleDevice::COMMAND_OUT,8, command); //подготовка

	abonent->clear_msg_list(OMNIBUSModuleDevice::RESPONSE);
	abonent->clear_msg_list(OMNIBUSModuleDevice::RESPONSE_DATA);
	abonent->clear_msg_list(OMNIBUSModuleDevice::DYN_STOP);
	abonent->clear_msg_list(OMNIBUSModuleDevice::DYN_DATA);
	dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::RESPONSE)->clearAll();
	dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::DYN_STOP)->clearAll();
	

	if (waiting_messages)
	{
		OMNIBUSModuleDevice::PORTS verifyer_port;
		OMNIBUSModuleDevice::PORTS receiver_port;
		
		std::vector<int> tmp_ports;
		tmp_ports.push_back(OMNIBUSModuleDevice::RESPONSE);
		tmp_ports.push_back(OMNIBUSModuleDevice::DYN_STOP);
		
		monitor.set_awaited_subadresses(QVariantList() << OMNIBUSModuleDevice::RESPONSE << OMNIBUSModuleDevice::DYN_STOP);

		SFOIModule::Instance().CBK_interupt();

		bool event_flag = wait_event(wait_time);
		monitor.clear_awaited_subadresses();
		if(!event_flag)
		{
			QString cmd_words = "";
			QString data_words = "";
			for(int i = 0; i < 8; ++i)
				cmd_words += QString("0x%1, ").arg(command[i], 4, 16, QChar('0'));
			cmd_words.chop(1);

			if(SDN)
			{
				for (int i=0; i < SDN->size();i++)
					data_words += QString("0x%1, ").arg((*SDN)[i].toInt(), 4, 16, QChar('0'));
				data_words.chop(1);
			}

			throw std::exception(QString("Ответ на команду %1 с параметрами %2 не получен за заданный промежуток времени: %3").arg(cmd_words)
																																.arg(data_words)
																																.arg(wait_time).toStdString().c_str());
		}
		bool read_flag= abonent->read_data(tmp_ports);
		if (!read_flag||(!dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::RESPONSE)->getGotSmthng() && !dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::DYN_STOP)->getGotSmthng()))
		{
			Sleep(100);
			read_flag= abonent->read_data(tmp_ports);
			if (!read_flag||(!dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::RESPONSE)->getGotSmthng() && !dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::DYN_STOP)->getGotSmthng()))
				throw std::exception("Данные еще не дошли");
		}

		if (dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::RESPONSE)->getGotSmthng())
		{
			verifyer_port = OMNIBUSModuleDevice::RESPONSE;
			receiver_port = OMNIBUSModuleDevice::RESPONSE_DATA;
		}
		if (dev_handler->getDefaultListener<Verifyer>(OMNIBUSModuleDevice::DYN_STOP)->getGotSmthng())
		{
			verifyer_port = OMNIBUSModuleDevice::DYN_STOP;
			receiver_port = OMNIBUSModuleDevice::DYN_DATA;
		}

		boost::shared_ptr<Verifyer> ver = dev_handler->getDefaultListener<Verifyer>(verifyer_port);
		boost::shared_ptr<Reciever> rec = dev_handler->getDefaultListener<Reciever>(receiver_port);
		rec->clear_counter();
		if(ver->data_expected())
		{
			abonent->read_data(receiver_port);
			if (rec->get_msgs_received() < ver->msgs_expected())
			{
				monitor.set_awaited_subadresses(QVariantList() << OMNIBUSModuleDevice::RESPONSE << OMNIBUSModuleDevice::DYN_STOP);
				wait_event(1000);
				monitor.clear_awaited_subadresses();
			}
			if (!rec->get_msgs_received())
				throw std::exception("Данные не получены");
		}

		op_result = ver->form_error(rec->get_data(), rec->data_crc());

		if(ver->data_expected())
			dev_handler->val = rec->get_data();
	}
	else
	{
		SFOIModule::Instance().CBK_interupt();
		if (!dev_handler->wait_for_messages(OMNIBUSModuleDevice::RESPONSE, wait_time, true))
		{
			throw std::exception("Были ошибки");
		}
	}
	return true;
}

bool OMNIBUSModule::WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	unsigned short res[8];
	FormCommand(OMNIBUSModuleDevice::WRITE_AB, adr, sub_adr, SDN.size(), res);
	return TransferCommand(chan, &SDN, res);
}
bool OMNIBUSModule::ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN)
{
	unsigned short res[8];
	FormCommand(OMNIBUSModuleDevice::READ_AB, adr, sub_adr, SDN[0].toInt(), res);
	return TransferCommand(chan, NULL, res);
}
bool OMNIBUSModule::F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN)
{
	unsigned short res[8];
	std::fill(res, res+8,0);
	int tmp_cwd = BTI1553_ValPackCWD(adr,1,31,cmd);
	res[0] = OMNIBUSModuleDevice::SEND_CMD;
	res[1] = tmp_cwd;
	res[2] = (**this)->getTargetChannel() | ((**this)->reserve_chan << 1);
	return TransferCommand(chan, &SDN, res);
}


int OMNIBUSModule::FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, unsigned short param, unsigned short res[])
{
	res[0] = cmd | (param   << 8);
	res[1] = static_cast<unsigned short>(adr | (sub_adr << 5) | ((**this)->getTargetChannel() << 10) | ((**this)->reserve_chan << 11));
	res[2] = 0;
	res[3] = 0;
	res[4] = 0;
	res[5] = 0;
	res[6] = 0;
	res[7] = 0;

	return 0;
}
