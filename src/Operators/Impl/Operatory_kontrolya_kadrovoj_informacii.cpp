#include "application.h"
#include <tuple>

int MApplication::POKAZAT_KADR_impl(int N, int ST, int B)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

	int frame_count = mkprm_dev->getReceiveFramesCount();
	if(frame_count < N)
		throw std::logic_error(QString("Задано для отображения недопустимое число кадров %1 при числе принятых кадров %2")
							.arg(N).arg(frame_count).toStdString().c_str()
						);
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	if((ST < 1) || (ST > par_rez[0] - 3))
		throw std::logic_error("Задан для отображения недопустимый номер строки");
	if((B < 1) || (B > par_rez[1] - 15))
		throw std::logic_error("Задан для отображения недопустимый номер байта");
		
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	QString ret_str = QString("Кадр %1 строка %2 байт %3").arg(N).arg(ST).arg(B);
	QList<QList<BYTE> > frame_strs = receive_frames[N-1];
	for(int i = -1; i < 3; ++i)
	{
		ret_str +=QString("\nНомер строки %1: ").arg(ST + i);
		for(int j = -1; j < 15; ++j)
			ret_str +=QString(" 0x%1").arg(frame_strs[ST + i][B + j], 0, 16);
	}
	toProtocol(ret_str);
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
int MApplication::REZHIM_KONTR_KADRA_impl(QString REZHIM)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		
	mkprm_dev->set_mode(REZHIM);
	mkprm_dev->stop();
	mkprm_dev->reset();

	ParamStruct cur_vals = mkprm_dev->getKPRMParams();

	mkprm_dev->inputeType(cur_vals.inputs);
	int psp_len = mkprm_dev->configPSP(cur_vals.mask_len, cur_vals.feedback, cur_vals.inv_state, cur_vals.sync_state); 
	QList<int> par_rez = mkprm_dev->Get_PAR_REZH();
	if(psp_len != (par_rez[1] * 8))
		throw std::exception(QString("Ошибка входных данных(длина ПСП расчетная %1 по эталону %2)").arg(psp_len).arg(par_rez[1] * 8).toLocal8Bit());

	mkprm_dev->configLevels(cur_vals.sync_lvl, cur_vals.adjust_lvl_start, cur_vals.adjust_lvl_str);
	return res;
}
/**
 * \brief Оператор приема кадровой информации по ВЧ входу

 *
\param N - число кадров для приема информации 

 */
