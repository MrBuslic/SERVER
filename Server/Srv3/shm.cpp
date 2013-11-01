#include "shm.h"
#include <iterator>     // std::back_inserter
#include <algorithm>    // std::copy
#include <qfile.h>
#include <qsettings.h>
#include <qcoreapplication.h>


SHMController::SHMController() : hMapFile(NULL),  shmki(NULL), connected(false), cur_frame_num(0)
{
	QSettings settings(QCoreApplication::applicationDirPath() + "/mode_settings.par", QSettings::IniFormat);

	if(!settings.contains("ПИ15"))
		settings.setValue("ПИ15", 2396);

	if(!settings.contains("ПИ8"))
		settings.setValue("ПИ8", 636);

	if(!settings.contains("ВТФ"))
		settings.setValue("ВТФ", 592);

	mode_map.insert("ПИ15", QPair<int, int>(2, settings.value("ПИ15").toInt()));
	mode_map.insert("ПИ8",  QPair<int, int>(3, settings.value("ПИ8").toInt()));
	mode_map.insert("ВТФ",  QPair<int, int>(1, settings.value("ВТФ").toInt()));
	
	settings.sync();
}

SHMController::~SHMController()
{
	clearPointers();
}


bool SHMController::SetConnection(QString obj_name)
{
	try
	{
		shm_name = obj_name;
		if(!hMapFile)
			if(!openSHM(sizeof(SHMKI), shm_name))
				throw std::exception(last_error.toLocal8Bit().data());

		connected= true;
		shmki->Cmd = 1;

		return waitExeResult();
	}
	catch(std::exception& e)
	{
		last_error = e.what();
	}
	catch (...)
	{
		last_error = "Неизвестная ошибка";
	}
	return false;
}

bool SHMController::SetMode(QString mode)
{
	try
	{
		if(!CloseConnection())
			return false;

		QPair<int, int> mode_params = mode_map.value(mode);

		shmki->Mode = mode_params.first;
		row_size = mode_params.second;
		
		tmp_buf.resize(row_size);

		return SetConnection(shm_name);
	}
	catch(std::exception& e)
	{
		last_error = e.what();
	}
	catch (...)
	{
		last_error = "Неизвестная ошибка";
	}
	return false;
}

bool SHMController::CloseConnection()
{
	/*if(!connected)
		return true;*/

	shmki->Cmd = 2;
	shmki->Mode = 0;
	cur_frame_num = 0;
	cur_str_num = 0;

	return waitExeResult();
}
bool SHMController::Finish()
{
	shmki->Cmd = 3;
	shmki->Mode = 0;

	bool res = waitExeResult();
	clearPointers();
	
	return res;
}

int SHMController::getCurStrNum()
{
	return cur_str_num;
}

int SHMController::getCurFrameNum()
{
	return cur_frame_num;
}

void SHMController::newFrame()
{
	++cur_frame_num;
	cur_str_num = 0;
}

void SHMController::clearPointers()
{
	if(shmki)
		UnmapViewOfFile(shmki);

	if(hMapFile)
		CloseHandle(hMapFile);
}

PSHMKI SHMController::getSHMData(unsigned int size)
{
	try
	{
		PSHMKI ret_data;
		ret_data = (PSHMKI)MapViewOfFile(
			  hMapFile,  // дескр. объекта проецируемый файл
			  FILE_MAP_ALL_ACCESS,      // режим доступа
			  0,     // старшее DWORD смещения
			  0,      // младшее DWORD смещения
			  size // число отображаемых байтов
			);
			if(!ret_data)
				throw std::exception(GetLastErrorStdStr("Ошибка отображения проецируемого файла в адресное пространство.").c_str());

			return ret_data;
	}
	catch(std::exception& e)
	{
		last_error = e.what();
	}
	catch (...)
	{
		last_error = "Неизвестная ошибка";
	}
	return 0;
}

