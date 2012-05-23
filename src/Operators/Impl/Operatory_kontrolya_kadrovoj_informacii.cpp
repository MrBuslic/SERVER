#include "application.h"
#include <tuple>

int MApplication::POKAZAT_KADR(unsigned int N, unsigned int ST, unsigned int B)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();

		if((cur_mode != "ПИ8") || (cur_mode != "ПИ15"))
			throw std::exception("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

		int frame_count = mkprm_dev->getReceiveFramesCount();
		if(frame_count < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(frame_count);
		
		QList<int> par_rez = mkprm_dev->get_mode_params();
		if(B>(par_rez[1] - 15) || (ST > par_rez[0] -4))
			throw QString("Заданы для обработки недопустимый номера строки и байта");

		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
		QString ret_str = QString("Кадр %1 строка %2 байт %3").arg(N).arg(ST).arg(B);
		QList<QList<ViInt8> > frame_strs = receive_frames[N-1];
		for(int i = -1; i < 3; ++i)
		{
			ret_str +="\n";
			for(int j = -1; j < 15; ++j)
				ret_str +=QString(" 0x%1").arg(frame_strs[ST + i][B + j], 0, 16);
		}
		toProtocol(ret_str);
	}	
	catch(QString& err)
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
};

/**
 * \brief Операторы контроля кадровой информации
 */
/**
 * \brief Оператор установки режима контроля кадровой информации

 *
\param РЕЖИМ - режим работы приемного тракта МКПА 

 */
int MApplication::REZHIM_KONTR_KADRA(QString REZHIM)
{
	int res = SUCCESS;
	
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		mkprm_dev->stop();

		MKPRMModuleDevice::KPRM_PARAMS cur_vals = mkprm_dev->getKPRMParams(REZHIM);

		mkprm_dev->inputeType(std::get<0>(cur_vals));
		mkprm_dev->configPSP(std::get<1>(cur_vals), std::get<2>(cur_vals), std::get<3>(cur_vals), std::get<4>(cur_vals));
		mkprm_dev->set_mode(REZHIM);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор приема кадровой информации по ВЧ входу

 *
\param N - число кадров для приема информации 

 */
int MApplication::PRINYAT_VCH(int N)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		const int kadr_size = 32; //длина кадра мезонина – 32 байта
		typedef std::vector<std::vector<std::vector<ViInt8> > > vextx3;
		QString cur_mode = mkprm_dev ->get_mode();
		
		if(REZHIM_KONTR_KADRA(cur_mode) != SUCCESS)
			throw QString("Параметры КПРМ не заданы.");
		
		QList<int> par_rez = mkprm_dev ->get_mode_params();
		long size = par_rez[0] * (par_rez[1] + 2);
		long full_size = size * (N + 1);
		if(full_size > 32 * 1024 * 1024)
			throw QString("Превышено допустимое число кадров.");

		mkprm_dev->allocMemory(full_size);

		if(cur_mode == "ПИ8")
			mkprm_dev->setWorkMode(MKPRMModuleDevice::BLOCK, full_size);
		else
			mkprm_dev->setWorkMode(MKPRMModuleDevice::CYCLE, size);
		int wait_time = (cur_mode == "ВТФ") ? 10300 : 4200;
		mkprm_dev->start();
		boost::shared_array<ViInt8> arr1(new ViInt8[full_size]);
		vextx3 arr3;
		//boost::shared_array<ViInt8> mask(new ViInt8[full_size]);//если маска не требуется можно 0
		if(cur_mode == "ПИ8")
		{
			Sleep(wait_time);
			//ViInt32 str_count = 0;
			if(!mkprm_dev->readyData(full_size/*, str_count*/))
			{
				mkprm_dev->stop();
				throw QString("Нет приема информации контроллером КПРМ");
			}
			mkprm_dev->readStrBlock(0, N + 1, arr1.get(), 0/*mask.get()*/);
			mkprm_dev->stop();
		}
		else
		{
			int frame_count = 0;
			while(frame_count != N + 1)
			{	
				//ViInt32 str_count=0;
				int tmp_wait_time = wait_time;
				while(!mkprm_dev->readyData(size/*, str_count*/) || (tmp_wait_time > 0))
				{
					Sleep(10);//Каждые 10 микросекунд опрашиваю
					tmp_wait_time = 10;
				}
				if(!tmp_wait_time)
				{				
					mkprm_dev->stop();
					throw QString("Нет приема информации контроллером КПРМ %1").arg((frame_count > 0) 
									? QString("после успешного приёма %1 кадров").arg(frame_count) 
									: "");
				}
				++frame_count;
				mkprm_dev->readPacket(size, arr1.get(), 0/*mask.get()*/);
				mkprm_dev->stop();
			}
		}

		QStringList msg;
		mkprm_dev->convertDataToFrames(full_size, N, arr1.get(), msg);

		foreach(QString str, msg)
			toProtocol(str);

		(mkprm_dev->getReceiveFramesCount() < N) ? res = LOGIC_ERROR : toProtocol(QString("Принято %1 достоверных кадров.").arg(N));

	}
	catch(QString& err)
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор контроля специальной информации

 *
