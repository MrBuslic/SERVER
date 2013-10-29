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
			openSHM(sizeof(SHMKI), shm_name);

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
	if(!connected)
		return true;

	shmki->Cmd = 2;
	shmki->Mode = 0;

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
				throw std::exception("Ошибка отображения проецируемого файла в адресное пространство.");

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
			throw std::exception("Ошибка открытия проецируемого файла");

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

bool SHMController::readNextReadyStrs(QFile* file)
{
	try
	{
		if(!file || !file->isOpen())
			std::exception("Ошибка записи принятых строк в файл : файл не открыт или нулевой указатель");

		BYTE ready_str_ind = shmki->IndStrRd;
		BYTE ready_str_count = shmki->IndStrWr - ready_str_ind;
		std::vector<BYTE> ret_data;

		if(!ready_str_count)
			throw std::exception("Нет готовых строк данных");
			
		if(shmki->CntString > 255)
			throw std::exception("Количество готовых строк превысило 256. Произошла потеря строк данных.");

		{//Проверка номера кадра
			int frame_num = shmki->String[ready_str_ind].NumKadr;
			if(frame_num != cur_frame_num)
				throw std::exception(QString("Неправильный номер кадра: текущий %1, ожидается %2").arg(frame_num).arg(cur_frame_num).toLocal8Bit().data());
		}

		{//Проверка номера строки
			int start_str_num = shmki->String[ready_str_ind].NumStr;
			if(start_str_num != (cur_str_num + 1))
				throw std::exception(QString("Неправильный номер строки: текущий %1, ожидается %2").arg(start_str_num).arg(cur_str_num + 1).toLocal8Bit().data());
		}

		int end_read = (shmki->IndStrWr < ready_str_ind) ? 256 : shmki->IndStrWr;
		bool new_circle = (shmki->IndStrWr < ready_str_ind);
		int i = ready_str_ind;
		while((i < end_read || new_circle))
		{
			STRINFO str_info = shmki->String[i];
			
			std::copy(str_info.Data, str_info.Data + row_size, tmp_buf.begin()); 
			file->write(tmp_buf.data());
			
			++i;

			if(new_circle && (i == end_read))
			{
				i = 0;
				end_read = shmki->IndStrWr;
				new_circle = false;
			}

			++cur_str_num;
			--shmki->CntString;
		}
		
		
		shmki->IndStrRd = shmki->IndStrWr;//смещаем начало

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
