#pragma warning (push, 0)
#include <winsock2.h>
#include <iostream>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <qvariant.h>
#include <QTimer>

#include <boost/lambda/bind.hpp>
#include <boost/lambda/lambda.hpp>
#pragma warning (pop)

#include "MASNServ.h"
#include "OMNIBUSModule.h"

namespace bl = boost::lambda;

void test(char* str, int res, unsigned short* words)
{
	Loki::SingletonHolder<MASNServ>::Instance().AddCommand(str, res,words);
}

MASNServ::MASNServ()  : hLib(LibFree(::LoadLibrary(L"asnlibDLL.dll"))), isWorking(true), isOn(true)
{
	//MessageBox(0, L"Crab!", L"Lul", 32);
	asn_init		 = (ASN_Init)		 GetProcAddress(hLib, "asn_Init");
	asnGetFromDLLMKO = (ASNGetFromDLLMKO)GetProcAddress(hLib, "asn_GetFromDLLMKO");
	asn_PutToDLLInfo = (ASN_PutToDLLInfo)GetProcAddress(hLib, "asn_PutToDLLInfo");
	asn_PutToDLLMKO  = (ASNPutToDLLMKO)	 GetProcAddress(hLib, "asn_PutToDLLMKO");

	SRMinit::Instance();
}


MASNServ::~MASNServ()
{
	Stop();
}
void MASNServ::Stop()
{
	asn_PutToDLLInfo(1);
	isWorking = false;
}
int MASNServ::Run(const char* scenario)
{
	int res = 0;
	unsigned short word[1024];
	asn_PutToDLLInfo(0);

	QTextCodec* codec = QTextCodec::codecForName("CP1251");

	if(asn_init(codec->fromUnicode("C:/Program Files/Cometa/СПО МКПА для БКУПИ/ASN").data(), const_cast<char*>(scenario), &test))
		throw std::exception("Ошибка инициализации библиотеки asnlibDLL");
	
	OMNIBUSModule& omni = SOMNIBUSModule::Instance();
	omni.addDefaultAbonent();

	isWorking = isOn = true;
	cmds.clear();

	while(isWorking)
	{
		QApplication::processEvents();
		//Чтение всех подадаресов АСН-Е
		if(isOn)
			GetMKO();

		OutputDebugString(L"Reading message\r\n");

		asnGetFromDLLMKO(word);
		Parse(word);

		if(cmds.size() > 0)
			std::for_each(cmds.begin(), cmds.end(), [this](const CMD& cmd){this->Invoke(const_cast<char*>(cmd.msg.c_str()), cmd.id, cmd.data);});
		cmds.clear();
	}
	asn_PutToDLLInfo(1);

	return res;
}

void MASNServ::Invoke(char* str, int cmd, const std::wstring& data)
{

	if(cmd == 117)
	{
		isWorking = false;
		return;
	}
	if(cmd < 200)//Если команды выполняются в comapp
	{
		if(cmd == 108 || cmd == 109)
			isOn = false;
		else if(cmd >= 104 && cmd <= 107)
			QTimer::singleShot(30000, this, SLOT(ASN_on()));

		asn_PutToDLLInfo(1);
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		emit MKPAction(cmd, codec->toUnicode(str).toLocal8Bit());
	}
	else
	{
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");

		emit asn_error(codec->toUnicode(str).toLocal8Bit());
		writeToMKO(data);
	}


	asn_PutToDLLInfo(0);
}

int MASNServ::Parse(const unsigned short* words)
{
	unsigned int state = words[2]|(words[3]<<16);

	if(words[0] != 0 || state ==0)
		return state;

	if( ((state)&(1<<31)) != 0 )
		isWorking = false;
	else
		throw std::exception(QString("Error DLL: %1").arg(state, 0, 16).toStdString().c_str());

	return 0;
}

void MASNServ::writeToMKO(const std::wstring& words)
{
	OMNIBUSModule& omni = SOMNIBUSModule::Instance();

	QVariantList v_list;
	std::transform(words.begin() + 2, words.end(), std::back_inserter(v_list), [](unsigned short a)->QVariant{return QVariant(a);});
	omni.WriteToAbonentAsAbonent(CHANNEL_2, 3, words[0], v_list);
}

void MASNServ::GetMKO()
{
	OMNIBUSModule& omni = SOMNIBUSModule::Instance();
	(*omni)->setSelectedChannel(CHANNEL_2);
	(*omni)->setTargetChannel(CHANNEL_2);
	omni.SendDir(QVariantList() << 0x35 << 13 << 1, QVariantList() << OMNIBUS_INTERFACE::FormCmdWord(3, 8,  30, true) 
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 9,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 10, 30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 11,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 12,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 13,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 14,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 15,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 16,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 17,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 18,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 19,  30, true)
																   << OMNIBUS_INTERFACE::FormCmdWord(3, 20,  30, true), 3000);

	unsigned short vec[32];
	const QVariantList& v_list = (*omni)->Data_Received();

	for(int i = 0; i<13; ++i)
	{
		std::transform(v_list.begin() + 30*i, v_list.begin() + 30*(i+1), vec + 2, [](const QVariant& a)->unsigned short{return static_cast<unsigned short>(a.toUInt());});
		vec[0] = 8 + i;
		vec[1] = v_list.size();
		asn_PutToDLLMKO(vec);
	}
	OutputDebugString(L"Wite to DLL \r\n");
}