\param N - число кадров контроля 
\param ЧБН - допустимое число бит несравнения 
\param ЭТАЛОН - имя массива из 32 16 -  разрядных слов 

 */
int MApplication::KONTROL_SP(int N, int CHBN, QVariantList ETALON1)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();

		if((cur_mode != "ПИ8") || (cur_mode != "ПИ15"))
			throw std::exception("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

		int frame_count = mkprm_dev->getReceiveFramesCount();
		if(frame_count < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(frame_count);
	
		int cur_CHBN = 0;
		int five_errors_byte = 0;
		QList<int> par_rez = mkprm_dev->get_mode_params();
		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
		for(int i = 1; i <= receive_frames.count(); ++i)
			for(int j = par_rez[2]; j < par_rez[2]+ par_rez[3]; ++j)
				for(int k = par_rez[3]; j < par_rez[3] + par_rez[4]; ++k)
				{
					/*unsigned short tmp = 1;
					unsigned short et = ETALON1[(k - 1) % 31].toUInt();
					unsigned short val = receive_frames[i - 1][j - 1][k - 1];
					for(int i = 0; i < 16; ++i)
					{
						if((val & tmp) == (tmp & et))
							++cur_CHBN;
						tmp <<= 1;
					}*/
					std::bitset<16> et = ETALON1[(k - 1) % 31].toInt();
					std::bitset<16> val = receive_frames[i - 1][j - 1][k - 1];
					for(int i = 0; i < 16; ++i)
						if(et[i] == val[j])
							++cur_CHBN;
					++five_errors_byte;

					if(five_errors_byte < 6)
						toProtocol(QString("В кадре %1 в строке %2 в байте %3 несовпадение бит данных 0x%4, 0x%5")
							.arg(i).arg(j).arg(k).arg(val.to_ulong() , 0, 16).arg(et.to_ulong(), 0, 16)
						);
				}
		/*for(auto itr1 = receive_frames.begin(); itr1 != receive_frames.end(); ++itr1)
		{
			auto st_str = itr1->begin() + par_rez[2] - 1;
			for(auto itr2 = st_str; itr2 != st_str + par_rez[3]; ++itr2)
			{
				auto st_byte = itr2->begin() + par_rez[3] -1;
				for(auto itr3 = st_byte; itr3 != st_byte + par_rez[4]; ++itr3)
				{
					unsigned short tmp = 1;
					int num = itr3 - st_byte;
					unsigned short et = ETALON1[num % 31].toUInt();
					for(int i = 0; i < 16; ++i)
					{
			
						if((*itr3 & tmp) == (tmp & et))
							++cur_CHBN;
						tmp <<= 1;
					}
					++five_errors_byte;

					if(five_errors_byte < 6)
						toProtocol(QString("В кадре %1 в строке %2 в байте %3 несовпадение бит данных 0x%4, 0x%5")
									.arg(itr1 - receive_frames.begin() + 1).arg(itr2 - st_str + 2).arg(++num).arg(*itr3 , 0, 16).arg(et, 0, 16)
						);
				}
			}
		}*/
		if(cur_CHBN > CHBN)
			throw QString("Превышено допустимое ЧБН.");
	}
	catch(QString& err)
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор контроля СЧБИ

 *
\param N - число кадров контроля 
\param ЭТАЛОН - имя массива с эталоном СЧБИ,  содержащего 8 16 -  разрядных слов.  

 */
int MApplication::KONTROL_SCHBI(int N, QVariantList ETALON1)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();
		if((cur_mode != "ПИ15") || (cur_mode != "ПИ8") || (cur_mode != "ВТФ"))
			throw QString("Режим приема МКПА не установлен. Контроль невозможен");

		int receive = mkprm_dev->getReceiveFramesCount();
		if(receive < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(receive);
		
		QList<unsigned short> local_array;
		for(int frame_n = 1; frame_n < N; ++frame_n)
		{
			QList<int> par_rez = mkprm_dev->get_mode_params();
			MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();

			int counter = 0, j = 0;
			QList<ViInt8> vals = receive_frames[frame_n - 1][par_rez[17] - 1];
			for(int k = par_rez[18] - 1; k < par_rez[18] + par_rez[19]; ++k)
			{
				if((vals[k] != 0x0F) || (vals[k] != 0xF0))
					throw QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3").arg(frame_n).arg(par_rez[17]).arg(++k);

				local_array.insert(j, (local_array[j] << 1) + (vals[k] != 0x0F));
				if(!(++counter%16))
					++j;
			}	

			QString err;
			for(auto itr = local_array.begin(); itr != local_array.end(); ++itr)
			{
				int num = itr - local_array.begin();
				unsigned short et = ETALON1[num % 31].toUInt();
				if(et != *itr)
					err += QString("\nслово №%1 - %2 с эталоном - %3").arg(num).arg(*itr, 0, 16).arg(et, 0, 16);
			
			}
			if(!err.isEmpty())
				throw QString("Несравнение СЧБИ с эталоном" + err);
		}
	}
	catch(QString& err)
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор чтения СЧБИ

 *
\param ИМЯ - массив для записи СЧБИ( по умолчанию вывод в протокол) 
\param N - номер принятого кадра 

 */
int MApplication::CHTENIE_SCHBI(QVariantList& SCHBI, int N)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();

		QString cur_mode = mkprm_dev->get_mode();
		if((cur_mode != "ПИ15") || (cur_mode != "ПИ8") || (cur_mode != "ВТФ"))
			throw QString("Режим приема МКПА не установлен.");

		int receive = mkprm_dev->getReceiveFramesCount();
		if(receive < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(receive);
		
		QList<int> par_rez = mkprm_dev->get_mode_params();
		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();

		int j = 0;
		int counter = 0;
		QList<ViInt8> vals = receive_frames[N - 1][par_rez[17] - 1];
		for(int k = par_rez[18] - 1; k < par_rez[18] + par_rez[19]; ++k)
		{
			if((vals[k] != 0x0F) || (vals[k] != 0xF0))
				throw QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3").arg(N).arg(par_rez[17]).arg(++k);

			if(SCHBI.count() <= j)
				SCHBI.push_back(0);

			SCHBI.insert(j, (unsigned short(SCHBI[j].toUInt()) << 1) + (vals[k] != 0x0F));
			if(!(++counter%16))
				++j;
		}	

		QString ret_str = "Чтение СЧБИ: ";
		foreach(QVariant val, SCHBI)
			ret_str += QString("0x%1, ").arg(val.toUInt(), 0, 16);
		toProtocol(ret_str);
	}
	catch(QString& err)
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор контроля СЧБК

 *
\param N - число кадров контроля 

 */
int MApplication::KONTROL_SCHBK(int N){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор чтения СЧБК

 *
\param ИМЯ - имя массива для записи СЧБК( по умолчанию вывод в протокол) 
\param N - номер принятого кадра 

 */
int MApplication::CHT_SCHBK(QVariantList& SCHBK, int N){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор контроля кадровых квитанций КПИ и СЧЗК

 *
\param N - число кадров контроля 

 */
int MApplication::KONTROL_KADR_KVIT(int N)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();
		if((cur_mode != "ПИ15") || (cur_mode != "ПИ8") || (cur_mode != "ВТФ"))
			throw QString("Режим приема МКПА не установлен. Контроль невозможен");

		int receive = mkprm_dev->getReceiveFramesCount();
		if(receive < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(receive);

		QList<int> par_rez = mkprm_dev->get_mode_params();
		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
		QList<unsigned short> local_array;
		int words = 0;
		int cur_fill_bits = 0;
		for(int i = 0; i < receive_frames.count(); ++i)
			for(int j = par_rez[10] ; j < par_rez[10] + par_rez[11]; ++j)
			{	
				mkprm_dev->checkForZeroBits(i, j, 12, cur_fill_bits, words, local_array);
				mkprm_dev->checkForZeroBits(i, j, 13, cur_fill_bits, words, local_array);
			}
		if(cur_fill_bits)
		{
			local_array.last() = local_array.last() << 16 - cur_fill_bits;
			if(!words)
				throw QString("Число принятых квитанций недостаточно для идентификации.");
		}
		//6)	Прочитать одно слово (16-разрядное) из п/а 10 МКПА (ЭТАЛОН). По словам Олега еще не реализуемо
		unsigned short etalon = 0;
		for(int i = 0; i <= words; ++i)
		{
			unsigned short tmp = etalon;
			int fill_bits = 16;
			while(local_array[0] != tmp)
			{
				tmp >>= 2;
				fill_bits -= 2;
				if(!fill_bits)
					throw QString("%1: значение %2 эталон %3").arg((i == 0) ? "Нет захвата эталона квитанций" : "Контроль не пройден").arg(local_array[0]).arg(etalon);
			}
		}
	}
	catch(QString& err) 
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор контроля информации ЦБК

 *
\param М - число принимаемых групп имитируемой информации 
\param ЧБН - допустимое число бит несравнения 

 */
int MApplication::KONTROL_INF_CBK(int M, int CHBN){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор контроля ДТК

 *
\param N - число анализируемых кадров информации  

 */
int MApplication::KONTROL_DTK(int N)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();
		if((cur_mode != "ПИ15") || (cur_mode != "ПИ8") || (cur_mode != "ВТФ"))
			throw QString("Режим приема МКПА не установлен. Контроль невозможен");

		int receive = mkprm_dev->getReceiveFramesCount();
		if(receive < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(receive);
		
		QList<int> par_rez = mkprm_dev->get_mode_params();
		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
		
		for(int frame_n = 1; frame_n < N; ++frame_n)
		{
			
			QList<ViInt8> vals = receive_frames[frame_n - 1][par_rez[0] - 1];
			if(!((vals[0] == 0xF0) &&  (vals[1] == 0x0F)))
				throw QString("Контроль ДТК: номер кадра %1, первый байт %2 второй байт %3").arg(frame_n).arg(vals[0]).arg(vals[1]);
		}
	}
	catch(QString& err) 
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
/**
 * \brief Оператор контроля КФК

 *
\param N - число анализируемых кадров информации 
\param М - допустимое число сбоев 

 */
int MApplication::KONTROL_KFK(int N, int M)
{
	int res = SUCCESS;
	try
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();
		if((cur_mode != "ПИ15") || (cur_mode != "ПИ8") || (cur_mode != "ВТФ"))
			throw QString("Режим приема МКПА не установлен. Контроль невозможен");

		int receive = mkprm_dev->getReceiveFramesCount();
		if(receive < N)
			throw QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2").arg(N).arg(receive);

		int cur_CHBN = 0;
		QList<int> par_rez = mkprm_dev->get_mode_params();
		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
		bool first_msg = true;

		for(int i = 1; i  < N; ++i)
			for(int j = par_rez[14]; j < par_rez[14] + par_rez[15]; ++j)
			{
				foreach(ViInt8 val, receive_frames[i-1][j-1])
				{
					std::bitset<8> bit_vals = val;
					for(int i = 0; i < 8; ++i)
						if(!bit_vals[i])
							++cur_CHBN;
				}
				if(first_msg && (cur_CHBN > M))
				{
					first_msg = false;
					toProtocol(QString("Превышено допустимое число бит несравнения в кадре %1, строке %2").arg(i).arg(j));
				}
			}
		/*for(auto itr1 = receive_frames.begin(); itr1 != receive_frames.end(); ++itr1)
		{
			auto tmp = itr1->begin() + par_rez[14] - 1;
			for(auto itr2 = tmp; itr2 != tmp + par_rez[15]; ++itr2)
			{
				foreach(ViInt8 val, *itr2)
				{
					std::bitset<8> bit_vals = val;
					for(int i = 0; i < 8; ++i)
						if(!bit_vals[i])
							++cur_CHBN;
				}
				if(first_msg && (cur_CHBN > M))
				{
					first_msg = false;
					toProtocol(QString("Превышено допустимое число бит несравнения в кадре %1, строке %2").arg(itr1 - receive_frames.begin() +1).arg(itr2 - tmp + 2));
				}
			}
		}*/
	}
	catch(QString& err) 
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}

