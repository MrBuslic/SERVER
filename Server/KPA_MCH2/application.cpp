#include "application.h"
#include "kpa_mch2_socket_rpc.h"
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

MApplication::MApplication(QObject *parent) : QObject(parent),
	pkmt_("192.168.0.200", 7300),
	ikns_("192.168.0.40", 7400),
	/*e4440a_m_("192.168.0.250", 5025),
	e4440a_a_("192.168.0.249", 5025),*/
	server_settings_("kpa_mch2")
{
 	this->QObject::setObjectName("Сервер КПА-МЧ2");

	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(6));

	connect(&pkmt_, SIGNAL(newPI8data(QByteArray)), this, SLOT(proceedPI8data(QByteArray)));
	connect(&pkmt_, SIGNAL(toProtocols(QString)), this, SLOT(toProtocol(QString)));
	connect(&ikns_, SIGNAL(toProtocols(QString)), this, SLOT(toProtocol(QString)));
	connect(signalObj, SIGNAL(toLogs(QString)), this, SIGNAL(toLogs(QString)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(client_list_updated(QStringList)),		this, SIGNAL(client_list_updated(QStringList)), Qt::DirectConnection);

	QString ip_str;
	int slot_port;
	int signal_port;
	ip_str = server_settings_.getSetting("kpa_mch2_server_ip", "").toString();
	slot_port = server_settings_.getSetting("kpa_mch2_server_slot_port", 20011).toInt();
	signal_port = server_settings_.getSetting("kpa_mch2_server_signal_port", 20012).toInt();
	Socket_RPC_SLOT_Thread* rpc_slot_srv = new Socket_RPC_SLOT_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	
	Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();

	freq_table_.insert("f1", 7515);
	freq_table_.insert("f2", 7955);
	freq_table_.insert("f3", 8200);
	freq_table_.insert("f4", 1498);

	unit_list_.insert("Вт", "w");
	unit_list_.insert("мВт", "w");
	unit_list_.insert("дБ", "dbm");
	unit_list_.insert("дБм", "dbm");

	server_settings_.checkFile(makeSettingsList());
	loadSettings();
	pkmt_.moveToThread(&ksusrack_thread_);
	ikns_.moveToThread(&ksusrack_thread_);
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
		ip_str = server_settings_.getSetting("IP_mon", "127.0.0.1").toString();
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
			toLog(QString("%1: Соединение с монитором МКО успешно установлено").arg(this->objectName()));
			//toProtocol("Сервер КПА-МЧ2: Установлен режим мониторинга шина МКО0 и МКО1.");
			signalObj = &SSignalClass::Instance();

			QObject::connect(this,					SIGNAL(timeStamp(QString&)),		mon.get(), SLOT(timeStamp(QString&)));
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
/*
void MApplication::showKsusRackMessages(KsusRack &rack)
{
	if(rack.get_message_list().isEmpty())
		return;
	QString str;
	foreach(str, rack.get_message_list())
		toProtocol(str);
	rack.clearMessageList();
}
*/
int MApplication::checkKsusRackConnection(const KsusRack &rack)
{
	if(rack.state() == QAbstractSocket::UnconnectedState)
	{
		toProtocol(QString("Соединение с %1 не установлено").arg(rack.objectName()));
		return LOGIC_ERROR;
	}
	else
		return SUCCESS;
}

int MApplication::checkOsbArg(QVariantList arg)
{
	bool argument_error = false;
	QList<quint8> imss_numbers;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i<arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();

		if (imss.size() != 7)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 7").arg(i + 1));
			argument_error = true;
			continue;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			argument_error = true;
		}
		else
		{
			if (i && imss_numbers.contains(imss[0].toUInt()))
			{
				toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
				toProtocol(QString("%1 настраиваемый ИМСС: номер ИМСС совпадает с уже заданным ранее").arg(i + 1));
				argument_error = true;
				break;
			}
			else
				imss_numbers << imss[0].toUInt();
		}
		if (imss[1].toUInt() < 1 || imss[1].toUInt() > 46)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер линейки").arg(i + 1));
			argument_error = true;
		}
		if (!pkmt_.get_gs_speed_osb().contains(imss[2].toUInt()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС").arg(i + 1));
			argument_error = true;
		}
		if (!pkmt_.get_receive_mode_osb().contains(imss[3].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Режим приема").arg(i + 1));
			argument_error = true;
		}
		if (!pkmt_.get_clock_speed_shps().contains(imss[4].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Частота ШПС").arg(i + 1));
			argument_error = true;
		}
		if (imss[5].toUInt() < 1 || imss[5].toUInt() > 16)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Ключ ШПС").arg(i + 1));
			argument_error = true;
		}
		if (!pkmt_.get_shps_struct().contains(imss[6].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Структура ШПС").arg(i + 1));
			argument_error = true;
		}
	}
	return argument_error ? ARGUMENT_ERROR : SUCCESS;
}

int MApplication::checkFreqArg(int nomer_imss, int nomer_lin)
{
	bool argument_error = false;
	if (nomer_imss < 1 || nomer_imss > 3) {
		toProtocol("Недопустимое значение аргумента Номер ИМСС");
		argument_error = true;
	}
	if (nomer_lin < 1 || nomer_lin > 46) {
		toProtocol("Недопустимое значение аргумента Номер линейки");
		argument_error = true;
	}
	return argument_error ? ARGUMENT_ERROR : SUCCESS;
}

QMap<QString, QVariant> MApplication::makeSettingsList()
{
	QMap<QString, QVariant> map;
	map["monitor/ip"] = "127.0.0.1";
	map["pk-mt/ip"] = "192.168.0.200";
	map["pk-mt/port"] = 7300;
	map["ikns/ip"] = "192.168.0.40";
	map["ikns/port"] = 7400;
	/*map["e4440a_m/ip"] = "192.168.0.250";
	map["e4440a_m/port"] = 5025;
	map["e4440a_a/ip"] = "192.168.0.249";
	map["e4440a_a/port"] = 5025;
	*/
	return map;
}

void MApplication::loadSettings()
{
	pkmt_.setIp(server_settings_.getSetting("pk-mt/ip").toString());
	pkmt_.setPort(server_settings_.getSetting("pk-mt/port").toUInt());

	ikns_.setIp(server_settings_.getSetting("ikns/ip").toString());
	ikns_.setPort(server_settings_.getSetting("ikns/port").toUInt());

	//e4440a_m_.setIp(server_settings_.getSetting("e4440a_m/ip").toString());
	//e4440a_m_.setPort(server_settings_.getSetting("e4440a_m/port").toUInt());

	//e4440a_a_.setIp(server_settings_.getSetting("e4440a_a/ip").toString());
	//e4440a_a_.setPort(server_settings_.getSetting("e4440a_a/port").toUInt());
}

int MApplication::addInstrument(QString name, QString ip, int port)
{
	if (instruments_map_.contains(name))
	{
		toProtocol(QString("Ошибка добавления инструмента %1: такой иструмент уже есть в списке").arg(name));
		return ksus_rack_codes::error;
	}
	else
	{
		MTOOLS * device_pointer = new MTOOLS(ip, port);
		device_pointer->moveToThread(&ksusrack_thread_);
		instruments_map_.insert(name, device_pointer);
		return ksus_rack_codes::success;
	}
}

int MApplication::removeInstrument(QString name)
{
	int res = instruments_map_.value(name)->sendCommand("disconnect", true);
	if (res)
		toProtocol(QString("Ошибка удаления инструмента %1: инструмент не отключен").arg(name));
	else
	{
		instruments_map_.value(name)->deleteLater();
		instruments_map_.remove(name);
	}
	return res;
}