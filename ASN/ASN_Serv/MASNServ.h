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

class LibFree
{
public:
	explicit LibFree(HMODULE hLib) : hRes(hLib)
	{
		if(hLib == NULL)
			throw std::exception("Ошибка загрузки библиотеки asnlib.dll");
	}
	~LibFree()
	{
		FreeLibrary(hRes);
	}
	operator HMODULE() const
	{
		return hRes;
	}
private:
	HMODULE hRes;
};

class MASNServ : public QObject
{
	Q_OBJECT
	typedef int (*ASN_Init)(char*, char*, void(*addr)(char*, int, unsigned short*));
	typedef int (*ASNGetFromDLLMKO)(unsigned short*);
	typedef int (*ASNPutToDLLMKO)(unsigned short*);
	typedef int (*ASN_PutToDLLInfo)(int);
	
	friend struct Loki::CreateUsingNew<MASNServ>;
private:
	MASNServ();
	~MASNServ();
public:
	int Run(const char* scenario);
	void Invoke(char* str, int cmd, const std::wstring& data);
	void Stop();
	void AddCommand(char* str, int cmd, unsigned short* data)
	{
		std::wstring tmp_data = data != NULL ? std::wstring(data, data + 2 + data[1]) : std::wstring();
		CMD tmp = {cmd, str, tmp_data};
		cmds.push_back(tmp);
	}
	int interupt()
	{
		emit cbk_interupt();
		return 0;
	}
public slots:
	void ASN_on()
	{
		isOn = true;
	}
signals:
	void MKPAction(int cmd, QString msg);
	void cbk_interupt();
	void asn_error(QString msg);
private:
	int Parse(const unsigned short* words);
	void writeToMKO(const std::wstring& words);
	void GetMKO();
private:
	struct CMD
	{
		int id;
		std::string msg;
		std::wstring data;
	};
	std::vector<CMD> cmds;
	const LibFree hLib;
	
	ASN_Init asn_init;
	ASNGetFromDLLMKO asnGetFromDLLMKO;
	ASN_PutToDLLInfo asn_PutToDLLInfo;
	ASNPutToDLLMKO asn_PutToDLLMKO;

	bool isWorking;
	bool isOn;
};

