#include "OMNI_controller.h"
#include "omnibus.h"

#include <boost/format.hpp>
#include <stdexcept> 

F4_COMMAND operator ++ (F4_COMMAND& V, int)
{
	return V = F4_COMMAND(int(V)+1);
}
F4_COMMAND operator ++ (F4_COMMAND& V)
{
	return V = F4_COMMAND(int(V)+1);
}

OMNI_Controller::OMNI_Controller(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel)
{
	card_interface = omni_interface;
	cur_channel = channel;
	cur_core = card_interface->getCurCore();

	int errval = BTI1553_BCConfig(BCCFG1553_DEFAULT/*|BCCFG1553_TERMONAB*/, cur_channel, cur_core);	/*Configure the core*/

	if (errval < 0)
		throw OMNI_CTRL_Error((boost::format("Ошибка конфигурирования канала %i в режиме контроллера (код ошибки 0x%X)") % cur_channel % errval).str().c_str(),errval);

	BTI1553_BCSchedFrame(FRAME_WIDTH_MKSEC, cur_channel, cur_core);

	for(F4_COMMAND a = F4_COMMAND(BEGIN + 1); a != RESERVE; ++a)
		commands[a] = std::make_pair(true/*прием/передача*/, false/*со словом данных*/);
	for(F4_COMMAND a = F4_COMMAND(RESERVE + 1); a != END; ++a)
		commands[a] = std::make_pair(true/*прием/передача*/, true/*со словом данных*/);

	commands[SYNC_WITH_DW].first			= false;
	commands[BLOCK_Nth_TRANSMITTER].first	= false;
	commands[DEBLOCK_Nth_TRANSMITTER].first = false;

	error_names["ЧЕТНОСТЬ"] = ERRDEF1553_PAR;
	error_names["ЧИСЛО_СЛОВ_АБС"] = ERRDEF1553_CNTWRDABS;
	error_names["ЧИСЛО_СЛОВ_ОТН"] = ERRDEF1553_CNTWRDREL;
	error_names["ЧИСЛО_БИТ"] = ERRDEF1553_CNTBIT;
	error_names["МАНЧЕСТЕР_1"] = ERRDEF1553_MAN1;
	error_names["МАНЧЕСТЕР_2"] = ERRDEF1553_MAN2;
	error_names["ИНВ_СИНХР"] = ERRDEF1553_SYNC;
	error_names["ПАУЗА"] = ERRDEF1553_GAP;
	error_names["ПЕРЕСЕЧЕНИЕ_1"] = ERRDEF1553_ZEROX1;
	error_names["ПЕРЕСЕЧЕНИЕ_2"] = ERRDEF1553_ZEROX2;
}
OMNI_Controller::~OMNI_Controller()
{
	BTI1553_BCConfig(BCCFG1553_DEFAULT | BCCFG1553_DISABLE, cur_channel, cur_core);
}

bool OMNI_Controller::send(int address, int subaddress, int word_count, bool with_answer, XMITFIELDS1553* Msg)
{
	Msg->ctrlflags = MSGCRT1553_BCRT | BUS;
	Msg->cwd1      = BTI1553_ValPackCWD(address, with_answer, subaddress, word_count);//term t/r subadr word_count
	last_cwd = Msg->cwd1;

	int errval = BTI1553_BCTransmitMsg(Msg, cur_channel, cur_core);
	if (errval < 0)
		throw OMNI_CTRL_Error((boost::format("Ошибка передачи данных в режиме контроллера (код ошибки 0x%X)") % errval).str().c_str(),errval);


	if (Msg->errflags & (MSGERR1553_NORESP) )
		throw OMNI_OS_Error("Нет ответа", 0);

	if (Msg->errflags & (MSGERR1553_ANYERR) )
		throw OMNI_OS_Error((boost::format("Ошибка на линии 0x%X") % Msg->errflags).str().c_str(), 1);

	return true;
}

