#include <application.h>
#include <tuple>

int MApplication::POKAZAT_KADR_impl(int N, int ST, int B)
{
	int res = SUCCESS;
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if(frame_source == MKI)
		throw std::logic_error("Для источника МКИ еще не реализовано");

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

	int frame_count = mkprm_dev->getReceiveFramesCount();
	if(frame_count < N)
		throw std::logic_error(
			QString("Задано для отображения недопустимое число кадров %1 при числе принятых кадров %2")
							.arg(N).arg(frame_count).toStdString().c_str()
						);
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	if((ST < 1) || (ST > par_rez[0] - 3))
		throw std::logic_error("Задан для отображения недопустимый номер строки");
	if((B < 1) || (B > par_rez[1] - 15))
		throw std::logic_error("Задан для отображения недопустимый номер байта");
		
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	QString ret_str = QString("Кадр %1 строка %2 байт %3").arg(N).arg(ST).arg(B);
	QList<QByteArray> frame_strs = receive_frames[N-1];
	for(int i = -1; i < 3; ++i)
	{
		ret_str += QString("\nНомер строки %1: ").arg(ST + i);
		for(int j = -1; j < 15; ++j)
			ret_str += QString(" %1").arg(BYTE(frame_strs[ST + i][B + j]), 2, 16, QChar('0'));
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
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	mki_dev->setMode(REZHIM);

	int cur_mode_for_srv1 = 0;//втф
	if(REZHIM == "ПИ15")
		cur_mode_for_srv1 = 1;

	if(REZHIM == "ПИ8" || (REZHIM == "ПИ8_БРТК"))
		cur_mode_for_srv1 = 2;

	int tmp_res = 0;
	emitRemoteCall("РЕЖИМ_ПРИЕМА_МЦА", QVariantList() << cur_mode_for_srv1, tmp_res);
	mkprm_dev->set_mode(REZHIM);
	mkprm_dev->stop();
	mkprm_dev->reset();

	ParamStruct cur_vals = mkprm_dev->getKPRMParams();

	mkprm_dev->inputeType(cur_vals.inputs);
	int psp_len = mkprm_dev->configPSP(cur_vals.mask_len, cur_vals.feedback, cur_vals.inv_state, \
									   cur_vals.sync_state); 
	QList<int> par_rez = mkprm_dev->Get_PAR_REZH();
	if(psp_len != (par_rez[1] * 8))
		throw std::exception(
			QString("Ошибка входных данных(длина ПСП расчетная %1 по эталону %2)")
									 .arg(psp_len)
									 .arg(par_rez[1] * 8).toLocal8Bit()
						    );

	mkprm_dev->configLevels(cur_vals.sync_lvl, cur_vals.adjust_lvl_start, 
		cur_vals.adjust_lvl_str);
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
	if(N <= 0)
		throw std::logic_error("Неверно задано количество кадров.");

	STOP_PRIEM_VCH_impl();
	STOP_PRIEM_MKPRM_impl();

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	const int kadr_size = 32; //длина кадра мезонина – 32 байта
	typedef std::vector<std::vector<std::vector<BYTE> > > vextx3;
	QString cur_mode = mkprm_dev->get_mode();
		
	if(cur_mode.isEmpty())
		throw std::logic_error("Параметры КПРМ не заданы.");
		
	const QList<int>& par_rez = mkprm_dev->Get_PAR_REZH();
	int size = par_rez[0] * (par_rez[1] + 2);
	int full_size = size * (N + 1);

	frame_source = MKPRM;
	mkprm_dev->allocMemory(full_size * 4);
	mkprm_dev->setCurReceiveType(MKPRMModuleDevice::DIRECT);

	mkprm_dev->setWorkMode(MKPRMModuleDevice::CYCLE, size);

	int wait_time = (cur_mode == "ВТФ") ? 15300 : 7200;
	mkprm_dev->setFrameWaitTime(wait_time);

	mkprm_dev->start();
	boost::shared_array<BYTE> arr1(new BYTE[full_size]);
	vextx3 arr3;
	
	int frame_count = 0;
	while(frame_count < N + 1)
	{	
		boost::shared_array<char> tmp_arr(new char[size]);
		long str_read = 0;
		if(!mkprm_dev->readStrPacket(par_rez[0], (par_rez[1] + 2) , tmp_arr.get(), str_read))
			throw std::logic_error(
				QString("Количество принятых строк %1 не соответствует ожидаемому %2")
										   .arg(str_read)
										   .arg(par_rez[0]).toStdString().c_str()
								  );

		std::copy(tmp_arr.get(), tmp_arr.get() + size, 
			arr1.get() + frame_count * size);
		++frame_count;
	}
	mkprm_dev->stop();

	/*std::fstream out_f("test_arr.txt", std::ios::out | std::ios::binary);
	std::copy(arr1.get(), arr1.get() + size * frame_count, std::ostream_iterator<BYTE>(out_f));*/

	QStringList msg;
	mkprm_dev->convertDataToFrames(full_size, N, par_rez[0], 
		par_rez[1], arr1.get(), msg);
		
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
	int must_miss = 1;
	QString cur_mode = "";
	int frame_count = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		frame_count = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		frame_count = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();

	}

	if(cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. "
		"Контроль невозможен.");

	/*if(cur_mode == "ПИ15")
		must_miss = 800; //минус 800 строк в режиме ПИ15 для СП*/

	if(frame_count < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(frame_count).toStdString().c_str()
								);
		
	int et_count = ETALON1.count();
	if(et_count != 32)
		throw std::logic_error(
			QString("Задано неверное количество элементов массива эталонов %1 вместо 32.")
								.arg(et_count).toStdString().c_str()
								);
	int cur_CHBN = 0;
	int five_errors_byte = 0;
	int bytes_in_str = par_rez[1];

	for(int i = 0, end = N; i < end; ++i)
	{
		QByteArray vals;
		switch(frame_source)
		{
			case MKI :
			case MKPRM_TH:
			{
				QVariantList tmp_strs;
				POLUCHIT_STROKI_KADRA_impl(i, par_rez[2] - 1, 
					par_rez[2] + par_rez[3] - 2, tmp_strs);
				
				for(int j = 0; j < par_rez[3] - 1; ++j)
					for(int k = par_rez[4] - 1, end = par_rez[5] + par_rez[4] - 1; 
						k < end; ++k)
						vals.push_back(tmp_strs[(j * bytes_in_str) + k].toUInt());
			}
			break;
			default :
			{
				MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
				MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
				for(int j = par_rez[2]; j < par_rez[2] + par_rez[3]; ++j)
					for(int k = par_rez[4] - 1, end = par_rez[5] + par_rez[4] - 1; 
						k < end; ++k)
						vals.push_back(receive_frames[i][j - 1][k]);
			}

		}
		int ind = 0;
		for(auto itr(vals.begin()), end(vals.end()); itr != end; ++itr, ++ind)
		{
			if(ind == par_rez[5])
				ind = 0;

			std::bitset<8> val = *itr;
			std::bitset<8> et = (ind % 2) ? ETALON1[(ind/ 2) % 32].toInt() & 0xFF 
										  : ETALON1[(ind / 2) % 32].toInt() >> 8;
			int tmp = (et ^ val).count();
			if(tmp)
			{
				cur_CHBN += tmp;

				if(five_errors_byte++ < 5)
					toProtocol(
						QString("Кадр %1, Строка %2, Байт %3 принято 0x%4 эталон 0x%5 несовпадение бит данных")
								.arg(i + 1)
								.arg(int(std::distance(vals.begin(), itr) / par_rez[1]))
								.arg(ind + par_rez[4]).arg(val.to_ulong(), 2, 16, QChar('0'))
								.arg(et.to_ulong(), 2, 16, QChar('0'))
							);
			}
		}
	}

	if(cur_CHBN > CHBN)
		throw std::logic_error(QString("Превышено допустимое ЧБН (%1 вместо %2)")
								.arg(cur_CHBN)
								.arg(CHBN).toStdString().c_str()
							  );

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
	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();

	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");


	if(receive < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	QList<unsigned short> local_array;
	for(int frame_n = 1; frame_n <= N; ++frame_n)
	{
		int counter = 0, j = 0;
		QByteArray vals;
		switch(frame_source)
		{
			case MKI:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames);
				vals = receive_frames[N-1].getSCHBIStr();
			}
			break;
			case MKPRM_TH:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);
				vals = receive_frames[N - 1].getSCHBIStr();
			}
			break;
			default:
			{
				MKPRMModuleDevice::vectx3 receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
				vals = receive_frames[N - 1][par_rez[17] - 1];
			}
		}
		unsigned short tmp_val = 0;
		for(int k = par_rez[18]; k < par_rez[18] + par_rez[19]; ++k)
		{
			if((BYTE(vals[k - 1]) != 0x0F) && (BYTE(vals[k - 1]) != 0xF0))
				throw std::logic_error(QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3 - 0x%4")
										.arg(N).arg(par_rez[17]).arg(++k).arg(vals[k - 1], 0, 16, QChar('0')).toStdString().c_str()
										);

			tmp_val = (tmp_val << 1) + (BYTE(vals[k - 1]) != 0x0F);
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
			throw std::logic_error(QString("Задано неверное количество элементов массива эталонов %1 вместо 8.")
									.arg(et_count).toStdString().c_str()
									);
			
		for(auto itr = local_array.begin(); itr != local_array.end(); ++itr)
		{
			int num = itr - local_array.begin();
			unsigned short et = ETALON1[num].toUInt();
			if(et != *itr)
				throw std::logic_error(
					QString("Несравнение СЧБИ с эталоном в кадре %1 в слове %2 - 0x%3 с эталоном - 0x%4")
										.arg(frame_n )
										.arg(num)
										.arg(*itr, 0, 16, QChar('0'))
										.arg(et, 0, 16, QChar('0')).toStdString().c_str()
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
	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();

	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен.");

	if(receive < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
									.arg(N).arg(receive).toStdString().c_str()
								);

	QByteArray vals;
	switch(frame_source)
	{
		case MKI:
		{
			QList<FrameInf> receive_frames;
			(*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames);
			vals = receive_frames[N-1].getSCHBIStr();
		}
		break;
		case MKPRM_TH:
		{
			QList<FrameInf> receive_frames;
			(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);
			vals = receive_frames[N - 1].getSCHBIStr();
		}
		break;
		default:
		{
			MKPRMModuleDevice::vectx3 receive_frames;
			receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
			vals = receive_frames[N - 1][par_rez[17] - 1];
		}
	}
	
	int counter = 0, j = 0;
	unsigned short tmp_val = 0;
	SCHBI.clear();
	for(int k = par_rez[18]; k < par_rez[18] + par_rez[19]; ++k)
	{
		if((BYTE(vals[k - 1]) != 0x0F) && (BYTE(vals[k - 1]) != 0xF0))
			throw std::logic_error(
				QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3 - 0x%4")
									.arg(N).arg(par_rez[17])
									.arg(k + 1)
									.arg(vals[k - 1], 2, 16, QChar('0')).toStdString().c_str()
								  );

		tmp_val = (tmp_val << 1) + (BYTE(vals[k - 1]) != 0x0F);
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
		ret_str += QString("0x%1, ").arg(val.toUInt(), 0, 16, QChar('0'));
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
	CHT_SCHBK_impl(local_array, N);

	if(imit_inf_schbk.count() != 2)
		throw  std::logic_error(std::string("Ошибка недостаточно данных для сравнения. ") +
				"Сымитированные данные по эталонам отсутствуют");
	
	unsigned short et1 = imit_inf_schbk.first().toUInt(), 
		et2 = imit_inf_schbk.last().toUInt();

	for(int i = 0, n = local_array.count(); i < n; ++i)
	{
		unsigned short val1 = local_array.at(i).toUInt(), 
			val2 = local_array.at(++i).toUInt();
		
		if((val1 != et2) || (val2 != et1))
			throw  std::logic_error(QString("Принято 0x%1 0x%2 вместо 0x%3 0x%4(СЧБК №%5)")
										.arg(val1, 2, 16, QChar('0'))
										.arg(val2, 2, 16, QChar('0'))
										.arg(et2, 2, 16, QChar('0'))
										.arg(et1, 2, 16, QChar('0'))
										.arg(i)
										.toStdString().c_str()
								   );
	}

	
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

	struct{
		void operator() (QVariantList& SCHBK, const BYTE& val, const BYTE& val2, FrameSource fs, const int& ind, int& i)
		{
			bool res1 = (val != 0x0F) && (val != 0xF0);
			bool res2 = (val2 != 0x0F) && (val2 != 0xF0);

			if(res1 || res2)
			{
				int symbol_num = ind + i - res1;
				throw std::logic_error(QString("Ошибка символа %1 СЧБК 0x%2")
					.arg((MKPRM == fs) ? (++i - res1): symbol_num)
					.arg(res1 ? val : val2, 2, 16, QChar('0')).toStdString().c_str()
					);
			}

			unsigned short tmp_val = SCHBK.last().toUInt();
			tmp_val = (tmp_val << 1) + (val2 == 0xF0);
			tmp_val = (tmp_val << 1) + (val == 0xF0);
			SCHBK.last() = tmp_val;
		}
	} addValsToSCHBK;

	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен.");

	if(receive < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);

	QByteArray vals;
	SCHBK.clear();
	if(cur_mode != "ПИ15")
	{
		switch(frame_source)
		{
			case MKI:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames);
				vals = receive_frames[N-1].getSCHBKData();
			}
			break;
			case MKPRM_TH:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);
				vals = receive_frames[N - 1].getSCHBKData();
			}
			break;
			default:
			{
				MKPRMModuleDevice::vectx3 receive_frames;
				receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
				vals = receive_frames[N - 1][par_rez[20] - 1];
			}
		}
		int len = 0;

		for(int i((MKPRM == frame_source) ? par_rez[22] - 1 : 0), 
			end((MKPRM == frame_source) ? par_rez[22] + par_rez[23] - 1 : vals.count()); 
			i < end; 
			++i)
		{
			BYTE val = vals[i], val2 = vals[++i];

			if((len == 16) || !len)
				SCHBK.push_back(0);

			if(!val || !val2)
				throw std::logic_error(QString("Отсутствие символа %1")
				.arg(((MKPRM == frame_source) ? ++i : par_rez[22] + i) - bool(val != 0))
				.toStdString().c_str()
				);

			addValsToSCHBK(SCHBK, val, val2, frame_source, par_rez[22], i);

			len += 2;
		}
	}
	else
	{
		QList<QByteArray> receive_frames;
		bool stop_cycles = false;
		int ind_j = - 1, first_str = par_rez[20] - 1, str_count = par_rez[21];
		switch(frame_source)
		{
			case MKI:
			{
				QList<FrameInf> tmp_receive_frames;
				(*getModuleReference<MKIModule>())->getMKIReceiveFrames(tmp_receive_frames);
				for(int i = N-1; (i < receive) && !stop_cycles; ++i)
					receive_frames.push_back(tmp_receive_frames[i].getSCHBKData());
			}
			break;
			case MKPRM_TH:
			{
				QList<FrameInf> tmp_receive_frames;
				(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(tmp_receive_frames);
				for(int i = N-1; (i < receive) && !stop_cycles; ++i)
					receive_frames.push_back(tmp_receive_frames[i].getSCHBKData());
			}
			break;
			default:
			{
				MKPRMModuleDevice::vectx3 tmp_receive_frames;
				tmp_receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
				for(int i = N-1; (i < receive) && !stop_cycles; ++i)
				{
					QByteArray tmp_ba;
					for(int j = first_str, end = str_count; (j < end) && !stop_cycles; ++j)
						tmp_ba.push_back(tmp_receive_frames[i][j][par_rez[22] - 1]);
					receive_frames.push_back(tmp_ba);
				}
			}
		}

		//////////////////////////////////////Поиск нуля////////////////////////////////////
		vals = receive_frames[0];
		for(auto itr(vals.begin()), end(vals.end()); (itr != end) && !stop_cycles; ++itr)
		{
			if(!(*itr))
			{
				ind_j = std::distance(vals.begin(), itr);
				stop_cycles = true;
			}
		}

		if(ind_j == -1)
			throw std::logic_error("Не найдены строки без информации СЧБК.");
		//////////////////////////////////////////////////////////////////////////


		bool from_prev = false;					
		int len = 0;
		for(int i = 0; (i < receive- N + 1); ++i)
		{
			int l = - 1;
			vals = receive_frames[i];
			//////////////////////////////////////Поиск начала СЧБК в кадре///////////////////////////////
			for(int j = (!i ? ind_j : first_str), end = str_count; (j < end); ++j)
			{
				if(vals[j])
				{
					if(len == 32)
						throw std::logic_error(
							QString("Неправильная длина СЧБК ожидается 32, получено 33(в начале кадра №%1)")
													   .arg(i + N).toStdString());

					l = j;
					break;
				}
				else
				{
					if(len == 32)
						len = 0;
						
					from_prev = false;
				}
			}
			if(l == -1)
				throw std::logic_error("Не найдено начало СЧБК.");
			//////////////////////////////////////////////////////////////////////////

			///////////////ЧТЕНИЕ СЧБК в кадре////////////////////////////////////
			for(int j = l, end = str_count; j < end; ++j)
			{

				BYTE val = vals[j], val2 = vals[++j];

				if((len == 16) || !len)
					SCHBK.push_back(0);

				if(len > 32)
					break;

				if(!val || !val2)
				{
					if(len != 32)
						throw std::logic_error(
						QString("Неправильная длина СЧБК ожидается 32, получено %1")
						.arg(len).toStdString()
						);
					else
						len = 0;
				}
				else
				{
					addValsToSCHBK(SCHBK, val, val2, frame_source, par_rez[22], j);

					len += 2;
				}
				//////////////////////////////////////////////////////////////////////////
			}

			if(len > 32)//если больше 32 
				throw std::logic_error(
					QString("Неправильная длина СЧБК ожидается 32, получено %1")
											   .arg(len).toStdString()
									  );

			if(len < 32)
				from_prev = true;
		}
		
		if(len && (len < 32))
		{
			SCHBK.removeLast();
			len -= 16;
		}

		if(len && (len < 16))
			SCHBK.removeLast();
	}

	QString show_str = "СЧБК = 0x";
	for(int i = 0, n = SCHBK.count(); i < n; ++i)		
		show_str += QString("%1").arg(SCHBK.at(i).toUInt(), 4, 16, QChar('0'));

	toProtocol(show_str);

	return res;
}
/**
 * \brief Оператор контроля кадровых квитанций КПИ и СЧЗК

 *
\param N - число кадров контроля 

 */
