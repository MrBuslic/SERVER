#include "hwmodule.h"

#include "OMNIBUSModule.h"
#include "table.h"

#include "MKPA_MKOSender.hpp"
#include "IRQListener.hpp"
#include "DYNListener.hpp"

#pragma warning (push, 0) 
#include <QApplication>
#include <QSettings>
#include <bitset>
#include <exception>
#include <boost\bind.hpp>
#pragma warning (pop)

BaseVerifyer::VERDATA TTPO_Codes::msgs = boost::assign::map_list_of
	(SPO_START,			QTextCodec::codecForName("UTF-8")->toUnicode("Передано управление ТПП"))
	(CBK_POST,			QTextCodec::codecForName("UTF-8")->toUnicode("Передача результатов выполнения тестов БТПО"))
	(CBK_PDO,			QTextCodec::codecForName("UTF-8")->toUnicode("Выполняется программа динамического останова"))
	(CBK_CONFIG,		QTextCodec::codecForName("UTF-8")->toUnicode("Конфигурация ЦБК"))
	(SCHBK_ERR,			QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка записи СЧБК"))
	(CMD_UNDEFINED,		QTextCodec::codecForName("UTF-8")->toUnicode("Несуществующая директива"))
	(CMD_DONE_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Команда выполнена, но возникли ошибки"))
	(CMD_PARAM_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка в параметрах директивы"))
	(CMD_CRC_ERROR,		QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка контрольной суммы команды"))
	(DATA_CRC_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка контрольной суммы данных"))
	(MKO_INT_ERROR,		QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка при связи по МКО, внутренние ошибки ОПО"))
	(MKO_NO_OS_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка при связи по МКО, нет ответного слова"))
	(MKO_LINK_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка при связи по МКО, нет связи с устройством"))
	(MKO_DATA_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка при связи по МКО, нет слов данных"))
	(MKO_DEVICE_BUSY,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка при связи по МКО, устройство занято"))
	(INTERNAL_ERROR,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка во внутренних данных (таблицы, ets))"))
	(MISS_OK_NUMBER,	QTextCodec::codecForName("UTF-8")->toUnicode("Данный номер ОК не найден в таблицах СПО"))
	(CMD_DONE,			QTextCodec::codecForName("UTF-8")->toUnicode("Команда выполнена успешно"))
	(OU_WR_ERR,			QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка записи в абонент"))
	(OU_RD_ERR,			QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка чтения абонента"))
	(RAM_WR_ERR,		QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка при выполнении записи в ОЗУ ЦБК"))
	(RAM_DATA,			QTextCodec::codecForName("UTF-8")->toUnicode("Выдача запрошенной информации ОЗУ ЦБК"))
	(MBK02_ERROR,		QTextCodec::codecForName("UTF-8")->toUnicode("Нет выключения МБК02"))
	(MBK04_ERROR,		QTextCodec::codecForName("UTF-8")->toUnicode("Нет выключения МБК04"))
	(CONFIG_SET,		QTextCodec::codecForName("UTF-8")->toUnicode("Установлена заданная директивой конфигурация заданного устройства"))
	(TEST_DONE,			QTextCodec::codecForName("UTF-8")->toUnicode("Передача результатов тестирования, проведенного по директиве"))
	(VM_ERROR,			QTextCodec::codecForName("UTF-8")->toUnicode("Наличие ошибок функций ОПО при выполнении директив включения/выключения ВМ"))
	(MKO_CHNG,			QTextCodec::codecForName("UTF-8")->toUnicode("Результат выполнения директив замены ведущего ВМ на МКО не соответствует ожидаемому"))
	(OS_MISS,			QTextCodec::codecForName("UTF-8")->toUnicode("При обмене с абонентом отсутствует ответное слово"))
	(BUP_OFF_ERR,		QTextCodec::codecForName("UTF-8")->toUnicode("БУП-Е проводит обмен по МКО1 после выполнения его выключения"))
	(MBK02_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц МБК02"))
	(R732_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц 14Р732"))
	(ASN_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц АСН"))
	(BECH_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц БЭЧ"))
	(R733_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц 14Р733"))
	(MBK07_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц МБК07"))
	(BUP_OK,			QTextCodec::codecForName("UTF-8")->toUnicode("Проведено включение/выключение резервируемых единиц БУП-Е"))
	(REQUEST_FINIK,		QTextCodec::codecForName("UTF-8")->toUnicode("Наличие запроса на обслуживание от формирователя импульса начала кадра БЭЧ-Е"))
	(REQUEST_FHV,		QTextCodec::codecForName("UTF-8")->toUnicode("Наличие запроса на обслуживание от формирователя шкалы времени БЭЧ-Е"))
	(VM_ON_ERR,			QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка включения ВМ"))
	(VM_OFF_ERR,		QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка выключения ВМ"))
	(INTERRUPT_SUC,		QTextCodec::codecForName("UTF-8")->toUnicode("Обработка прерывания успешно завершена"))
	(ZAPROS0_SUC,       QTextCodec::codecForName("UTF-8")->toUnicode("Контроль запрос0 успешно завершен"))
	(ERR_CBK_RECONF,	QTextCodec::codecForName("UTF-8")->toUnicode("Ошибка ЦБК - нет машин для втягивания"));

OMNIBUSModule::OMNIBUSModule()
	: /*dataReceivedMutex(CreateEvent(0,true, false, NULL)),*/ tmp_cwd(-1), under_control(true), restr_counter(0)
{
	RenewDevices();
	commands["ЗАПАБ"]		  = &OMNIBUSModuleDevice::WriteToAbonent;
	commands["ЧТАБ"]		  = &OMNIBUSModuleDevice::ReadFromAbonent;
	commands["Ф4"]			  = &OMNIBUSModuleDevice::F4Command;
	commands["НЕПКОМ"]		  = &OMNIBUSModuleDevice::SendKsSd;

	tpo_commands["АБЗАПАБ"]	  = &OMNIBUSModule::WriteToAbonentAsAbonent;
	tpo_commands["АБЧТАБ"]	  = &OMNIBUSModule::ReadFromAbonentAsAbonent;
	tpo_commands["АБФ4"]	  = &OMNIBUSModule::F4CommandAsAbonent;

	//todo Это все должно быть в настроечном файле
	directives["PRERYV"]		= DIRECTIVE_PAIR(PRERYV,	   3000);
	directives["VKL_MBK02"]		= DIRECTIVE_PAIR(VKL_MBK02,    15000);
	directives["VKL_14P732"]	= DIRECTIVE_PAIR(VKL_14P732,   120000);
	directives["VKL_MBK04"]		= DIRECTIVE_PAIR(VKL_MBK04,	   30000);
	directives["VKL_BECH"]		= DIRECTIVE_PAIR(VKL_BECH,	   10000);
	directives["VKL_14P733"]	= DIRECTIVE_PAIR(VKL_14P733,   120000);
	directives["VKL_MBK07"]		= DIRECTIVE_PAIR(VKL_MBK07,	   120000);
	directives["VKL_LKA05"]		= DIRECTIVE_PAIR(VKL_LKA05,    30000);
	directives["VKL_ASN"]		= DIRECTIVE_PAIR(VKL_ASN,	   40000);
	directives["VKL_AFS"]		= DIRECTIVE_PAIR(VKL_AFS,	   30000);
	directives["SEND_MKO"]		= DIRECTIVE_PAIR(SEND_MKO,	   30000);
	directives["VKL_ВМ1"]		= DIRECTIVE_PAIR(VKL_VM1,	   30000);
	directives["VKL_ВМ2"]		= DIRECTIVE_PAIR(VKL_VM2,	   30000);
	directives["VKL_ВМ3"]		= DIRECTIVE_PAIR(VKL_VM3,	   30000);
	directives["VKL_ВМ4"]		= DIRECTIVE_PAIR(VKL_VM4,	   30000);
	directives["VYKL_ВМ1"]		= DIRECTIVE_PAIR(VYKL_VM1,	   30000);
	directives["VYKL_ВМ2"]		= DIRECTIVE_PAIR(VYKL_VM2,	   30000);
	directives["VYKL_ВМ3"]		= DIRECTIVE_PAIR(VYKL_VM3,	   30000);
	directives["VYKL_ВМ4"]		= DIRECTIVE_PAIR(VYKL_VM4,	   30000);
	directives["MKO_VED_0"]		= DIRECTIVE_PAIR(MKO_VED_0,	   30000);
	directives["MKO_VED_1"]		= DIRECTIVE_PAIR(MKO_VED_1,	   30000);
	directives["ZAPROS_0"]		= DIRECTIVE_PAIR(ZAPROS_0,	   2000);
	directives["CBK_RECONFIG"]	= DIRECTIVE_PAIR(CBK_RECONFIG, 4000);
	directives["BTPO_TEST"]		= DIRECTIVE_PAIR(BTPO_TEST,    300000);
	directives["READ_AB"]		= DIRECTIVE_PAIR(READ_AB,	   3000);
	directives["WRITE_AB"]		= DIRECTIVE_PAIR(WRITE_AB,	   3000);

	QSettings timeout_settings(QCoreApplication::applicationDirPath()+"/command_timeouts.ini", QSettings::IniFormat, NULL);
	QStringList keys = timeout_settings.allKeys();
	for (int i=0; i<keys.count(); i++)
		if (directives.find(keys.at(i))!=directives.end())
			directives[keys.at(i)].second/*timeout*/ = timeout_settings.value(keys.at(i)).toInt();

	BUP_E_9 = 0;
	BUP_E_19 = 0;
	BUP_E_20 = 0;

}

void OMNIBUSModule::RenewDevices()
{
	AddDevice<OMNIBUSModuleDevice>("МКО", "0");
}



bool OMNIBUSModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return false;
	try
	{
		bool _flag1 = (getDefaultAbonent(CHANNEL_1) != NULL);
		bool _flag2 = (getDefaultAbonent(CHANNEL_2) != NULL);

		bool _flag3 = ((**this)->getController(CHANNEL_1) != NULL);
		bool _flag4 = ((**this)->getController(CHANNEL_2) != NULL);

		res = (**this)->self_test();//todo Бывает ли false и что делать?

		if (_flag3)
		{
			(**this)->addController(CHANNEL_1);
			status["МКО/МКО-0"] = "КШ";
		}
		if (_flag4)
		{
			(**this)->addController(CHANNEL_2);
			status["МКО/МКО-1"] = "КШ";
		}

		if (_flag1)
		{
			addDefaultAbonent(CHANNEL_1);
			status["МКО/МКО-0"] = "ОУ";
		}
		if (_flag2)
		{
			addDefaultAbonent(CHANNEL_2);
			status["МКО/МКО-1"] = "ОУ";
		}



		//addDefaultAbonent(CHANNEL_2);

		status.clear();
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
	{
		auto lst = vec[i].toList();
		if(!lst.empty())
			tmp_map[lst.at(0).toInt()] = QString("%1").arg(lst.at(1).toInt(), 4, 16, QChar('0')).toUpper();
	}

	//Пройти по всем эталонам и проверить заданные константы и заполнение Хов
	const DATA_WORDS& words = cmd->second.get<4>();
	QString err_msg = "";
	for(DATA_WORDS::size_type i = 0; i < words.size(); ++i)
	{
		bool contains = tmp_map.contains(i);
		//Если в строке есть Х, а пользователь слово не предоставил
		if((words.at(i).find_first_of('X') != std::string::npos) && !contains)
		{
			err_msg += QString("Выдача %1. Слово данных %2 не задано. Требуется слово вида %3\n")\
				.arg(IMYA).arg(i + 1).arg(words.at(i).c_str());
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
							err_msg += QString("Выдача %1. Нарушен шаблон ввода 0x%1 в %2 слове в %3 символе\n")\
							.arg(IMYA).arg(words.at(i).c_str()).arg(i).arg(j);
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

	ExecuteCmd(boost::bind(&OMNIBUSModule::Apply_commandImpl, this, command_name, 
		cmd->second.get<2>(), cmd->second.get<3>(), data), tpo);
}

void OMNIBUSModule::Apply_command(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_)
{
	return ExecuteCmd(boost::bind(&OMNIBUSModule::Apply_commandImpl, this, IMYA, A, P_A, SDN_), 
		IMYA.startsWith("АБ"));
}

void OMNIBUSModule::SendDir(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendDirImpl, this, SKN_, SDN_, _timeout), 
		true, false);
}

void OMNIBUSModule::SendBigData(int cmd_word, const QList<QVariant>& SDN_, int _timeout)
{
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendBigDataImpl, this, cmd_word, SDN_, _timeout),
		true, false);
}

void OMNIBUSModule::send_directive(const QString& IMYA, const QList<QVariant>& konf)
{
	if (directives.find(IMYA) == directives.end())
		throw std::exception((QString("Директива %1 не найдена").arg(IMYA)).toLocal8Bit());

	DIRECTIVE_PAIR tmp_data = directives[IMYA];
	int tmp_plus_timeout = 0;
	
	if (konf.count() > 1)
		tmp_plus_timeout = konf.at(1).toInt();
	
	if (tmp_data.first == ZAPROS_0)
		tmp_plus_timeout*=1000;
	
	if (tmp_data.first == VKL_14P733)
		tmp_plus_timeout = konf.at(2).toInt();
	//16 и 17
	//указать тайм аут
	return ExecuteCmd(boost::bind(&OMNIBUSModule::SendDirImpl, this, 
								 /*командные слова*/QList<QVariant>() << tmp_data.first << konf, 
								 /*слова данных*/QList<QVariant>(), 
								 /*таймаут*/tmp_data.second + tmp_plus_timeout), true, false);
}

void OMNIBUSModule::BTPOTest(int type, int n_test)
{
	const int BTPO_TIMEOUT = 300000;
	return ExecuteCmd(boost::bind(	&OMNIBUSModule::SendDirImpl, this, 
									QVariantList(), 
									QVariantList() << directives["BTPO_TEST"].first << type << n_test, 
									directives["BTPO_TEST"].second), true, false);
}

void OMNIBUSModule::SendKsSdTPO(int cmd, const QList<QVariant>& SDN)
{
	const int DEF_TIMEOUT = 3000;
	return ExecuteCmd(boost::bind(	&OMNIBUSModule::SendDirImpl, this, 
									QVariantList() << directives["SEND_MKO"].first << cmd 
										<< ((**this)->getTargetChannel() | ((**this)->isOnReserveLine() << 1)), 
									SDN, directives["SEND_MKO"].second), true, true);

}

template<typename F>
void OMNIBUSModule::ExecuteCmd(F func, bool tpo, bool test_trans)//+
{
	if (!test_trans)
		SSignalClass::Instance().toLog("Контроль ОС отключен сервером", 
			ClientMessage::msgDebugLogging);

	std::exception exc;
	bool has_error = false;
	(**this)->set_exchange_flag(false);
	try
	{
		func();
	}
	catch(const std::exception& e)
	{
		has_error = true;
		exc = e;
	}

	if(!test_trans)
	{
		(**this)->set_exchange_flag(true);
		if(has_error)
			throw exc;

		return;
	}

	if(tpo)
	{
		(**this)->set_os( getAwaitedOS() );
		if (caught_os==0)
			throw std::exception("Обмен не зафиксирован");
		monitor->clear_awaited_ks(this->tmp_cwd);
	}
	(**this)->set_exchange_flag(true);

	if(has_error)
		throw exc;

	if ((**this)->get_os() == OMNIBUSModuleDevice::NO_SWD)
		throw std::exception("Нет ответа");

	if ((**this)->get_os() & SWD1553_BUSY)
		throw std::exception("Абонент занят");

	if ((**this)->get_os() & SWD1553_SSF)
		throw std::exception("Неисправность абонента");
}

void OMNIBUSModule::KSFound(int KS, int chan, QVariantList data, int os)
{
	if (KS==tmp_cwd)
	{
		SSignalClass::Instance().toLog(QString("Зафиксирован ожидаемый обмен с КС %1 ОС %2").arg(KS).arg(os));
		caught_os = os;
	}
}

int OMNIBUSModule::getAwaitedOS()
{
	for (int i=0;i<150;++i)
	{
		if(caught_os != 0)
			break;
		Sleep(20);
		QApplication::processEvents();
	}
	return caught_os;
}

void OMNIBUSModule::Apply_commandImpl(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_)
{
	QString tmp(IMYA);
	// Алгоритм невозможности одновременного включения  двух каналов БУП-Е
	//short tmp_cwd = BTI1553_ValPackCWD(4, 0, 28, 1);
	//tmp_cwd = 9089 = 0x2381
	if (((A == 4) && (P_A == 28)) || ((IMYA == "НЕПКОМ") && (A == 0x2381)))
	{
		if (SDN_.size() != 1)
			throw std::exception((QString("Команда %1 принимает 1 слово").arg(IMYA)).toLocal8Bit());
		int SD = SDN_.at(0).toInt();
		//БУП-Е-9
		
		if ((SD == 0x1020) || (SD == 0x1040) || (SD == 0x1080))
		{
			if (BUP_E_9 != 3 && SD != 0x1080)
				throw std::exception((QString("Попытка включения БУП-Е-9 без его выключения заблокирована!").toLocal8Bit()));
			if (SD == 0x1020)
				/*сост_буп_9 = вкл1*/
				BUP_E_9 = 1;
			else
			if (SD == 0x1040)
				/*сост_буп_9 = вкл2*/
				BUP_E_9 = 2;
			else
			if (SD == 0x1080)
				/*сост_буп_9 = выкл*/
				BUP_E_9 = 3;			
		}
		//БУП-Е-19
		if ((SD == 0x5040) || (SD == 0x6040) || (SD == 0x3040))
		{
			if (BUP_E_19 != 3 && SD != 0x3040)
				throw std::exception((QString("Попытка включения БУП-Е-19 без его выключения заблокирована!").toLocal8Bit()));
			if (SD == 0x5040)
				/*сост_буп_9 = вкл1*/
				BUP_E_19 = 1;
			else
			if (SD == 0x6040)
				/*сост_буп_9 = вкл2*/
				BUP_E_19 = 2;
			else
			if (SD == 0x3040)
				/*сост_буп_9 = выкл*/
				BUP_E_19 = 3;
		}
		//БУП-Е-20
		if ((SD == 0x5080) || (SD == 0x6080) || (SD == 0x3080))
		{
			if (BUP_E_20 != 3 && SD != 0x3080)
				throw std::exception((QString("Попытка включения БУП-Е-9 без его выключения заблокирована!").toLocal8Bit()));
			if (SD == 0x5080)
				/*сост_буп_9 = вкл1*/
				BUP_E_20 = 1;
			else
			if (SD == 0x6080)
				/*сост_буп_9 = вкл2*/
				BUP_E_20 = 2;
			else
			if (SD == 0x3080)
				/*сост_буп_9 = выкл*/
				BUP_E_20 = 3;
		}
	}

	if (IMYA.startsWith("АБ"))
	{
		TPO_COMMAND::const_iterator cmd = tpo_commands.find(IMYA);
		CHANNELS chan = (**this)->getSourceChannel();
		
		if(cmd == tpo_commands.end())//если команда не найдена, то это скорее всего Ф4
		{
			F4_COMMAND f4_code;
			tmp.remove(0,2);
			cmd = tpo_commands.find("АБФ4");
			chan = (**this)->getSourceChannel();
			
			if((**this)->f4_flag(tmp, f4_code))
				P_A = f4_code;//получение кода команды
			else
				throw std::exception((QString("Команда %1 не найдена").arg(IMYA)).toLocal8Bit());
		}
		OMNI_Abonent* abonent = getDefaultAbonent((**this)->getSourceChannel());
		if(!abonent)
			throw std::exception("Не настроен режим ОУ МКПА");

		auto ver = (**this)->getDefaultListener<Verifyer>(OMNIBUSModule::RESPONSE);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE_DATA,	ver->get_Reciever());
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE,		ver);

		(this->*cmd.value())(chan, A, P_A, SDN_);//Вызываем функции объекта OMNIBUSModule
	}
	else
	{
		OMNI_COMMAND::const_iterator cmd = commands.find(IMYA);
		CHANNELS chan = (**this)->getSelectedChannelAb(A);
		if(cmd == commands.end())//если команда не найдена, то это скорее всего Ф4
		{
			F4_COMMAND f4_code;
			cmd = commands.find("Ф4");

			if((**this)->f4_flag(tmp, f4_code))
				P_A = f4_code;//получение кода команды
			else
				throw std::exception((QString("Команда %1 не найдена").arg(IMYA)).toLocal8Bit());
		}
	
		((**this)->*cmd.value())(chan, A, P_A, SDN_);//Вызываем функции объекта OMNIBUSModuleDevice
	}
}

void OMNIBUSModule::SendDirImpl(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{
	int cnt_k = SKN_.count();
	if(cnt_k > SUBADDR_DATA_SIZE)
		throw std::exception("Превышение числа СД для первого подадреса");

	int cnt_d= SDN_.count();
	if(cnt_d > SUBADDR_DATA_SIZE)
		throw std::exception("Превышение числа СД для второго подадреса");

	unsigned short words_k[8];
	std::fill(words_k, words_k+8,0);
	for (int i = 0; i < cnt_k; i++)
		words_k[i] = SKN_[i].toInt();

	OMNI_Abonent* abonent = getDefaultAbonent((**this)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	if(directives["CBK_RECONFIG"].first == SKN_[0].toInt())
	{
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE, 
			boost::shared_ptr<Waiter>(new Waiter(directives["CBK_RECONFIG"].second)), _timeout);

		TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
			boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), (**this)->getSourceChannel(), &SDN_, words_k);

		abonent->removeLastActiveListener(OMNIBUSModule::RESPONSE);
	}
	else if(directives["BTPO_TEST"].first == SKN_[0].toInt())
	{
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE, 
			boost::shared_ptr<Listener>(new Waiter(_timeout)));
		abonent->setBlockingListener(OMNIBUSModule::DYN_STOP, 
			boost::shared_ptr<Listener>(new TPOMessageWaiter(directives["BTPO_TEST"].second, TTPO_Codes::CBK_PDO)), 
			directives["BTPO_TEST"].second);
		//todo Добавится читалка состояния ЦБК
		TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)),
			boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)),(**this)->getSourceChannel(), &SDN_, words_k);

		abonent->removeLastActiveListener(OMNIBUSModule::RESPONSE);
		abonent->removeLastActiveListener(OMNIBUSModule::DYN_STOP);
	}
	else if(directives["PRERYV"].first == SKN_[0].toInt())
	{
		RemoveMKOControl mk(*this);

		auto ver = (**this)->getDefaultListener<Verifyer>(OMNIBUSModule::RESPONSE);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE_DATA,	ver->get_Reciever(), _timeout);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE,	ver, _timeout);
		
		TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
			boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), (**this)->getSourceChannel(), &SDN_, words_k);
	}
	else
	{
		auto ver = (**this)->getDefaultListener<Verifyer>(OMNIBUSModule::RESPONSE);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE_DATA,	ver->get_Reciever(), _timeout);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE,	ver, _timeout);
		
		TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
			boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), (**this)->getSourceChannel(), &SDN_, words_k);
	}
}

void OMNIBUSModule::SendBigDataImpl(int cmd_word, const QList<QVariant>& SDN_, int _timeout)
{
	OMNI_Abonent* abonent = getDefaultAbonent((**this)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	int words_count = SDN_.count();

	int i = 0;
	for(; i < words_count/BIGDATA_BLOCK_SIZE; ++i)
	{
		auto ver = (**this)->getDefaultListener<Verifyer>(OMNIBUSModule::RESPONSE);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE_DATA,	ver->get_Reciever(), _timeout);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE,	ver, _timeout);

		unsigned short command_data[] = {cmd_word, BIGDATA_BLOCK_SIZE*2, 0 , 0 , 0 , 0 , 0, 0};
		QVariantList tmp;
		std::copy(SDN_.begin() + i*BIGDATA_BLOCK_SIZE, SDN_.begin() + (i+1)*BIGDATA_BLOCK_SIZE, std::back_inserter(tmp));
		TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
			boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), (**this)->getSourceChannel(), &tmp, command_data);
	}
	if(words_count%BIGDATA_BLOCK_SIZE)
	{
		auto ver = (**this)->getDefaultListener<Verifyer>(OMNIBUSModule::RESPONSE);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE_DATA,	ver->get_Reciever(), _timeout);
		abonent->setBlockingListener(OMNIBUSModule::RESPONSE,	ver, _timeout);

		unsigned short command_data[] = {cmd_word, 2*(words_count % BIGDATA_BLOCK_SIZE), 0 , 0 , 0 , 0 , 0, 0};
		QVariantList tmp;
		std::copy(SDN_.begin() + i*BIGDATA_BLOCK_SIZE, 
			SDN_.begin() + i*BIGDATA_BLOCK_SIZE + words_count % BIGDATA_BLOCK_SIZE, std::back_inserter(tmp));
		TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)),
			boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), (**this)->getSourceChannel(), &tmp, command_data);
	}
}

