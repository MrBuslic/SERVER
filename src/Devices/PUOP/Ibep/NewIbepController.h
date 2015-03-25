#ifndef IBEP_CONTROLLER_H
#define IBEP_CONTROLLER_H

#include "IbepController.hpp"
#include "Settings.h"

class NewIBEPController : public IBEPController
{
	Q_OBJECT
public:
	NewIBEPController(QObject* parent = 0) : IBEPController(parent)
	{

		SettingsManager config("Cometa", "СПО МКПА МЦА");
		setHost(config.GetString("ibep_ctr_addr", "192.168.0.18"), config.GetInt("ibep_ctr_port", 10001));
	}
	enum CrashFlags {ONE_DC = 0x1, MORE_DC=0x2, U_VX_MIN=0x8, U_VX_MAX=0x10, CONTACTOR1=0x20, CONTACTOR2 = 0x80, // первый байт
					 EM_SHUTDOW=0x4000,//второй байт
					 ALL_ERR = 0x40BB
					};
	bool readTM();
	bool contactorON(const unsigned char num);//num 1 - коммутир, 2 - некоммутир, 7 - обе
	bool contactorOFF(const unsigned char num);//num 1 - коммутир, 2 - некоммутир, 7 - обе
	bool allContactorStates(unsigned char& states_byte);//0-5 бит = 1-6 номер контактора
	bool setU(float new_U);
	bool setUWithWrite(float new_U);
	bool readPOVer(quint16& ver);
	bool readSN(unsigned short num, quint32& sn);
	bool checkDCState(unsigned short num);
	bool DC_ON(unsigned char num);
	bool DC_OFF(unsigned char num);
	bool ALL_DC_ON();
	bool ALL_DC_OFF();
	bool passVerify();
	bool DC_ADD_LIST();
	bool addCRC(QByteArray& ba);
	QList<unsigned char> getConverterList()
	{
		return converters_list;
	}
private:
	QList<unsigned char> converters_list;//номер, значение
	quint8 getCRC(QByteArray::iterator begin, QByteArray::iterator end);
};



#endif//IBEP_CONTROLLER_H