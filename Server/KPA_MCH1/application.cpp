#include "application.h"
#include "kpa_mch1_socket_rpc.h"
#include "application_props.hpp"

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)

QStringList MApplication::client_addresses = QStringList();

int MApplication::get_num_by_name(QString com_name)
{
	bool int_flag;
	//Команду могут передать как в виде условного номера, так и в виде имени
	com_name.toInt(&int_flag);
	if (int_flag)
		return com_name.toInt();
	else
	{
		/*KIAK_COMMANDS::iterator itr = std::find_if(kiak_commands.begin(), kiak_commands.end(), 
			[&com_name](const KIAK_COMMANDS::value_type& val){return QString(val.second.get<0>().c_str()) == com_name;});
		if (itr == kiak_commands.end())
			return 0;
		return itr->first;*/
		return 0;
	}
}

void QVariantListToQVariantHash(const QVariantList& m_list, QHash<QString, QVariant>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toString()] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0).toString()] = s_list;
	}
}

void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map)
{
	std::for_each(m_list.begin(), m_list.end(), 
		[m_map](const QVariant& val)
			{
				auto list = val.toList();
				m_map->insert(list.at(0).toString(), list.at(1).toInt());
			}
	);
};

void QVariantListToQVariantMap(const QVariantList& m_list, QMap<int, QVariantList>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toInt()] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0).toInt()] = s_list;
	}
}
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toInt()] = v_list.at(1).toInt();
	}
}

void QVariantListToQUIntList(const QVariantList& v_list, QList<quint16>* uint_list)
{
	foreach(QVariant buf, v_list)
		uint_list->append((quint16)buf.toUInt());
}

MApplication::MApplication(QObject *parent) : QObject(parent),
	pksep_("192.168.0.120", 10000),
	ibkupi_("192.168.0.210", 10001),
	icbk_(),
	server_settings_("kpa_mch1")
{
 	this->QObject::setObjectName("Сервер КПА-МЧ1");

	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(6));

	connect(&pksep_, SIGNAL(toProtocols(QString)), this, SLOT(toProtocol(QString)));
	connect(&ibkupi_, SIGNAL(toProtocols(QString)), this, SLOT(toProtocol(QString)));
	connect(&ibkupi_, SIGNAL(toLogs(QString)), this, SLOT(toLog(QString)));
	connect(&ibkupi_, SIGNAL(baloiMessages(quint16, QList<quint16>)), &icbk_, SLOT(processBaloiMessage(quint16, QList<quint16>)));
	connect(&icbk_, SIGNAL(toProtocols(QString)), this, SLOT(toProtocol(QString)));
	connect(&icbk_, SIGNAL(toLogs(QString)), this, SLOT(toLog(QString)));
	//connect(&ibkupi_, SIGNAL(mkoBuferData(QVariantList)), &icbk_, SLOT(setMkoBufer(QVariantList)));
	connect(&icbk_, SIGNAL(mkoBuferData(QVariantList)), &ibkupi_, SLOT(setMkoBufer(QVariantList)));
	connect(&ibkupi_, SIGNAL(commands(QObject*)), &icbk_, SIGNAL(ibkupiCommands(QObject*))); //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!


	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(client_list_updated(QStringList)), this, SIGNAL(client_list_updated(QStringList)), Qt::DirectConnection);
	connect(&pksep_, SIGNAL(SEPdata(QString)), this, SLOT(newSEPdata(QString)));


	QString ip_str;
	int slot_port;
	int signal_port;
	ip_str = server_settings_.getSetting("kpa_mch1_server_ip", "").toString();
	slot_port = server_settings_.getSetting("kpa_mch1_server_slot_port", 20021).toInt();
	signal_port = server_settings_.getSetting("kpa_mch1_server_signal_port", 20022).toInt();
	Socket_RPC_SLOT_Thread* rpc_slot_srv = new Socket_RPC_SLOT_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();

	server_settings_.checkFile(makeSettingsList());
	loadSettings();
	server_settings_.getSetting("monitor/ip").toString();
	server_settings_.getSetting("monitor/ip").toString();
	server_settings_.getSetting("monitor/ip").toString();
	
	// Установка интерфейса для работы всех конечных автоматов
	IcbkInterface* interface_ptr = new IcbkInterface(&ibkupi_, &icbk_);
	interface_ptr->moveToThread(&ksusrack_thread_);
	icbk_.setMachinesInterface(interface_ptr);

	pksep_.moveToThread(&ksusrack_thread_);
	ibkupi_.moveToThread(&ksusrack_thread_);
	icbk_.moveToThread(&ksusrack_thread_);
	ksusrack_thread_.setObjectName("ksusRackThread");
	ksusrack_thread_.start();
}