void OMNIBUSModule::waitSPO(CHANNELS chan)
{
	OMNI_Abonent* abonent = getDefaultAbonent(chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	abonent->setBlockingListener(OMNIBUSModule::DYN_STOP,
		boost::shared_ptr<Listener>(new TPOMessageWaiter(directives["BTPO_TEST"].second, TTPO_Codes::CBK_PDO)), directives["BTPO_TEST"].second);
	abonent->reset_listeners();
	Listen(abonent, boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)));
	abonent->removeLastActiveListener(OMNIBUSModule::DYN_STOP);
}

bool OMNIBUSModule::hasTPOConnected(CHANNELS chan) const
{
	return (getDefaultAbonent(chan) != NULL);
}

bool OMNIBUSModule::wait_event(int wait_time, const LARGE_INTEGER& st)
{
	LARGE_INTEGER cur, freq;

	QEventLoop().processEvents();

	QueryPerformanceCounter(&cur);
	QueryPerformanceFrequency(&freq);
	if(((double(cur.QuadPart - st.QuadPart))/freq.QuadPart)*1000.0 > (double)wait_time)
		return true;

	return false;
}


bool OMNIBUSModule::TransferCommand(boost::shared_ptr<BaseSender> sender, 
	boost::shared_ptr<BaseSaver> sav, CHANNELS chan, const QList<QVariant>* SDN, unsigned short command[])
{
	(**this)->val.clear();

	OMNI_Abonent* abonent = getDefaultAbonent(chan);
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	//Сбрасываем данные на подадресах, приводим listeners в исходное состояние
	abonent->reset_listeners();
	//Передача данных ЦБК
	sender->send(abonent, command, SDN);

	Listen(abonent, sav);

	return true;
}

