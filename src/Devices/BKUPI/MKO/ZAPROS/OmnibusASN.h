#pragma once
#pragma warning (push, 0) 
#include <QApplication>
#pragma warning (pop)

class OMNIBUSModule;

class OmnibusASN
{
public:
	OmnibusASN(OMNIBUSModule& omnibus_handler) : omni(omnibus_handler){};
	///Ожидание окончания контроля запроса 0
	void OmnibusASN::waitASN(int timeout = 2000);
private:
	OMNIBUSModule& omni;
};