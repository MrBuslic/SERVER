#include "hwmodule.h"

#include "OMNIBUSModule.h"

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