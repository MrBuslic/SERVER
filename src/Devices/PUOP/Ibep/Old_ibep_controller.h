#ifndef OLD_IBEP_CONTROLLER_H
#define OLD_IBEP_CONTROLLER_H

#include "IbepController.hpp"

class OldIBEPController  : public IBEPController
{
	Q_OBJECT
public:
	OldIBEPController(QObject* parent = 0) : IBEPController(parent)
	{
		setHost(/*"127.0.0.1"*/"192.168.0.19", 10001);
		setClearReceiveData(true);
	}
	bool readTM();
	bool contactorON(const unsigned char num);//num 1 - коммутир, 2 - некоммутир, 7 - обе
	bool contactorOFF(const unsigned char num);//num 1 - коммутир, 2 - некоммутир, 7 - обе
	bool allContactorStates(unsigned char& states_byte);//0-5 бит = 1-6 номер контактора
	bool setU(float new_U);
	bool setUWithWrite(float new_U);
	bool setSilence();
};



#endif//OLD_IBEP_CONTROLLER_H