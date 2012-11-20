#pragma once

#pragma warning (push, 0) 
#include <windows.h>
#include <map>
#include <boost\noncopyable.hpp>
#include <string>
#include <loki/Singleton.h>
#include <QApplication>
#include <QTextCodec>
#include <vector>
#pragma warning (pop)

/**
 * \brief Автомат освобождения ресурсов подгружаемых библиотек
 */
class LibFree
{
public:
	/**
	 * \brief Инициализация автомата освобождения ресурсов
	 * \param hLib - идентификатор ресурса 
	 *
	 */
	explicit LibFree(HMODULE hLib) : hRes(hLib)
	{
		if(hLib == NULL)
			throw std::exception("Ошибка загрузки библиотеки asnlib.dll");
	}
	/**
	 *\ brief Автоматическое осовбождение ресурса
	 */
	~LibFree()
	{
		FreeLibrary(hRes);
	}
	/**
	 * Получение идентификатора ресурса
	 */
	operator HMODULE() const
	{
		return hRes;
	}
private:
	///Идентификатор освобождаемого ресурса
	HMODULE hRes;
};
/**
 * \brief Класс объекта управления КПА АСН-Е
 */
class MASNServ : public QObject
{
	Q_OBJECT
	///Тип функции инициализации библиотеки проверки АСН-Е
	typedef int (*ASN_Init)(char*, char*, void(*addr)(char*, int, unsigned short*));
	///Тип функции получения данных для передачи в АСН-Е
	typedef int (*ASNGetFromDLLMKO)(unsigned short*);
	///Тип функции для записи в библиотеку проверки АСН-Е
	typedef int (*ASNPutToDLLMKO)(unsigned short*);
	///Тип функции записи флага продолжения проверки
	typedef int (*ASN_PutToDLLInfo)(int);
	
	friend struct Loki::CreateUsingNew<MASNServ>;
private:
	MASNServ();
	~MASNServ();
public:
	/**
	 * \brief Запуск программы проверки АСН-Е
	 * \param scenario - имя файла сценария проверки
	 * \return 0 - нет ошибок
	 */
	int Run(const char* scenario);
	/**
	 * \brief Выдача управляющих воздействий на ПУОП
	 * \param str - текстовое сообщение, сопровождающее команду
	 * \param cmd - код выполняемой команды
	 * \param data - параметры выполняемой команды
	 */
	void Invoke(char* str, int cmd, const std::wstring& data);
	/**
	 * \brief Остановка процесса проверки
	 */
	void Stop();
	/**
	 * \brief Добавление команды к списку выполняемых ПУПОП команд
	 * \param str - текстовое сообщение, сопровождающее команду
	 * \param cmd - код выполняемой команды
	 * \param data - параметры выполняемой команды
	 */
	void AddCommand(char* str, int cmd, unsigned short* data)
	{
		std::wstring tmp_data = data != NULL ? std::wstring(data, data + 2 + data[1]) : std::wstring();
		CMD tmp = {cmd, str, tmp_data};
		cmds.push_back(tmp);
	}
	/**
	 * \brief Выдать прерывание ЦБК
	 */
	int interupt()
	{
		emit cbk_interupt();
		return 0;
	}
public slots:
	/**
	 * Установка флага включения АСН-Е
	 */
	void ASN_on()
	{
		isOn = true;
	}
signals:
	/**
	 * \brief Передача команды на исполнение в ПУОП
	 * \param cmd - код выполняемой команды
	 * \param str - текстовое сообщение, сопровождающее команду
	 */
	void MKPAction(int cmd, QString msg);
	/**
	 * \brief Выдать прерывание ЦБК
	 */
	void cbk_interupt();
	/**
	 * \brief Выдать сообщение об ошибке КПА АСН-Е
	 * \param msg - Сообщение об ошибке
	 */
	void asn_error(QString msg);
private:
	/**
	 * \brief Разбор результата проверки
	 * \param words - массив данных - текущий результат проверки АСН-Е
	 */
	int Parse(const unsigned short* words);
	/**
	 * \brief Запись данных по МКО
	 * \param words - данные для записи по МКО в АСН-Е
	 */
	void writeToMKO(const std::wstring& words);
	/**
	 * \brief Прочитать данные по МКО из АСН-Е
	 */
	void GetMKO();
private:
	/**
	 * \brief Структура передачи команды для выполнения на ПУОП
	 */
	struct CMD
	{
		///Идентификатор команды
		int id;
		///Сообщение пользователю
		std::string msg;
		///Параметры команды
		std::wstring data;
	};
	///Текущая очередь команд на выполнение
	std::vector<CMD> cmds;
	///Библиотека проверки АСН-Е
	const LibFree hLib;
	
	///Функция инициализации библиотеки проверки АСН-Е
	ASN_Init asn_init;
	///Функция получения данных для передачи в АСН-Е
	ASNGetFromDLLMKO asnGetFromDLLMKO;
	///Функция для записи в библиотеку проверки АСН-Е
	ASN_PutToDLLInfo asn_PutToDLLInfo;
	///Функция записи флага продолжения проверки
	ASNPutToDLLMKO asn_PutToDLLMKO;

	///Признак рабоыт программы проверки АСН-Е
	bool isWorking;
	///Признак включенного АСН-Е
	bool isOn;
};

