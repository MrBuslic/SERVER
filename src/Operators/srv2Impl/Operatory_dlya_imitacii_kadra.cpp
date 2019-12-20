#include "application.h"
#include "frameSettings.hpp"
#include <QDir>
#include "BKOIOLSModule.h"

class DataGenerator
{
public:
	DataGenerator(const QVariantList& data) : srcData(data), cycle(0) 
	{
		assert(data.size() == BLOCK_SIZE_WORDS);
	};

	unsigned char operator()()
	{
	// каждое слово эталона используется на 2 итерациях генерации
		size_t arrayidx = (cycle / 2 ) % BLOCK_SIZE_WORDS; // индекс разбиваемого слова в эталоне
		unsigned short dataWord = static_cast<unsigned short>(srcData[arrayidx].toUInt());
		if (cycle % 2 == 0) // первым выделяем старший байт слова
			dataWord >>= 8;
		cycle++;
		return (dataWord & 0xFF);
	};
	static const int	BLOCK_SIZE_WORDS = 32;

protected:
	const QVariantList& srcData;
	int				 cycle;
};

int ResolveCommand(QString name);

/**
 * \page Операторы_для_имитации_кадра
 */
/**
 * \brief Оператор установки имитируемой специнформации

 *
Оператор должен выполнять следующие действия
1 ) Установить признаки ИМ_СП и ПАР_СП в 0. 


\param ЭТАЛОН1 - массив из 32 -  х 16 -  разрядных слов,  используемых для имитации СП 

 */
int MApplication::ZADAT_IMIT_SP(QVariantList ETALON1)
{

	bool imitator = getModuleReference<FRAMEModule>().is_running();

	if (!imitator)
		LOG_AND_RETURN("Имитатор кадра не запущен!", LOGIC_ERROR);

	bool PI8 = true;

	auto modeData = FrameParams().getParams().value("ПИ8");

	if (ETALON1.size() != DataGenerator::BLOCK_SIZE_WORDS)
		LOG_AND_RETURN("Неверная длина массива ЭТАЛОН (должна быть 32 слова)", 
		ARGUMENT_ERROR);

// Длина строки информации
	size_t lineSize = modeData[5];
	
	// Массив под одну строку информации
	std::vector<ViInt8> data(lineSize);
	// Заполняем строку размноженным эталоном
	std::generate(data.begin(), data.end(), DataGenerator(ETALON1));

// Количество строк
	size_t A = (PI8 ? modeData[3] : modeData[3] - 800); 

// Массив под всю информацию кадра - строки * ширина
	std::vector<ViInt8> DTS(A * lineSize);
// Заполнение массива строками
	//for (auto it = DTS.begin(); it != DTS.end(); it += A)
	//	std::copy(data.begin(), data.end(), it);
for (size_t i = 0; i < A; ++i)
	std::copy(data.begin(), data.end(), DTS.begin() + i * lineSize);

	BYTE_ARRAY tmp_arr = BYTE_ARRAY(new BYTE(DTS.size()));
	std::copy(DTS.begin(), DTS.end(), tmp_arr.get());
	getModuleReference<FRAMEModule>().set_sp(tmp_arr, DTS.size());

	return SUCCESS; 
}
/**
 * \brief Оператор установки СЧБК для имитации и отработки прерывания 2

 *
Оператор должен записать в п а 8 МКПА два слова СД1 из 16 -  ти старших разрядов СЧБК,  СД2 из 16 младших разрядов СЧБК


\param СЧБК - тридцатидвухразрядное слово,  по умолчанию сохраняется старая информация 

 */
int MApplication::ZADAT_IMIT_SCHBK(int SCHBK)
{
	if (getModuleReference<FRAMEModule>().is_running())
	{
		if (SCHBK == -1)
			getModuleReference<FRAMEModule>().clear_schbk();
		else
			getModuleReference<FRAMEModule>().set_schbk(SCHBK);

		QVariantList imit_vals = QVariantList() << (SCHBK & 0xFFFF) << ((SCHBK & 0xFFFF0000) >> 16);
		emit imitInfUpdated(imit_vals, II_SCHBK);
	}
	else
		LOG_AND_RETURN("Имитатор кадра не запущен!", LOGIC_ERROR);
	
	

	return SUCCESS;
}
/**
 * \brief Оператор установки СЧБИ для имитации

 *
Оператор должен записать СЧБИ


\param СЧБИ1 - тридцатидвухразрядное слово,  по умолчанию сохраняется старая информация 

 */
int MApplication::ZADAT_IMIT_SCHBI(QVariantList SCHBI1)
{
	if (getModuleReference<FRAMEModule>().is_running())
		getModuleReference<FRAMEModule>().set_schbi(SCHBI1);
	else
		LOG_AND_RETURN("Имитатор кадра не запущен!", LOGIC_ERROR);
	return SUCCESS;
}
/**
 * \brief Оператор установки порядка имитации квитанций КПИ и СЧЗК

 *
Оператор должен выполнять следующие действия
1 ) Квитанции ДА СЧЗК поставить в соответствие биты 11,  квитанции НЕТ СЧЗК -  10,  квитанции ДА КПИ -  1,  квитанции НЕТ КПИ -  0. 
2 ) Составить из битов –  шестнадцатиразрядное слово( начиная со старшего разряда в порядке следования параметров в операторе),  которое записать в п а 9 МКПА. 

\param ИМЯ - имя квитанции 

 */