bool MApplication::connect_to_monitor()
{
	try
	{
		QString ip_str;
		int slot_port;
		int signal_port;
		ip_str = server_settings_.getSetting("IP_mon", "192.168.1.11").toString();
		slot_port = server_settings_.getSetting("Slot_mon", 20007).toInt();
		signal_port = server_settings_.getSetting("Signal_mon", 20008).toInt();
		int ask_code = CON_SUCCESS;

		while (!signalObj->Init(ip_str, slot_port, 0/*не нужны сигналы*/))
		{
			ask_code = CON_NEXT;
			emit emitAskReconnect("монитором со стороны сервера КПА-МЧ", ask_code);

			if (ask_code == CON_CANCEL)//кнопка "отмена"
				return false;

			if (ask_code == CON_NEXT)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с монитором МКО");
				break;
			}
		}
		if (ask_code == CON_SUCCESS)
		{
			changeStatusFunc("МКО/МКО-0", "МОН");
			changeStatusFunc("МКО/МКО-1", "МОН");
			toLog(QString("%1: Соединение с монитором МКО успешно установлено").arg(this->objectName()));
			//toProtocol("Сервер КПА-МЧ2: Установлен режим мониторинга шина МКО0 и МКО1.");
			signalObj = &SSignalClass::Instance();

			QObject::connect(this, SIGNAL(timeStamp(QString&)), mon.get(), SLOT(timeStamp(QString&)));
		}
		return true;


	}
	catch(std::exception& err)
	{
		toLog(QString("%1: критическая ошибка при соединении с монитором МКО: %2").arg(this->objectName()).arg(err.what()).toLocal8Bit());
		return true;
	}
}

bool MApplication::ask_user(QString message)
{
	int flag = -1;
	emit QueryOption(message, flag);
	
	if (flag > 0)
		toProtocol(tr("Прервано по запросу оператора."));
	return (flag==0);
}

// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;

QVariantList MApplication::QueryMKOBuf()
{
	return ibkupi_.get_mko_bufer(0);
}

int MApplication::get_OS()
{
	return ibkupi_.get_os(0);
}

float MApplication::get_SEP_P()
{
	return pksep_.get_sep_p();
}

float MApplication::get_SEP_U()
{
	return pksep_.get_sep_u();
}

float MApplication::get_SEP_I()
{
	return pksep_.get_sep_i();
}

int MApplication::checkKsusRackConnection(const KsusRack &rack)
{
	if(rack.state() == QAbstractSocket::UnconnectedState) {
		toProtocol(QString("Соединение с %1 не установлено").arg(rack.objectName()));
		return LOGIC_ERROR;
	}
	else
		return SUCCESS;
}

QMap<QString, QVariant> MApplication::makeSettingsList()
{
	QMap<QString, QVariant> map;
	map["monitor/ip"] = "127.0.0.1";
	map["pk-sep/ip"] = "192.168.0.120";
	map["pk-sep/port"] = 10000;
	map["ibkupi/ip"] = "192.168.0.210";
	map["ibkupi/port"] = 10001;
	
	return map;
}

void MApplication::loadSettings()
{
	pksep_.setIp(server_settings_.getSetting("pk-sep/ip").toString());
	pksep_.setPort(server_settings_.getSetting("pk-sep/port").toUInt());

	ibkupi_.setIp(server_settings_.getSetting("ibkupi/ip").toString());
	ibkupi_.setPort(server_settings_.getSetting("ibkupi/port").toUInt());
}

