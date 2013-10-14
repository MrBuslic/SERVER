#include "application.h"
int MApplication::ZAGLUSHKA_BTO_impl(int CHISLO, QString TEKST)
{
	for (int i = 0; i<CHISLO; i++)
		toProtocol(TEKST);

	return SUCCESS;
}