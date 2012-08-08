#include "hwmodule.h"

#include "OMNIBUSModule.h"
#include "table.h"

#pragma warning (push, 0) 
#include <QApplication>
#include <QSettings>
#pragma warning (pop)

#include <exception>
#include <boost\bind.hpp>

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
		tmp_plus_timeout*1000;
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
	OMNI_COMMAND::const_iterator cmd = commands.find(IMYA);
	CHANNELS chan;
	if (IMYA.startsWith("АБ"))
		chan = (**this)->getSourceChannel();
	else
		chan = (**this)->getSelectedChannel();
	if(cmd == commands.end())//если команда не найдена, то это скорее всего Ф4
	{
		QString tmp(IMYA);
		F4_COMMAND f4_code;
		if (IMYA.startsWith("АБ"))//если в имени присутствует "АБ", то нужно их убрать и вызывать через ТПО
		{
			tmp.remove(0,2);
			cmd = commands.find("АБФ4");
			chan = (**this)->getSourceChannel();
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
	
	((**this)->*cmd.value())(chan, A, P_A, SDN_);//Вызываем функции объекта OMNIBUSModuleDevice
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

	(**this)->TransferCommand((**this)->getSourceChannel(), &SDN_, words_k, _timeout);
}
