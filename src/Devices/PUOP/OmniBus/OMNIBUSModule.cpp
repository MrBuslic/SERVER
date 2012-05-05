#include "hwmodule.h"

#include "OMNIBUSModule.h"
#include "table.h"

#pragma warning (push, 1) 
#include <QApplication>
#include <QSettings>
#pragma warning (pop)

bool OMNIBUSModule::send_directive(const QString& IMYA, int konf)
{
	QList<QVariant> tmp_list;
	if (directives.find(IMYA) == directives.end())
		throw std::exception((QString("Директива %1 не найдена").arg(IMYA)).toLocal8Bit());

	DIRECTIVE_PAIR tmp_data = directives[IMYA];
	tmp_list << konf;
	return Apply_command("ВКЛ_УСТРОЙСТВ", (**this)->getSourceChannel(), tmp_data.first/*code*/, tmp_data.second/*timeout*/, tmp_list);
}
bool OMNIBUSModule::send_ks_sd_tpo(int KS, QVariantList& SD)
{
	return Apply_command("ВЫДАТЬ_КМД", (**this)->getSourceChannel(), 0, KS, SD);
}

bool OMNIBUSModule::Apply_command(const QString& IMYA, CHANNELS chan, int A, int P_A, const QList<QVariant>& SDN_)
{
	OMNI_COMMAND::const_iterator cmd = commands.find(IMYA);

	if(cmd == commands.end())//если команда не найдена, то это скорее всего Ф4
	{
		QString tmp(IMYA);
		F4_COMMAND f4_code;
		if (IMYA.startsWith("АБ"))//если в имени присутствует "АБ", то нужно их убрать и вызывать через ТПО
		{
			tmp.remove(0,2);
			cmd = commands.find("АБФ4");
		}
		else
			cmd = commands.find("Ф4");
		if((**this)->f4_flag(tmp, f4_code))
		{
			P_A = f4_code;//получение кода команды
		}
		else
			throw std::exception((QString("Команда %1 не найдена").arg(IMYA)).toLocal8Bit());
	}
	
	CMD_EXECUTOR func = cmd.value(); 
	(**this)->set_exchange_flag(false);
	bool tmp_flag = ((**this)->*func)(chan, A, P_A, SDN_);
	(**this)->set_exchange_flag(true);
	return tmp_flag;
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
		status["МКО/МКО-1"]= "ОУ";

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
void OMNIBUSModule::VYDAT_SP(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool kpi)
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
			err_msg += QString("Слово данных %1 не задано. Требуется слово вида %2\n").arg(i + 1).arg(words.at(i).c_str());
			continue;
		}

		if(!contains)//Если пользователь не заменил слово, берем из таблицы
			tmp_map[i] = QString(words.at(i).c_str());
		else//Иначе проверяем, что он нам понаписал
		{
			for(DATA_WORDS::value_type::size_type j = 0; j < words.at(i).size(); ++j)
			{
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
		dest_chan = (**this)->getSourceChannel();
	}
	else
		dest_chan = (**this)->getSelectedChannel();

	QVariantList data;
	for(int i = 0; i < tmp_map.size(); ++i)
		data.append(tmp_map[i].toInt(NULL, 16));

	Apply_command(command_name, dest_chan, cmd->second.get<2>(), cmd->second.get<3>(), data);
}