bool OMNI_Controller::send_data(int address, int subaddress, int word_count, unsigned short* words)
{
	if(words == NULL)
		throw std::invalid_argument("Не указан буфер для приема/передачи данных");

	bool res = false;
	XMITFIELDS1553 Msg;
	std::copy(words, words + word_count, Msg.data);
	res = send(address, subaddress, word_count, false, &Msg);

	return res;
}
bool OMNI_Controller::send_nep(int ks, int word_count, unsigned short* words)
{
	if(words == NULL)
		throw std::invalid_argument("Не указан буфер для приема/передачи данных");

	int address;
	int subaddress;
	int wcval;
	int rt;

	BTI1553_ValUnpackCWD(ks, &address, &rt, &subaddress, &wcval);
	if ((!rt)&&(wcval != word_count))
		throw std::invalid_argument("Число слов данных в командном слове не совпадает с размером буфера для приема/передачи");

	bool res = false;

	XMITFIELDS1553 Msg;
	if(!rt)
		std::copy(words, words + word_count, Msg.data);
	res = send(address, subaddress, wcval, rt==1, &Msg);

	return res;

}
bool OMNI_Controller::send_command(int address, F4_COMMAND code, USHORT* data)
{
	bool res = false;
	XMITFIELDS1553 Msg;

	COMMANDS::const_iterator itr = commands.find(code);
	if(itr == commands.end())
		throw OMNI_CTRL_Error((boost::format("Команда контроллера (0x%X) отсутствует в ГОСТ Р52070-2003") % code).str().c_str(), -1);

	if((itr->second.first == false) && (itr->second.second == true) /*Есть передача данных*/)
		Msg.data[0] = *data;

	try
	{
		res = send(address, 0/*subaddress*/, code, itr->first/*Прием/передача*/, &Msg);
	}
	catch(USHORT err)
	{
		throw OMNI_CTRL_Error((boost::format("Ошибка передачи данных в режиме контроллера, формат Ф4. Адрес %i канал %i. Ошибка передачи команды 0x%X")%
																							address % cur_channel % code).str().c_str(), err);
	}
	if((itr->second.first == true) &&  (itr->second.second == true)/*Есть прием данных*/)
		*data = Msg.data[0];

	return res;
}
bool OMNI_Controller::query_data(int address, int subaddress, int word_count, unsigned short* words)
{
	if(words == NULL)
		throw std::invalid_argument("Не указан буфер для приема данных");

	bool res = false;
	XMITFIELDS1553 Msg;
	res = send(address, subaddress, word_count, true, &Msg);
	std::copy(Msg.data, Msg.data + word_count, words);

	return res;//false если NORESP
}
int OMNI_Controller::get_last_cwd()
{
	return last_cwd;
}
void OMNI_Controller::set_bus(bool reserve)
{
	BUS = reserve ? MSGCRT1553_BUSB : MSGCRT1553_BUSA;
}

unsigned short OMNI_Controller::getAmplitude()
{
	unsigned short tmp;
	BTI1553_ParamAmplitudeGet(&tmp, cur_channel, cur_core);
	return tmp;
}

void OMNI_Controller::setAmplitude(unsigned short ampl)
{
	BTI1553_ParamAmplitudeConfig(PARAMCFG1553_DEFAULT, ampl, cur_channel, cur_core);
}

void OMNI_Controller::set_error(bool on)
{
	BTI1553_ErrorCtrl(on ? (ERRCTRL1553_ON | ERRCTRL1553_ANYMSG) : ERRCTRL1553_OFF, cur_channel, cur_core);
}

void OMNI_Controller::set_error_type(std::string _name, int value, int count, int wordpos, int bitpos)
{
	if (error_names.find(_name) == error_names.end())
		throw std::exception("Неизвестное имя ошибки");
	BTI1553_ErrorDefine(error_names[_name], value, count, wordpos, bitpos, cur_channel, cur_core);
}