bool SHMController::openSHM(const unsigned int size, QString obj_name)
{
	try
	{
		clearPointers();//чистим память от старых данных

		hMapFile = OpenFileMapping(
                   FILE_MAP_ALL_ACCESS,				// read/write access
                   FALSE,							// do not inherit the name
                   obj_name.toStdWString().c_str());// name of mapping object

		if(!hMapFile)
			throw std::exception(GetLastErrorStdStr("Ошибка открытия проецируемого файла.").c_str());

		shmki = getSHMData(size);
	
		return (bool(hMapFile) && bool(shmki));
	}
	catch(std::exception& e)
	{
		last_error = e.what();
	}
	catch (...)
	{
		last_error = "Неизвестная ошибка";
	}
	return false;
}

bool SHMController::readNextReadyStrs(QFile* file, QString& msg)
{
	try
	{
		int const max_strs = 256;
		if(!file || !file->isOpen())
			std::exception("Ошибка записи принятых строк в файл : файл не открыт или нулевой указатель");

		SHMKI shmki_obj = *shmki;
		BYTE ready_str_ind = shmki_obj.IndStrRd;
		shmki->IndStrRd =  shmki_obj.IndStrWr;//смещаем начало
		int str_count = shmki_obj.CntString;
		std::vector<BYTE> ret_data;

		if(!str_count)
			msg += "Нет готовых строк данных";

		if(str_count > (max_strs - 1))
			throw std::exception("Количество готовых строк превысило 255. Произошла потеря строк данных.");

		int frame_num = shmki_obj.String[ready_str_ind].NumKadr;//Проверка номера кадра
		if(frame_num != cur_frame_num)
			throw std::exception(QString("Неправильный номер кадра: текущий %1, ожидается %2").arg(frame_num).arg(cur_frame_num).toLocal8Bit().data());
		
		{//Проверка номера строки
			int start_str_num = shmki_obj.String[ready_str_ind].NumStr;
			if(start_str_num != (cur_str_num + 1))
				throw std::exception(QString("Неправильный номер строки: текущий %1, ожидается %2").arg(start_str_num).arg(cur_str_num + 1).toLocal8Bit().data());
		}

		int i = ready_str_ind;
		for(int i = 0; i < str_count; ++i)
		{
			
			if(i == max_strs)
				i = 0;

			STRINFO str_info = shmki_obj.String[i];
			if(str_info.NumKadr > frame_num)
				break;

			std::copy(str_info.Data, str_info.Data + row_size, tmp_buf.begin()); 
			file->write(tmp_buf);

			++cur_str_num;
			--shmki->CntString;
		}
		return true;
	}
	catch(std::exception& e)
	{
		last_error = e.what();
	}
	catch (...)
	{
		last_error = "Неизвестная ошибка";
	}
	return false;
}

QString SHMController::getLastError()
{
	return last_error;
}

bool SHMController::waitExeResult()
{
	try
	{
		int max_wait = 200, step = 10;
		while(!shmki->Result)
		{
			Sleep(step);
			max_wait -= step;
			if(max_wait <= 0)
				throw std::exception("Ошибка: результат выполнения команды не был получен в течение 200мс");
		}
		shmki->Result = 0;
		return true;
	}
	catch(std::exception& e)
	{
		last_error = e.what();
	}
	catch (...)
	{
		last_error = "Неизвестная ошибка";
	}
	return false;
}


std::string SHMController::GetLastErrorStdStr(std::string msg)
{
  DWORD error = GetLastError();
  if (error)
  {
    LPVOID lpMsgBuf;
    DWORD bufLen = FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | 
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        error,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPTSTR) &lpMsgBuf,
        0, NULL );
    if (bufLen)
    {
      LPCSTR lpMsgStr = (LPCSTR)lpMsgBuf;
      std::string result(lpMsgStr, lpMsgStr+bufLen);
      
      LocalFree(lpMsgBuf);

      return msg + result;
    }
  }
  return std::string();
}