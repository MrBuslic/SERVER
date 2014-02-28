#include "application.h"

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

MApplication::MApplication(QObject *parent) : QObject(parent), m_config("Cometa", "СПО КПА-МЧ"), 
	pkmt_("192.168.0.200", 7300, parent),
	ikns_("192.168.0.40", 7400, parent),
	e4440a_m_("192.168.0.250", 5025, parent),
	e4440a_a_("192.168.0.249", 5025, parent)
{
 	this->QObject::setObjectName("Сервер КПА-МЧ №2");

	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	
	connect(signalObj, SIGNAL(toLogs(QString)), this, SIGNAL(toLogs(QString)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(client_list_updated(QStringList)),		this, SIGNAL(client_list_updated(QStringList)), Qt::DirectConnection);

	freq_table_.insert("f1", 7515);
	freq_table_.insert("f2", 7955);
	freq_table_.insert("f3", 8200);
	freq_table_.insert("f4", 1498);

	unit_list_.insert("Вт", "w");
	unit_list_.insert("мВт", "w");
	unit_list_.insert("дБ", "dbm");
	unit_list_.insert("дБм", "dbm");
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

void MApplication::showKsusRackMessages(KsusRack &rack)
{
	if(rack.get_message_list().isEmpty())
		return;
	QString str;
	foreach(str, rack.get_message_list())
		toProtocol(str);
	rack.clearMessageList();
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