void OMNIBUSModule::Listen(OMNI_Abonent* abonent, boost::shared_ptr<BaseSaver> sav)
{
	try
	{
		LARGE_INTEGER st;
		QueryPerformanceCounter(&st);
		bool f = false;
		while(abonent->hasBlockingListeners())//Ждем пока не кончатся блокирующие listeners. Не зациклится, потому что сработает таймаут
		{
			abonent->read_data();
			abonent->FormListenersData(f, sav.get());//кидает исключение если что не так
			f = wait_event(abonent->get_next_wait_time(), st);
			QApplication::processEvents();
		}
	}
	catch(...)
	{
		abonent->clearBlockingListeners();
		throw;
	}
}

bool OMNIBUSModule::WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	//16 и 17
	unsigned short res[8];
	tmp_cwd = OMNIBUS_INTERFACE::FormCmdWord(adr, sub_adr, SDN.size(), false);
	caught_os = 0;
	monitor->set_awaited_ks(tmp_cwd);
	FormCommand(directives["WRITE_AB"].first, adr, sub_adr, SDN.size(), res);
	return TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
		boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), chan, &SDN, res);
}

bool OMNIBUSModule::ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN)
{
	//16 и 17
	unsigned short res[8];
	tmp_cwd = OMNIBUS_INTERFACE::FormCmdWord(adr, sub_adr, SDN[0].toInt(), true);
	caught_os = 0;
	monitor->set_awaited_ks(tmp_cwd);
	FormCommand(directives["READ_AB"].first, adr, sub_adr, SDN[0].toInt(), res);
	return TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
		boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), chan, NULL, res);
}

