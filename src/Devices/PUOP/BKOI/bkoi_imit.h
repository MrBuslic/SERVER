#ifndef BKOI_IMIT
#define BKOI_IMIT
#include <QMap>
//инициализация
enum BKOI_IMIT_INTS
{
	I1_INT = 1,
	I3_INT = 2,
	I4_INT = 3,
	I5_INT = 4,
	I6_INT = 5,
	I10_INT = 6,
	I12_INT = 7
};
//команды БКОИ
enum BKOI_IMIT_COMMANDS
{
	I1_COM = 0,
	I3_COM = 0x1000,
	I4_COM = 0x2000,
	I5_COM = 0x3000,
	I6_COM = 0x4000,
	I10_COM = 0x5000,
	I12_COM = 0x6000
};
//Длина сообщений бкои
enum BKOI_IMIT_MSG_COUNT
{
	I1_MSGS = 1,
	I3_MSGS = 1,
	I4_MSGS = 1,
	I5_MSGS = 1,
	I6_MSGS = 8,
	I10_MSGS = 31,
	I12_MSGS = 1
};

/**
*	\class BKOI_Imitator
*	\brief имитатор БКОИ
*/
class BKOI_Imitator
{
public:
	BKOI_Imitator();
	QMap<int, BKOI_IMIT_INTS> interval_map;
	QMap<int, BKOI_IMIT_COMMANDS> command_map;
	QMap<int, BKOI_IMIT_MSG_COUNT> msgs_map;
	QMap<int, int> ind_map;
};

#endif BKOI_IMIT
