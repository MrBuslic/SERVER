#include "hwmodule.h"

#include "OMNIBUSModuleBU.h"
#include "table.h"

OMNIBUSModuleBU::OMNIBUSModuleBU(): /*dataReceivedMutex(CreateEvent(0,true, false, NULL)),*/ auto_bus(false), monitor(NULL)
{
	RenewDevices();

	mko_addresses.insert(2, CHANNEL_2);
	mko_addresses.insert(3, CHANNEL_2);
	mko_addresses.insert(4, CHANNEL_2);
	mko_addresses.insert(5, CHANNEL_2);
	mko_addresses.insert(6, CHANNEL_2);
	mko_addresses.insert(7, CHANNEL_2);
	mko_addresses.insert(9, CHANNEL_2);

	mko_addresses.insert(12, CHANNEL_2);
	mko_addresses.insert(13, CHANNEL_2);
	mko_addresses.insert(18, CHANNEL_2);
	mko_addresses.insert(19, CHANNEL_2);
	mko_addresses.insert(20, CHANNEL_2);
	mko_addresses.insert(21, CHANNEL_2);

	mko_addresses.insert(10, CHANNEL_1);
	mko_addresses.insert(11, CHANNEL_1);
	mko_addresses.insert(23, CHANNEL_1);
	mko_addresses.insert(24, CHANNEL_1);

	mko_addresses.insert(14, CHANNEL_1);
	mko_addresses.insert(15, CHANNEL_1);
	mko_addresses.insert(16, CHANNEL_1);
	mko_addresses.insert(17, CHANNEL_1);
	mko_addresses.insert(27, CHANNEL_1);
	mko_addresses.insert(22, CHANNEL_1);


	type_ks = BTI1553_ValPackCWD(1/*adr*/, 0, TYPE_IN, 1);
	code_ks = BTI1553_ValPackCWD(1/*adr*/, 0, RESP_IN, 1);
	data_ks = BTI1553_ValPackCWD(1/*adr*/, 0, DATA_IN, 1);
}

void OMNIBUSModuleBU::RenewDevices()
{
	AddDevice<OMNIBUSModuleDevice>("МКО", "0");
}

bool OMNIBUSModuleBU::setMonitor(commonLib::MonAppl* _monitor)
{
	monitor = _monitor;
	return !monitor->isNull();
}

bool OMNIBUSModuleBU::selfTest(const QString& device)
{
	return true;
}

OMNI_Abonent* OMNIBUSModuleBU::getDefaultAbonent(CHANNELS chan) const
{
	return (**this)->getAbonent(chan, OMNIBUSModuleDevice::MKPA_ADDRESS);
}


void OMNIBUSModuleBU::send_SK(int KS, QList<int> IS, int receive_words)
{
	send_word(KS, SK_KS);
	for (int i=0; i< IS.count()-1; i++)
		send_word(IS.at(i), SK_IS);
	send_word(IS.last(), SK_IS, receive_words);
}
void OMNIBUSModuleBU::send_word(int _data, DON_CODES don_code, int receive_words)
{
	OMNI_Abonent* abonent = getDefaultAbonent((**this)->getSourceChannel());
	unsigned short tmp_type[1];
	tmp_type[0] = BU_SK;
	unsigned short tmp_don[1];
	tmp_don[0] = don_code;
	unsigned short tmp_data[2];
	std::copy((short*)(&_data), (short*)(&_data)+1, tmp_data);

	abonent->send_data_async(TYPE_OUT, 1, tmp_type);
	abonent->send_data_async(CODE_OUT, 1, tmp_don);
	abonent->send_data_async(DATA_OUT, 2, tmp_data);

	int type_flag;
	int code_flag;
	int data_flag;

	QVariantList type_data;
	QVariantList code_data;
	QVariantList data_data;

	monitor->set_awaited_ks(type_ks, type_flag, type_data);
	monitor->set_awaited_ks(code_ks, code_flag, code_data);
	if (receive_words != 0)
	{
		data_ks = BTI1553_ValPackCWD(1/*adr*/, 0, DATA_IN, receive_words);
		monitor->set_awaited_ks(data_ks, data_flag, data_data);
	}

	foi_handler->CBK_interupt();

	QTime begin_time = QTime::currentTime();
	while(begin_time.msecsTo(QTime::currentTime()) < wait_time)
	{
		if (type_flag == 1)
		{
			if (type_data.isEmpty() || !type_data[0].canConvert(QVariant::List))
				throw std::exception("Получен пустой массив данных для кода запроса (ошибка СПО МКПА)");
			if ((type_data[0].toList().at(0).toInt() & 0x8000) != 0)
				throw std::exception("СПО БУ передало отрицательную квитанцию на код запроса");
		}
		if (code_flag > 0)
		{
			if (code_data.isEmpty() || !code_data[0].canConvert(QVariant::List))
				throw std::exception("Получен пустой массив данных для кода донесения (ошибка СПО МКПА)");
			if (!type_flag)
				throw std::exception("Нарушена логика работы СПО БУ: получена квитанция о коде донесения, хотя квитанция о коде запроса не получена");
			int tmp_code = code_data[0].toList().at(0).toInt();

			if (tmp_code == 0xFF00)
				throw std::exception("СПО БУ передало отрицательную квитанцию на код донесения");
			else if (tmp_code != 0x00FF)
				throw std::exception(QString("СПО БУ передало неизвестную квитанцию на код донесения (%1)").arg(tmp_code).toLocal8Bit().data());
			if (code_flag == 2)
			{
				tmp_code = code_data[1].toList().at(0).toInt();
				if (tmp_code == 0xFF00)
					throw std::exception("СПО БУ передало отрицательную квитанцию на прочитанные данные");
				else if (tmp_code != 0x00FF)
					throw std::exception(QString("СПО БУ передало неизвестную квитанцию на прочитанные данные (%1)").arg(tmp_code).toLocal8Bit().data());

			}
		}
		
		if (receive_words != 0)
		{
			if (data_flag == 1)
			{
				if (data_data.isEmpty() || !data_data[0].canConvert(QVariant::List))
					throw std::exception("Получен пустой массив данных для полученных данных (ошибка СПО МКПА)");
				if (code_flag != 2)
					throw std::exception("Нарушена логика работы СПО БУ: получены данные в 4-й подадрес без квитанции об успешном приеме команды");
				(**this)->val = data_data[0].toList();
			}
		}

		if ( (type_flag == 1) && (code_flag == 2) && ( (receive_words == 0) || (data_flag == 1) ) )
			break;
	}

	if (begin_time.msecsTo(QTime::currentTime()) >= wait_time)
		throw std::exception(QString("Все необходимые ответы не были получены за время %1мс").arg(wait_time).toLocal8Bit().data());

}

