#include "application.h"

int MApplication::USTANOVIT_OBMEN_MKO(int NOMER)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setSelectedChannel(CHANNELS(NOMER));
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setLineC(LINIYA == "О");
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::USTANOVIT_ISKAZHENIYA_MKO()
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setDeviationC(true);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;	
}

int MApplication::SNYAT_ISKAZHENIYA_MKO()
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setDeviationC(false);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1)
{
	return VYDAT_NEP("ЗАПАБ", A, P_A, SD1);
}

int MApplication::CHTENIE_AB_NEP(int A, int P_A, int CHSD)
{
	QVariantList tmp_lst;
	tmp_lst << CHSD;
	int res = VYDAT_NEP("ЧТАБ", A, P_A, tmp_lst);
	emit dataReady();
	return res;
}

int MApplication::VYDAT_OU_NEP(QString IMYA, int A)
{
	return VYDAT_NEP(IMYA, A, 31, QVariantList());
}

int MApplication::VYDAT_NEP_SP(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	return VYDAT_SP(IMYA, SD1_ZNACHENIE1, false);
}

int MApplication::VYDAT_NEP_KOM(int KS, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->SendKsSd((*tmp_handler)->getSelectedChannel(), KS, SD1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1)
{
	return VYDAT_NEP("АБЗАПАБ", A, P_A, SD1);
}

int MApplication::CHTENIE_AB_TPO(int A, int P_A, int CHSD)
{
	QVariantList tmp_lst;
	tmp_lst << CHSD;
	int res = VYDAT_NEP("АБЧТАБ", A, P_A, tmp_lst);
	emit dataReady();
	return res;
}

int MApplication::VYDAT_OU_TPO(QString IMYA, int A)
{
	return VYDAT_NEP(IMYA.insert(0, "АБ"), A, 31, QVariantList());
}

int MApplication::VYDAT_TPO_SP(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	return VYDAT_SP(IMYA, SD1_ZNACHENIE1, true);
}

int MApplication::VYDAT_TPO_KOM(int KS, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_ks_sd_tpo(KS, SD1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}


int MApplication::ZADAT_DANNYE(int A, int P_A, QVariantList SDN_)
{
	try
	{
		if(A > 31)
			throw std::exception("Недопустимый адрес абонента");

		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		OMNI_Abonent* abonent = (*tmp_handler)->getAbonent((*tmp_handler)->getSelectedChannel(), A);
		
		if (abonent == NULL)
			throw std::exception("Выполнение невозможно. Имитатора абонента с таким адресом не существует");

		int cnt = SDN_.count();
		if(cnt > 32)
			throw std::exception("Превышение числа СД");

		
		boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
		for (int i = 0; i < cnt; i++)
			words[i] = static_cast<unsigned short>(SDN_[i].toUInt());

		abonent->send_data_async(P_A, cnt, words.get());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}


int MApplication::VYDAT_DIR(QVariantList SK1, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		(*tmp_handler)->SendDir((*tmp_handler)->getSourceChannel(), SK1, SD1);

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

//несмотря на суффикс "неп" функция обрабатывает все команды мко
int MApplication::VYDAT_NEP(QString IMYA, int A, int P_A, const QList<QVariant>& SDN_)//+
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		CHANNELS dest_chan;
		if (IMYA.startsWith("АБ"))
		{//выдача через ТПО
			dest_chan = (*tmp_handler)->getSourceChannel();//выдача команды будет происходить по каналу, установленному в фунции "МКО_ОУ"
			(*tmp_handler)->setTargetChannel((*tmp_handler)->getSelectedChannel());//запоминание целевого канала для передачи его в ТПО
			monitor->set_awaited_msg((int)(*tmp_handler)->getSelectedChannel(), A);//задать монитору ожидание по выбранному каналу и заданному адресу
		}
		else
		{//непосредственная выдача
			dest_chan = (*tmp_handler)->getSelectedChannel();//выдача команды будет по целевому каналу
			monitor->want_to_get();
		}

		tmp_handler.Apply_command(IMYA, dest_chan, A, P_A, SDN_);
		if (IMYA.startsWith("АБ"))
		{
			write_OS( monitor->retrieve_awaited() );
			//toProtocol(QString("ТПО Ответное слово: ")+QString::number((*tmp_handler)->monitor->retrieve_awaited()));
		}
		else
		{
			int cwd = 0;
			write_OS( monitor->retrieve(cwd) );
			if (cwd != (*tmp_handler)->get_cwd() )
			{
				toProtocol(QString("Командное слово (0x%1) не совпадает с ожидаемым (0x%2).").arg(cwd, 4, 16, QChar('0')).arg((*tmp_handler)->get_cwd(), 4, 16, QChar('0')));
				return 1;
			}
			//toProtocol(QString("НЕП Ответное слово: ")+QString::number(swd)+QString(" командное слово: ")+QString::number(cwd));
		}
		if (get_OS() & SWD1553_BUSY)
		{
			throw std::exception("Абонент занят");
		}
		if (get_OS() & SWD1553_SSF)
		{
			throw std::exception("Неисправность абонента");
		}

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYDAT_SP(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool kpi)
{
	try
	{
		/*SDN_ZNACHENIEN_ - <СДi, ЗНАЧ>*/
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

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
				err_msg += QString("Слово данных %1 не задано. Требуется слово вида %2\n").arg(i + 1).arg(words.at(i).c_str());
				continue;
			}

			if(!contains)//Если пользователь не замеил слово, берем из таблицы
				tmp_map[i] = QString(words.at(i).c_str());
			else//Иначе проверяем, что он нам понаписал
			{
				for(DATA_WORDS::value_type::size_type j = 0; j < words.at(i).size(); ++j)
				{
					if(words.at(i).find_first_of('X') != std::string::npos)
						if(words.at(i).at(j) != 'X' && tmp_map[i].at(j) != words.at(i).at(j))
							err_msg += QString("Нарушен шаблон ввода 0x%1 в %2 слове в %3 символе\n").arg(words.at(i).c_str()).arg(i).arg(j);
				}
			}
		}

		if(err_msg != "")
			throw std::exception(err_msg.toAscii());

		QString command_name = QString(cmd->second.get<0>().c_str());

		CHANNELS dest_chan;
		if (kpi)//Выдать через ТПО
		{
			command_name.insert(0,"АБ");
			dest_chan = (*tmp_handler)->getSourceChannel();
		}
		else
			dest_chan = (*tmp_handler)->getSelectedChannel();

		QVariantList data;
		for(int i = 0; i < tmp_map.size(); ++i)
			data.append(tmp_map[i].toInt(NULL, 16));

		if (command_name.startsWith("АБ"))
		{//выдача через ТПО
			monitor->set_awaited_msg((int)(*tmp_handler)->getSelectedChannel(), cmd->second.get<2>());//задать монитору ожидание по выбранному каналу и заданному адресу
		}
		else
		{//непосредственная выдача
			monitor->want_to_get();
		}

		tmp_handler.Apply_command(command_name, dest_chan, cmd->second.get<2>(), cmd->second.get<3>(), data);

		if (command_name.startsWith("АБ"))
		{
			write_OS( monitor->retrieve_awaited() );
		}
		else
		{
			int cwd = 0;
			write_OS( monitor->retrieve(cwd) );
			if (cwd != (*tmp_handler)->get_cwd() )
			{
				toProtocol(QString("Командное слово (0x%1) не совпадает с ожидаемым (0x%2).").arg(cwd, 4, 16, QChar('0')).arg((*tmp_handler)->get_cwd(), 4, 16, QChar('0')));
				return 1;
			}
		}
		if (get_OS() == SWD1553_BUSY)
		{
			throw std::exception("Абонент занят");
		}
		if (get_OS() == SWD1553_SSF)
		{
			throw std::exception("Неисправность абонента");
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;

}

int MApplication::NOMER_KU(QVariantList IMYA, QVariantList& NOMER){return NOT_IMPLEMENTED;}
int MApplication::IMYA_KU(QVariantList NOMER, QVariantList& IMYA){return NOT_IMPLEMENTED;}

int MApplication::ZADAT_NAPRYAZHENIE(int NAPR)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		(*tmp_handler)->setVoltage(NAPR);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}