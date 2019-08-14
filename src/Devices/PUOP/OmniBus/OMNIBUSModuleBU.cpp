#include "hwmodule.h"

#include "OMNIBUSModuleBU.h"
#include "table.h"

OMNIBUSModuleBU::OMNIBUSModuleBU(): monitor(NULL)
{
	RenewDevices();

	type_ks = OMNIBUS_INTERFACE::FormCmdWord(OWN_ADDRESS, TYPE_IN, 1, false);
	code_ks = OMNIBUS_INTERFACE::FormCmdWord(OWN_ADDRESS, RESP_IN, 1, false);
	data_ks = OMNIBUS_INTERFACE::FormCmdWord(OWN_ADDRESS, DATA_IN, 32, false);
}

void OMNIBUSModuleBU::RenewDevices()
{
	AddDevice<OMNIBUSModuleDeviceBU>("OmniBusBoxBU", "0");
}

bool OMNIBUSModuleBU::selfTest(const QString& device)
{
	return true;
}

OMNI_Abonent* OMNIBUSModuleBU::getDefaultAbonent(CHANNELS chan) const
{
	return cur_dev->getAbonent(chan, OMNIBUSModuleDevice::MKPA_ADDRESS);
}


void OMNIBUSModuleBU::send_SK(unsigned int KS, QList<unsigned int> IS, int receive_words, int wait_time)
{
	send_word(KS, SK_KS, receive_words, wait_time);
	for (int i = 0; i < IS.count(); i++)
	{
		QCoreApplication::processEvents();
		send_word(IS.at(i), SK_IS);
	}
}

void OMNIBUSModuleBU::KSFound(int KS, int chan, QVariantList data, int os)
{
	QMap<int, AWAITED_MSG>::iterator itr = awaited_msgs.find(KS);
	if ( (itr != awaited_msgs.end()) && (itr->chan == chan) )
	{
		{
			QMutexLocker lock(&KS_found_mut);
			itr->flag++;
			itr->data << QVariant(data);
			itr->os << os;
		}
		//SSignalClass::Instance().toProtocol(QString("right ks 0x%1 chan %2 flag %3").arg(KS, 4, 16, QChar('0')).arg(chan).arg(itr->flag));
		SSignalClass::Instance().toLog(QString("Зафиксировано ожидаемое КС 0x%1 канал %2 обнаружений %3. Размер данных %4, ОС %5").arg(KS, 4, 16, QChar('0')).arg(chan).arg(itr->flag).arg(data.count()).arg(os));
	}
	/*
	else
		SSignalClass::Instance().toProtocol(QString("wrong ks 0x%1 chan %2").arg(KS).arg(chan));
	*/

}

void OMNIBUSModuleBU::set_awaited_ks(int KS, int chan)
{
	if (chan == -1)
		chan = cur_dev->getSourceChannel();
	QMap<int, AWAITED_MSG>::iterator itr = awaited_msgs.find(KS);
	if (itr == awaited_msgs.end())
	{
		awaited_msgs.insert(KS, AWAITED_MSG(chan));
		monitor->set_awaited_ks(KS);
	}
}

void OMNIBUSModuleBU::clear_awaited_ks(int KS)
{
	if (KS == 0)
	{
		awaited_msgs.clear();
		monitor->clear_awaited_ks(KS);
	}
	QMap<int, AWAITED_MSG>::iterator itr = awaited_msgs.find(KS);
	if (itr != awaited_msgs.end())
	{
		awaited_msgs.remove(KS);
		monitor->clear_awaited_ks(KS);
	}
}

int OMNIBUSModuleBU::get_awaited_msg(int KS, QVariantList& _data, int& _os)
{
	QMap<int, AWAITED_MSG>::iterator itr = awaited_msgs.find(KS);
	if (itr != awaited_msgs.end())
	{
		//if (itr->flag != 1)
		//	return 0;
		if (itr->data.isEmpty())
			_data = QVariantList();
		else
			_data = itr->data.last().toList();
		if (!itr->os.isEmpty())
			_os = itr->os.last().toInt();
		return itr->flag;
	}
	return 0;
}