bool OMNIBUSModule::F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN)
{
	//16 и 17
	unsigned short res[8];
	std::fill(res, res+8,0);
	tmp_cwd = OMNIBUS_INTERFACE::FormCmdWord(adr, 31, cmd, true);
	caught_os = 0;
	monitor->set_awaited_ks(tmp_cwd);
	res[0] = directives["SEND_MKO"].first;
	res[1] = tmp_cwd;
	res[2] = ((**this)->auto_bus ? (**this)->mko_addresses[adr] : (**this)->getTargetChannel() ) | ((**this)->reserve_chan << 1);

	return TransferCommand(boost::shared_ptr<BaseSender>(new MKPA_MKOSender(foi_handler)), 
		boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)), chan, &SDN, res);
}

int OMNIBUSModule::FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, 
	unsigned short param, unsigned short res[])
{
	res[0] = cmd | (param   << 8);
	res[1] = static_cast<unsigned short>(adr | (sub_adr << 5) | 
		(((**this)->auto_bus ? (**this)->mko_addresses[adr] : (**this)->getTargetChannel() ) << 10) | ((**this)->reserve_chan << 11));
	res[2] = 0;
	res[3] = 0;
	res[4] = 0;
	res[5] = 0;
	res[6] = 0;
	res[7] = 0;

	return 0;
}