int MApplication::PRINYAT_VCH_impl(int N)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	const int kadr_size = 32; //длина кадра мезонина – 32 байта
	typedef std::vector<std::vector<std::vector<BYTE> > > vextx3;
	QString cur_mode = mkprm_dev->get_mode();
		
	if(cur_mode.isEmpty())
		throw std::logic_error("Параметры КПРМ не заданы.");
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	int size = par_rez[0] * (par_rez[1] + 2);
	int full_size = size * (N + 1);


	mkprm_dev->allocMemory(full_size * 4);

	mkprm_dev->setWorkMode(MKPRMModuleDevice::CYCLE, size);

	int wait_time = (cur_mode == "ВТФ") ? 10300 : 4200;
	mkprm_dev->setReadOptions(N + 1, size, wait_time);

	mkprm_dev->start();
	boost::shared_array<BYTE> arr1(new BYTE[full_size]);
	vextx3 arr3;
	
	int frame_count = 0;
	while(frame_count < N + 1)
	{	
		boost::shared_array<BYTE> tmp_arr(new BYTE[size]);
		long str_read = 0;
		if(!mkprm_dev->readStrPacket(par_rez[0], (par_rez[1] + 2) , tmp_arr.get(), str_read))
			throw std::logic_error(QString("Количество принятых строк %1 не соответствует ожидаемому ").arg(str_read).arg(par_rez[0]).toLocal8Bit());

		/*long bytes_read = 0;
		const ViInt32 read_interval = 100 * (par_rez[1] + 2);//100 строк в байтах
		
		if(!mkprm_dev->readPacket(size, read_interval, tmp_arr.get(), bytes_read))
			throw std::logic_error(QString("Количество принятых байт %1 кадра %2 не соответствует ожидаемому %3").arg(bytes_read).arg(frame_count + 1).arg(size).toLocal8Bit());*/

		std::copy(tmp_arr.get(), tmp_arr.get() + size, arr1.get() + frame_count * size);
		++frame_count;
	}
	mkprm_dev->stop();

	std::fstream out_f("test_arr.txt", std::ios::out | std::ios::binary);
	std::copy(arr1.get(), arr1.get() + size * frame_count, std::ostream_iterator<BYTE>(out_f));

	QStringList msg;
	mkprm_dev->convertDataToFrames(full_size, N, par_rez[0], par_rez[1], arr1.get(), msg);
		
	if(!msg.isEmpty())
		foreach(QString str, msg)
			toProtocol(str);

	if(mkprm_dev->getReceiveFramesCount() < N)
		res = LOGIC_ERROR;
	else
	{
		toProtocol(QString("Принято %1 достоверных кадров.").arg(N));
		mkprm_dev->read_is_successful();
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
int MApplication::KONTROL_SP_impl(int N, int CHBN, QVariantList ETALON1)
{
	int res = SUCCESS;

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();

	if(cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

	int frame_count = mkprm_dev->getReceiveFramesCount();
	if(frame_count < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(frame_count).toStdString().c_str()
								);
		
	int et_count = ETALON1.count();
	if(et_count != 32)
		throw std::logic_error(QString("Задано неверное количество элементов массива эталонов %1 вместо 32.")
								.arg(et_count).toStdString().c_str()
								);

	int cur_CHBN = 0;
	int five_errors_byte = 0;
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	for(int i = 0, end = receive_frames.count(); i < end; ++i)
		for(int j = par_rez[2]; j < par_rez[2] + par_rez[3]; ++j)
			for(int k = par_rez[4]; k < par_rez[4] + par_rez[5]; ++k)
			{

				std::bitset<8> et = (k % 2) ? ETALON1[(k - 1) % 32].toInt() & 0xFF : ETALON1[(k - 1) % 32].toInt() >> 8;
				std::bitset<8> val = receive_frames[i][j - 1][k - 1];
				int tmp = (et ^= val).count();
				if(tmp)
				{
					cur_CHBN += tmp;
					if(five_errors_byte++ < 5)
						toProtocol(QString("Кадр %1, Строка %2, Байт %3 принято %4 эталон 0x%5 несовпадение бит данных 0x%5 ")
							.arg(i+1).arg(j).arg(k).arg(val.to_ulong() , 0, 16) .arg(et.to_ulong(), 0, 16)
						);
				}
			}
	if(cur_CHBN > CHBN)
		throw std::logic_error("Превышено допустимое ЧБН.");

	return res;
}
/**
 * \brief Оператор контроля СЧБИ

 *
\param N - число кадров контроля 
\param ЭТАЛОН - имя массива с эталоном СЧБИ,  содержащего 8 16 -  разрядных слов.  

 */
int MApplication::KONTROL_SCHBI_impl(int N, QVariantList ETALON1)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	QList<unsigned short> local_array;
	for(int frame_n = 1; frame_n <= N; ++frame_n)
	{
		const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
		MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();

		int counter = 0, j = 0;
		QList<BYTE> vals = receive_frames[N - 1][par_rez[17] - 1];
		unsigned short tmp_val = 0;
		for(int k = par_rez[18]; k < par_rez[18] + par_rez[19]; ++k)
		{
			if((vals[k - 1] != 0x0F) && (vals[k - 1] != 0xF0))
				throw std::logic_error(QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3 - 0x%4")
										.arg(N).arg(par_rez[17]).arg(++k).arg(vals[k - 1], 0, 16).toStdString().c_str()
										);

			tmp_val = (tmp_val << 1) + (vals[k - 1] != 0x0F);
			if(!(++counter % 16))
			{
				++j;
				local_array.push_back(tmp_val);
				tmp_val = 0;
			}
		}	
		if(tmp_val) //на всяк случай
			local_array.push_back(tmp_val);	

			
		int et_count = ETALON1.count();
		if(et_count != 8)
			throw std::logic_error(QString("Задано неверное количество элементов массива эталонов %1 вместо 32.")
									.arg(et_count).toStdString().c_str()
									);
			
		for(auto itr = local_array.begin(); itr != local_array.end(); ++itr)
		{
			int num = itr - local_array.begin();
			unsigned short et = ETALON1[num].toUInt();
			if(et != *itr)
				throw std::logic_error(QString("Несравнение СЧБИ с эталоном в кадре %1 \nв слове %2 - 0x%3 с эталоном - 0x%4")
										.arg(frame_n ).arg(num).arg(*itr, 0, 16).arg(et, 0, 16).toStdString().c_str()
										);
		}
		local_array.clear();
	}
	return res;
}
/**
 * \brief Оператор чтения СЧБИ

 *
\param ИМЯ - массив для записи СЧБИ( по умолчанию вывод в протокол) 
\param N - номер принятого кадра 

 */
int MApplication::CHTENIE_SCHBI_impl(QVariantList& SCHBI, int N)
{
	int res = SUCCESS;

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();

	QString cur_mode = mkprm_dev->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен.");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();

	int counter = 0, j = 0;
	QList<BYTE> vals = receive_frames[N - 1][par_rez[17] - 1];
	unsigned short tmp_val = 0;
	SCHBI.clear();
	for(int k = par_rez[18]; k < par_rez[18] + par_rez[19]; ++k)
	{
		if((vals[k - 1] != 0x0F) && (vals[k - 1] != 0xF0))
			throw std::logic_error(QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3 - 0x%4")
									.arg(N).arg(par_rez[17]).arg(++k).arg(vals[k - 1], 0, 16).toStdString().c_str()
									);

		tmp_val = (tmp_val << 1) + (vals[k - 1] != 0x0F);
		if(!(++counter % 16))
		{
			++j;
			SCHBI.push_back(tmp_val);
			tmp_val = 0;
		}
	}	
	if(tmp_val) //на всяк случай
		SCHBI.push_back(tmp_val);

	QString ret_str = "Чтение СЧБИ: ";
	foreach(QVariant val, SCHBI)
		ret_str += QString("0x%1, ").arg(val.toUInt(), 0, 16);
	ret_str.chop(1);
	toProtocol(ret_str);
	return res;
}
/**
 * \brief Оператор контроля СЧБК

 *
\param N - число кадров контроля 

 */
int MApplication::KONTROL_SCHBK_impl(int N)
{
	int res = SUCCESS;
	QVariantList local_array;
	if(SUCCESS != CHT_SCHBK(local_array, N))
		return LOGIC_ERROR;

	if(imit_inf_schbk.count() != 2)
		throw  std::logic_error("Ошибка недостаточно данных для сравнения. Сымитированные данные по эталонам отсутствуют");
		
	unsigned short val1 = local_array.first().toUInt(), val2 = local_array.last().toUInt(), \
					et1 = imit_inf_schbk.first().toUInt(), et2 = imit_inf_schbk.last().toUInt();

	if((val1 != et1) || (val2 != et2))
		throw  std::logic_error(QString("Принято 0x%1 0x%2 вместо 0x%3 0x%4")
								.arg(QString::number(val1, 16).toUpper()).arg(QString::number(val2, 16).toUpper())
								.arg(QString::number(et1, 16).toUpper()).arg(QString::number(et2, 16).toUpper()).toStdString().c_str()
								);
	return res;
}
/**
 * \brief Оператор чтения СЧБК

 *
\param ИМЯ - имя массива для записи СЧБК( по умолчанию вывод в протокол) 
\param N - номер принятого кадра 

 */
int MApplication::CHT_SCHBK_impl(QVariantList& SCHBK, int N)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();

	QString cur_mode = mkprm_dev->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен.");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);

	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	QList<BYTE> vals = receive_frames[N - 1][par_rez[20] - 1];
	SCHBK.clear();
	if(cur_mode != "ПИ15")
	{
		int len = 0;

		for(int i(par_rez[22] - 1), end(par_rez[22] + par_rez[23] - 1); i < end; ++i)
		{
			unsigned short val = vals[i];

			if((len == 16) || !len)
				SCHBK.push_back(0);

			if(!val)
				throw std::logic_error(QString("Отсутствие символа %1").arg(++i).toStdString().c_str());

			if((val != 0x0F) && (val != 0xF0))
				throw std::logic_error(QString("Ошибка символа %1 СЧБК %2").arg(++i).arg(val).toStdString().c_str());

			unsigned short tmp_val = SCHBK.last().toUInt();
			SCHBK.last() = (tmp_val << 1) + (val == 0xF0);

			++len;
		}
	}
	else
	{
		int ind_i = -1, ind_j = - 1;
		bool stop_cycles = false;
		for(int i = N-1; (i < receive) && !stop_cycles; ++i)
			for(int j = par_rez[20] - 1, end = par_rez[21]; (j < end) && !stop_cycles; ++j)
			{
				if(!receive_frames[i][j][par_rez[22] - 1])
				{
					ind_i = i;
					ind_j = j;
					stop_cycles = true;
				}
			}
		if((ind_i == -1) || (ind_j == -1))
			throw std::logic_error("Не найдены строки без информации СЧБК.");

		int k = -1, l = - 1;
		stop_cycles = false;
		for(int i = ind_i; (i < receive) && !stop_cycles; ++i)
			for(int j = (i == ind_i) ? ind_j : par_rez[20] - 1, end = par_rez[21]; (j < end) && !stop_cycles; ++j)
			{
				if(receive_frames[i][j][par_rez[22] - 1])
				{
					k = i;
					l = j;
					stop_cycles = true;
				}
			}

		if((k == -1) || (l == -1))
			throw std::logic_error("Не найдено начало СЧБК.");

		int len = 0;
		for(int i = k; i < receive; ++i)
		{	
			for(int j = (k == i) ? l : par_rez[20] - 1, end = par_rez[21]; j < end; ++j)
			{
				BYTE val = receive_frames[i][j][par_rez[22] - 1];
				if(!val || (len > 32))
					break;
				else
				{
					if((val != 0x0F) && (val != 0xF0))
						throw std::logic_error("Ошибка символа СЧБК.");

					if((len == 16) || !len)
						SCHBK.push_back(0);
						
					unsigned short tmp_val = SCHBK.last().toUInt();
					SCHBK.last() = (tmp_val << 1) + (val == 0xF0);
							
					++len;
				}
			}
			if(len != 32)
				throw std::logic_error("Неправильная длина СЧБК.");
		}
	}
	toProtocol(QString("СЧБК = 0x%1 0x%2").arg(SCHBK.first().toUInt()).arg(SCHBK.last().toUInt()));
	return res;
}
/**
 * \brief Оператор контроля кадровых квитанций КПИ и СЧЗК

 *
\param N - число кадров контроля 

 */
