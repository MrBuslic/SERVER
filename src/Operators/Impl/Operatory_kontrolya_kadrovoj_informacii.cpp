#include "application.h"
#include <tuple>

int MApplication::POKAZAT_KADR(unsigned int N, unsigned int ST, unsigned int B)
{
	return NOT_IMPLEMENTED;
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
	MKPRMModule& mkprm_module = getModuleReference<MKPRMModule>();
	try
	{
		(*mkprm_module)->stop();
		
		(*mkprm_module)->set_mode(REZHIM);

		MKPRMModuleDevice::KPRM_PARAMS cur_vals = (*mkprm_module)->getKPRMParams(REZHIM);

		(*mkprm_module)->inputeType(std::get<0>(cur_vals));
		(*mkprm_module)->configPSP(std::get<1>(cur_vals), std::get<2>(cur_vals), std::get<3>(cur_vals), std::get<4>(cur_vals));
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
		(*mkprm_module)->set_mode(""); 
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
	QVector<QVector<ViInt8> > tmp_data;

	/*//ПАР_РЕЖ/////////////////////////////////////////////
	int par_rez[25];/////////////////////////////////////
	////////////////////////////////////////////////////
	try
	{
		MKPRMModule& mkprm_module = getModuleReference<MKPRMModule>("МКПРМ");
		const int kadr_size = 32; //длина кадра мезонина – 32 байта
		
		//	Для приема одного байта данных требуется 4 байта выделенной памяти, оскольку в нераскодированном потоке информации 
		//	мезонина содержатся флаги указания типа: маска или данные, а также собственно байты маски и байты данных.
		
		//const int full_size_for_info_byte = 4;

		int size = N * frame_size;
		if(size > (63 * 1024 * 1024))
			throw QString("Превышено допустимое число кадров.");

		mkprm_module.reset();

		mkprm_module.setWorkMode(MKPRMModule::BLOCK, size);
		const float frame_time = 0;//Длительность кадра пока неизвестна мне
		const int magic_par = 2;//
		float wait_time = ceilf((N + magic_par) * frame_time);
		
		mkprm_module.start();

		Sleep(wait_time);
		ViInt32 str_count = 0;
		if(!mkprm_module.readyData(size,str_count))
			throw QString("Нет приема информации контроллером КПРМ.");

		ViPInt8 data;
		ViPInt8 mask;
		mkprm_module.readStrBlock(0,str_count,data,mask);
		int read_frame_count = 0;//КОЛИЧЕСТВО_ПРИНЯТЫХ_КАДРОВ
		int el_num = 0; //Номер_элемента=0.
		int match[] = {par_rez[24],par_rez[25]};
		ViPInt8 it= data;
		bool continue_read = true;
		std::vector<ViInt8> arr3; //массив3
		read_frame_count = 0;
		while(continue_read)//п.9
		{
			el_num = 0; 

			it = std::search(it, data + size, match, match+2);//поиск в массив1 два последовательно идущих байта, равные ПАР_РЕЖ[24]  и ПАР_РЕЖ[25]
		
			if(it == data + size)
			{
				QString msg = "Не удалось найти начало строки. НЕ НОРМА";
				if(arr3.empty())
				{
					msg += QString("\n Количество кадров: %1").arg(arr3.size());
					//признак ошибки  = arr3.size()-1;
				}
				throw msg;
			}
			el_num = it - data;
			int frame_start_byte  = el_num;//Начало_кадра

			while(true)
			{
				if((mask[el_num] == 0xFF) && (mask[el_num + 1] == 0xFF))
					el_num += par_rez[1];
				for(int i=2; i < par_rez[0]; ++i)
				{
					el_num += par_rez[1];
					if( ((mask[el_num] == 0xFF) && (mask[el_num+1] == 0xFF)) || ((data[el_num] == par_rez[24]) && (data[el_num+1] == par_rez[25])) )
					{
						throw QString("Неправильная длина кадра");
						break;
						//Прервать цикл и перейти на п.9 ??	
					}
					//На месте комментария выполняется обработка пос.ледней строки кадра в массиве1
					el_num += par_rez[1];
					++read_frame_count;
					
					arr3.push_back(read_frame_count);
					arr3.push_back(frame_start_byte);
					if(r
				}
			}
		}
	}
	catch(QString err)
	{
		toProtocol(err);
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}*/
	return res;
}
/**
 * \brief Оператор контроля специальной информации

 *
\param N - число кадров контроля 
\param ЧБН - допустимое число бит несравнения 
\param ЭТАЛОН - имя массива из 32 16 -  разрядных слов 

 */
int MApplication::KONTROL_SP(int N, int CHBN, QString ETALON)
{
	int res = SUCCESS;
	try
	{
		MKPRMModule& mkprm_module = getModuleReference<MKPRMModule>();
		QString cur_mode = (*mkprm_module)->get_mode();
		if((cur_mode != "ПИ8") || (cur_mode != "ПИ15"))
			throw std::exception("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");
		int frame_count = (*mkprm_module)->getReceiveFrameCount();
		if( frame_count < N)
		{
			throw std::exception(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								 .arg(N)
								 .arg(frame_count)
								 .toStdString().c_str()
								);
		}
		int cur_CHBN = 0;
		QList<int> mode_params = (*mkprm_module)->get_mode_params();
		foreach(QVector<ViInt8> vect_str, (*mkprm_module)->getReceiveFrames())
		{
			/*for(int i = 0; i < mode_params[1] - mode_params[2] + mode_params[3] -1
			{

			}*/
		}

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
int MApplication::KONTROL_SCHBI(int N, QString ETALON){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор чтения СЧБИ

 *
\param ИМЯ - имя массива для записи СЧБИ( по умолчанию вывод в протокол) 
\param N - номер принятого кадра 

 */
int MApplication::CHTENIE_SCHBI(QString IMYA, int N){return NOT_IMPLEMENTED;}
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
int MApplication::CHT_SCHBK(QString IMYA, int N){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор контроля кадровых квитанций КПИ и СЧЗК

 *
\param N - число кадров контроля 

 */
int MApplication::KONTROL_KADR_KVIT(int N){return NOT_IMPLEMENTED;}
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
int MApplication::KONTROL_DTK(int N){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор контроля КФК

 *
\param N - число анализируемых кадров информации 
\param М - допустимое число сбоев 

 */
int MApplication::KONTROL_KFK(int N, int M){return NOT_IMPLEMENTED;}