#include "IRQListener.hpp"
#include "KPIListeners.hpp"

OMNI_Abonent* OMNIBUSModule::addDefaultAbonent(CHANNELS chan)
{
	OMNI_Abonent* abonent = (**this)->getAbonent(chan, OMNIBUSModuleDevice::MKPA_ADDRESS);
	if (abonent)
	{
		abonent->set_state(true);
		abonent->reset_listeners();
		return abonent;
	}
	abonent = (**this)->addAbonent(chan, OMNIBUSModuleDevice::MKPA_ADDRESS);
	
	(**this)->addDefaultListener(chan, RESPONSE, 
		boost::shared_ptr<Listener> (
		new Verifyer (3000, (**this)->addDefaultListener<BaseReciever>(chan,	RESPONSE_DATA, 3000), 
		boost::assign::list_of(TTPO_Codes::CMD_DONE))));
	(**this)->addDefaultListener(chan, DYN_STOP, 
						boost::shared_ptr<Listener> (
						new Verifyer (3000, (**this)->addDefaultListener<BaseReciever>(chan,	DYN_DATA, 3000), 
						BaseVerifyer::VER_SUCCESS())));

	(**this)->addDefaultListener(chan, R732_RESP,
		boost::shared_ptr<Listener>(
		new KPIVerifyer(3000, (**this)->addDefaultListener<BaseReciever>(chan,	R732_RESP_DATA, 3000))));

	(**this)->setSourceChannel(chan);

	return abonent;
}
OMNI_Abonent* OMNIBUSModule::getDefaultAbonent(CHANNELS chan) const
{
	OMNI_Abonent* tmp_ab = (**this)->getAbonent(chan, OMNIBUSModuleDevice::MKPA_ADDRESS);
	if ((tmp_ab != NULL) && tmp_ab->get_state())
		return tmp_ab;
	else
		return NULL;
}