int MApplication::KONTROL_KADR_KVIT_impl(int N)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if((cur_mode != "ПИ15") && (cur_mode != "ПИ8") && (cur_mode != "ВТФ"))
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);

	QList<int> par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	QList<unsigned short> local_array;
	int words = 0;
	int cur_fill_bits = 0;
	for(int i = 0; i < N; ++i)
		for(int j = par_rez[10] ; j < par_rez[10] + par_rez[11]; ++j)
		{	
			mkprm_dev->checkForZeroBits(i, j - 1, 12, cur_fill_bits, words, local_array);
			mkprm_dev->checkForZeroBits(i, j - 1, 13, cur_fill_bits, words, local_array);
		}
	if(cur_fill_bits)
	{
		unsigned short tmp_val = local_array.last();
		local_array.last() = tmp_val << (16 - cur_fill_bits);
	}
	if(!words)
		throw std::logic_error("Число принятых квитанций недостаточно для идентификации.");
		
	unsigned short etalon = imit_kvit_word;
	for(auto itr = local_array.begin(); itr != local_array.end(); ++itr)
	{
		unsigned short tmp = etalon;
		int fill_bits = 8;
		while(*itr != tmp)
		{
			tmp = (tmp >> 2) | (tmp << 14);
			--fill_bits;
			if(!fill_bits)
				throw std::logic_error(QString("%1: значение %2 эталон %3").arg((itr == local_array.begin()) ? "Нет захвата эталона квитанций" : "Контроль не пройден")
										.arg(*itr).arg(etalon).toStdString().c_str()
										);
		}
	}
	return res;
}
/**
 * \brief Оператор контроля информации ЦБК

 *
\param М - число принимаемых групп имитируемой информации 
\param ЧБН - допустимое число бит несравнения 

 */