int MApplication::KONTROL_KADR_KVIT_impl(int N)
{
	class
	{
	public:
		bool operator ()(BYTE val)
		{
			return ((val == 0x0F) || (val == 0xF0));
		}
	} checkKvit;

	if(N < 1)
		throw std::logic_error(QString("Неправильный номер кадра %1; требуется больше 0")
								.arg(N).toLocal8Bit().data()
							  );

	int res = SUCCESS;

	int imit_res = 0;
	emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), imit_res);	
	bool imitator = !imit_res;

	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	if(receive < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
	QList<WORD> local_array;
	int words = 0, cur_fill_bits = 0;
	if((MKI == frame_source) || (MKPRM_TH == frame_source))
	{
		QList<FrameInf> receive_frames;
		(MKI == frame_source) 
			? (*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames)
			: (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);

		for(int i = imitator ? N - 1 : 0; i < N; ++i)
		{
			QByteArray ba = receive_frames[i].getKVITData();
			if(imitator)
				return !(checkKvit(BYTE(ba.begin())) && checkKvit(BYTE(ba.begin() + 1)));
			else
			{
				for(auto itr(ba.begin()), end(ba.end()); itr != end; ++itr)
				{
					MKPRMModuleDevice::checkForZeroBits(*itr, 12, cur_fill_bits, words, 
														local_array);
					MKPRMModuleDevice::checkForZeroBits(*(++itr), 13, cur_fill_bits, words, 
														local_array);
				}
			}
		}
	}
	else
	{
		MKPRMModuleDevice::vectx3 receive_frames;
		receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
		for(int i = imitator ? N - 1 : 0; i < N; ++i)
			for(int j = par_rez[10] ; j < par_rez[10] + par_rez[11]; ++j)
			{	
				QByteArray ba = receive_frames[i][j - 1];
				if(imitator)
					return !(checkKvit(BYTE(ba[par_rez[12] - 1])) && 
							checkKvit(BYTE(ba[par_rez[13] - 1])));

				MKPRMModuleDevice::checkForZeroBits(ba[par_rez[12] - 1], 12, 
													cur_fill_bits, words, local_array);
				MKPRMModuleDevice::checkForZeroBits(ba[par_rez[13] - 1], 13, 
													cur_fill_bits, words, local_array);
			}
	}
	if(cur_fill_bits)
	{
		WORD tmp_val = local_array.last();
		local_array.last() = tmp_val << (16 - cur_fill_bits);
	}
	if(!words)
		throw std::logic_error("Число принятых квитанций недостаточно для идентификации.");
		
	WORD etalon = imit_kvit_word;
	
	WORD first_val = local_array.first();
	int fill_bits = 8, la_n = local_array.count();
	while(first_val != etalon)
	{
		etalon = (etalon >> 2) | (etalon << 14);
		--fill_bits;
		if(!fill_bits)
			throw std::logic_error(
				QString("Нет захвата эталона квитанций: значение 0x%1 эталон 0x%2")
										   .arg(first_val, 0, 16)
										   .arg(etalon, 0, 16).toStdString().c_str()
								  );
	}
	for(int i = 1; i < la_n; ++i)
	{
		unsigned short val = local_array[i];
		if((i == (la_n - 1)) && cur_fill_bits)
		{
			int j = 16 - cur_fill_bits;
			etalon  = (etalon >> j) << j;
		}
		if(val != etalon)
			throw std::logic_error(
				QString("Контроль не пройден в %1 группе: значение 0x%2 эталон 0x%3")
									  .arg(i)
									  .arg(val, 4, 16, QChar('0'))
									  .arg(etalon, 4, 16, QChar('0')).toStdString().c_str()
								 );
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
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	bool imitator = (flag == 0);
	
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	if((MKI == frame_source) && !imitator)
		throw std::logic_error("Текущий источник кадров - МКИ. Имитатор выключен. "
		"Выполнение оператора невозможно.");

	if(receive < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	if(imitator)
	{
		int i = 0, count = imit_inf_cbk.count(), CHBNT = 0;
		if((frame_source == MKI) || (frame_source == MKPRM_TH))
		{
			QList<FrameInf> frames_data;
			(MKI == frame_source) 
				? (*getModuleReference<MKIModule>())->getMKIReceiveFrames(frames_data)
				: (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(frames_data);

			QList<WORD> receive_cbk = frames_data[N].getImitCBKInf();
		
			for(auto itr(receive_cbk.begin()), end(receive_cbk.end()); 
				itr != end; ++itr, ++i)
			{
				if(i == count)
					i = 0;
			
				std::bitset<16> et = WORD(imit_inf_cbk[i].toUInt());
				std::bitset<16> val = *itr;
				CHBNT += (et ^= val).count();
			}
		}
		else
		{
			MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
			for(int j = par_rez[6] - 1, end_j = par_rez[6] + par_rez[7] - 1;
				(j < end_j); ++j)
			{
				int start = par_rez[8] - 1;
				int ind = (j * (par_rez[1])) + start;
				for(int k = ind, end_k = ind + 64; k < end_k; ++k)
				{
					if(i == count)
						i = 0;

					std::bitset<16> et = WORD(imit_inf_cbk[i].toUInt());
					std::bitset<16> val = WORD(WORD(receive_frames[N][j][k] << 8) | 
													receive_frames[N][j][++k]);
					CHBNT += (et ^= val).count();
				}
			}
		}
		(CHBNT <= CHBN) ? toProtocol("Число бит несравнения не превышает заданное") 
						: throw std::logic_error(
							QString("Число бит несравнения превышает заданное (%1 вместо %2)")
														.arg(CHBNT)
														.arg(CHBN).toStdString().c_str()
												);
		return (CHBNT > CHBN);
	}
		
	MKPRMModuleDevice::vectx3 receive_frames = mkprm_dev->getReceiveFrames();
	QList<unsigned short> etalons;
	if(imit_inf_cbk.count() != 32)
		throw std::logic_error("Неверное количество слов данных в подадресе 10 МКПА");

	for(int i = 0; i < 32; ++i)
	{
		etalons.push_back((imit_inf_cbk[i].toUInt() & 0xff00) >> 8);
		etalons.push_back(imit_inf_cbk[i].toUInt() & 0x00ff);
	}
	int CHST = 0;
	if((cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"))
	{
		int CHBNT = 0, cbk_msg_count = 0, cur_buf_mbk04 = 0, mbk04_msg_count = 0;
		bool stop_cycles = false, is_null = false;
		for(int i = N - 1; (i < receive) && !stop_cycles; ++i)
			for(int j = par_rez[6] - 1, end_j = par_rez[6] + par_rez[7] - 1; 
				(j < end_j) && !stop_cycles; ++j)
			{
				WORD first = (receive_frames[i][j][par_rez[8]-1] << 8) |
							  receive_frames[i][j][par_rez[8]];
				int start = par_rez[8] - 1;

				if(!first)
				{
					if(is_null)
						throw std::logic_error("Нулевая информация ЦБК в более чем одной строке");
					is_null = true;
					continue;
				}

				if((first == 1) || (first == 2))
				{
					is_null = false;
					start += 4;
					if((cbk_msg_count != 32) && cbk_msg_count && cur_buf_mbk04)
						toProtocol( (QString("Ошибка количества пакетов сообщений от ЦБК. ") + 
									"Ожидалось полных пакетов: 32, получено пакетов: (%1)")
										   .arg(cbk_msg_count)
								  );

					if(cur_buf_mbk04 && cur_buf_mbk04 == first)
						toProtocol(QString("Повтор в кадре %1 в строке %2 номера буфера мбк04 (%3)")
										.arg(i + 1).arg(j + 1).arg(cur_buf_mbk04));
					
					cur_buf_mbk04 = first;
					WORD second = (receive_frames[i][j][par_rez[8] + 1] << 8) | 
								   receive_frames[i][j][par_rez[8] + 2];
					if(mbk04_msg_count && ((second - mbk04_msg_count) != 1))
						toProtocol( (QString("Счётчик сообщений МБК04 в кадре %1 в строке %2 ") +
										   "сбился: ожидалось (%3), получено (%4)")
										   .arg(i + 1)
										   .arg(j + 1)
										   .arg(mbk04_msg_count + 1)
										   .arg(second)
								  );
					
					mbk04_msg_count = second;
					cbk_msg_count = 0;
				}
				if(cbk_msg_count > 32)
					throw std::logic_error(std::string("В 32-х пакетах сообщений ЦБК не найден номер буфера ") +
										   "МБК04 в первом слове");

				int m = (start == par_rez[8] - 1)?0:4;
				for(int k = start, end_k = par_rez[8] + 63; (k < end_k) && !stop_cycles; ++k)
				{
					std::bitset<8> et = etalons[m++];
					std::bitset<8> val = receive_frames[i][j][k];
					CHBNT += (et ^= val).count();
				}
				++CHST;
				++cbk_msg_count;
				if(CHST == M)
					stop_cycles = true;
			}
		(CHBNT <= CHBN) ? toProtocol("Число бит несравнения не превышает заданное") 
						: throw std::logic_error(
							QString("Число бит несравнения превышает заданное (%1 вместо %2)")
														 .arg(CHBNT)
														 .arg(CHBN).toStdString().c_str());	
	}

	if(cur_mode == "ВТФ")
	{
		int CHBNT = 0, cur_buf_mbk04 = 0, mbk04_msg_count = 0, index_byte = 0,
			cbk_msg_count = 0;
		bool stop_cycles = false, is_null = false;
		for(int i = N - 1; (i < receive) && !stop_cycles; ++i)
			for(int j = par_rez[6] - 1, end = par_rez[6] + par_rez[7] - 1; 
				(j < end) && !stop_cycles; ++j)
				for(int k = 0; (k < 8) && !stop_cycles; ++k)
				{
					int start = 0;
					index_byte = par_rez[8] + 2 + k * 74;
					WORD first = (receive_frames[i][j][index_byte - 1] << 8) | 
								  receive_frames[i][j][index_byte];

					if(!first)
					{
						if(is_null)
							throw std::logic_error("Нулевая информация ЦБК в более чем одном сообщении");
						is_null = true;
						continue;
					}

					if((first == 1) || (first == 2))
					{
						is_null = false;
						start = 4;
						if((cbk_msg_count != 32) && cbk_msg_count && cur_buf_mbk04)
							toProtocol( (QString("Ошибка количества пакетов сообщений от ЦБК. ") + 
										"Ожидалось полных пакетов: 32, получено пакетов: (%1)")
											   .arg(cbk_msg_count));

						if(cur_buf_mbk04 && cur_buf_mbk04 == first)
							toProtocol(QString("Повтор в кадре %1 в строке %2 номера буфера мбк04 (%3)")
										.arg(i + 1)
										.arg(j + 1)
										.arg(cur_buf_mbk04)
									  );
					
						cur_buf_mbk04 = first;
						WORD second = (receive_frames[i][j][index_byte + 1] << 8) | 
									   receive_frames[i][j][index_byte + 2];
						if(mbk04_msg_count && ((second - mbk04_msg_count) != 1))
							toProtocol( (QString("Счётчик сообщений МБК04 в кадре %1 в строке %2 ") +
											   "сбился: ожидалось (%3), получено (%4)")
											   .arg(i + 1)
											   .arg(j + 1)
											   .arg(mbk04_msg_count + 1).arg(second)
									  );
					
						mbk04_msg_count = second;
						cbk_msg_count = 0;
					}
					
					if(cbk_msg_count > 32)
						throw std::logic_error(std::string("В 32-х пакетах сообщений ЦБК не найден номер ") +
											   "буфера МБК04 в первом слове");

					for(int m = start; (m < 64) && !stop_cycles; ++m)
					{
						unsigned short et = etalons[m];
						unsigned short val = receive_frames[i][j][index_byte -1 + m];
						CHBNT += std::bitset<8>(val ^= et).count();
					}
					++CHST;
					++cbk_msg_count;

					if(CHST == M)
						stop_cycles = true;
				}
		
		(CHBNT <= CHBN) ? toProtocol("Число бит несравнения не превышает заданное") 
						: throw std::logic_error( (QString("Число бит несравнения превышает ") +
														 "заданное (%1 вместо %2)")
														 .arg(CHBNT)
														 .arg(CHBN).toStdString().c_str());	
		if(CHST < M)
			throw std::logic_error("Число сообщений в принятой информации менее заданного");
	}
	if(cur_mode == "ПИ15")
	{
		int SCHPI = 0, CHBNS = 0;
		bool find_zero = false, stop_cycles = false;
		WORD cur_buf_mbk04 = 0, mbk04_msg_count = 0;
		for(int i = N - 1; (i < receive) && !stop_cycles; ++i)
		{
			for(int j = par_rez[6] - 1, end = par_rez[6] + par_rez[7] - 1;
				(j < end) && !stop_cycles; ++j)
			{	
				BYTE first = receive_frames[i][j][par_rez[8] - 1];
				BYTE second = receive_frames[i][j][par_rez[8]];

				if(!first && !second)
				{
					find_zero = true;
				
					if(SCHPI == 32)
						SCHPI = 0;
					else if(SCHPI &&  (j != par_rez[6] + par_rez[7] - 2))
							throw std::logic_error(
								(QString("Неправильное число строк с информацией ЦБК. ") +
									"Вместо 32 ЧСПИ получено %1 в кадре %2 в строке %3")
								.arg(SCHPI)
								.arg(i + 1).arg(j).toLocal8Bit()
								);
				}
				else 
				{
					if(SCHPI > 32)
						throw std::logic_error( (QString("Неправильное число строк ")+
							"с информацией ЦБК. Вместо 0x0000 в кадре %1 в строке %2 получено 0x%3%4")
							.arg(i + 1)
							.arg(j)
							.arg(first, 2, 16, QChar('0'))
							.arg(second, 2, 16, QChar('0')).toLocal8Bit()
							);

					if(find_zero)
					{
						QByteArray tmp_list = receive_frames[i][j];
						if(SCHPI == 0)
						{
							if(!cur_buf_mbk04)
							{
								cur_buf_mbk04 = (tmp_list[par_rez[8] - 1] << 8) | 
												tmp_list[par_rez[8]];
								mbk04_msg_count = (tmp_list[par_rez[8] + 1] << 8) | 
												   tmp_list[par_rez[8] + 2];
							}
							else
							{
								WORD tmp_buf_num =  (tmp_list[par_rez[8] - 1] << 8) | 
													 tmp_list[par_rez[8]];
								if((tmp_buf_num != 1) && (tmp_buf_num != 2))
									throw std::logic_error(QString("Неизвестный буфер МБК04 %1")
															.arg(tmp_buf_num).toLocal8Bit());
							
								if(tmp_buf_num == cur_buf_mbk04)
								{
									toProtocol(QString("Повтор в кадре %1 в строке %2 номера буфера мбк04 %3")
													   .arg(i + 1)
													   .arg(j)
													   .arg(tmp_buf_num)
											  );
									res = LOGIC_ERROR;
								}
								cur_buf_mbk04 = tmp_buf_num;

								WORD tmp_msg_count = WORD(tmp_list[par_rez[8] + 1] << 8) | 
														 BYTE(tmp_list[par_rez[8] + 2]);
								if(tmp_msg_count != (mbk04_msg_count + 1))
								{
									toProtocol((QString("Счётчик сообщений МБК04 в кадре %1 в") +
													   "строке %2 сбился: ожидалось %3, получено %4")
													   .arg(i + 1)
													   .arg(j)
													   .arg(mbk04_msg_count + 1)
													   .arg(tmp_msg_count)
											  );

									res = LOGIC_ERROR;
								}
								mbk04_msg_count = tmp_msg_count;
							}
						}
						for(int m = !SCHPI ? 4 : 0; m < 64; ++m)
						{
							std::bitset<8> val = tmp_list[par_rez[8] - 1 + m];
							std::bitset<8> et = etalons[m];
							CHBNS += std::bitset<8>(val ^= et).count();
						}
						++SCHPI;
						++CHST;
						if(CHST == M)
							stop_cycles = true;
					}
				}
			}
		}
		if(!find_zero)
			throw std::logic_error("Не найдено строк без информации ЦБК.");

		if(CHBNS > CHBN)
			throw  std::logic_error((QString("Превышено допустимое число бит ") +
											"несравнения: %1 вместо %2.")
											.arg(CHBNS)
											.arg(CHBN).toLocal8Bit()
								   );
	}
	if(cur_mode == "НУЛЬ_ВТФ")
	{
		int CHBNT = 0, index_byte = 0;
		for(int i = N - 1; i < receive; ++i)
			for(int j = par_rez[6] - 1, end = par_rez[6] + par_rez[7] - 1; j < end; ++j)
				for(int k = 0; k < 8; ++k)
				{
					index_byte = par_rez[8] + 2 + k * 74;
					for(int m = 0; m < 64; ++m)
					{
						unsigned short et = etalons[m];
						CHBNT += std::bitset<8>(receive_frames[i][j][index_byte - 1 + m] ^
												et).count();
					}
					++CHST;
				}
		
		(CHBNT <= CHBN) ? toProtocol("Число бит несравнения не превышает заданное") 
						: throw std::logic_error(
							QString("Число бит несравнения превышает заданное (%1 вместо %2)")
														 .arg(CHBNT)
														 .arg(CHBN).toStdString().c_str()
												 );	
	}
	if(CHST < M)
		throw std::logic_error(
			QString("Число сообщений в принятой информации менее заданного: %1 вместо %2.")
									   .arg(CHST)
									   .arg(M).toLocal8Bit()
							  );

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
	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");
	
	/*if(MKPRMModuleDevice::MKI == mkprm_dev->getCurrentSourceDevice())
		throw std::logic_error("Текущий источник кадров - МКИ. Проверка на ДТК уже была проведена.");*/

	if(receive < N)
		throw std::logic_error((QString("Задано для обработки недопустимое число кадров %1 ") +
									   "при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
		
	for(int frame_n = 0; frame_n < N; ++frame_n)
	{
		QByteArray vals;
		if((MKI == frame_source) || (MKPRM_TH == frame_source))
		{
			QList<FrameInf> receive_frames;
			(MKI == frame_source) 
				? (*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames)
				: (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);

			WORD val = receive_frames[N-1].getDTKData();
			vals.push_back(BYTE(val >> 8));
			vals.push_back(BYTE(val));
		}
		else
		{
			MKPRMModuleDevice::vectx3 receive_frames;
			receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
			vals = receive_frames[frame_n][par_rez[0] - 1];
		}
		if(!((BYTE(vals[0]) == 0x0F) &&  (BYTE(vals[1]) == 0xF0)))
			throw std::logic_error((QString("Контроль ДТК: номер кадра %1, ") +
										   "первый байт 0x%2 второй байт 0x%3")
										.arg(frame_n + 1)
										.arg(vals[0], 2, 16, QChar('0'))
										.arg(vals[1], 2, 16, QChar('0')).toStdString().c_str()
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
	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	/*if(MKPRMModuleDevice::MKI == mkprm_dev->getCurrentSourceDevice())
		throw std::logic_error("Текущий источник кадров - МКИ. Проверка на КФК уже была проведена.");*/

	if(receive < N)
		throw std::logic_error((QString("Задано для обработки недопустимое число кадров ") +
									   "%1 при числе принятых кадров %2")
									.arg(N)
									.arg(receive).toStdString().c_str()
							  );

	int cur_CHBN = 0;
	
	bool first_msg = true;

	for(int i = 0; i < N; ++i)
	{
		if((MKI == frame_source) || (MKPRM_TH == frame_source))
		{
			QList<FrameInf> receive_frames;
			(MKI == frame_source) 
				? (*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames)
				: (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);

			QByteArray vals = receive_frames[N-1].getKFKData();
			for(auto itr(vals.begin()), end(vals.end()); itr != end; ++itr)
			{
				cur_CHBN += 8 - std::bitset<8>(*itr).count();
				if(first_msg && (cur_CHBN > M))
				{
					first_msg = false;
					throw std::logic_error((QString("Превышено допустимое число бит несравнения ") +
						 "в кадре %1, строке %2")
						.arg(i + 1)
						.arg(std::distance(vals.begin(), itr) + par_rez[14]).toStdString().c_str()
						);
				}
			}
		}
		else
		{
			MKPRMModuleDevice::vectx3 receive_frames;
			receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
			for(int j = par_rez[14]; j < par_rez[14] + par_rez[15]; ++j)
			{
				cur_CHBN += 8 - std::bitset<8>(receive_frames[i][j - 1][par_rez[16] - 1]).count();

				if(first_msg && (cur_CHBN > M))
				{
					first_msg = false;
					throw std::logic_error((QString("Превышено допустимое число бит несравнения ") +
												   "в кадре %1, строке %2")
											.arg(i + 1)
											.arg(j).toStdString().c_str()
										  );
				}
			}
		}
	}
	return res;
}

int MApplication::KONTROL_SHI_impl(int N, int NOMER)
{
	int res = SUCCESS;

	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;

	if((NOMER < 1) || (NOMER > 18))
		throw std::logic_error(std::string("Неправильный значение входного параметра 2 - %1.") + 
							   "Значение должно быть в пределах 01 - 18.");

	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		receive = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		receive = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен.");

	if(receive < N)
		throw std::logic_error((QString("Задано для обработки недопустимое число кадров ") +
									   "%1 при числе принятых кадров %2")
								.arg(N)
								.arg(receive).toStdString().c_str()
							  );

	QString num_pi15 = "147", num_pi8 = "258", num_vtf = "36";

	QString low_digit = QString::number(NOMER % 10);
	if((num_pi15.contains(low_digit) && (cur_mode != "ПИ15")) 
		|| (num_pi8.contains(low_digit) && (!cur_mode.contains("ПИ8"))) 
		|| (num_vtf.contains(low_digit) && (cur_mode != "ВТФ")))
		throw std::logic_error("Несоответствие эталона установленному режиму приема.");

	QList<BYTE> etalons = MKPRMModuleDevice::readShiEtalons((NOMER > 9), low_digit);

	int need_et_count = 629;
	if(cur_mode == "ПИ15")
		need_et_count = 2388;
	if(cur_mode == "ВТФ")
		need_et_count = 584;
	if(etalons.count() != need_et_count)
		throw std::logic_error(QString("Неверное количество эталонов(байт) %1 вместо %2.")
									.arg(etalons.count())
									.arg(need_et_count).toStdString().c_str()
							  );

	QByteArray vals;
	switch(frame_source)
	{
		case MKI :
		{
			QList<FrameInf> receive_frames;
			(*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames);
			vals = receive_frames[N-1].getSHIStr();
		}
		break;
		case MKPRM_TH :
		{
			QList<FrameInf> receive_frames;
			(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);
			vals = receive_frames[N-1].getSHIStr();
		}
		break;
		default:
		{
			MKPRMModuleDevice::vectx3 receive_frames;
			receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
			vals = receive_frames[N - 1][1];
		}
	}
	int CHBN = 0;
	for(int i = par_rez[8] -1, end = par_rez[13] - 1; i < end; ++i)
	{
		int cur_byte = i - par_rez[8] + 1;
		if(BYTE(vals[i]) != etalons[cur_byte])
		{
			res = LOGIC_ERROR;
			if(++CHBN < 6)
				toProtocol((QString("Несравнение байта с эталоном в кадре %1 в байте %2. ") +
								   "Принято 0x%3 вместо 0x%4")
								   .arg(N)
								   .arg(cur_byte + 1)
								   .arg(vals[i], 2, 16, QChar('0'))
								   .arg(etalons[cur_byte], 2, 16, QChar('0'))
						   );
		}
	}
	if(res != SUCCESS)
		toProtocol(QString::number(CHBN));


	return res;
}

int MApplication::KONTROL_INFORMACII_BRTK_impl(int TAKT1, int TAKT2,
	int TAKT3, int DANNYE)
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
	
	if(!mbkupi_dev->readyData(size))
		throw std::logic_error("Число принятых байт данных меньше запрошенного.");

	mbkupi_dev->stop();
	boost::shared_array<ViInt8> src1(new ViInt8[size]), 
		src2(new ViInt8[size]), src3(new ViInt8[size]);

	mbkupi_dev->readBlock(size, 0, src1.get(), src2.get(), src3.get());
	/*bool src1_and_src2 = std::equal(src1.get(), src1.get() + size, src2.get());
	bool src2_and_src3 = std::equal(src2.get(), src2.get() + size, src3.get());*/
	QString err_msg = "";
	int err_bytes_count = 0;
	for(int i = 0; i < size; ++i)
	{
		if((src1[i] == src2[i]) && (src2[i] == src3[i]))
			continue;

		if(++err_bytes_count < 10)
		{
			int st = (i < 2) ? 0 : i - 2;
			int end = ((st + 4) > size) ? size : st + 4;
			err_msg += QString("\nнесовпадение информации в байте %1 :\n"
				"Массив данных канала 1:").arg(i);
			for(int k = st; k <= end; ++k)
				err_msg += QString("№%1: 0x%2 ")\
				.arg(k).arg(src1[k] & 0xff, 2, 16, QChar('0'));	
			err_msg +="\nМассив данных канала 2:";
			for(int k = st; k <= end; ++k)
				err_msg += QString("№%1: 0x%2 ")\
				.arg(k).arg(src2[k] & 0xff, 2, 16, QChar('0'));	
			err_msg +="\nМассив данных канала 3:";
			for(int k = st; k <= end; ++k)
				err_msg += QString("№%1: 0x%2 ")\
				.arg(k).arg(src3[k] & 0xff, 2, 16, QChar('0'));	
		}
	}
	if(!err_msg.isEmpty())
	{
		err_msg += QString("\nОбщее количество несовпадающих байт %1")\
			.arg(err_bytes_count);
		throw std::logic_error(err_msg.toLocal8Bit());
	}
	/*else
	{
		QString arr1_10vals = "", arr2_10vals = "", arr3_10vals = "";
		for(int i = 0; i < 10; ++i)
		{
			arr1_10vals += QString("0x%1 ").arg(src1[i] & 0xff, 2, 16, QChar('0'));
			arr2_10vals += QString("0x%1 ").arg(src2[i] & 0xff, 2, 16, QChar('0'));
			arr3_10vals += QString("0x%1 ").arg(src3[i] & 0xff, 2, 16, QChar('0'));
		}
		toProtocol(QString("\n%1...;\n%2...;\n%3...;")
			.arg("Массив данных канала 1: " + arr1_10vals)
			.arg("Массив данных канала 2: " + arr2_10vals)
			.arg("Массив данных канала 3: " + arr3_10vals));
	}*/
	mbkupi_dev->reset();
	return res;
}

int MApplication::PRINYAT_KADR_BRTK_impl(int N)
{
	if((*getModuleReference<MKPRMModule>())->get_mode() != "ПИ8_БРТК")
		throw std::logic_error("Несоответствие установленному режиму приема.");
		
	return PRINYAT_VCH_impl(N);
}
/**
 * \brief Оператор приема кадровой информации по ВЧ с МПР

 *
\param N - число кадров для приема информации 

 */
int MApplication::NACHAT_PRIEM_VCH_impl(int N, QString IMYA_PAPKI)
{
	int res = SUCCESS;
	if((N < 0) && (N != -1))
		throw std::logic_error("Неверно задано количество кадров.");

	STOP_PRIEM_MKPRM_impl();
	emit infToFile(QString("Начат прием кадров с МКИ %1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);

	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	QString cur_mode = mki_dev->get_mode();
	int receive = mki_dev->getReceiveFramesCount();
	QList<int> par_rez = mki_dev->Get_PAR_REZH();
	
	if(cur_mode.isEmpty())
		throw std::logic_error("Ошибка: не задан режим приёма информации");
	
	frame_source = MKI;
	if(!mki_dev->setFramesPath(IMYA_PAPKI))
		return ARGUMENT_ERROR;
	mki_dev->startMKIReceiveFrames(N, IMYA_PAPKI);

	return res;
}


int MApplication::STOP_PRIEM_VCH_impl()
{
	int res = SUCCESS;
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	mki_dev->stopMKIreceiveFrames();
	emit infToFile(QString("Остановлен прием кадров с МКПРМ %1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);
	return res;
}

int MApplication::POLUCHIT_STROKI_KADRA_impl(int NOMER_KADRA, int I, 
	int J, QVariantList& DANNYE)
{
	int res = SUCCESS;
	QString read_res = "";
	DANNYE.clear();

	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();

	QList<QByteArray> ba_list;
	int frame_count = (frame_source == MKI) ? mki_dev->getReceiveFramesCount() 
											: mkprm_dev->getReceiveFramesCount();
	QList<int> par_rez = (frame_source == MKI) ? mki_dev->Get_PAR_REZH() 
											   : mkprm_dev->Get_PAR_REZH();
	if((NOMER_KADRA < 1) || (NOMER_KADRA > frame_count))
		throw std::logic_error((QString("Задано для обработки недопустимый номер кадра %1.") +
								"Текущее число принятых кадров %2")
								.arg(I).arg(frame_count).toStdString().c_str());
	
	switch(frame_source)
	{
		case MKI :
			{
				FrameTcpReceiver& ftr = mki_dev->getFrameReceiver();
				ba_list = ftr.getFrameStrs(NOMER_KADRA, I,J, read_res);
			}
		break;
		case MKPRM_TH:
			{
				ba_list = mkprm_dev->getFrameStrs(NOMER_KADRA, I, J, read_res);
			}
		break;
		default :
		{
			MKPRMModuleDevice::vectx3 receive_frames = \
				(*getModuleReference<MKPRMModule>())->getReceiveFrames();

			for(int j = I; j < J + 1; ++j)
				ba_list.push_back(receive_frames[NOMER_KADRA][j - 1]);
		}

	}

	if(!read_res.isEmpty())
	{
		toProtocol(read_res);
		return LOGIC_ERROR;
	}
	foreach(QByteArray ba, ba_list)
	{
		QVariantList tmp_ba;
		std::copy(ba.begin(), ba.end(), std::back_inserter(DANNYE));
	}
	return res;
}

int MApplication::PODKLYUCHIT_MKI_impl()
{
	int res = SUCCESS;
	
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();

	toProtocol("Установка режима ЦУ");
	if(!frameSender.setMKU_RU(FrameTcpSender::TSU))
		throw std::logic_error("Ошибка установки  режима ЦУ МКИ");

	toProtocol("Установка режима БР");
	if(!frameSender.setMKU_RR(FrameTcpSender::BR))
		throw std::logic_error("Ошибка установки боевого режима работы МКИ");
	QList<int> ip_list;
	ip_list << int(0xC0A8010D);/*192.168.1.13*/

	toProtocol("Установка адреса абонента");
	if(!frameSender.setMT_UA(ip_list))
		throw std::logic_error("Ошибка установки абонентов");
	
	const int i_type = 2;//МИК
	toProtocol("Установка МВИ");
	if(!frameSender.setMZ_MVI(ip_list, i_type))
		throw std::logic_error("Ошибка установки МВИ");
	
	return res;
}
int MApplication::OTKLYUCHIT_MKI_impl()
{
	int res = SUCCESS;

	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();

	toProtocol("Сброс режима кадра");
	frameSender.setMKU_RPIK(FrameTcpSender::VYKL);
	
	toProtocol("Установка режима МУ");
	if(!frameSender.setMKU_RU(FrameTcpSender::MU))
		throw std::logic_error("Ошибка установки режима МУ МКИ");

	//mki_dev->stopMKI();

	toProtocol("Для возобновления работы со шкафом МКИ необходимо выключить режим МУ");
	
	return res;
}
int MApplication::UST_REZH_KADR_MKI_impl(QString REZHIM)
{
	int res = SUCCESS;

	FrameTcpSender::RPIK_MODES mode = FrameTcpSender::VYKL;
	int cur_mode_for_srv1 = 0;//втф
	if(REZHIM == "ПИ15")
	{
		cur_mode_for_srv1 = 1;
		mode = FrameTcpSender::IK15;
	}
	if(REZHIM == "ПИ8")
	{
		cur_mode_for_srv1 = 2;
		mode = FrameTcpSender::IK8;
	}
	if(REZHIM == "ВТФ")
		mode = FrameTcpSender::VTF;
	
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();

	int tmp_res = 0;
	emitRemoteCall("РЕЖИМ_ПРИЕМА_МЦА", QVariantList() << cur_mode_for_srv1, tmp_res);

	int imit_res = 0;
	emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), imit_res);	
	bool imitator = !imit_res;

	mki_dev->getFrameReceiver().setFrameHatSize(mki_dev->getFrameMKIHat());
	mki_dev->getFrameReceiver().setSaveImitInfCBK(imitator);
	toProtocol("Сброс режима кадра");
	frameSender.setMKU_RPIK(FrameTcpSender::VYKL);
	mki_dev->setMode(REZHIM);
	toProtocol("Установка режима кадра "+REZHIM);
	if(!frameSender.setMKU_RPIK(mode))
		throw std::logic_error(QString("Ошибка установки режима " + REZHIM)\
		.toUtf8().data());
		
	return res;
}

int MApplication::SNYAT_REZH_KADR_MKI_impl()
{
	int res = SUCCESS;

	FrameTcpSender::RPIK_MODES mode = FrameTcpSender::VYKL;

	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();
	toProtocol("Сброс режима кадра");
	if(!frameSender.setMKU_RPIK(FrameTcpSender::VYKL))
		throw std::logic_error("Ошибка снятия режима");

	return res;
}

int MApplication::NACHAT_PRIEM_MKPRM_impl(int N, QString IMYA_PAPKI)
{
	int res = SUCCESS;
	if((N < 0) && (N != -1))
		throw std::logic_error("Неверно задано количество кадров.");


	STOP_PRIEM_VCH_impl();
	emit infToFile(QString("Начат прием кадров с МКИ %1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();

	if(cur_mode.isEmpty())
		throw std::logic_error("Ошибка: не задан режим приёма информации");
	
	REZHIM_KONTR_KADRA_impl(cur_mode);

	frame_source = MKPRM_TH;
	if(!mkprm_dev->setFramesPath(IMYA_PAPKI))
		return ARGUMENT_ERROR;

	mkprm_dev->startReceiveFrames(N);

	return res;
}

int MApplication::VYDAT_PARAM_MKPRM_impl(QString REZHIM, int NOMER, 
	QVariant& IMYA_PARAM)
{
	int res = SUCCESS;
	QList<int> par_rez;

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	mkprm_dev->set_mode(REZHIM);
	par_rez = mkprm_dev->Get_PAR_REZH();
	mkprm_dev->set_mode(cur_mode);

	if(par_rez.count() <= NOMER)
		throw std::logic_error(QString("Задан недопустимый номер(%1) параметра МКПРМ, "
			"допустимо от 0 до %2").arg(NOMER).arg(par_rez.count() - 1)\
		.toStdString().c_str());

	IMYA_PARAM = par_rez[NOMER];
	return res;
}



int MApplication::CHTENIE_FAJLA_KADRA_impl(QString REZHIM, QString PUT)
{
	int res = SUCCESS;

	if(!FrameConverter::checkDirPath(PUT))
		throw std::logic_error(QString("Ошибка: директория %1 не существует").arg(PUT).toLocal8Bit());

	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor()
												 : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	pfi.clearData();

	(frame_source == MKI) ? (*getModuleReference<MKIModule>())->setMode(REZHIM)
						  : (*getModuleReference<MKPRMModule>())->set_mode(REZHIM);

	QString ret_str = "";
	QDir dir(PUT);
	foreach(QString f_name, dir.entryList(QStringList() << QString("*frame*.bin"), 
		QDir::NoDotAndDotDot | QDir::Files, QDir::Time | QDir::Reversed)
		)
	{
		QFile file(QString("%1/%2").arg(dir.absolutePath()).arg(f_name));
		if(!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}
		if(file.size() > 0xA00000)
			throw std::logic_error("Размер файла превышает допустимые 10 МБайт");

		QByteArray ba = file.readAll();
		file.close();

		if(ba.isEmpty())
			throw std::logic_error(QString("Ошибка: открытия файла %1").arg(f_name).toLocal8Bit());
		FrameInf fi;
		toProtocol(pfi.fetchInf(ba, fi, false));
		toProtocol(QString("Прочитан файл %1").arg(file.fileName()));
	}

	return res;
}

int MApplication::KONTROL_SP_TEST_impl(int KADR_NACH, int KADR_KON, 
	int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT)
{
	int res = SUCCESS;
	int must_miss = 1;
	QString cur_mode = "";
	int frame_count = 0;
	QList<int> par_rez;

	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		frame_count = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		frame_count = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();

	}

	if(cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. "
		"Контроль невозможен.");


	if((KADR_NACH > KADR_KON) || (KADR_NACH <= 0) || (frame_count < KADR_KON))
		throw std::logic_error((QString("Задано для обработки недопустимое число кадров с %1 по %2 ") + 
								"при числе принятых кадров %3")
								.arg(KADR_NACH).arg(KADR_KON).arg(frame_count).toStdString().c_str()
								);

	if((STR_NACH > STR_KON) || (STR_NACH < par_rez[2]) ||  (STR_KON > par_rez[2] + par_rez[3] - 1))
		throw std::logic_error((QString("Ошибка: номера строк не соотвествуют режиму приема. ") +
								"Заданные - нач. %1 кон. %2 , требуемые - нач. %3 кон. %4")
								.arg(STR_NACH)
								.arg(STR_KON)
								.arg(par_rez[2])
								.arg(par_rez[2] + par_rez[3] - 1)
								.toStdString());
	if((TAKT >= (par_rez[5] + par_rez[4] - 1)) || (TAKT < 0))
		throw std::logic_error((QString("Параметр смещения %1 не соотвествует допустимому ") +
					"диапазону от 0 до %2 ").arg(TAKT).arg(par_rez[5] + par_rez[4] - 1).toStdString());

	if(ETALON1.isEmpty())
		throw std::logic_error("Ошибка: массив эталонов пуст");

	int cur_CHBN = 0, five_errors_byte = 0, bytes_in_str = par_rez[1];
		
	for(int i = KADR_NACH, end = KADR_KON; i <= end; ++i)
	{
		QByteArray vals;
		
		switch(frame_source)
		{
			case MKI :
			case MKPRM_TH:
			{
				QVariantList tmp_strs;
				POLUCHIT_STROKI_KADRA_impl(i, STR_NACH - 1, STR_KON - 1, tmp_strs);
				
				for(int j = 0; j < STR_KON - STR_NACH; ++j)
					for(int k = par_rez[4] - 1 + ((j == 0) ? TAKT : 0), 
						end = par_rez[5] + par_rez[4] - 1; k < end; ++k)
						vals.push_back(tmp_strs[(j * bytes_in_str) + k].toUInt());
			}
			break;
			//case MKI :
			//{
			//	auto receive_frames = (*getModuleReference<MKIModule>())->getMKIReceiveFrames();
			//	QByteArray tmp_vals = receive_frames[i].getSPInf();
			//	vals.resize(STR_KON * bytes_in_str);
			//	std::copy(tmp_vals.begin() + STR_NACH * bytes_in_str, tmp_vals.begin() + STR_KON * bytes_in_str, vals.begin());
			//}
			//break;
			//case MKPRM_TH:
			//{
			//	auto receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh();
			//	QByteArray tmp_vals = receive_frames[i].getSPInf();
			//	vals.resize(STR_KON * bytes_in_str);
			//	std::copy(tmp_vals.begin() + STR_NACH * bytes_in_str, tmp_vals.begin() + STR_KON * bytes_in_str, vals.begin());
			//}
			//break;
			default :
			{
				MKPRMModuleDevice::vectx3 receive_frames = \
					(*getModuleReference<MKPRMModule>())->getReceiveFrames();

				for(int j = STR_NACH; j < STR_KON + 1; ++j)
					for(int k = par_rez[4] - 1 + ((j == STR_NACH) ? TAKT : 0), 
						end = par_rez[5] + par_rez[4] - 1; k < end; ++k)
						vals.push_back(receive_frames[i - 1][j - 1][k]);
			}

		}
		int ind = TAKT, et_ind = 0;
		for(auto itr(vals.begin()), end(vals.end()); itr != end; ++itr, ++ind, ++et_ind)
		{
			if(ind == par_rez[5])
				ind = 0;

			if(et_ind == ETALON1.count())
				et_ind = 0;

			std::bitset<8> val = *itr;
			std::bitset<8> et = BYTE(ETALON1[et_ind].toUInt());
			int tmp = (et ^ val).count();
			if(tmp)
			{
				cur_CHBN += tmp;

				if(five_errors_byte++ < 10)
					toProtocol(QString("Кадр %1, Строка %2, Байт %3 принято 0x%4 "\
					"эталон(№%5) 0x%6 несовпадение бит данных")
					.arg(i)
					.arg(int(std::distance(vals.begin(), itr) / par_rez[1]) + 2)
					.arg(ind + par_rez[4]).arg(val.to_ulong(), 2, 16, QChar('0'))
					.arg(et_ind)
					.arg(et.to_ulong(), 2, 16, QChar('0'))
					);
			}
		}
	}

	if(cur_CHBN > CHBN)
		throw std::logic_error(QString("Превышено допустимое ЧБН (%1 вместо %2)")
			.arg(cur_CHBN)
			.arg(CHBN).toStdString().c_str());

	return res;
}

int MApplication::KONTROL_SP_TEST_FAJL_impl(int KADR_NACH, int KADR_KON, 
	int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT)
{
	int res = SUCCESS;

	if(IMYA_FAJLA.isEmpty())
		throw std::logic_error("Ошибка: пустое имя файла");

	QString path = QString("%1/%2").arg(QCoreApplication::applicationDirPath())\
		.arg(IMYA_FAJLA);
	QFile file(path);
	if(!file.exists())
		throw std::logic_error("Ошибка: файл не существует");
	
	if(!file.open(QIODevice::ReadOnly))
		throw std::logic_error("Ошибка открытия файла");
	
	if(file.size() > 0xA00000)
		throw std::logic_error("Ошибка: размер файла эталона не может превышать"
		" 10 мегабайт");
	QByteArray ba = file.readAll();
	file.close();

	QVariantList vals;
	std::copy(ba.begin(), ba.end(), std::back_inserter(vals));

	return KONTROL_SP_TEST_impl(KADR_NACH, KADR_KON, STR_NACH, 
		STR_KON, CHBN, vals, TAKT);
}

int MApplication::STOP_PRIEM_MKPRM_impl()
{
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	int res = !mkprm_dev->stopReceiveFrames();
	emit infToFile(QString("Остановлен прием кадров с МКПРМ %1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);
	return res;
}

int MApplication::CHTENIE_MASSIVA_VCH_SD_impl(QString BV, QString M,
	QVariantList& vals)
{
	int res = SUCCESS;
	vals.clear();

	QRegExp rx("^М(\\d{1,2})$");
	if(rx.indexIn(M) == -1)
		throw std::logic_error("Неверное имя массива");

	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	
	int int_bv = decode_bv_to_tick(BV);
	int m_ind = static_cast<int>(BU_Data::NameResolver::GetId(M)) - 1;
	QMap<WORD, WORD> m_arr_data;
	pfi.getMArrayForBV(int_bv, m_ind, m_arr_data);
	int need_msgs = pfi.getArrayNeedMsgs(m_ind) * 32;
	
	if(need_msgs != m_arr_data.count())
		return LOGIC_ERROR;

	for(auto itr(m_arr_data.begin()), end(m_arr_data.end()); itr != end; ++itr)
		vals.push_back(itr.value());
	
	return res;
}

int MApplication::POKAZAT_MASSIV_CBK_impl(QString BV, QVariantList M1)
{
	int res = SUCCESS;
	QString cur_mode = "";
	int frame_count = 0;
	QList<int> par_rez;
	QString ret_str = "";
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		cur_mode = mki_dev->get_mode();
		frame_count = mki_dev->getReceiveFramesCount();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		cur_mode = mkprm_dev->get_mode();
		frame_count = mkprm_dev->getReceiveFramesCount();
		par_rez = mkprm_dev->Get_PAR_REZH();

	}
	QString vse = "ВСЕ";
	auto itr = std::find_if(M1.begin(), M1.end(), [vse](const QVariant& val)
			{return !vse.compare(val.toString(), Qt::CaseInsensitive);}
	);
	if(itr != M1.end())
	{
		M1.clear();
		for(int i = ProcessFrameInf::M1; i < ProcessFrameInf::M_FINISH; ++i)
			M1.push_back(QString("М%1").arg(i+1));
	}
	foreach(QVariant val, M1)
	{
		int m_ind = static_cast<int>(BU_Data::NameResolver::GetId(val.toString())) - 1;

		ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
													 : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
		int int_bv = decode_bv_to_tick(BV);
		{
			toProtocol("Отсутствуют данные для заданного БВ");
			res = LOGIC_ERROR;
			break;
		}

		QMap<WORD, WORD> m_arr_data;
		pfi.getMArrayForBV(int_bv, m_ind, m_arr_data);
		if(m_arr_data.isEmpty())
		{
			toProtocol(QString("Отсутствуют данные массива №%1 в принятых "
				"данных для заданного БВ").arg(m_ind + 1));
			res = LOGIC_ERROR;
			continue;
		}

		QString m_arr_desc = pfi.getMArrayDesc(m_ind);
		ret_str = QString("Массив М%1(%2)").arg(m_ind + 1).arg(m_arr_desc);
		int i = 0;
		ret_str += "\n";
		for(auto itr(m_arr_data.begin()), end(m_arr_data.end()); itr != end; ++itr, ++i)
		{
			if(i == 32)
			{
				ret_str += "\n";
				i = 0;
			}
			ret_str += QString("0x%1 ").arg(itr.value(), 4, 16, QChar('0'));
		}
		toProtocol(ret_str);
	}
	return res;
}

int MApplication::MASSIV_PRINYATYX_BV_impl(QVariantList& ZNACHENIYA)
{
	int res = SUCCESS;
	ZNACHENIYA.clear();
	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
												 : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	auto bv_list = pfi.getBVList();
	std::transform(bv_list.begin(), bv_list.end(), std::back_inserter(ZNACHENIYA), 
			[](const int& val)
			{
				return QTime(0,0,0,0).addSecs(val * 4).toString("hh:mm:ss");
			}
		);

	return res;
}

int MApplication::TEK_REZHIM_PRIEMA_INF_impl(QString& REZHIM)
{
	REZHIM = (frame_source == MKI)  ? (*getModuleReference<MKIModule>())->get_mode() 
									: (*getModuleReference<MKPRMModule>())->get_mode();

	return SUCCESS;
}


int MApplication::KONTROL_SI_SPO_BO_impl(QString IMYA_DIR, QVariantList ETALON1)
{
	int res = SUCCESS;

	QString cur_mode = (frame_source == MKI) ? 
							(*getModuleReference<MKIModule>())->get_mode() 
							: (*getModuleReference<MKPRMModule>())->get_mode();

	if(cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");
	
	if(!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR).toLocal8Bit());

	QDir dir(IMYA_DIR);
	foreach(QString f_name, dir.entryList(QStringList() << QString("*frame*.bin"), 
							QDir::NoDotAndDotDot | QDir::Files)
		   )
	{
		QFile file(QString("%1/%2").arg(dir.absolutePath()).arg(f_name));
		if(!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}

		QByteArray ba = file.readAll();
		file.close();

		if(ba.isEmpty())
			throw std::logic_error(QString("Ошибка: открытия файла %1").arg(f_name).toLocal8Bit());

		const ProcessFrameInf& pfi = (frame_source == MKI) ? 
			(*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
			: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

		BKOIInfDescriptor bkoi_desc =  const_cast<ProcessFrameInf*>(&pfi)->getBKOIDesc();

		QString bkoi_str;
		if(!bkoi_desc.checkTextInf(ba, bkoi_str, TextInfo::R1_INF))
		{
			toProtocol("\n" + bkoi_str);
			res = LOGIC_ERROR;
		}

	}
	


	return res;
}

int MApplication::KONTROL_BAO_DEFEKT_impl(QString IMYA_DIR, QVariantList D1, int STOLB, int STR, int AMP)
{
	struct D_val
	{
		D_val(int _x = -1, int _y = -1, quint16 _A = 0) 
			: x(_x), y(_y), A(_A)
		{}
		int x;
		int y;
		quint16 A;
	};
	struct
	{
		int operator() (const QVector<D_val>& D, int d1, int d2, float d3, VideoCadrInfo* vci, QVector<D_val>& Df)
		{
			std::vector<quint16> tmp_vect;
			std::copy(vci->array_video.begin(), vci->array_video.end(), std::back_inserter(tmp_vect));
			int max_val = vci->array_video.count();
			for(auto itr(D.begin()), end(D.end()); itr != end; ++itr)
			{
				D_val val;
				int imin = itr->x - d1, jmin = itr->y - d2;
				float h= itr->A + d3;
				for(int i = itr->x - d1; i <=  itr->x + d1; ++i)
				{
					for(int j = itr->y - d2; j <= itr->y + d2; ++j)
					{
						int cur_ind = vci->count_number * i + j;
						int min_ind = vci->count_number * imin + jmin;
						if((cur_ind < 0) || (min_ind < 0) || (cur_ind >= max_val) || (min_ind >= max_val) )
							continue;
						quint16 cur_val = vci->array_video[cur_ind];
						quint16 min_val = vci->array_video[min_ind];
						if(cur_val < min_val)
						{
							imin = i;
							jmin = j;
							if(cur_val <= h)
								val = D_val(imin, jmin, cur_val);
						}
					}
				}
				if(val.x >= 0)
					Df.push_back(val);
			} 
			return Df.count();
		}
	} calcDefect;

	int res = SUCCESS;

	QString cur_mode = (frame_source == MKI) ? 
							(*getModuleReference<MKIModule>())->get_mode() 
							: (*getModuleReference<MKPRMModule>())->get_mode();

	if(cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");
	
	if(!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует")
								.arg(IMYA_DIR).toLocal8Bit());

	const ProcessFrameInf& pfi = (frame_source == MKI) ? 
			(*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
			: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc =  const_cast<ProcessFrameInf*>(&pfi)->getBKOIDesc();

	QVector<D_val> D_val_vect;
	for(int i = 0; i < D1.count(); ++i)
	{
			int x = D1[i].toInt();
			int y = (D1.count() > i + 1) ? D1[++i].toInt() : 0;
			quint16 A = (D1.count() > i + 1) ? D1[++i].toUInt() : 0;
			D_val_vect.push_back(D_val(x, y, A));
	}

	QDir dir(IMYA_DIR);
	foreach(QString f_name, dir.entryList(QStringList() << QString("*frame*.bin"), 
							QDir::NoDotAndDotDot | QDir::Files)
		   )
	{
		QFile file(QString("%1/%2").arg(dir.absolutePath()).arg(f_name));
		if(!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}

		QByteArray ba = file.readAll();
		file.close();

		if(ba.isEmpty())
			throw std::logic_error(QString("Ошибка: открытия файла %1")
									.arg(f_name).toLocal8Bit());
		

		QLinkedList<VideoCadrInfo*> tmp_vect;
		QString tmp_str = "";
		bkoi_desc.checkAllAndConvert(ba, tmp_str, tmp_vect);
		foreach(VideoCadrInfo* vci, tmp_vect)
		{
			QVector<D_val> Df;
			int defect_count = calcDefect(D_val_vect, STOLB, STR, AMP, vci, Df);
			if((defect_count > 0) && (defect_count != D_val_vect.count()))
			{
				toProtocol(QString("Количество дефектов в кадре %1 не совпадает с эталоном:" \
									"%2 вместо %3").arg(file.fileName()).arg(defect_count).arg(D_val_vect.count())
						  );
				
				res = LOGIC_ERROR;
			}
			QString df_str = "";
			if(!Df.isEmpty())
				for(int i = 0; i < Df.count(); ++i)
					df_str += QString("\n№%1(%3, %4) A(%2)").arg(i + 1).arg(Df[i].A).arg(Df[i].x).arg(Df[i].y);
			else
			{
				df_str = "Дефектов не обнаружено!";
				res = LOGIC_ERROR;
			}
			toProtocol(df_str);
		}
	}
	return res;
}



int MApplication::KONTROL_SI_BAO_impl(QString IMYA_DIR_OM, QString IMYA_DIR_ZM, double POROG_KOEF, double MIN_RAZN, QString IMYA_FAJLA_GAS)
{
	int res = SUCCESS;

	struct DataForMath
	{
		DataForMath(){};
		QByteArray mask;
		quint32 frame_size;
		int count_in_str;
		QList<QVector<quint16> > frames_vect;
	};
	
	struct
	{
		bool operator() (BKOIInfDescriptor& bkoi_desc, const QString path, 
				const QStringList& str_list, DataForMath& spk_data, 
				DataForMath& upk_data, const QByteArray& g_ba, 
				QStringList& ext_str_list, QStringList& err_list)
		{
			bool res = true;
			int i = 0;
			foreach(const QString& fname, str_list)
			{
				QFile file(QString("%1/%2").arg(path).arg(fname));
				if(!file.open(QIODevice::ReadOnly))
				{
					err_list.push_back(QString("Ошибка чтения файла %1").arg(fname));
					continue;
				}
				QString tmp_str = "";
				QLinkedList<VideoCadrInfo*> tmp_vect;
				QByteArray ba = file.readAll();
				file.close();
				bkoi_desc.checkAllAndConvert(ba, tmp_str, tmp_vect);
				foreach(VideoCadrInfo* vci, tmp_vect)
				{
					if(vci->type.contains("spk"))
					{
						quint32 r_count = 0;
						QString tmp_str = "";
						QVector<quint16> r_arr;
						res &= bkoi_desc.extinguishCalc(vci->array_video, vci->mask, g_ba, r_arr, r_count, tmp_str);
						ext_str_list.push_back(QString("Кадр %1\n%2\n").arg(file.fileName()).arg(tmp_str));

						spk_data.frame_size = vci->string_number * vci->count_number;
						spk_data.count_in_str = vci->count_number;
						spk_data.frames_vect.push_back(vci->array_video);
						BKOIMath::calcMask(vci->mask, spk_data.mask);
					}
					else
					{
						upk_data.frame_size = vci->string_number * vci->count_number;
						upk_data.count_in_str = vci->count_number;
						upk_data.frames_vect.push_back(vci->array_video);
						BKOIMath::calcMask(vci->mask, upk_data.mask);
					}

					/*QByteArray mtmp;
					for(int l = 0; l < 48; ++l)
						mtmp.push_back(char(0x0));
					for(int j = 0; j < vci->mask.size(); ++j)
					{
						mtmp.push_back(vci->mask[j]);
						mtmp.push_back(char(0x0));
					}
					QFile tmpf(QString("%1/mask_file%2.q10").arg(path).arg(++i));
					tmpf.open(QIODevice::WriteOnly);
					tmpf.write(mtmp);
					tmpf.close();


					QByteArray vtmp;
					for(int l = 0; l < 48; ++l)
						vtmp.push_back(char(0x0));
					for(int j = 0; j < vci->array_video.size(); ++j)
					{
						vtmp.push_back(char(vci->array_video[j]));
						vtmp.push_back(char(vci->array_video[j] >> 8));
					}
					QFile tmpf2(QString("%1/video_file%2.q10").arg(path).arg(++i));
					tmpf2.open(QIODevice::WriteOnly);
					tmpf2.write(vtmp);
					tmpf2.close();*/
				}
				bkoi_desc.clearVideoInf();
			}
			return res;
		}
	} getQ10Files;

	struct  
	{
		bool operator() (QString str_type, DataForMath& om_data, DataForMath& zm_data, const QByteArray& def_mask, BKOIInfDescriptor& bkoi_desc, QStringList& msgs)
		{
			msgs.clear();
			msgs.push_back(QString("Для серии кадров ") + str_type);
			msgs.push_back("----------------------------------------------------------------");

			QByteArray mask_ba = def_mask;
			BKOIMath::calcMask(om_data.mask, mask_ba);
			om_data.mask.clear();
			BKOIMath::calcMask(zm_data.mask, mask_ba);
			zm_data.mask.clear();
			bkoi_desc.setFrameParams(om_data.count_in_str, om_data.frame_size);

			BKOICalcData bkoi_calc;
			return bkoi_desc.mathFrames(om_data.frames_vect, zm_data.frames_vect, mask_ba, bkoi_calc, msgs);
		}
	} calcFrameVideoParams;

	QByteArray g_ba;
	if(!IMYA_FAJLA_GAS.isEmpty() && !FrameConverter::checkDirPath(IMYA_FAJLA_GAS))
	{
		toProtocol(QString("Ошибка при чтнеии файла с кадром \"Гасящего\": директория  %1" 
							"не существует").arg(IMYA_FAJLA_GAS));
		res = LOGIC_ERROR;
	}
	else
	{
		QFile g_file(IMYA_FAJLA_GAS);
		if(g_file.open(QIODevice::ReadOnly))
		{
			const int q10_header_size = 48;
			QByteArray tmp_g_ba = g_file.readAll();
			tmp_g_ba.remove(0, q10_header_size);//удаляем заголовок
			for(auto itr(tmp_g_ba.begin()), end(tmp_g_ba.end()); itr != end; ++itr)
			{
				g_ba.push_back(*itr);
				if(++itr == end)
					break;
			}
		}
		g_file.close();
	}

	bool only_extinguish = IMYA_DIR_ZM.trimmed().isEmpty();

	const ProcessFrameInf& pfi = (frame_source == MKI) ? 
							(*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
							: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc =  const_cast<ProcessFrameInf*>(&pfi)->getBKOIDesc();
	bkoi_desc.setMathPrams(POROG_KOEF, MIN_RAZN);
	
	if(!FrameConverter::checkDirPath(IMYA_DIR_OM))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR_OM));
		res = LOGIC_ERROR;
	}
	
	if(!FrameConverter::checkDirPath(IMYA_DIR_ZM))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR_ZM));
		res = LOGIC_ERROR;
	}

	QDir om_dir(IMYA_DIR_OM), zm_dir(IMYA_DIR_ZM);
	
	QString res_str = "";
	DataForMath om_spk_data, zm_spk_data, om_upk_data, zm_upk_data;
	QStringList om_ext_list, zm_ext_list, err_list;
	if(!getQ10Files(bkoi_desc, om_dir.absolutePath(),
			om_dir.entryList(QStringList() << QString("*frame*.bin"), QDir::NoDotAndDotDot | QDir::Files),
			om_spk_data, om_upk_data, g_ba, om_ext_list, err_list))
	{
		res = LOGIC_ERROR;
	}

	if(!only_extinguish)
	{
		if(!getQ10Files(bkoi_desc, zm_dir.absolutePath(),
				zm_dir.entryList(QStringList() << QString("*frame*.bin"), QDir::NoDotAndDotDot | QDir::Files), 
				zm_spk_data, zm_upk_data, g_ba, zm_ext_list, err_list))
		{
			res = LOGIC_ERROR;
		}
	}
	foreach(const QString& err_str, err_list)
		toProtocol(err_str);

	if(om_spk_data.frames_vect.empty() && om_upk_data.frames_vect.empty() && 
		zm_spk_data.frames_vect.empty() && zm_upk_data.frames_vect.empty() )
	{
		toProtocol("Ошибка: массивы с информацей пусты");
		return LOGIC_ERROR;
	}

	if(!om_ext_list.isEmpty())
	{
		toProtocol("Определение состояния БАО и тракта передачи информации "\
			"по \"Гасящему\" импульсу в кадре ШПК БАО с открытым модулятором");

		foreach(const QString& str, om_ext_list)
			toProtocol(str);
	}

	if(!zm_ext_list.isEmpty())
	{
		toProtocol("Определение состояния БАО и тракта передачи информации "\
			"по \"Гасящему\" импульсу в кадре ШПК БАО с закрытым модулятором");

		foreach(const QString& str, zm_ext_list)
			toProtocol(str);
	}

	if(!only_extinguish)
	{
		toProtocol("Определение состояния канала ШПК/УПК БАО и тракта передачи информации "\
			"по амплитудному параметру и параметру перепада сигнала");
		toProtocol("----------------------------------------------------------------");

		if(!om_spk_data.frames_vect.empty())
		{
			QStringList msgs;
			if(!calcFrameVideoParams("ШПК", om_spk_data, zm_spk_data, g_ba, bkoi_desc, msgs))
				res = LOGIC_ERROR;

			foreach(const QString& str, msgs)
				toProtocol(str);
		}

		if(!om_upk_data.frames_vect.empty())
		{
			QStringList msgs;
			g_ba.clear();
			if(!calcFrameVideoParams("УПК", om_upk_data, zm_upk_data, g_ba, bkoi_desc, msgs))
				res = LOGIC_ERROR;

			foreach(const QString& str, msgs)
				toProtocol(str);
		}

	}

	return res;
}


bool MApplication::convertFrameToQ10(const QByteArray& ba, const QString& fname, 
		const QString& out_path, QStringList& q10Files)
{
	bool res = true;
	q10Files.clear();

	const ProcessFrameInf& pfi = (frame_source == MKI) ? 
							(*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
							: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc =  const_cast<ProcessFrameInf*>(&pfi)->getBKOIDesc();
	QFile file(fname);
	QFileInfo fi(file);
	QLinkedList<VideoCadrInfo*> tmp_vect;
	QString tmp_str = "";
	if(!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, tmp_vect))
	{
		toProtocol(tmp_str);
		res = false;
	}
	foreach(VideoCadrInfo* vci, tmp_vect)
	{
		QString tmp_name = QString("%1/%2_%3.q10").arg(out_path).arg(fi.completeBaseName()).arg(vci->type);	
		q10Files.push_back(tmp_name);
		QFile file(tmp_name);
		file.open(QIODevice::WriteOnly);
		const int q10_header_size = bkoi_desc.getQ10HeaderSize();
		QByteArray ret_ba;
		ret_ba.resize(q10_header_size + vci->array_video.count() * 2);
		std::fill_n(ret_ba.begin(), q10_header_size, 0);
		int i = q10_header_size - 1;
		foreach(quint16 val, vci->array_video)
		{
			ret_ba[++i] = char(val);
			ret_ba[++i] = char(val >> 8);
		}
		file.write(ret_ba);
		file.close();
	}
	bkoi_desc.clearVideoInf();
	
	return res;
}

int MApplication::PREOBRAZ_KADR_V_KU10_impl(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	int res = SUCCESS;
	if(!FrameConverter::checkDirPath(IMYA_VX_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_VX_DIR));
		res = LOGIC_ERROR;
	}
	
	if(!FrameConverter::checkDirPath(IMYA_VYX_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_VYX_DIR));
		res = LOGIC_ERROR;
	}

	QDir vx_dir(IMYA_VX_DIR), vyx_dir(IMYA_VYX_DIR);
	
	QString in_path = vx_dir.absolutePath();
	
	QStringList files = vx_dir.entryList(QStringList() << QString("*frame*.bin"), QDir::NoDotAndDotDot | QDir::Files);
	QStringList q10Files;
	foreach(const QString& fname, files)
	{
		QFile file(QString("%1/%2").arg(in_path).arg(fname));
		if(!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(fname));
			res = LOGIC_ERROR;
			continue;
		}
		if(!convertFrameToQ10(file.readAll(), file.fileName(), IMYA_VYX_DIR, q10Files))
		{
			toProtocol(QString("Ошибка преобразования файла %1").arg(fname));
			res = LOGIC_ERROR;
		}
	}

	return res;
}

int MApplication::POBIT_SRAVN_KADR_impl(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK)
{
	int res = SUCCESS;

	//////////////////////////////////////////////////////////////////////////////////////////////

	struct 
	{
		bool operator()(QString& f_name, const int& q10_header_size, QVector<quint16>& et_vect)
		{
			if(f_name.trimmed().isEmpty())
				return false;

			if(!f_name.contains(QRegExp("^\\w\\:.*")))
				f_name = QCoreApplication::applicationDirPath() + "/" + f_name;

			QFile file_et(f_name);
			if(!file_et.open(QIODevice::ReadOnly))
				return false;
	
			QByteArray ba_et = file_et.readAll();
			file_et.close();

			for(int i = q10_header_size; i < ba_et.size(); i += 2)
				et_vect.push_back((quint8(ba_et[i]) | (quint16(quint8(ba_et[i + 1])) << 8 )));
			
			return true;
		}
	} checkAndCreateEtalonVect;

	//////////////////////////////////////////////////////////////////////////////////////////////

	const ProcessFrameInf& pfi = (frame_source == MKI) ? 
							(*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
							: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc =  const_cast<ProcessFrameInf*>(&pfi)->getBKOIDesc();
	
	if(!IMYA_KADRA.contains(QRegExp("^\\w\\:.*")))
		IMYA_KADRA = QCoreApplication::applicationDirPath() + "/" + IMYA_KADRA;

	QFile file(IMYA_KADRA);
	if(!file.open(QIODevice::ReadOnly))
	{
		toProtocol(QString("Ошибка чтения файла %1").arg(IMYA_KADRA));
		return LOGIC_ERROR;
	}
	QByteArray ba = file.readAll();
	file.close();

	QLinkedList<VideoCadrInfo*> tmp_vect;
	QString tmp_str = "";
	if(!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, tmp_vect))
	{
		toProtocol(QString("Ошибка преобразования файла %1").arg(IMYA_KADRA));
		return LOGIC_ERROR;
	}

	const int q10_head = bkoi_desc.getQ10HeaderSize();
	foreach(const VideoCadrInfo* vci, tmp_vect)
	{
		bool is_shpk = vci->type.contains("spk");

		QVector<quint16> et_vect;
		if(!checkAndCreateEtalonVect(is_shpk ? ETALON_SHPK : ETALON_UPK, q10_head, et_vect))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(is_shpk ? ETALON_SHPK : ETALON_UPK));
			res = LOGIC_ERROR;
			continue;
		}

		toProtocol(QString("\nАнализ %1\n").arg(is_shpk ? "ШПК" : "УПК"));

		QString ret_str = "";
		if(vci->compression)
		{
			//подсчет и замена запрещенного числа 1023(при сжатии запрещено, т.к. окончания информации считается)
			int count_1023 = std::count(et_vect.begin(), et_vect.end(), 1023);
			std::replace(et_vect.begin(), et_vect.end(), 1023, 1022);
			if(count_1023)
				ret_str += QString("количество отсчетов со значением 1023 для эталонного кадра(с сжатием) %1\n").arg(count_1023);
		}

		int count_mark = std::count(vci->mask.begin(), vci->mask.end(), 0);
		ret_str += QString("общее количество отсчетов контролируемого кадра %1\n").arg(count_mark);
		ret_str += QString("Режим работы БКОИ %1; Признак сжатия%2\n")
			.arg(vci->conversion_mode)
			.arg(vci->compression ? "с сжатием" : "без сжатия");

		QString left_border_arr = "Массив левых границ УПК: ";
		for (int i = 0; i < vci->array_left_border.size(); ++i)
			left_border_arr += QString("%1 ").arg(vci->array_left_border[i]);
		left_border_arr += "\n";

		int correct_count = 0, err_count = 0;
		for(int i = 0, end = vci->mask.size(); i < end; ++i)
		{
			if(!vci->mask[i])
			{
				quint16 et = et_vect[i];
				quint16 val = vci->array_video[i];
				err_count += (et != val);
			}
		}
		correct_count = count_mark - err_count;

		ret_str += QString("количество совпавших отсчетов %1\n").arg(correct_count);
		ret_str += QString("количество несовпавших отсчетов %1").arg(err_count);

		toProtocol(ret_str);
	}
	bkoi_desc.clearVideoInf();
	
	return res;
}