void OMNIBUSModuleBU::send_command(BU_CODES code, int wait_time)
{
	OMNI_Abonent* abonent = getDefaultAbonent(cur_dev->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");
	unsigned short tmp_type[1] = { code } ;

	abonent->send_data_async(TYPE_OUT, 1, tmp_type);

	clear_awaited_ks(type_ks);
	//clear_awaited_ks(0);//сброс всех

	set_awaited_ks(type_ks);

	foi_handler->CBK_interupt();

	/////////////////////////////////////////////

	//OMNI_Controller* controller =cur_dev->getController(CHANNEL_1);
	//unsigned short aa = 0x0000 + BU_SK;
	//controller->send_data(1, TYPE_IN, 1, &aa);

	/////////////////////////////////////////////

	QTime begin_time = QTime::currentTime();
	while(true)
	{
		QMutexLocker lock(&KS_found_mut);
		QApplication::processEvents();
		int & type_flag = awaited_msgs[type_ks].flag;
		QVariantList & type_data = awaited_msgs[type_ks].data;
		if (type_flag == 1)
		{
			if (type_data.isEmpty() || !type_data[0].canConvert(QVariant::List))
				throw std::exception("Получен пустой массив данных для кода запроса (ошибка СПО МКПА)");
			if ((type_data[0].toList().at(0).toInt() & 0x8000) != 0)
				throw std::exception("СПО БУ передало отрицательную квитанцию на код запроса");
		}

		if ( (type_flag == 1) )
			break;

		if (begin_time.msecsTo(QTime::currentTime()) >= wait_time)
			throw std::exception(QString("Ответ не был получен за время %1мс").arg(wait_time).toStdString().c_str());

	}

	//////////////////////////ГРЯЗНАЯ ХРЕНЬ ДЛЯ ЗАТЫКАНИЯ ФРОЛОВА/////////////////////////////////////
	tmp_type[0] = 0;

	abonent->send_data_async(TYPE_OUT, 1, tmp_type);
	//////////////////////////ГРЯЗНАЯ ХРЕНЬ ДЛЯ ЗАТЫКАНИЯ ФРОЛОВА/////////////////////////////////////

}

void OMNIBUSModuleBU::send_word(unsigned int _data, DON_CODES don_code, int receive_words, int wait_time)
{
	OMNI_Abonent* abonent = getDefaultAbonent(cur_dev->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	SSignalClass::Instance().toProtocol(QString("Отправка 0x%1").arg(_data, 4, 16, QChar('0')));

	unsigned short tmp_type[1];
	tmp_type[0] = BU_SK;
	unsigned short tmp_don[1];
	tmp_don[0] = don_code;
	unsigned short tmp_data[2];
	tmp_data[0] = ((short*)(&_data))[0];
	tmp_data[1] = ((short*)(&_data))[1];
	//std::copy((short*)(&_data), ((short*)(&_data))+1, tmp_data);

	abonent->send_data_async(TYPE_OUT, 1, tmp_type);
	abonent->send_data_async(CODE_OUT, 1, tmp_don);
	abonent->send_data_async(DATA_OUT, 2, tmp_data);

	//clear_awaited_ks(0);//сброс всех
	clear_awaited_ks(type_ks);
	clear_awaited_ks(code_ks);
	clear_awaited_ks(data_ks);


	set_awaited_ks(type_ks);
	set_awaited_ks(code_ks);
	if (receive_words != 0)
	{
		data_ks = OMNIBUS_INTERFACE::FormCmdWord(OWN_ADDRESS, DATA_IN, receive_words, false);
		set_awaited_ks(data_ks);
	}
	bool op_success = false;

	for (int i = 0; i < 3; i++)
	{
		if (i > 0)
			SSignalClass::Instance().toProtocol(QString("Повторная отправка 0х%1").arg(_data, 4, 16, QChar('0')));

		foi_handler->CBK_interupt();

		/////////////////////////////////////////////

		//OMNI_Controller* controller =cur_dev->getController(CHANNEL_1);
		//unsigned short aa = 0x0000 + BU_SK;
		//controller->send_data(1, TYPE_IN, 1, &aa);
		//unsigned short bb = 0x00FF;
		//Sleep(100);
		//controller->send_data(1, RESP_IN, 1, &bb);
		//unsigned short dd = 0x00FF;
		//Sleep(100);
		//controller->send_data(1, RESP_IN, 1, &dd);
		//unsigned short* cc = new unsigned short[32];
		//for (int i = 0; i < 32; i++)
		//	cc[i] = i;
		//Sleep(100);
		//controller->send_data(1, DATA_IN, 32, cc);

		/////////////////////////////////////////////
		QTime begin_time = QTime::currentTime();
		try {
			
			while (true)
			{
				QApplication::processEvents();
				int code_flag, type_flag;
				{
					QMutexLocker lock(&KS_found_mut);

					type_flag = awaited_msgs[type_ks].flag;
					QVariantList & type_data = awaited_msgs[type_ks].data;
					code_flag = awaited_msgs[code_ks].flag;
					QVariantList & code_data = awaited_msgs[code_ks].data;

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
						int & data_flag = awaited_msgs[data_ks].flag;
						QVariantList & data_data = awaited_msgs[data_ks].data;
						if (data_flag == 1)
						{
							if (data_data.isEmpty() || !data_data[0].canConvert(QVariant::List))
								throw std::exception("Получен пустой массив данных для полученных данных (ошибка СПО МКПА)");
							//if (code_flag != 2)
							//	throw std::exception("Нарушена логика работы СПО БУ: получены данные в 4-й подадрес без квитанции об успешном приеме команды");
							cur_dev->val = data_data[0].toList();
						}
					}

				}

				if ((type_flag == 1) && (code_flag == 2) && ((receive_words == 0) || (awaited_msgs[data_ks].flag == 1)))
				{
					op_success = true;
					break;
				}

				if (begin_time.msecsTo(QTime::currentTime()) >= wait_time)
				{
					if ((type_flag == 0) && (code_flag == 0))
						break;
					throw std::exception(QString("Все необходимые ответы не были получены за время %1мс").arg(wait_time).toLocal8Bit().data());
				}

			}
		}
		catch (std::exception& e)
		{

			//////////////////////////ГРЯЗНАЯ ХРЕНЬ ДЛЯ ЗАТЫКАНИЯ ФРОЛОВА/////////////////////////////////////
			tmp_type[0] = 0;
			abonent->send_data_async(TYPE_OUT, 1, tmp_type);
			abonent->send_data_async(CODE_OUT, 1, tmp_type);
			abonent->send_data_async(DATA_OUT, 1, tmp_type);
			//////////////////////////ГРЯЗНАЯ ХРЕНЬ ДЛЯ ЗАТЫКАНИЯ ФРОЛОВА/////////////////////////////////////
			throw e;
		}

		int exchange_time = begin_time.msecsTo(QTime::currentTime());

		if (exchange_time < 500)
			Sleep(500 - exchange_time);

		if (op_success)
			break;
	}

	if (!op_success)
		throw std::exception("Три попытки выдать слово провалились.");
	//////////////////////////ГРЯЗНАЯ ХРЕНЬ ДЛЯ ЗАТЫКАНИЯ ФРОЛОВА/////////////////////////////////////
	tmp_type[0] = 0;
	abonent->send_data_async(TYPE_OUT, 1, tmp_type);
	abonent->send_data_async(CODE_OUT, 1, tmp_type);
	abonent->send_data_async(DATA_OUT, 1, tmp_type);
	//////////////////////////ГРЯЗНАЯ ХРЕНЬ ДЛЯ ЗАТЫКАНИЯ ФРОЛОВА/////////////////////////////////////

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