int MApplication::KONTROL_INF_CBK_impl(int N, int M, int CHBN)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	QList<int> par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	QList<unsigned short> etalons;
	if(imit_inf_cbk.count() != 32)
		throw std::logic_error("Неверное количество слов данных в подадресе 10 МКПА");

	for(int i = 0; i < 32; ++i)
	{
		etalons.push_back((imit_inf_cbk[i].toUInt() & 0xff00) >> 8);
		etalons.push_back(imit_inf_cbk[i].toUInt() & 0x00ff);
	}

	if((cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"))
	{
		int CHCT = 0, CHBNT = 0;
		bool stop_cycles = false;
		for(int i = N - 1; (i < receive) && !stop_cycles; ++i)
			for(int j = par_rez[6] - 1, end_j = par_rez[6] + par_rez[7] - 1; (j < end_j) && !stop_cycles; ++j)
			{
				int m = 0;
				for(int k = par_rez[8] - 1, end_k = par_rez[8] + 63; (k < end_k) && !stop_cycles; ++k)
				{
					std::bitset<8> et = etalons[m++];
					std::bitset<8> val = receive_frames[i][j][k];
					CHBNT += (et ^= val).count();
				}
				++CHCT;
				if(CHCT == M)
					stop_cycles = true;
			}
		(CHBNT <= CHBN) ? toProtocol("Число бит несравнения не превышает заданное") : throw std::logic_error("Число бит несравнения превышает заданное");
		if(CHCT < M)
			throw std::logic_error("Число сообщений в принятой информации менее заданного");
			
	}
	if(cur_mode == "ВТФ")
	{
		int CHST = 0, CHBNT = 0, CHPST = 0;
		bool stop_cycles = false;
		for(int i = N - 1; (i < receive) && !stop_cycles; ++i)
			for(int j = par_rez[6] - 1, end = par_rez[6] + par_rez[7] - 1; (j < end) && !stop_cycles; ++j)
				for(int k = 0; (k < 8) && !stop_cycles; ++k)
					for(int m = 0; (m < 64) && !stop_cycles; ++m)
					{
						BYTE tmp_val = receive_frames[i][j][((par_rez[8] + 2) + 74*k + m)];
						if(!tmp_val)
							++CHPST;
						else
						{
							unsigned short et = etalons[m];
							CHBNT += std::bitset<8>(tmp_val ^= et).count();
							++CHST;
							CHPST = 0;
						}
						if(CHPST > 3)
							throw std::logic_error("Превышено допустимое число нулевых байт подряд");

						if(CHST == M)
							stop_cycles = true;
					}
		
		(CHBNT <= CHBN) ? toProtocol("Число бит несравнения не превышает заданное") : throw std::logic_error("Число бит несравнения превышает заданное");
		if(CHST < M)
			throw std::logic_error("Число сообщений в принятой информации менее заданного");
	}
	if(cur_mode == "ПИ15")
	{
		int cur_frame = -1, cur_str = -1;
		bool zero_is_find = false, read_inf = false, first_inf_bit_find = false, first_zero_find = false;
		int SCHPI = 0, CHST = 0, CHBNS = 0;
		bool stop_cycles = false;
		for(int i = N - 1; (i < receive) && !stop_cycles; ++i)
		{
			for(int j = par_rez[6] - 1, end = par_rez[6] + par_rez[7] - 1; (j < end) && !stop_cycles; ++j)
			{	
				BYTE first = receive_frames[i][j][par_rez[8] - 1];
				BYTE second = receive_frames[i][j][par_rez[8]];

				if(!first && !second)
				{
					(read_inf) ? throw std::logic_error("Найдена строка без информации в информации ЦБК.")
								: zero_is_find = true;
						
					first_zero_find = true;
				}
				else 
				{
					if(zero_is_find)
					{
						read_inf = true;
						zero_is_find = false;
						first_inf_bit_find = true;
					}
					if(read_inf)
					{
						QList<BYTE> tmp_list = receive_frames[i][j];
						for(int m = 0; m < 64; ++m)
						{
							std::bitset<8> val = tmp_list[par_rez[8] -1 + m];
							std::bitset<8> et = etalons[m];
							CHBNS += std::bitset<8>(val ^= et).count();
						}
						++SCHPI;
						++CHST;
					
						if(SCHPI == 31)
						{
							read_inf = false;
							++i;
							++j;
							BYTE tmp_first = receive_frames[i][j][par_rez[8]];
							BYTE tmp_second = receive_frames[i][j][par_rez[8] - 1];
							if(tmp_first || tmp_second)
								throw std::logic_error(QString("Неправильное число строк с информацией ЦБК. Вместо 0 в кадре %1 в строке %2 получено 0x%3 %4")
														.arg(i).arg(j).arg(tmp_first, 0, 16).arg(tmp_second, 0, 16).toStdString().c_str()
														);
							else
								zero_is_find = true;

							SCHPI = 0;
						}
						if(CHST == M)
							stop_cycles = true;
					}
				}

			}

			if(!first_zero_find)
				throw std::logic_error("Не найдено строк без информации ЦБК.");
		
			if(!first_inf_bit_find)
				throw std::logic_error("Не найдены очередные строки с информацией ЦБК");
				
			first_inf_bit_find = false;
		}

		if(CHST < M)
			throw std::logic_error(QString("Недопустимое число сообщений анализируемой информации требуется %1 при числе принятых %2.")
									.arg(M).arg(CHST).toStdString().c_str()
									);

		if(CHBNS > CHBN)
			throw  std::logic_error("Превышено допустимое число бит несравнения.");
	}
	return res;
}
/**
 * \brief Оператор контроля ДТК

 *
\param N - число анализируемых кадров информации  

 */
int MApplication::KONTROL_DTK_impl(int N)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if((cur_mode != "ПИ15") && (cur_mode != "ПИ8") && (cur_mode != "ВТФ"))
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
		
	for(int frame_n = 0; frame_n < N; ++frame_n)
	{
		QList<BYTE> vals = receive_frames[frame_n][par_rez[0] - 1];
		if(!((vals[0] == 0x0F) &&  (vals[1] == 0xF0)))
			throw std::logic_error(QString("Контроль ДТК: номер кадра %1, первый байт %2 второй байт %3")
									.arg(frame_n + 1).arg(vals[0]).arg(vals[1]).toStdString().c_str()
									);
	}
	return res;
}
/**
 * \brief Оператор контроля КФК

 *
\param N - число анализируемых кадров информации 
\param М - допустимое число сбоев 

 */