int MApplication::checkPI8Arg(quint8 arg1, QVariantList arg2)
{
	bool argument_error = false;
	QList<quint8> channel_mode;
	QList<QString> manage_codes;
	QList<int> channel_numbers;
	channel_mode << 0 << 1;
	channel_numbers << 1 << 2 << 3;
	manage_codes << "Отключен" << "Информация" << "Инверсная_информация" << "Логическая_1";
	if (arg2.size() > 3)
	{
		toProtocol("Максимальное кол-во каналов - 3");
		return ARGUMENT_ERROR;
	}
	if (!channel_mode.contains(arg1))
	{
		toProtocol("Недопустимое значение аргумента Режим Выдачи");
		argument_error = true;
	}
	for (int i = 0; i<arg2.size(); i++)
	{
		QVariantList channel = arg2[i].toList();

		if (channel.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый канал: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			argument_error = true;
			continue;
		}
		if (!channel_numbers.contains(channel[0].toUInt()))
		{
			toProtocol(QString("%1 настраиваемый канал: недопустимое значение аргумента Номер Канала").arg(i + 1));
			argument_error = true;
		}
		if (!manage_codes.contains(channel[1].toString()))
		{
			toProtocol(QString("%1 настраиваемый канал: недопустимое значение аргумента Коды Управления").arg(i + 1));
			argument_error = true;
		}
	}
	return argument_error ? ARGUMENT_ERROR : SUCCESS;
}

IcbkInterface::IcbkInterface(Ibkupi* ibkupi_ptr, Icbk* icbk_ptr)
{
	ibkupi_ = ibkupi_ptr;
	icbk_ = icbk_ptr;
}

quint16 IcbkInterface::sendCommand(QString command_name, QVariantList arg, bool chain)
{
	return ibkupi_->addCommand(command_name, arg, chain)->getNumber();
}

const QList<quint16> IcbkInterface::getMkoData()
{
	QVariantList buf = ibkupi_->get_mko_bufer(1);
	QList<quint16> sd;
	QVariantListToQUIntList(buf, &sd);
	return sd;
}

const QList<quint16> IcbkInterface::getMessageData()
{
	return icbk_->getMessage();
}

quint16 IcbkInterface::getVariable(QString name, quint16 first_index, quint16 second_index, quint16 third_index)
{
	return icbk_->getVariables()[name].getData(first_index, second_index, third_index);
}

void IcbkInterface::setVariable(QString name, quint16 value, quint16 first_index, quint16 second_index, quint16 third_index)
{
	icbk_->getVariables()[name].getData(first_index, second_index, third_index) = value;
}

quint16 IcbkInterface::makeMkoCommandWord(bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number)
{
	return ibkupi_->makeMkoCommandWord(read_mode, address, subaddress, sd_number);
}

QVariantList IcbkInterface::makeBaloiMessage(quint16 message_code, quint16 length)
{
	return icbk_->makeBaloiMessage(message_code, length);
}

void IcbkInterface::toProtocol(QString message)
{
	ibkupi_->toProtocol(QString("Ошибка при работе имитатора ЦБК: %1").arg(message));
}

void IcbkInterface::toLog(QString message)
{
	ibkupi_->toLog(message);
}

void IcbkInterface::sbrosPriznakov()
{
	icbk_->getVariables()["САА_УСТАНОВЛЕНА"].getData() = 0;
	icbk_->getVariables()["ДН_ВВЕДЕНА"].getData() = 0;
	icbk_->getVariables()["ЛПЧ_ВКЛЮЧЕНА"].getData() = 0;
}

quint16 IcbkInterface::k_brtk_a(bool LPCH)
{
	quint16 sd = (0x10000 >> icbk_->getVariables()["КОМПЛЕКТ_АЛПС"].getData()) | (0x2000 >> icbk_->getVariables()["КОМПЛЕКТ_МФС"].getData());

	if(icbk_->getVariables()["БУФАР"].getData())
		sd |= 0x80 >> icbk_->getVariables()["БУФАР"].getData();

	if(LPCH)
		sd |= 0x400 >> icbk_->getVariables()["КОМПЛЕКТ_АЛПС"].getData();

	return sd;
}
