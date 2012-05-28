#pragma once

#include <QApplication>
#include "OMNIBUSModuleDevice.h"

class HWModule;
class MApplication;

class protocol_listener: public QObject, public Listener
{
	Q_OBJECT
public:
	virtual ~protocol_listener(){}
	virtual void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words);
signals:
	void toProtocol(QString message);
};

enum DIRECTIVE_CODES
{
	PRERYV = 0x01,
	VKL_MBK02 = 0x07,
	VKL_14P732 = 0x08,
	VKL_MBK04 = 0x09,
	VKL_BECH = 0x0A,
	VKL_14P733 = 0x0B,
	VKL_MBK07 = 0x0C,
	VKL_LKA05 = 0x0D,
	VKL_ASN = 0x0F,
	VKL_AFS = 0x10,
	SEND_MKO = 0x2D,
	VKL_VM1 = 0x23,
	VKL_VM2 = 0x24,
	VKL_VM3 = 0x25,
	VKL_VM4 = 0x26,
	VYKL_VM1 = 0x27,
	VYKL_VM2 = 0x28,
	VYKL_VM3 = 0x29,
	VYKL_VM4 = 0x2A,
	MKO_VED_0 = 0x2B,
	MKO_VED_1 = 0x2C,
	CBK_RECONFIG = 0xFE
};

class OMNIBUSModule : public Dereferencer<OMNIBUSModuleDevice>
{
	typedef bool (OMNIBUSModuleDevice::*CMD_EXECUTOR)(CHANNELS, int, int, const QList<QVariant>&);
	typedef QMap<QString, CMD_EXECUTOR> OMNI_COMMAND;
	///код директивы - время ожидания
	typedef std::pair<DIRECTIVE_CODES, int> DIRECTIVE_PAIR;
	///имя директивы - параметры
	typedef QMap<QString, DIRECTIVE_PAIR> CBK_DIRECTIVE;

private:
	OMNIBUSModule()
	{
		AddDevice<OMNIBUSModuleDevice>("МКО", "0");

		commands["ЗАПАБ"]		  = &OMNIBUSModuleDevice::WriteToAbonent;
		commands["ЧТАБ"]		  = &OMNIBUSModuleDevice::ReadFromAbonent;
		commands["Ф4"]			  = &OMNIBUSModuleDevice::F4Command;

		commands["АБЗАПАБ"]		  = &OMNIBUSModuleDevice::WriteToAbonentAsAbonent;
		commands["АБЧТАБ"]		  = &OMNIBUSModuleDevice::ReadFromAbonentAsAbonent;
		commands["АБФ4"]		  = &OMNIBUSModuleDevice::F4CommandAsAbonent;

		commands["БТПО"]		  = &OMNIBUSModuleDevice::BTPOTest;
		commands["ВКЛ_УСТРОЙСТВ"] = &OMNIBUSModuleDevice::sendTPODirective;
		commands["ДИРЕКТИВА_ТПО_С_ПАРАМЕТРОМ"] = &OMNIBUSModuleDevice::readOK;

		commands["ВЫДАТЬ_КМД"]	  = &OMNIBUSModuleDevice::SendKsSdTPO;

		directives["PRERYV"]	 = DIRECTIVE_PAIR(PRERYV, 3);
		directives["VKL_MBK02"]  = DIRECTIVE_PAIR(VKL_MBK02, 3);
		directives["VKL_14P732"] = DIRECTIVE_PAIR(VKL_14P732, 3);
		directives["VKL_MBK04"]  = DIRECTIVE_PAIR(VKL_MBK04, 3);
		directives["VKL_BECH"]   = DIRECTIVE_PAIR(VKL_BECH, 3);
		directives["VKL_14P733"] = DIRECTIVE_PAIR(VKL_14P733, 3);
		directives["VKL_MBK07"]  = DIRECTIVE_PAIR(VKL_MBK07, 3);
		directives["VKL_LKA05"]  = DIRECTIVE_PAIR(VKL_LKA05, 3);
		directives["VKL_ASN"]	 = DIRECTIVE_PAIR(VKL_ASN, 3);
		directives["VKL_AFS"]	 = DIRECTIVE_PAIR(VKL_AFS, 3);
		directives["SEND_MKO"]	 = DIRECTIVE_PAIR(SEND_MKO, 3);
		directives["VKL_ВМ1"]	 = DIRECTIVE_PAIR(VKL_VM1, 3);
		directives["VKL_ВМ2"]	 = DIRECTIVE_PAIR(VKL_VM2, 3);
		directives["VKL_ВМ3"]	 = DIRECTIVE_PAIR(VKL_VM3, 3);
		directives["VKL_ВМ4"]	 = DIRECTIVE_PAIR(VKL_VM4, 3);
		directives["VYKL_ВМ1"]	 = DIRECTIVE_PAIR(VYKL_VM1, 3);
		directives["VYKL_ВМ2"]	 = DIRECTIVE_PAIR(VYKL_VM2, 3);
		directives["VYKL_ВМ3"]	 = DIRECTIVE_PAIR(VYKL_VM3, 3);
		directives["VYKL_ВМ4"]	 = DIRECTIVE_PAIR(VYKL_VM4, 3);
		directives["MKO_VED_0"]	 = DIRECTIVE_PAIR(MKO_VED_0, 3);
		directives["MKO_VED_1"]	 = DIRECTIVE_PAIR(MKO_VED_1, 3);
		directives["CBK_RECONFIG"]	 = DIRECTIVE_PAIR(CBK_RECONFIG, 5);

		QSettings timeout_settings(QString("command_timeouts.ini"), QSettings::IniFormat, NULL);
		QStringList keys = timeout_settings.allKeys();
		for (int i=0; i<keys.count(); i++)
			if (directives.find(keys.at(i))!=directives.end())
				directives[keys.at(i)].second/*timeout*/ = timeout_settings.value(keys.at(i)).toInt();
	}

	friend struct Loki::CreateUsingNew<OMNIBUSModule>;

	OMNI_COMMAND commands;
	CBK_DIRECTIVE directives;
	CHANNELS outChannel;
public:
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "OmniBusBox";
	}
	bool send_directive(const QString& IMYA, int konf);
	bool send_ks_sd_tpo(int KS, QVariantList& SD);
	bool Apply_command(const QString& IMYA, CHANNELS chan, int A, int P_A, const QList<QVariant>& SDN_);
	void VYDAT_SP(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool kpi);

#ifdef TEST_ENV
	static bool selfTest_res;
	static bool send_command_res;
	static bool send_command_res_SD;
	static bool Apply_command_res;
	static bool hasTPOConnected_res;
#endif

};
SINGLETON_DEF(OMNIBUSModule);