int MApplication::KONTROL_KFK_impl(int N, int M)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if((cur_mode != "ПИ15") && (cur_mode != "ПИ8") && (cur_mode != "ВТФ"))
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);

	int cur_CHBN = 0;
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	bool first_msg = true;

	for(int i = 0; i < N; ++i)
		for(int j = par_rez[14]; j < par_rez[14] + par_rez[15]; ++j)
		{
			cur_CHBN += 8 - std::bitset<8>(receive_frames[i][j - 1][par_rez[16] - 1]).count();

			if(first_msg && (cur_CHBN > M))
			{
				first_msg = false;
				throw std::logic_error(QString("Превышено допустимое число бит несравнения в кадре %1, строке %2")
										.arg(i).arg(j).toStdString().c_str()
										);
			}
		}
	return res;
}

int MApplication::KONTROL_SHI_impl(int N, QString IMYA)
{
	int res = SUCCESS;

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if((cur_mode.isEmpty()) || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

	int receive = mkprm_dev->getReceiveFramesCount();
	if(receive < N)
		throw std::logic_error(QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str());

	if(((IMYA == "01C1" || IMYA == "08F1") && (cur_mode != "ПИ15")) || ((IMYA == "01C2" || IMYA == "08F2") && (cur_mode == "ПИ15")))
		throw std::logic_error("Несоответствие эталона установленному режиму приема.");

	//QString fileName = QString("%1/shi_etalons/%2.HEX").arg(QCoreApplication::applicationDirPath()).arg(IMYA);
	QList<BYTE> etalons = mkprm_dev->readShiEtalons(IMYA);

	int need_et_count = (cur_mode == "ПИ15") ? 2388 : 629;
	if(etalons.count() != need_et_count)
		throw std::logic_error(QString("Неверное количество эталонов(байт) %1 вместо %2.").arg(etalons.count()).arg(need_et_count).toStdString().c_str());

	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();

	QList<BYTE> vals = receive_frames[N-1][1];
	int CHBN = 0;
	for(int i = par_rez[8] -1, end = par_rez[13] - 1; i < end; ++i)
	{
		int cur_byte = i - par_rez[8] + 1;
		BYTE vv = vals[i];
		BYTE ee = etalons[cur_byte];
		if(vals[i] != etalons[cur_byte])
		{
			res = LOGIC_ERROR;
			if(++CHBN < 6)
				toProtocol(QString("Несравнение байта с эталоном в кадре %1 в байте %2. Принято 0x%3 вместо 0x%4").arg(N).arg(cur_byte).arg(vals[i], 0, 16).arg(etalons[cur_byte], 0, 16));
		}
	}
	if(res != SUCCESS)
		toProtocol(QString::number(CHBN));


	return res;
}

int MApplication::KONTROL_INFORMACII_BRTK_impl(int TAKT1, int TAKT2, int TAKT3, int DANNYE)
{
	int res = SUCCESS;
	MBKUPIModuleDevice* mbkupi_dev = *getModuleReference<MBKUPIModule>();
		
	mbkupi_dev->stop();
	mbkupi_dev->reset();

	mbkupi_dev->configSync(TAKT1, TAKT2, TAKT3);
	const int size = 64 * DANNYE;
	mbkupi_dev->allocMemory(4 * size);
	mbkupi_dev->setWorkMode(MBKUPIModuleDevice::BLOCK, size);
	int wait_time = size + 1000;
	mbkupi_dev->start();
	Sleep(wait_time);
	mbkupi_dev->stop();
	if(!mbkupi_dev->readyData(size))
		throw std::logic_error("Число принятых байт данных меньше запрошенного.");

	boost::shared_array<ViInt8> src1(new ViInt8[size]), src2(new ViInt8[size]), src3(new ViInt8[size]);

	mbkupi_dev->readBlock(size, 0, src1.get(), src2.get(), src3.get());
	bool src1_and_src2 = std::equal(src1.get(), src1.get() + size, src2.get());
	bool src2_and_src3 = std::equal(src2.get(), src2.get() + size, src3.get());
	if(!(src1_and_src2 && src2_and_src3))
		throw std::logic_error("Несовпадение принятой по разным выходам информации.");
	mbkupi_dev->reset();
	return res;
}

int MApplication::TEST_PRINYAT_VCH_PI15_impl(int N)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();

	QString cur_mode = mkprm_dev->get_mode();
	if(REZHIM_KONTR_KADRA(cur_mode) != SUCCESS)
		throw std::logic_error("Параметры КПРМ не заданы.");
	
	const int kadr_size = 32; //длина кадра мезонина – 32 байта
	typedef std::vector<std::vector<std::vector<BYTE> > > vextx3;
	const int str_count = 3136, bytes_in_str = 2396;
	int size = str_count * (bytes_in_str + 2);
	int full_size = size * (N + 1);
	if(full_size > 32 * 1024 * 1024)
		throw std::logic_error("Превышено допустимое число кадров.");

	mkprm_dev->allocMemory(full_size * 4);
	mkprm_dev->setWorkMode(MKPRMModuleDevice::BLOCK, full_size);
	int wait_time = 4200;
	
	mkprm_dev->start();
	boost::shared_array<BYTE> arr1(new BYTE[full_size]);
	vextx3 arr3;
	Sleep(wait_time * (N + 1));
	if(!mkprm_dev->readyData(full_size/*, str_count*/))
	{
		mkprm_dev->stop();
		throw std::logic_error("Нет приема информации контроллером КПРМ");
	}
	mkprm_dev->readStrBlock(full_size, 0, (N + 1) * str_count, arr1.get(), 0/*mask.get()*/);
	mkprm_dev->stop();
	QStringList msg;

	mkprm_dev->convertDataToFrames(full_size, N, str_count, bytes_in_str, arr1.get(), msg);
		
	if(!msg.isEmpty())
		foreach(QString str, msg)
			toProtocol(str);

	if(mkprm_dev->getReceiveFramesCount() < N)
		res = LOGIC_ERROR;
	else
	{
		toProtocol(QString("Принято %1 достоверных кадров.").arg(N));
		mkprm_dev->read_is_successful();
	}
	return res;
}