int MApplication::ZADAT_IMIT_KVIT(QString IMYA)
{
	if (getModuleReference<FRAMEModule>().is_running())
	{
		int _code = ResolveCommand(IMYA.toStdString().c_str());
		if (_code == -1) //todo fix ResolveCommand не возвращает -1 никогда
			getModuleReference<FRAMEModule>().clear_kvit();
		else
			getModuleReference<FRAMEModule>().set_kvit(3-_code);
		
		emit imitInfUpdated(QVariantList() << _code, II_KVIT);
	}
	else
		LOG_AND_RETURN("Имитатор кадра не запущен!", LOGIC_ERROR);

	return SUCCESS;
}
/**
 * \brief Оператор установки имитируемой информации ЦБК

 *
Оператор должен обеспечить запись слов из массива в п а 10 МКПА в порядке их следования в массиве,  начиная с нулевого индекса. 

\param ИМЯ1 - массив из 32 -  х 16 -  разрядных слов,  содержащих имитируемую информацию 

 */
int MApplication::ZADAT_IMIT_INF_CBK(QVariantList IMYA1)
{
	SErrorLog::Instance().writeln("imit inf cbk begin");
	if (getModuleReference<FRAMEModule>().is_running())
	{
		auto modeData = FrameParams().getParams().value("ПИ8");

		// Длина строки информации
		size_t lineSize = modeData[5];
	
		// Массив под одну строку информации
		std::vector<ViInt8> data(lineSize);
		// Заполняем строку размноженным эталоном
		std::generate(data.begin(), data.end(), DataGenerator(IMYA1));

		// Количество строк
		size_t A = modeData[3] - 1;//для ПИ15 modeData[3] - 800); 

		// Массив под всю информацию кадра - строки * ширина
		std::vector<ViInt8> DTS(A * lineSize);
		// Заполнение массива строками
		//for (auto it = DTS.begin(); it != DTS.end(); it += A)
		//	std::copy(data.begin(), data.end(), it);
		for (size_t i = 0; i < A; ++i)
			std::copy(data.begin(), data.end(), DTS.begin() + i * lineSize);

		BYTE_ARRAY tmp_arr = BYTE_ARRAY(new BYTE(DTS.size()));
	
		tmp_arr.get()[0] = DTS[0];
		std::copy(DTS.begin(), DTS.end(), tmp_arr.get());
		SErrorLog::Instance().writeln("imit inf cbk data formed");

		getModuleReference<FRAMEModule>().set_inf(tmp_arr, DTS.size());
		
		SErrorLog::Instance().writeln("imit inf set_inf worked");

		emit imitInfUpdated(IMYA1, II_CBK);
		SErrorLog::Instance().writeln("imit inf cbk end");

	}
	else
		LOG_AND_RETURN("Имитатор кадра не запущен!", LOGIC_ERROR);

	

	return SUCCESS;

}
/**
 * \brief Оператор включения имитации кадра

 *
Оператор должен обеспечить включение имитации кадра

\param ЧАСТОТА - частота импульсов 
\param ПЕРИОДЫ - периодов тактового импульса в такте 
\param ДЛИНА - длина тактового импульса 
\param ФРОНТ - признак фронта тактового импульса 

 */
int MApplication::VKLYUCHIT_IMIT_KADR()
{
	auto& frame_handler = getModuleReference<FRAMEModule>();
	if (frame_handler.is_running())
		LOG_AND_RETURN("Имитатор уже запущен", SUCCESS);
	OCHISTIT_IMIT_KADR();
	getModuleReference<FRAMEModule>().start_imit();
	return SUCCESS;
}
int MApplication::OTKLYUCHIT_IMIT_KADR()
{
	auto& frame_handler = getModuleReference<FRAMEModule>();
	if (!frame_handler.is_running())
		LOG_AND_RETURN("Имитатор не запущен", SUCCESS);
	frame_handler.stop_imit();
	return SUCCESS;
}

int MApplication::SOSTOYANIE_IMIT_KADR()
{
	auto& frame_handler = getModuleReference<FRAMEModule>();
	return frame_handler.is_running() ? SUCCESS : LOGIC_ERROR;
}

