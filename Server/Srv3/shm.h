#ifndef SHM_H
#define SHM_H

#include <QString>
#include <windows.h>
#include <stdio.h>
#include <conio.h>
#include <QVector>
#include <QMap>
#include <qprocess.h>
#include <qpair.h>
#include <qfile.h>

typedef struct _STRINFO
  {
  WORD  NumKadr;		
  WORD  NumStr;		
  BYTE  Data[2460];	
  }STRINFO, *PSTRINFO;


typedef struct _SHMKI
  {
  WORD  Cmd;		// код команды на исполнение
  WORD  Result;		// код результата исполнения команды
  WORD  Mode;    // код режима приема кадровой информации (1- ВТФ, 
                           // 2 - ПИ-15, 3 - ПИ-8, другие значения - режим приема                                	 // не установлен)
  BYTE  IndStrWr;  // индекс в массиве строк для записи вновь принятой       //строки
  BYTE  IndStrRd;	// индекс 1-ой строки в массиве строк для чтения строк
  DWORD CntString;	// число строк готовых для чтения
  STRINFO String[256];	 // массив строковой информации
  }SHMKI, *PSHMKI;


class SHMController
{
public:
	SHMController();
	~SHMController();
	bool SetConnection(QString obj_name);//Установить сетевое соединение
	bool SetMode(QString mode);//Установить режим приема кадра(mode: 1-ВТФ,2-ПИ15,3-ПИ8)
	bool CloseConnection();//Разорвать сетевое соединение
	bool Finish();//Завершить работу
	void newFrame();//инкремент текущего номера кадра и обнуление текущей строки кадра
	int getCurFrameNum();//Выдача текущего кадр
	int getCurStrNum();//Выдача текущего строка кадра
	bool readNextReadyStrs(QFile* file);//Запись готовых строк кадра в файл
	QString getLastError();
private:
	QVector<char> tmp_buf;
	bool waitExeResult();
	QString last_error;
	QString shm_name;
	QMap <QString, QPair<int, int> > mode_map;//Название режима, код команды, количество строк
	bool connected;
	HANDLE hMapFile;//указатель на проецируемый файл
	PSHMKI shmki;//Описатель данных проецируемого файла
	int cur_frame_num;//текущий кадр
	int cur_str_num;//текущая строка в кадре
	unsigned int row_size; //количество значимых байт в строке
	bool openSHM(const unsigned int size, QString obj_name);//Открытие проецируемого файла
	bool createSHM(const unsigned int size, QString name);//Создание проецируемого файла
	PSHMKI getSHMData(unsigned int size);//Проебразование проецируемого файла
	void clearPointers();//Очистка данных
};

#endif