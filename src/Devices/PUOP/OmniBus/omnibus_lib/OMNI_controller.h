#ifndef OMNI_CTR_H
#define OMNI_CTR_H

#include "defines.h"

#pragma warning (push, 0)
#include <map>
#include <boost/noncopyable.hpp>
#pragma warning (pop)

class OMNI_CTRL_Error : public std::exception
{
public:
	OMNI_CTRL_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	int code;
};

class OMNI_OS_Error : public std::exception
{
public:
	OMNI_OS_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	int code;
};

class OMNIBUS_INTERFACE;

class OMNI_Controller : public boost::noncopyable
{
	friend class OMNIBUS_INTERFACE;

	OMNI_Controller(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel);
public:
	~OMNI_Controller();

	/*!
	 * \brief Отправка сообщения в формате Ф1.
	 * \param address - адрес(номер) терминала
	 * \param subaddress - подадрес
	 * \param words - слова данных
	 * \param word_count - количество слов данных
	 */
	bool send_data(int address, int subaddress, int word_count, unsigned short* WORDS);
	/*!
	 * \brief Отправка сообщения по уже сформированному командному слову
	 * \param ks - заранее сформированное командное слово
	 * \param words - слова данных
	 * \param word_count - количество слов данных
	 */
	bool send_nep(int ks, int word_count, unsigned short* WORDS);
	/*!
	 * \brief Получение сообщения в формате Ф1.
	 * \param address - адрес(номер) терминала
	 * \param subaddress - подадрес
	 * \param words - буфер для слов данных
	 * \param word_count - количество слов данных
	 */
	bool send_command(int address, F4_COMMAND code, USHORT* data);
	/*!
	 * \brief Запрос данных в формате Ф2
	 * \param address - адрес(номер) терминала
	 * \param subaddress - подадрес
	 * \param words - буфер для слов данных
	 * \param word_count - количество слов данных
	 */
	bool query_data(int address, int subaddress, int max_word_count, unsigned short* words);
	int get_last_cwd();
	void set_bus(bool reserve);
	void set_dev_flag(bool _dev_flag);
	unsigned short getAmplitude();
	void setAmplitude(unsigned short ampl);
	void set_error(bool on);
	void set_error_type(std::string _name, int value, int count, int wordpos, int bitpos);
private:
	bool send(int address, int subaddress, int word_count, bool with_answer, XMITFIELDS1553* Msg);
private:
	OMNIBUS_INTERFACE *card_interface;
	std::map<std::string, ULONG> error_names;
	CHANNELS cur_channel;
	HCORE cur_core;
	static const int FRAME_WIDTH_MKSEC = 50;

	typedef std::map<F4_COMMAND, std::pair<bool/*прием/передача*/, bool/*со словом данных*/> > COMMANDS;
	COMMANDS commands;

	mutable int BUS;
	bool dev_flag;
	int last_cwd;

#ifdef TEST_ENV
public:
	static int last_cwd_res;
#endif

};

#endif