int MApplication::OCHISTIT_IMIT_KADR()
{
	auto& frame_handler = getModuleReference<FRAMEModule>();

	QFile psp_file(QCoreApplication::applicationDirPath() + "/"+frame_handler.rezh+".psp");
	if (!psp_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return 1;
	
	QTextStream in_psp(&psp_file);
	QStringList tmp_list  = in_psp.readAll().split("\n");
	BYTE_ARRAY tmp_psp = BYTE_ARRAY(new BYTE[tmp_list.count()]);
	int i =0;
	for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++, i++)
	{
		tmp_psp[i] = itr->toInt();
	}
	psp_file.close();
	frame_handler.set_psp(tmp_psp);

	QFile frame_file(QCoreApplication::applicationDirPath() + "/"+frame_handler.rezh+".dat");
	if (!frame_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return 1;
	
	QTextStream in_frame(&frame_file);
	tmp_list  = in_frame.readAll().split("\n");
	BYTE_ARRAY tmp_frame = BYTE_ARRAY(new BYTE[tmp_list.count()]);
	i =0;
	for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++, i++)
	{
		tmp_frame[i] = itr->toInt();
	}
	frame_file.close();
	frame_handler.init_frame(tmp_frame);

	return SUCCESS;
}


int MApplication::REZHIM_IMIT_KADR(QString REZH)
{
	auto& frame_handler = getModuleReference<FRAMEModule>();
	frame_handler.setModeParams(FrameParams().getParams().value(REZH) );
	frame_handler.setMode(REZH);
	return SUCCESS;
}

int MApplication::PSP_IMIT_KADR(int PSP)
{
	getModuleReference<FRAMEModule>().set_psp_add(PSP==1);
	return SUCCESS;
}

int MApplication::FAJL_IMIT_KADR(QString IMYA)
{
	auto& frame_handler = getModuleReference<FRAMEModule>();
	frame_handler.set_frame(IMYA);
	return SUCCESS;
}

int MApplication::ZAGRUZKA_IMIT_BKOI(QString IMYA, QString REZHIM)
{
	if (!QFileInfo(IMYA).isDir())
	{
		LOG_AND_RETURN("Теперь поддерживается только запись папки", LOGIC_ERROR);
		//toProtocol("Запись кадра ШПК");
		//SBKOI_FrameModule::Instance().load_frame_shpk(IMYA, REZHIM.contains("Р"));
	}

	QDir tmp_dir(IMYA);
	if(!tmp_dir.exists())
		LOG_AND_RETURN(QString("Отсутствует директория %1").arg(IMYA), LOGIC_ERROR);

	IMYA.replace(QString("/"), QString("\\"));

	QStringList tmp_list = tmp_dir.entryList(QStringList()<<"*.q10");

	if(tmp_list.isEmpty())
		LOG_AND_RETURN("Не найдены файлы q10", LOGIC_ERROR);

	if (REZHIM.contains("ШПК"))
	{
		SBKOIOLSModule::Instance().reset_imitator(true);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), true);
		for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра ШПК "+*itr);
			SBKOIOLSModule::Instance().load_frame_shpk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	if (REZHIM.contains("УПК"))
	{
		SBKOIOLSModule::Instance().set_upk_mode(UPK_REZH);
		SBKOIOLSModule::Instance().reset_imitator(false);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), false);
		for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра УПК " + *itr);
			SBKOIOLSModule::Instance().load_frame_upk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	if (REZHIM.contains("ФКПЧ"))
	{
		SBKOIOLSModule::Instance().set_upk_mode(FKPCH_REZH);
		SBKOIOLSModule::Instance().reset_imitator(false);
		SBKOIOLSModule::Instance().set_frames_count(tmp_list.count(), false);
		for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		{
			toProtocol("Запись кадра ФКПЧ " + *itr);
			SBKOIOLSModule::Instance().load_frame_upk(IMYA + "\\" + *itr, REZHIM.contains("Р"));
		}
	}
	return SUCCESS;
}
int MApplication::ZAPUSK_IMIT_BKOI(double VYX_NAPR, int CIKL)
{
	if((VYX_NAPR != 2.5) && (VYX_NAPR != 3.3) && (VYX_NAPR != 5.0))
		LOG_AND_RETURN(QString("Недопустимое значение напряжения %1. "\
				"Допустимые значения: 2.5, 3.3, 5.0").arg(VYX_NAPR), LOGIC_ERROR);
	SBKOIOLSModule::Instance().set_cycle(CIKL);
	SBKOIOLSModule::Instance().setUout(VYX_NAPR, "ШПК");
	SBKOIOLSModule::Instance().setUout(VYX_NAPR, "УПК");
	SBKOIOLSModule::Instance().start_imit();
	return SUCCESS;
}

int MApplication::SBROS_IMIT_BKOI()
{
	SBKOIOLSModule::Instance().reset_imitator(true);
	SBKOIOLSModule::Instance().reset_imitator(false);
	return SUCCESS;
}

int MApplication::OPROS_IMIT_BKOI(int& SOST)
{
	SOST = SBKOIOLSModule::Instance().opr_sost();
	toProtocol(QString("Состояние имитации ЦВС: %1").arg(SOST));
	return SUCCESS;


}

int MApplication::STOP_IMIT_BKOI()
{
	SBKOIOLSModule::Instance().stop_imit();
	
	return SUCCESS;

}