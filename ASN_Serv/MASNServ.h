#pragma once

#include <windows.h>
#include <map>
#include <boost\noncopyable.hpp>
#include <string>
#include <loki/Singleton.h>
#include <QApplication>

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
	typedef int (*ASN_Init)(char*, char*, void(*addr)(char*, int));
	typedef int (*ASNGetFromDLLMKO)(unsigned short*);
	typedef int (*ASNPutToDLLMKO)(unsigned short*);
	typedef int (*ASN_PutToDLLInfo)(int);
	
	friend struct Loki::CreateUsingNew<MASNServ>;
private:
	MASNServ();
	~MASNServ();
public:
	int Run(const char* scenario);
	void Ivoke(char* str, int cmd);
	void Stop();
	int interupt()
	{
		emit cbk_interupt();
		return 0;
	}
signals:
	void MKPAction(int cmd, QString msg);
	void cbk_interupt();
	void asn_error(QString);
private:
	int Parse(const unsigned short* words);
	void writeToMKO(const unsigned short* words);
	void GetMKO();
private:
	const LibFree hLib;
	
	ASN_Init asn_init;
	ASNGetFromDLLMKO asnGetFromDLLMKO;
	ASN_PutToDLLInfo asn_PutToDLLInfo;
	ASNPutToDLLMKO asn_PutToDLLMKO;

	bool isWorking;
};