int MApplication::TEST_PRINYAT_I_POKAZAT_KADR_impl(int N, int ST, int B)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	const int kadr_size = 32; //длина кадра мезонина – 32 байта
	typedef std::vector<std::vector<std::vector<BYTE> > > vextx3;
	const int str_count = 3136, bytes_in_str = 2396;

	int size = str_count * (bytes_in_str + 2);
	int full_size = size * (N + 1);
	if(full_size > 32 * 1024 * 1024)
		throw std::logic_error("Превышено допустимое число кадров.");
	
	if((ST < 1) || (ST > str_count))
		throw std::logic_error("Задан для отображения недопустимый номер строки");
	if((B < 1) || (B > bytes_in_str))
		throw std::logic_error("Задан для отображения недопустимый номер байта");

	mkprm_dev->allocMemory(full_size);
	mkprm_dev->setWorkMode(MKPRMModuleDevice::BLOCK, full_size);
	int wait_time = 4200;
	
	mkprm_dev->start();
	boost::shared_array<BYTE> arr1(new BYTE[full_size]);
	vextx3 arr3;
	Sleep(wait_time);
	if(!mkprm_dev->readyData(full_size/*, str_count*/))
	{
		mkprm_dev->stop();
		throw std::logic_error("Нет приема информации контроллером КПРМ");
	}
	mkprm_dev->readStrBlock(full_size, 0, (N + 1) * str_count, arr1.get(), 0/*mask.get()*/);
	mkprm_dev->stop();
	QStringList msg;

	mkprm_dev->convertDataToFrames(full_size, N, str_count, bytes_in_str, arr1.get(), msg);
		
	if(!msg.isEmpty())
		foreach(QString str, msg)
			toProtocol(str);

	if(mkprm_dev->getReceiveFramesCount() < N)
		res = LOGIC_ERROR;
	else
	{
		toProtocol(QString("Принято %1 достоверных кадров.").arg(N));
		mkprm_dev->read_is_successful();
	}	

	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	BYTE val = receive_frames[N - 1][ST - 1][B - 1];
	QString ret_str = QString("Кадр %1 строка %2 байт %3 значение %4 %5").arg(N).arg(ST).arg(B).arg(val, 0, 2).arg(val, 0, 16);

	toProtocol(QString("%1"));
	return res;
}