void OMNIBUSModule::ForceTPOAbonent(CHANNELS chan)
{
	(**this)->stopCore();

	addDefaultAbonent(chan);
	(**this)->setTargetChannel(chan);//запоминание целевого канала для передачи его в ТПО

	//(**this)->removeController(chan, false);

	(**this)->startCore();
}

bool OMNIBUSModule::wait_for_messages(int sub_addr, int wait_time, int _code)
{
	OMNI_Abonent* abonent = getDefaultAbonent((**this)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto waiter = boost::shared_ptr<TPOMessageWaiter>(new TPOMessageWaiter(wait_time, _code));
	abonent->setBlockingListener(sub_addr,
		boost::dynamic_pointer_cast<Listener, TPOMessageWaiter>(waiter), wait_time);
	abonent->reset_listeners();
	Listen(abonent, boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)));

	abonent->removeLastActiveListener(sub_addr);

	return waiter->isSuccessfull();
}

bool OMNIBUSModule::waitIRQ(int n, int timeout)
{
	OMNI_Abonent* abonent = getDefaultAbonent((**this)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto ver = (**this)->getDefaultListener<Verifyer>(RESPONSE);
	auto rec = ver->get_Reciever();
	std::set<unsigned int> tmp_list = ver->getSuccessCodes();
	abonent->setBlockingListener(RESPONSE_DATA, rec, timeout);

	ver->setSuccessCodes(boost::assign::list_of(TTPO_Codes::INTERRUPT_SUC));

	abonent->setBlockingListener(RESPONSE, ver, ver->getTimeout());
	abonent->reset_listeners();
	try
	{
		Listen(abonent, boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(this)));
	}
	catch(TimeoutException& err)
	{
		abonent->clearBlockingListeners();
		ver->setSuccessCodes(tmp_list);
		return false;
	}
	ver->setSuccessCodes(tmp_list);
	return std::bitset<16>(rec->get_data()[0].toInt() & 0xFFFD).test(n)/*кроме первого прерывания*/;
}

void OMNIBUSModule::WatchForOKs(const QVariantList& oks)
{
	this->monitor->setupOKsWatcher(true);
	this->monitor->reconfigOKsWatcher(oks, QVariantList());
}

void OMNIBUSModule::ResetOKsWatch()
{
	this->monitor->setupOKsWatcher(false);
}

void OMNIBUSModule::WatchForTPO()
{
	this->monitor->setupTPOWatcher(true);
}

void OMNIBUSModule::ResetTPOWatch()
{
	this->monitor->setupTPOWatcher(false);
}