//void OMNIBUSModuleBU::ExecuteFromList(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool tpo)
//{
//	/*SDN_ZNACHENIEN_ - <СДi, ЗНАЧ>*/
//	KPI_COMMANDS::const_iterator cmd = kpi_commands.find(IMYA.toStdString());
//	if(cmd == kpi_commands.end())
//		throw std::exception("Вызов неизвестной команды");
//
//	QMap<int, QString> tmp_map;
//	QVector<QVariant> vec = SDN_ZNACHENIEN_.toVector();
//
//	//Получаем map со славами переданными пользователем
//	for(int i = 0; i < vec.size(); ++i)
//	{
//		auto lst = vec[i].toList();
//		if(!lst.empty())
//			tmp_map[lst.at(0).toInt()] = QString("%1").arg(lst.at(1).toInt(), 4, 16, QChar('0')).toUpper();
//	}
//
//	//Пройти по всем эталонам и проверить заданные константы и заполнение Хов
//	const DATA_WORDS& words = cmd->second.get<4>();
//	QString err_msg = "";
//	for(DATA_WORDS::size_type i = 0; i < words.size(); ++i)
//	{
//		bool contains = tmp_map.contains(i);
//		if((words.at(i).find_first_of('X') != std::string::npos) && !contains)//Если в строке есть Х, а пользователь слово не предоставил
//		{
//			err_msg += QString("Выдача %1. Слово данных %2 не задано. Требуется слово вида %3\n").arg(IMYA).arg(i + 1).arg(words.at(i).c_str());
//			continue;
//		}
//
//		if(!contains)//Если пользователь не заменил слово, берем из таблицы
//			tmp_map[i] = QString(words.at(i).c_str());
//		else//Иначе проверяем, что он нам понаписал
//		{
//			for(DATA_WORDS::value_type::size_type j = 0; j < words.at(i).size(); ++j)
//			{
//					if(words.at(i).find_first_of('X') != std::string::npos)
//						if(words.at(i).at(j) != 'X' && tmp_map[i].at(j) != words.at(i).at(j))
//							err_msg += QString("Выдача %1. Нарушен шаблон ввода 0x%1 в %2 слове в %3 символе\n").arg(IMYA).arg(words.at(i).c_str()).arg(i).arg(j);
//			}
//		}
//	}
//
//	if(err_msg != "")
//		throw std::exception(err_msg.toLocal8Bit());
//
//	QVariantList data;
//	for(int i = 0; i < tmp_map.size(); ++i)
//		data.append(tmp_map[i].toInt(NULL, 16));
//
//	QString command_name = QString(cmd->second.get<0>().c_str());
//
//	if (tpo)//Выдать через ТПО
//		command_name.insert(0,"АБ");
//
//	ExecuteCmd(boost::bind(&OMNIBUSModule::Apply_commandImpl, this, command_name, cmd->second.get<2>(), cmd->second.get<3>(), data), tpo);
//}
