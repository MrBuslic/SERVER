#include <application.h>
#include <tuple>
#include "msg_data.h"
#include "fftw_wrapper.hpp"
#include "fft_classes.hpp"

#include "cbk_inf_descriptor.h"
#include "frameseries.h"
#include <cadr_converter.h>
#include <easy_frame_io.h>
#include <boost/range/combine.hpp>
#include <omp.h>
#include <QSet>


void MApplication::checkFramesCount(const QString& cur_mode, int& receive, int& N)
{
	if(receive < N)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 при числе принятых кадров %2")
								.arg(N).arg(receive).toStdString().c_str()
								);
	quint64 max_frames = maxFrames(cur_mode);
	if ((receive - N) >= max_frames)
		throw std::logic_error(
			QString("Задано для обработки недопустимое число кадров %1 в памяти хранится не более %2 от последнего кадра %3").arg(N).arg(MAX_FRAMES_IN_MEMORY).arg(receive).toStdString().c_str());

	if (receive < max_frames)
		return;

	//Из максимального числа в памяти вычитаем отставание от текущего номера, \
	// а это и будет до какого
	N = max_frames - (receive - N);

	/*if( ((frame_source == MKI) || (frame_source == MKPRM_TH)) //число принятых кадров не может превысить
						&& (receive > MAX_FRAMES_IN_MEMORY) )
		receive = MAX_FRAMES_IN_MEMORY;*/
}


int MApplication::setParamsAndCheckData(QString& cur_mode, QList<int>& par_rez, int& N)
{
	int receive = 0;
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
	
	checkFramesCount(cur_mode, receive, N);
	
	return receive;
}

int MApplication::POKAZAT_KADR(int N, int ST, int B)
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
int MApplication::REZHIM_KONTR_KADRA(QString REZHIM)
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
int MApplication::PRINYAT_VCH(int N)
{
	int res = SUCCESS;
	if(N <= 0)
		throw std::logic_error("Неверно задано количество кадров.");

	STOP_PRIEM_VCH();
	STOP_PRIEM_MKPRM();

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
		{
			mkprm_dev->stop();
			throw std::logic_error(
				QString("Количество принятых строк %1 не соответствует ожидаемому %2")
										   .arg(str_read)
										   .arg(par_rez[0]).toStdString().c_str()
								  );
		}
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
int MApplication::KONTROL_SP(int N, int CHBN, QVariantList ETALON1)
{
	int res = SUCCESS;
	int must_miss = 1;
	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = N;
	int receive = setParamsAndCheckData(cur_mode, par_rez, N);

	/*if(cur_mode == "ПИ15")
		must_miss = 800; //минус 800 строк в режиме ПИ15 для СП*/

	if(cur_mode == "ВТФ")
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. "
		"Контроль невозможен.");
		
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
				POLUCHIT_STROKI_KADRA(i + 1, par_rez[2] - 1, 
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
								.arg(old_N - N + i + 1)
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
int MApplication::KONTROL_SCHBI(int N, QVariantList ETALON1)
{
	int res = SUCCESS;
	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = N;
	int receive = setParamsAndCheckData(cur_mode, par_rez, N);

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
				vals = receive_frames[frame_n-1].getSCHBIStr();
			}
			break;
			case MKPRM_TH:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);
				vals = receive_frames[frame_n - 1].getSCHBIStr();
			}
			break;
			default:
			{
				MKPRMModuleDevice::vectx3 receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
				vals = receive_frames[frame_n - 1][par_rez[17] - 1];
			}
		}
		unsigned short tmp_val = 0;
		for(int k = par_rez[18]; k < par_rez[18] + par_rez[19]; ++k)
		{
			if((BYTE(vals[k - 1]) != 0x0F) && (BYTE(vals[k - 1]) != 0xF0))
				throw std::logic_error(QString("Ошибка символа СЧБИ: номер кадра %1 номер строки %2 номер байта %3 - 0x%4")
										.arg(old_N - N + frame_n).arg(par_rez[17]).arg(++k).arg(vals[k - 1], 0, 16, QChar('0')).toStdString().c_str()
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
										.arg(old_N - N + frame_n)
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
int MApplication::CHTENIE_SCHBI(QVariantList& SCHBI, int N)
{
	int res = SUCCESS;
	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = N;
	setParamsAndCheckData(cur_mode, par_rez, N);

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
									.arg(old_N).arg(par_rez[17])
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
int MApplication::KONTROL_SCHBK(int N)
{
	int res = SUCCESS;
	QVariantList local_array;
	CHT_SCHBK(local_array, N);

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
int MApplication::CHT_SCHBK(QVariantList& SCHBK, int N)
{
	int res = SUCCESS;

	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = N;
	int receive = setParamsAndCheckData(cur_mode, par_rez, N);
	if(receive > MAX_FRAMES_IN_MEMORY)
		receive = MAX_FRAMES_IN_MEMORY;

	SCHBK.clear();
	int len = 0;
	DWORD tmp_schbk = 0;
	
	if(cur_mode != "ПИ15")
	{
		QList<SCHBKData> schbk_frames_list;
		QByteArray vals;
		switch(frame_source)
		{
			case MKI:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames);
				vals = receive_frames[N-1].getSCHBKFullByteArray();
			}
			break;
			case MKPRM_TH:
			{
				QList<FrameInf> receive_frames;
				(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);
				vals = receive_frames[N - 1].getSCHBKFullByteArray();
			}
			break;
			default:
			{
				MKPRMModuleDevice::vectx3 receive_frames;
				receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
				QByteArray tmp_vals = receive_frames[N - 1][par_rez[20] - 1];
				vals = tmp_vals.mid(par_rez[22] - 1,  par_rez[23]);
			}
		}
		QString tmp_str = "";
		if(!FrameInf::checkDataSCHBK(vals, par_rez, schbk_frames_list, tmp_str))
			throw std::logic_error(tmp_str.toStdString());

		if(schbk_frames_list.count() > 0)
			tmp_schbk = schbk_frames_list.at(0).getWORD();
	}
	else
	{
		QList<QByteArray> receive_frames;
		
		switch(frame_source)
		{
			case MKI:
			{
				QList<FrameInf> tmp_receive_frames;
				(*getModuleReference<MKIModule>())->getMKIReceiveFrames(tmp_receive_frames);
				for(int i = N-1; i < receive; ++i)
					receive_frames.push_back(tmp_receive_frames[i].getSCHBKFullByteArray());
			}
			break;
			case MKPRM_TH:
			{
				QList<FrameInf> tmp_receive_frames;
				(*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(tmp_receive_frames);
				for(int i = N-1; i < receive; ++i)
					receive_frames.push_back(tmp_receive_frames[i].getSCHBKFullByteArray());
			}
			break;
			default:
			{
				MKPRMModuleDevice::vectx3 tmp_receive_frames;
				tmp_receive_frames = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
				for(int i = N-1; i < receive; ++i)
				{
					QByteArray tmp_ba;
					for(int j = 0, end = par_rez[0]; j < end; ++j)
						tmp_ba.push_back(tmp_receive_frames[i][j][par_rez[22] - 1]);
					receive_frames.push_back(tmp_ba);
				}
			}
		}
		QByteArray vals, schbk_tmp_ba;
		QString tmp_str = "";
		for(int i = 0; i < receive - N + 1; ++i)
		{
			QList<SCHBKData> schbk_frames_list;
			vals = receive_frames[i];
			
			if(!FrameInf::checkDataSCHBK(vals, par_rez, schbk_frames_list, tmp_str))
				throw std::logic_error(tmp_str.toStdString());
			
			foreach(const SCHBKData& tmp, schbk_frames_list)
			{
				if(tmp.getLen() == 32)
					schbk_tmp_ba.clear();

				if(tmp.getLen() > 0)
					schbk_tmp_ba.append(tmp.getArr());

				len = schbk_tmp_ba.count();
				if(len == 32)
					break;

				else if(len > 32)
					throw std::logic_error(QString("\nПревышение допустимой длины СЧБК %1 вместо 32.")
												.arg(len).toStdString());
			}
			if(len == 32)
				break;
		}
		tmp_schbk = SCHBKData::convertSCHBKArrToDWORD(schbk_tmp_ba, tmp_str);
	}
	
	SCHBK.push_back(quint16(tmp_schbk >> 16));
	SCHBK.push_back(quint16(tmp_schbk));

	if(len && (len < 32))
	{
		SCHBK.removeLast();
		len -= 16;
	}

	if(len && (len < 16))
		SCHBK.removeLast();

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
int MApplication::KONTROL_KADR_KVIT(int N)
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
	QList<int> par_rez;
	setParamsAndCheckData(cur_mode, par_rez, N);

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
int MApplication::KONTROL_INF_CBK(int N, int M, int CHBN)
{
	int res = SUCCESS;

	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = 0;
	int receive = setParamsAndCheckData(cur_mode, par_rez, N);
	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	bool imitator = (flag == 0);
		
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
			MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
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
	
	MKPRMModuleDevice::vectx3 receive_frames;

	if((frame_source == MKI) || (frame_source == MKPRM_TH))
	{
		QString read_res = "";
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		FrameTcpReceiver& ftr = mki_dev->getFrameReceiver();
		for(int i = N-1; i < receive; ++i)
		{
			QList<QByteArray> ba_list;
				ba_list = (frame_source == MKI) ? ftr.getFrameStrs(i, 0, par_rez[0] - 1, read_res)
								: (*getModuleReference<MKPRMModule>())->getFrameStrs(i, 0, 
																			par_rez[0] - 1, read_res);


			if(!read_res.isEmpty())
			{
				toProtocol(read_res);
				return LOGIC_ERROR;
			}

			receive_frames.push_back(ba_list);
		}
	}
	else
	{
		auto tmp = (*getModuleReference<MKPRMModule>())->getReceiveFrames();
		std::copy(tmp.begin() + N -1, tmp.end(), std::back_inserter(receive_frames));
	}
	QList<unsigned short> etalons;
	if(imit_inf_cbk.count() != 32)
		throw std::logic_error("Неверное количество слов данных в подадресе 10 МКПА");

	for(int i = 0; i < 32; ++i)
	{
		etalons.push_back((imit_inf_cbk[i].toUInt() & 0xff00) >> 8);
		etalons.push_back(imit_inf_cbk[i].toUInt() & 0x00ff);
	}
	int finish = receive - N + 1;
	int CHST = 0;
	if((cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"))
	{
		int CHBNT = 0, cbk_msg_count = 0, cur_buf_mbk04 = 0, mbk04_msg_count = 0;
		bool stop_cycles = false, is_null = false;
		for(int i = 0; (i < finish) && !stop_cycles; ++i)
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
										.arg(old_N + i).arg(j + 1).arg(cur_buf_mbk04));
					
					cur_buf_mbk04 = first;
					WORD second = (receive_frames[i][j][par_rez[8] + 1] << 8) | 
								   receive_frames[i][j][par_rez[8] + 2];
					if(mbk04_msg_count && ((second - mbk04_msg_count) != 1))
						toProtocol( (QString("Счётчик сообщений МБК04 в кадре %1 в строке %2 ") +
										   "сбился: ожидалось (%3), получено (%4)")
										   .arg(old_N + i)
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

				int m = (start == par_rez[8] - 1) ? 0 : 4;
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
		for(int i = 0; (i < finish) && !stop_cycles; ++i)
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
										.arg(old_N + i)
										.arg(j + 1)
										.arg(cur_buf_mbk04)
									  );
					
						cur_buf_mbk04 = first;
						WORD second = (receive_frames[i][j][index_byte + 1] << 8) | 
									   receive_frames[i][j][index_byte + 2];
						if(mbk04_msg_count && ((second - mbk04_msg_count) != 1))
							toProtocol( (QString("Счётчик сообщений МБК04 в кадре %1 в строке %2 ") +
											   "сбился: ожидалось (%3), получено (%4)")
											   .arg(old_N + i)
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
		for(int i = 0; (i < finish) && !stop_cycles; ++i)
		{
			//а тут плин "-2", дружно скажем спасибо Сан Санычу!!!
			for(int j = par_rez[6] - 1, end = par_rez[6] + par_rez[7] - 2;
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
								.arg(old_N + i).arg(j).toLocal8Bit()
								);
				}
				else 
				{
					if(SCHPI > 32)
						throw std::logic_error( (QString("Неправильное число строк ")+
							"с информацией ЦБК. Вместо 0x0000 в кадре %1 в строке %2 получено 0x%3%4")
							.arg(old_N + i)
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
								cur_buf_mbk04 = WORD((tmp_list[par_rez[8] - 1] << 8) | 
												BYTE(tmp_list[par_rez[8]]));
								mbk04_msg_count = WORD((tmp_list[par_rez[8] + 1] << 8) | 
									static_cast<unsigned char>(tmp_list[par_rez[8] + 2]));
							}
							else
							{
								WORD tmp_buf_num =  WORD((tmp_list[par_rez[8] - 1] << 8) | 
													 BYTE(tmp_list[par_rez[8]]));
								if((tmp_buf_num != 1) && (tmp_buf_num != 2))
									throw std::logic_error(QString("Неизвестный буфер МБК04 %1")
															.arg(tmp_buf_num).toLocal8Bit());
							
								if(tmp_buf_num == cur_buf_mbk04)
								{
									toProtocol(QString("Повтор в кадре %1 в строке %2 номера буфера мбк04 %3")
													   .arg(old_N + i)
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
													   .arg(old_N + i)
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
		for(int i = 0; i < finish; ++i)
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
int MApplication::KONTROL_DTK(int N)
{
	int res = SUCCESS;
	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = N;
	int receive = setParamsAndCheckData(cur_mode, par_rez, N);
		
	for(int frame_n = 0; frame_n < N; ++frame_n)
	{
		QByteArray vals;
		if((MKI == frame_source) || (MKPRM_TH == frame_source))
		{
			QList<FrameInf> receive_frames;
			(MKI == frame_source) 
				? (*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames)
				: (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);

			WORD val = receive_frames[frame_n].getDTKData();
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
										.arg(old_N - N + frame_n + 1)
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
int MApplication::KONTROL_KFK(int N, int M)
{
	int res = SUCCESS;
	QString cur_mode = "";
	QList<int> par_rez;
	int old_N = N;
	int receive = setParamsAndCheckData(cur_mode, par_rez, N);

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

			QByteArray vals = receive_frames[i].getKFKData();
			for(auto itr(vals.begin()), end(vals.end()); itr != end; ++itr)
			{
				cur_CHBN += 8 - std::bitset<8>(*itr).count();
				if(first_msg && (cur_CHBN > M))
				{
					first_msg = false;
					throw std::logic_error((QString("Превышено допустимое число бит несравнения ") +
						 "в кадре %1, строке %2")
						.arg(old_N - N + i + 1)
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
				cur_CHBN += 8 - std::bitset<8>(receive_frames[i][j - 1][par_rez[16]]).count();

				if(first_msg && (cur_CHBN > M))
				{
					first_msg = false;
					throw std::logic_error((QString("Превышено допустимое число бит несравнения ") +
												   "в кадре %1, строке %2")
											.arg(old_N - N + i + 1)
											.arg(j).toStdString().c_str()
										  );
				}
			}
		}
	}
	return res;
}

int MApplication::KONTROL_SHI(int N, int NOMER)
{
	int res = SUCCESS;

	QString cur_mode = "";
	int receive = 0;
	QList<int> par_rez;

	if((NOMER < 1) || (NOMER > 18))
		throw std::logic_error(std::string("Неправильный значение входного параметра 2 - %1.") + 
							   "Значение должно быть в пределах 01 - 18.");

	int old_N = N;
	setParamsAndCheckData(cur_mode, par_rez, N);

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
								   .arg(old_N)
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

int MApplication::KONTROL_INFORMACII_BRTK(int TAKT1, int TAKT2,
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

int MApplication::PRINYAT_KADR_BRTK(int N)
{
	if((*getModuleReference<MKPRMModule>())->get_mode() != "ПИ8_БРТК")
		throw std::logic_error("Несоответствие установленному режиму приема.");
		
	return PRINYAT_VCH(N);
}
/**
 * \brief Оператор приема кадровой информации по ВЧ с МПР

 *
\param N - число кадров для приема информации 

 */
int MApplication::NACHAT_PRIEM_VCH(int N, QString IMYA_PAPKI)
{
	int res = SUCCESS;
	if((N < 0) && (N != -1))
		throw std::logic_error("Неверно задано количество кадров.");


	if(STOP_PRIEM_MKPRM() != SUCCESS)
		toProtocol("Отсутствует модуль МКПРМ");

	STOP_CHTENIE_FAJLOV_KADRA();

	infToFile(QString("Начат прием кадров с МКИ %1\n")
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
		throw std::logic_error("Ошибка в имени папки");
		
	mki_dev->startMKIReceiveFrames(N);
	mki_dev->getCBKInfDescriptor().clear_chbn();
	return res;
}


int MApplication::get_CHBN()
{
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	return mki_dev->getCBKInfDescriptor().get_chbn();
}


int MApplication::STOP_PRIEM_VCH()
{
	int res = SUCCESS;
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	mki_dev->stopMKIreceiveFrames();
	infToFile(QString("Остановлен прием кадров%1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);
	return res;
}


int MApplication::POLUCHIT_STROKI_KADRA(int NOMER_KADRA, int I, 
	int J, QVariantList& DANNYE)
{
	int res = SUCCESS;
	QString read_res = "";
	DANNYE.clear();

	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		par_rez = mki_dev->Get_PAR_REZH();
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		par_rez = mkprm_dev->Get_PAR_REZH();
	}

	QList<QByteArray> ba_list;

	switch(frame_source)
	{
		case MKI :
		{
			FrameTcpReceiver& ftr = (*getModuleReference<MKIModule>())->getFrameReceiver();
			ba_list = ftr.getFrameStrs(NOMER_KADRA, I,J, read_res);
		}
		break;
		case MKPRM_TH:
		{
			ba_list = (*getModuleReference<MKPRMModule>())->getFrameStrs(NOMER_KADRA, I, J, read_res);
		}
		break;
		default :
		{
			int frame_count = (*getModuleReference<MKPRMModule>())->getReceiveFramesCount();

			if((NOMER_KADRA < 1) || (NOMER_KADRA > frame_count))
				throw std::logic_error((QString("Задано для обработки недопустимый номер кадра %1.") +
								"Текущее число принятых кадров %2")
								.arg(I).arg(frame_count).toStdString().c_str());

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
	foreach(const QByteArray& ba, ba_list)
	{
		for(int i = 0; i < ba.count(); ++i)
			DANNYE.push_back(quint8(ba[i]));
	}
	return res;
}


int MApplication::PODKLYUCHIT_MKI()
{
	int res = SUCCESS;
	
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();

	//QByteArray mas_mt_tks;

	//frameSender.getMT_TKS(mas_mt_tks); //ПИНГ ДЛЯ ТИМА ПРИ ПОДКЛЮЧЕНИИ!!!
	//unsigned int ru = frameSender.numberFromBA<unsigned int>(mas_mt_tks, frameSender.header_reserve_ru);
	//
	//if (ru == 1)
	//{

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
	//}

	//else
	//	toProtocol("Шкаф МКИ уже подключен. Режим управления - ЦУ");

	return res;
}


int MApplication::OTKLYUCHIT_MKI()
{
	int res = SUCCESS;

	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();

	//QByteArray mas_mt_tks;

	//frameSender.getMT_TKS(mas_mt_tks); 
	//unsigned int ru = frameSender.numberFromBA<unsigned int>(mas_mt_tks, frameSender.header_reserve_ru);

	//if (ru == 2)
	//{

		toProtocol("Сброс режима кадра");
		frameSender.setMKU_RPIK(FrameTcpSender::VYKL);

		toProtocol("Установка режима МУ");
		if (!frameSender.setMKU_RU(FrameTcpSender::MU))
			throw std::logic_error("Ошибка установки режима МУ МКИ");

		//mki_dev->stopMKI();

		toProtocol("Для возобновления работы со шкафом МКИ необходимо выключить режим МУ");
	//}
	//else
	//{
	//	toProtocol("МКИ в режиме МУ. Для возобновления работы со шкафом МКИ необходимо выключить режим МУ");
	//}
	return res;
}


int MApplication::UST_REZH_KADR_MKI(QString REZHIM)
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

	/*int tmp_res = 0;
	emitRemoteCall("РЕЖИМ_ПРИЕМА_МЦА", QVariantList() << cur_mode_for_srv1, tmp_res);*/


	//QByteArray mas_mt_tks;
	//frameSender.getMT_TKS(mas_mt_tks);
	//unsigned int ru = frameSender.numberFromBA<unsigned int>(mas_mt_tks, frameSender.header_reserve_ru);

	//if (ru == 2)
	//{
	//	unsigned int rezh_inf = frameSender.numberFromBA<unsigned int>(mas_mt_tks, frameSender.header_reserve_rezh_inf);
	//	
	//	if(rezh_inf == mode)
	//	{ 
			int imit_res = 0;
			toProtocol("Проверка на включенный имитатор информации...");
			emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), imit_res);
			bool imitator = !imit_res;
			toProtocol(QString("Имитатор информации %1").arg(imitator ? "включен!" : "выключен!"));

			mki_dev->getFrameReceiver().setFrameHatSize(mki_dev->getFrameMKIHat());
			mki_dev->getFrameReceiver().setSaveImitInfCBK(imitator);
			toProtocol("Сброс режима кадра");
			frameSender.setMKU_RPIK(FrameTcpSender::VYKL);
			mki_dev->setMode(REZHIM);
			//Очистка блока 
			Sleep(2000);
			ProcessFrameInf& pfi = mki_dev->getCBKInfDescriptor();
			pfi.clearData();
			toProtocol("Установка режима кадра " + REZHIM);
			if (!frameSender.setMKU_RPIK(mode))
				throw std::logic_error(QString("Ошибка установки режима " + REZHIM)\
					.toUtf8().data());
	//	}
	//	else
	//	{
	//		toProtocol("Режима кадра " + REZHIM + " уже установлен");
	//	}
	//}
	return res;
}


int MApplication::SNYAT_REZH_KADR_MKI()
{
	int res = SUCCESS;

	FrameTcpSender::RPIK_MODES mode = FrameTcpSender::VYKL;

	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	FrameTcpSender& frameSender = mki_dev->getFrameSender();
	
	//
	//QByteArray mas_mt_tks;
	//frameSender.getMT_TKS(mas_mt_tks);
	//unsigned int ru = frameSender.numberFromBA<unsigned int>(mas_mt_tks, frameSender.header_reserve_ru);

	//if (ru == 2)
	//{
	//	unsigned int rezh_inf = frameSender.numberFromBA<unsigned int>(mas_mt_tks, frameSender.header_reserve_rezh_inf);

	//	if (rezh_inf != 0)
	//	{


			toProtocol("Сброс режима кадра");
			if (!frameSender.setMKU_RPIK(FrameTcpSender::VYKL))
				throw std::logic_error("Ошибка снятия режима");
	//	}
	//	else
	//	{
	//		toProtocol("Режим кадра был сброшен");
	//	}
	//}
	return res;
}


int MApplication::NACHAT_PRIEM_MKPRM(int N, QString IMYA_PAPKI)
{
	int res = SUCCESS;
	if((N < 0) && (N != -1))
		throw std::logic_error("Неверно задано количество кадров.");


	STOP_PRIEM_VCH();
	STOP_CHTENIE_FAJLOV_KADRA();

	infToFile(QString("Начат прием кадров с МКИ %1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();

	if(cur_mode.isEmpty())
		throw std::logic_error("Ошибка: не задан режим приёма информации");
	
	REZHIM_KONTR_KADRA(cur_mode);

	frame_source = MKPRM_TH;
	if(!mkprm_dev->setFramesPath(IMYA_PAPKI))
		return ARGUMENT_ERROR;

	mkprm_dev->startReceiveFrames(N);

	return res;
}


int MApplication::VYDAT_PARAM_MKPRM(QString REZHIM, int NOMER, 
	QVariant& IMYA_PARAM)
{
	int res = SUCCESS;

	QList<int> par_rez;
	if(frame_source == MKI) 
	{
		MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
		QString cur_mode = mki_dev->get_mode();
		mki_dev->setMode(REZHIM);
		par_rez = mki_dev->Get_PAR_REZH();
		mki_dev->setMode(cur_mode);
	}
	else
	{
		MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
		QString cur_mode = mkprm_dev->get_mode();
		mkprm_dev->set_mode(REZHIM);
		par_rez = mkprm_dev->Get_PAR_REZH();
		mkprm_dev->set_mode(cur_mode);
	}

	if(par_rez.count() <= NOMER)
		throw std::logic_error(QString("Задан недопустимый номер(%1) параметра МКПРМ, "
			"допустимо от 0 до %2").arg(NOMER).arg(par_rez.count() - 1)\
		.toStdString().c_str());

	IMYA_PARAM = par_rez[NOMER];
	return res;
}


int MApplication::CHTENIE_FAJLOV_KADRA(QString REZHIM, QString PUT, int IMIT_PRIEMA)
{
	int res = SUCCESS;

	if(!FrameConverter::checkDirPath(PUT))
		throw std::logic_error(QString("Ошибка: директория %1 не существует").arg(PUT).toLocal8Bit());

	ProcessFrameInf& pfi = *get_current_processframeinf();
	pfi.clearData();

	bool set_mode_res = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->setMode(REZHIM)
												: (*getModuleReference<MKPRMModule>())->set_mode(REZHIM);

	if(!set_mode_res)
		throw std::logic_error(QString("Ошибка: установки режима").arg(PUT).toLocal8Bit());

	(frame_source == MKI) ? STOP_PRIEM_VCH() : STOP_PRIEM_MKPRM();

	QString ret_str = "";
	QDir dir(PUT);
	int sleep_time = 0;
	rf_th.setPfi(&pfi);
	rf_th.setMode(REZHIM);
	rf_th.setDirPath(dir.path());
	if(dir.exists())
	{
		(frame_source == MKI) ? (*getModuleReference<MKIModule>())->setFramesPath(dir.path())
							: (*getModuleReference<MKPRMModule>())->setFramesPath(dir.path());
	}

	if(!IMIT_PRIEMA)
		rf_th.setWaitTime(500);

	rf_th.startRead(dir.entryList(QStringList() << QString("*frame*.bin"), 
		QDir::NoDotAndDotDot | QDir::Files)
		);

	return res;
}


int MApplication::STOP_CHTENIE_FAJLOV_KADRA()
{
	rf_th.stopThread();
	infToFile(QString("Остановлен прием кадров %1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);
	return SUCCESS;
}


int MApplication::KONTROL_SP_TEST(int KADR_NACH, int KADR_KON, 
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
				POLUCHIT_STROKI_KADRA(i, STR_NACH - 1, STR_KON - 1, tmp_strs);
				
				for(int j = 0; j < STR_KON - STR_NACH; ++j)
					for(int k = par_rez[4] - 1 + ((j == 0) ? TAKT : 0), 
						end = par_rez[5] + par_rez[4] - 1; k < end; ++k)
						vals.push_back(tmp_strs[(j * bytes_in_str) + k].toUInt());
			}
			break;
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


int MApplication::KONTROL_SP_TEST_FAJL(int KADR_NACH, int KADR_KON, 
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

	return KONTROL_SP_TEST(KADR_NACH, KADR_KON, STR_NACH, 
		STR_KON, CHBN, vals, TAKT);
}


int MApplication::STOP_PRIEM_MKPRM()
{
	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	int res = !mkprm_dev->stopReceiveFrames();
	infToFile(QString("Остановлен прием кадров%1\n")
					.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
					);
	return res;
}


int MApplication::CHTENIE_MASSIVA_VCH_SD(QString BV, QString M,
	QVariantList& vals)
{
	int res = SUCCESS;
	vals.clear();

	QRegExp rx("^М(\\d{1,2})$");
	if(rx.indexIn(M) == -1)
		throw std::logic_error("Неверное имя массива");

	ProcessFrameInf& pfi = *get_current_processframeinf();
	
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


int MApplication::MASSIV_PRINYATYX_BV(QVariantList& ZNACHENIYA)
{
	int res = SUCCESS;
	ZNACHENIYA.clear();
	ProcessFrameInf& pfi = *get_current_processframeinf();
	auto bv_list = pfi.getBVList();
	
	qSort(bv_list.begin(), bv_list.end());
	std::transform(bv_list.begin(), bv_list.end(), std::back_inserter(ZNACHENIYA), 
			[](const int& val)
			{
				return QTime(0,0,0,0).addSecs(val * 4).toString("hh:mm:ss");
			}
		);

	return res;
}


int MApplication::TEK_REZHIM_PRIEMA_INF(QString& REZHIM)
{
	REZHIM = (frame_source == MKI)  ? (*getModuleReference<MKIModule>())->get_mode() 
									: (*getModuleReference<MKPRMModule>())->get_mode();

	return SUCCESS;
}


int MApplication::KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1)
{
	checkFrameReceive();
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

		BKOIInfDescriptor& bkoi_desc =  *get_current_bkoi_desc();

		QString bkoi_str;
		if(!bkoi_desc.checkTextInf(ba, bkoi_str, TextInfo::R1_INF))
		{

			toProtocol(file.fileName() + "\n" + bkoi_str);
			res = LOGIC_ERROR;
		}

	}
	
	return res;
}

int MApplication::KONTROL_R1(QString IMYA_DIR, QString REZHIM, int POROG_KANALA, int START_KADR, int KOLICHESTVO_KADROV)
{
	checkFrameReceive();
	/*IMYA_DIR = "C:/IK/SHPK";
	REZHIM = "ШПК";
	POROG_KANALA = 0;
	START_KADR = 1;
	KOLICHESTVO_KADROV = 23;*/
	int res = SUCCESS;
	const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZHIM) };

	QString cur_mode = (frame_source == MKI) ?
		(*getModuleReference<MKIModule>())->get_mode()
		: (*getModuleReference<MKPRMModule>())->get_mode();

	//if (cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		//throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

	if (!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR).toLocal8Bit());

	QDir dir(IMYA_DIR);
	int cur_cadr = 1;	//i-ый кадр
	int end_kadr = START_KADR + KOLICHESTVO_KADROV;	// Последний кадр для контроля
	//1 + 199 1+200
	if (end_kadr > dir.entryList(QStringList() << QString("*frame*.bin"), QDir::NoDotAndDotDot | QDir::Files).size() + 1)
	{
		toProtocol(QString("Ошибка: не хватает кадров для анализа"));
		return LOGIC_ERROR;
	}

	foreach(QString f_name, dir.entryList(QStringList() << QString("*frame*.bin"),
		QDir::NoDotAndDotDot | QDir::Files)
		)
	{

		if ( cur_cadr < START_KADR)
		{
			++cur_cadr;
			continue;
		}
		if (cur_cadr >= end_kadr && KOLICHESTVO_KADROV != 0)
		{
			++cur_cadr;
			continue;
		}
		++cur_cadr;
		QFile file(QString("%1/%2").arg(dir.absolutePath()).arg(f_name));
		if (!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}

		QByteArray ba = file.readAll();
		file.close();

		if (ba.isEmpty())
			throw std::logic_error(QString("Ошибка: открытия файла %1").arg(f_name).toLocal8Bit());

		BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();

		QString bkoi_str;
		QVector<BitStruct> R1PointVector;
		QVector<QPair<quint16, quint16>> XYPairVector;
		bool r = bkoi_desc.checkR1(ba, bkoi_str, TextInfo::R1_INF, pict_data->name, R1PointVector, XYPairVector);
		if (!r)
		{
			toProtocol(file.fileName() + "\n" + bkoi_str);
			res = LOGIC_ERROR;
		}

		int count = 0;
		bool previshenie = false;
		if (r)
		{
			if (R1PointVector.isEmpty())
			{
				toProtocol(file.fileName() + "\n" + "Точки Р1 отсутствуют!");
				res = OTHER_ERROR;
			}
			else
				foreach(const BitStruct& point, R1PointVector)
				{
					if (point.n_2 > POROG_KANALA)
					{
						if (count < 10)
							toProtocol(file.fileName() + "\n" +
								QString("Превышение канала в точке x:%1, y:%2, k:%3").arg(point.Xn).arg(point.Yn).arg(point.n_2));
						if (count == 5)
							res = OTHER_ERROR;
						previshenie = true;
						++count;
					}
				}
		}
		if (previshenie)
		{
			toProtocol(file.fileName() + "\n" + QString("Превышение порога канала! Количество превышений %1").arg(count));
		}

		/*QString bkoi_str;
		if (!bkoi_desc.checkTextInf(ba, bkoi_str, TextInfo::R1_INF))
		{

			toProtocol(file.fileName() + "\n" + bkoi_str);
			res = LOGIC_ERROR;
		}*/

	}

	return res;
}


int MApplication::PREOBRAZ_KIA_BAO_V_KU10(QString IMYA_VX_FAIL, QString REZHIM, QString IMYA_VYX_DIR)
{
	const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZHIM) };
	if (pict_data == nullptr)
		LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

	QString msgs;
	bool res = CadrUnpacker::unpack(IMYA_VX_FAIL, pict_data, IMYA_VYX_DIR, msgs);
	toProtocol(msgs);
	return res ? SUCCESS : LOGIC_ERROR;
}


bool readGMatrix(const QString& fname, QByteArray& g_ba, QString& err)
{
	QString tmp_g_name = fname;
	err.clear();
	if(fname.isEmpty())
	{
		err = "Контроль без учета \"гасящего\" кадра: имя файла не задано";
		return false;
	}
	if(!FrameConverter::checkDirPath(tmp_g_name))
	{
		err = QString("Ошибка при чтении файла с кадром \"Гасящего\": директория  %1" 
							"не существует\nРасчет будет без кадра \"гасящего\".").arg(tmp_g_name);
		return false;
	}

	QFile g_file(tmp_g_name);
	if (!g_file.open(QIODevice::ReadOnly))
		return false;

	const int q10_header_size = 48;
	QByteArray tmp_g_ba = g_file.readAll();
	tmp_g_ba.remove(0, q10_header_size);//удаляем заголовок
	g_ba.reserve(tmp_g_ba.length() - 48);
	for(auto itr(tmp_g_ba.begin()), end(tmp_g_ba.end()); itr != end; ++itr)
	{
		g_ba.push_back(*itr);
		if (++itr == end)
			break;
	}
	g_file.close();
	
	return true;
}

QByteArray MApplication::getEffectiveMaskForFrames(const QString& in_frame_dir, const QString& gas, const PictStruct* pict_data)
{
	QByteArray mask;
	QString err_str = "";

	if (gas.isEmpty())
		toProtocol("Гасящий кадр не задан");
	else
	{
		toProtocol(QString("Загрузка \"гасящего\" кадра ('%1')").arg(gas));
		if (!readGMatrix(gas, mask, err_str))
			toProtocol(err_str);
	}

	QStringList err_list;
	if (!BKOIMath::calcGeneralMask(in_frame_dir, pict_data->name, mask, err_list))
		toProtocol(QString("Ошибка загрузки масок кадров: %1").arg(err_list.join((','))));

	if (mask.isEmpty())
	{
		toProtocol("Внимание: маска не определена, используются все пискели!");
		mask.resize(pict_data->n_pix);
		mask.fill(0);
	}

	static const int LAST_SPK_LINE_WITH_DATA = 2020;
	if (pict_data->string_count > LAST_SPK_LINE_WITH_DATA)
		std::fill(mask.begin() + LAST_SPK_LINE_WITH_DATA * pict_data->string_length, mask.end(), 1);

	return mask;
}


int MApplication::KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, 
											int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS)
{
	int res = SUCCESS;
	checkFrameReceive();


	struct
	{
		QVector<BKOI_D_val> operator()(const QVariantList& D)
		{
			QVector<BKOI_D_val> d_vect;
			for(int i = 0; i < D.count(); ++i)
			{
					int x = D[i].toInt();
					int y = (D.count() > i + 1) ? D[++i].toInt() : 0;
					quint16 A = (D.count() > i + 1) ? D[++i].toUInt() : 0;
					d_vect.push_back(BKOI_D_val(x, y, A));
			}
			return d_vect;
		}
	}convertQVariantLisToBKOIVect;
	
	if(!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует")
								.arg(IMYA_DIR).toLocal8Bit());

	QByteArray g_ba;
	QString err_str = "";
	if(!readGMatrix(IMYA_FAJLA_GAS, g_ba, err_str))
		toProtocol(err_str);

	BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();
	bkoi_desc.setDefectParams(STOLB, STR, AMP);

	QString q10_path = getPathForQ10Files(IMYA_DIR);

	QStringList msg_list; 
	int NO_SPK = 0, NO_UPK = 0;
	if(D_SHPK1.count() > 0)
	{
		msg_list.push_back("-------------------------------------ШПК-------------------------------------");
		QVector<BKOI_D_val> BKOI_SHPK_vect = convertQVariantLisToBKOIVect(D_SHPK1);
		bkoi_desc.switchFrameParams("SPK");
		NO_SPK = bkoi_desc.calcDefectNew(BKOI_SHPK_vect, q10_path, "SPK", msg_list, g_ba);
	}

	g_ba.clear();
	if(D_UPK1.count() > 0)
	{
		msg_list.push_back("-------------------------------------УПК-------------------------------------");
		QVector<BKOI_D_val> BKOI_SHPK_vect = convertQVariantLisToBKOIVect(D_UPK1);
		bkoi_desc.switchFrameParams("UPK");
		NO_SPK = bkoi_desc.calcDefectNew(BKOI_SHPK_vect, q10_path, "UPK", msg_list, g_ba);
	}

	foreach(const QString& msg, msg_list)
		toProtocol(msg);

	if(NO_SPK || NO_UPK)
		res = LOGIC_ERROR;

	return res;
}

int MApplication::KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON)
{
	checkFrameReceive();
	int res = SUCCESS;

	BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();

	if(!FrameConverter::checkDirPath(IMYA_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR));
		return LOGIC_ERROR;
	}

	if(!FrameConverter::checkDirPath(ETALON))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(ETALON));
		return LOGIC_ERROR;
	}
	QString q10_path = getPathForQ10Files(IMYA_DIR);

	QString r_dir = IMYA_DIR + "/" +"g_data";
	QDir out_dir(r_dir);
	out_dir.mkpath(r_dir);

	QStringList msg_list;
	msg_list.push_back("Определение состояния БАО и тракта передачи информации "\
						"по \"Гасящему\" импульсу в кадре ШПК БАО");

	bkoi_desc.switchFrameParams("SPK");
	if (!bkoi_desc.extinguishCalcNew(q10_path, out_dir.absolutePath(), ETALON, msg_list))
		res = LOGIC_ERROR;

	foreach(const QString& msg, msg_list)
		toProtocol(msg);

	return res;
}


int MApplication::KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, 
							double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS)
{
	checkFrameReceive();
	int res = SUCCESS;

	struct 
	{
		int operator() (QString& path, MApplication* app)
		{
			if(!FrameConverter::checkDirPath(path))
				app->toProtocol(QString("Ошибка: директория %1 не существует").arg(path));

			return QDir(path).entryList(QStringList() << QString("*.q10"),
				QDir::NoDotAndDotDot | QDir::Files).count();
		}
	} checkEtDir;

	BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();
	
	if(!FrameConverter::checkDirPath(IMYA_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR));
		return LOGIC_ERROR;
	}
	
	//Формирование G матрицы для рассчета гасящей и для формирования маски
	QByteArray g_ba;
	QString err_str = "";
	if(!readGMatrix(IMYA_FAJLA_GAS, g_ba, err_str))
		toProtocol(err_str);

	QString q10_path = getPathForQ10Files(IMYA_DIR);
	
	QStringList msg_list;
	
	bool flag_shpk = !ET_SHPK.trimmed().isEmpty();
	bool flag_upk = !ET_UPK.trimmed().isEmpty();

	if(!flag_shpk && !flag_upk)
	{
		toProtocol("Ошибка: директории с эталонами для ШПК и УПК не заданы");
		return LOGIC_ERROR;
	}

	bool tmp_res = true;
	int spk_count = flag_shpk ? checkEtDir(ET_SHPK, this) : 0;
	int upk_count = flag_upk ? checkEtDir(ET_UPK, this) : 0;

	if(!spk_count && !upk_count)
	{
		toProtocol("Ошибка: отсутствуют эталоны для ШПК и УПК - контроль невозможен");
		return LOGIC_ERROR;
	}
	
	if(spk_count > 0)
	{
		msg_list.push_back("---------------------------------------------------ШПК---------------------------------------------------");
		bkoi_desc.switchFrameParams("SPK");
		tmp_res = bkoi_desc.calcMath(q10_path, ET_SHPK, "SPK", MO_POGRESH, SKO_POGRESH, g_ba, msg_list);

	}
	g_ba.clear();
	
	if(upk_count > 0)
	{
		msg_list.push_back("---------------------------------------------------УПК---------------------------------------------------");
		bkoi_desc.switchFrameParams("UPK");
		tmp_res &= bkoi_desc.calcMath(q10_path, ET_UPK, "UPK", MO_POGRESH, SKO_POGRESH, g_ba, msg_list);
	}
	
	if(!tmp_res)
	{
		msg_list.push_back(QString("\nСостояние канала ШПК/УПК БАО и тракта передачи информации "\
					"для этого канала %1исправно").arg(tmp_res ? "" : "не "));

		res = LOGIC_ERROR;
	}

	foreach(const QString& msg, msg_list)
		toProtocol(msg);

	return res;
}


int MApplication::PREOBRAZ_KADR_V_KU10(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	checkFrameReceive();
	return PREOBRAZ_KADR_V_KU10_With_Max_Limit(IMYA_VX_DIR, IMYA_VYX_DIR, -1);
}


int MApplication::POBIT_SRAVN_KADR(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N, int PK, int PK_ET)
{
	checkFrameReceive();
	const int COMPARE_SUCCSES = 0, COMPARE_FAILURE = 1, OTHER_FAILURE = 2;//results
	int res = COMPARE_SUCCSES;

	if ((PK < 0) || (PK > 8) || (PK_ET < 0) || (PK_ET > 8))
		return ARGUMENT_ERROR;

	BKOIInfDescriptor& bkoi_desc =  *get_current_bkoi_desc();
	
	if(!IMYA_KADRA.contains(QRegExp("^\\w\\:.*")))
		IMYA_KADRA = QCoreApplication::applicationDirPath() + "/" + IMYA_KADRA;

	QFile file(IMYA_KADRA);
	if(!file.open(QIODevice::ReadOnly))
	{
		toProtocol(QString("Ошибка чтения файла %1").arg(IMYA_KADRA));
		return OTHER_FAILURE;
	}
	QByteArray ba = file.readAll();
	file.close();

	QLinkedList<VideoCadrInfo*> tmp_vect;
	QString tmp_str = "";
	if(!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, tmp_vect))
	{
		toProtocol(QString("Ошибка преобразования файла %1.\n%2").arg(IMYA_KADRA).arg(tmp_str));
		return OTHER_FAILURE;
	}

	const int q10_head = bkoi_desc.getQ10HeaderSize();
	foreach(const VideoCadrInfo* vci, tmp_vect)
	{
		bool is_shpk = vci->type.contains("SPK");

		bool is_fkpch = vci->type.contains("FKPCH");

		QByteArray header;
		VideoCadrInfo et_inf;
		if (!BKOIMath::fileQ10ToVideoInf(is_shpk ? ETALON_SHPK : ETALON_UPK, header, et_inf))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(is_shpk ? ETALON_SHPK : ETALON_UPK));
			res = OTHER_FAILURE;
			continue;
		}

		if (vci->array_video.size() != et_inf.array_video.size())
		{
			toProtocol("Размер информации в кадре и в эталоне не совпадает.");
			res = OTHER_FAILURE;
			continue;
		}

		toProtocol(QString("\nАнализ %1\n").arg(is_shpk ? "ШПК" : (is_fkpch ? "ФКПЧ" : "УПК")));
		QByteArray mask = vci->mask;
		if (is_fkpch && ((PK == 0) || (PK_ET == 0)))
		{
			toProtocol("Для ФКПЧ необходимо указать номер фрагмента от 1 до 8.");
			res = OTHER_FAILURE;
			continue;
		}

		QString mask_name = (is_shpk ? ETALON_SHPK : ETALON_UPK);
		mask_name.chop(4);
		mask_name += "_mask.bin";
		QFile mask_file(mask_name);
		if (mask_file.exists())
		{
			mask_file.open(QIODevice::ReadOnly);
			QByteArray ba = mask_file.readAll();
			BKOIMath::calcMask(ba, mask);
			mask_file.close();
		}

		



		//if (is_fkpch && (PK != 0))
		//{
		//	mask = vci->mask.mid((PK-1)*vci->count_number*vci->string_number, vci->count_number*vci->string_number);
		//}
		QString ret_str = "";
		//if(vci->compression)
		{
			//подсчет и замена запрещенного числа 1023(при сжатии запрещено, т.к. окончания информации считается)
			int count_1023 = std::count(et_inf.array_video.begin(), et_inf.array_video.end(), 1023);
			std::replace(et_inf.array_video.begin(), et_inf.array_video.end(), 1023, 1022);
			if(count_1023)
				ret_str += QString("количество отсчетов со значением 1023 для эталонного кадра(с сжатием) %1\n").arg(count_1023);
		}

		int count_mark = std::count(mask.begin(), mask.end(), 0);
		ret_str += QString("общее количество отсчетов контролируемого кадра %1\n").arg(count_mark);
		ret_str += QString("Режим работы БКОИ %1; Признак сжатия: %2\n")
			.arg(vci->conversion_mode)
			.arg(vci->compression ? "с сжатием" : "без сжатия");

		QString left_border_arr = QString("Массив левых границ %1: ").arg(is_shpk ? "ШПК" : "УПК");
		for (int i = 0; i < vci->array_left_border.size(); ++i)
			left_border_arr += QString("%1 ").arg(vci->array_left_border[i]);
		left_border_arr += "\n";

		int correct_count = 0, err_count = 0;
		for(int i = 0, end = mask.size(); i < end; ++i)
		{
			if(!mask[i])
			{
				quint16 et; 
				quint16 val;
				if (is_fkpch && (PK != 0))
				{
					et = et_inf.sub_frames[PK_ET-1][i];
					val = vci->sub_frames[PK-1][i];
				}
				else
				{
					et = et_inf.array_video[i];
					val = vci->array_video[i];
				}
				err_count += (et != val);
			}
		}
		correct_count = count_mark - err_count;

		ret_str += QString("количество совпавших отсчетов %1 (%2% от общего)\n").arg(correct_count).arg(100. * correct_count / count_mark, 0, 'G', 4);
		ret_str += QString("количество несовпавших отсчетов %1 (%2% от общего)").arg(err_count).arg(100. * err_count / count_mark, 0, 'G', 4);
		if(err_count > N) 
			res = COMPARE_FAILURE;

		toProtocol(ret_str);
	}
	bkoi_desc.clearVideoInf();
	
	return res;
}


int MApplication::RASCHET_MASKA_DEFEKTY_BAO(QString IMYA_DIR, QString REZIM, QString GAS, double N_SIGMA, int KONTUR_STOLBEC, int KONTUR_STROKA, int PERCENTILE)
{
	checkFrameReceive();
	BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();
	const PictStruct* pict_data{ bkoi_desc.getPictParams(REZIM) };
	if (pict_data == nullptr)
		LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

	//проверяем, существует ли путь к папке
	if (!FrameConverter::checkDirPath(IMYA_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR));
		return LOGIC_ERROR;
	}

	QByteArray mask = getEffectiveMaskForFrames(IMYA_DIR, GAS, pict_data);
	if (mask.length() != pict_data->n_pix)
		LOG_AND_RETURN("Ошибка: число пикселей в \"гасящем\" кадре неверно!", LOGIC_ERROR);

	// DEBUG: visual for G
	Q10File g_visual{ QString("%1/g_debug_%2.q10").arg(IMYA_DIR).arg(pict_data->name), pict_data };
	if (!g_visual.open(true))
		LOG_AND_RETURN("Ошибка создания файла с визуализацией маски кадра!", LOGIC_ERROR);
	//auto out_mo_frame_ptr = g_visual.get_subframe_data_ptr(0);
	std::transform(mask.cbegin(), mask.cend(), g_visual.get_subframe_data_ptr(0), [](const QChar val) -> short {
		return val == 0 ? 0 : 1000;
	});
	g_visual.close();
	// END DEBUG

	toProtocol("Вычисление СКО и МО");
	if (PERCENTILE)
		toProtocol(QString("Отбрасывается %1% максимальных и минимальных значений отсчётов").arg(PERCENTILE));

	QString frameNameMask = QString("*frame*%1.q10").arg(pict_data->name);
	IFrameSeriesMath::FrameData TMP_SRED;
	{
		std::unique_ptr<IFrameSeriesMath> pSeriesMath;
		if (PERCENTILE == 0)
			pSeriesMath = std::make_unique<FrameSeriesMath>(IMYA_DIR, frameNameMask, pict_data);
		else
			pSeriesMath = std::make_unique<FilteredFrameSeriesMath>(IMYA_DIR, frameNameMask, pict_data, PERCENTILE);

		pSeriesMath->process();

		TMP_SRED = pSeriesMath->get_avg();
	}

	double avg_val = 0.0, sd_val = 0.0;
	int n_valued_pix = 0;
	for (quint32 i = 0; i < pict_data->n_pix; ++i)
	{
		if (mask[i])
			continue;

		n_valued_pix += 1;
		double pix_val = TMP_SRED[i];
		avg_val += pix_val;
		sd_val += pix_val * pix_val;
	}

	if (n_valued_pix < 2)
		LOG_AND_RETURN("В кадре с учётом гасящего не найдено достаточное количество значащих пикселей!", LOGIC_ERROR);

	int n_discarded_pix = pict_data->n_pix - n_valued_pix;
	toProtocol(QString("%1 пикселей маскировано \"гасящим\" кадром (%2% кадра)").arg(n_discarded_pix).arg(100. * n_discarded_pix / pict_data->n_pix, 0, 'G', 4));

	avg_val /= n_valued_pix;
	sd_val = std::sqrt(static_cast<double>(sd_val - avg_val * avg_val * n_valued_pix) / static_cast<double>(n_valued_pix - 1));
	toProtocol(QString("МО значащих пикселей в кадре = %1, СКО структурной помехи = %2").arg(avg_val, 0, 'G', 5).arg(sd_val, 0, 'G', 5));

	QList<int> primary_defect_pix;
	const double delta_Nsigma = N_SIGMA * sd_val;
	for (quint32 i = 0; i < pict_data->n_pix; ++i)
	{
		if (mask[i])
			continue;

		double pix_val = TMP_SRED[i];
		if (qFabs(pix_val - avg_val) > delta_Nsigma)
			primary_defect_pix.push_back(i);
	}

	int n_primary_defect_pix = primary_defect_pix.count();
	toProtocol(QString("%1 пикселей отфильтрованы по %2 сигма (%3% кадра)").arg(n_primary_defect_pix).arg(N_SIGMA, 0, 'G', 3)
		.arg(100. * n_primary_defect_pix / pict_data->n_pix, 0, 'G', 4));

	// DEBUG: visual for primary defects
	Q10File defect_raw_visual{ QString("%1/defect_raw_%2.q10").arg(IMYA_DIR).arg(pict_data->name), pict_data };
	if (!defect_raw_visual.open(true))
		LOG_AND_RETURN("Ошибка создания файла с первичными отметками дефектов!", LOGIC_ERROR);
	auto def_raw_frame = defect_raw_visual.get_subframe(0);
	std::fill(def_raw_frame.begin(), def_raw_frame.end(), 0);
	for (int defect_idx : primary_defect_pix)
	{
		def_raw_frame[defect_idx] = 1000;
	}
	defect_raw_visual.close();
	// END DEBUG


	QSet<int> expanded_defect_pix = QSet<int>::fromList(primary_defect_pix);
	for (int defect_idx : primary_defect_pix)
	{
		const int row = defect_idx / pict_data->string_length;
		const int column = defect_idx % pict_data->string_length;
		
		for (int extended_row = qMax(0, row - KONTUR_STOLBEC); extended_row <= qMin(row + KONTUR_STOLBEC, pict_data->string_count - 1); ++extended_row)
			for (int extended_column = qMax(0, column - KONTUR_STROKA); extended_column <= qMin(column + KONTUR_STROKA, pict_data->string_length - 1); ++extended_column)
				expanded_defect_pix += extended_row * pict_data->string_length + extended_column;
	}

	int n_expanded_defect_pix = expanded_defect_pix.count();
	toProtocol(QString("%1 пикселей определены как дефектные (%2% кадра)").arg(n_expanded_defect_pix).arg(100. * n_expanded_defect_pix / pict_data->n_pix, 0, 'G', 4));

	// OUTPUT: visual for extended defects
	QString defect_output_fn = QString("%1/defect_%2.q10").arg(IMYA_DIR).arg(pict_data->name);
	Q10File defect_ext_visual{ defect_output_fn, pict_data };
	if (!defect_ext_visual.open(true))
		LOG_AND_RETURN("Ошибка создания файла с первичными отметками дефектов!", LOGIC_ERROR);
	toProtocol(QString("Маска дефектов сохранена в файл '%1'.").arg(defect_output_fn));
	//auto out_ptr = defect_ext_visual.get_subframe_data_ptr(0);
	auto out_frame = defect_ext_visual.get_subframe(0);
	std::fill(out_frame.begin(), out_frame.end(), 0);
	for (int defect_idx : expanded_defect_pix)
	{
		out_frame[defect_idx] = 1000;
	}
	defect_ext_visual.close();
	// END OUTPUT

	return SUCCESS;
}

int MApplication::OBRABOTKA_SI_BAO(QString IMYA_DIR, QString GAS, QString REZIM, int AMIN, int AMAX, int PERCENTILE)
{
	checkFrameReceive();
	BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();
	const PictStruct* pict_data{ bkoi_desc.getPictParams(REZIM) };
	if (pict_data == nullptr)
		LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

	int iNstr = 2020;
	int iAmpG = 1;
	double fThreshold;

	
	QVector<unsigned short> TMP_DEAD;
	TMP_DEAD.resize(pict_data->n_pix);
	
	//проверяем существует ли путь к папке
	if (!FrameConverter::checkDirPath(IMYA_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR));
		return LOGIC_ERROR;
	}

	QByteArray mask = getEffectiveMaskForFrames(IMYA_DIR, GAS, pict_data);


	toProtocol("Вычисление СКО и МО");
	QString frameNameMask = QString("*frame*%1.q10").arg(pict_data->name);
	IFrameSeriesMath::FrameData TMP_SRED, TMP_SKO;
	{
		std::unique_ptr<IFrameSeriesMath> pSeriesMath;
		if (PERCENTILE == 0)
			pSeriesMath = std::make_unique<FrameSeriesMath>(IMYA_DIR, frameNameMask, pict_data);
		else
			pSeriesMath = std::make_unique<FilteredFrameSeriesMath>(IMYA_DIR, frameNameMask, pict_data, PERCENTILE);

		pSeriesMath->process();

		TMP_SRED = pSeriesMath->get_avg();
		TMP_SKO = pSeriesMath->get_sd();
		
		fThreshold = 0.5 / static_cast<double>(pSeriesMath->n_files() * pict_data->kadr_count);
	}

	toProtocol("Вычисление мёртвых пикселей");
	int dead_count = 0;
	for (quint32 i = 0; i < pict_data->n_pix; ++i)
	{
		if ((mask.at(i) == 0) && ((i / pict_data->string_length) <= iNstr))
			if ((AMIN < TMP_SRED[i]) && (TMP_SRED[i] < AMAX))
				if (TMP_SKO[i] <= fThreshold)
				{
					TMP_DEAD[i] = 1;
					++dead_count;
				}
	}

	toProtocol("Сохранение результата");

	MapFile avgfile{ QString("%1/MO_%2.map").arg(IMYA_DIR).arg(pict_data->name), pict_data };
	if (!avgfile.open(true))
		LOG_AND_RETURN("Ошибка записи файла с данными МО!", LOGIC_ERROR);
	std::copy(TMP_SRED.cbegin(), TMP_SRED.cend(), avgfile.get_data_ptr());
	avgfile.close();

	MapFile sdfile{ QString("%1/SKO_%2.map").arg(IMYA_DIR).arg(pict_data->name), pict_data };
	if (!sdfile.open(true))
		LOG_AND_RETURN("Ошибка записи файла с данными СКО!", LOGIC_ERROR);
	std::copy(TMP_SKO.cbegin(), TMP_SKO.cend(), sdfile.get_data_ptr());
	sdfile.close();

	Q10File maskfile{ QString("%1/Mask_%2.q10").arg(IMYA_DIR).arg(pict_data->name), pict_data };
	if (!maskfile.open(true))
		LOG_AND_RETURN("Ошибка записи файла с данными о мёртвых пикселях!", LOGIC_ERROR);

	std::copy(mask.cbegin(), mask.cend(), maskfile.get_data_ptr());
	maskfile.close();

	Q10File deadfile{ QString("%1/DeadPixel_%2.q10").arg(IMYA_DIR).arg(pict_data->name), pict_data };
	if (!deadfile.open(true))
		LOG_AND_RETURN("Ошибка записи файла с данными о мёртвых пикселях!", LOGIC_ERROR);

	std::transform(TMP_DEAD.cbegin(), TMP_DEAD.cend(), deadfile.get_data_ptr(), [](const uint16_t pix) -> uint16_t {
		return (pix == 1) ? 1000 : 1;
	});
	deadfile.close();

	toProtocol(QString("Обнаружено %1 мёртвых пикселей (%2% кадра)").arg(dead_count).arg(100. * dead_count / pict_data->n_pix, 0, 'G', 4));

	return (dead_count == 0) ? SUCCESS : LOGIC_ERROR;
}


int MApplication::SRAVNIT_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZIM, double MO, double SKO, int NESRAV_MERTV, int NESRAV_MO, int NESRAV_SKO)
{
	checkFrameReceive();
	const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZIM) };
	if (!pict_data)
		LOG_AND_RETURN("Передано неверное имя режима.", ARGUMENT_ERROR);

	int col_countET = 0;
	int str_countET = 0;
	int col_count = 0;
	int str_count = 0;
	int MOerr = 0, SKOerr = 0, DEADerr = 0;

	const QString frameFn = QString("*frame*%1.q10").arg(pict_data->name);
	auto etalon_files = getMatchingFilenames(IMYA_DIR1, frameFn);
	const quint32 n_etalon_files = etalon_files.count();
	toProtocol(QString("Число файлов в эталонной серии %1").arg(n_etalon_files));

	toProtocol("Создаем общую маску");
	QByteArray mask_res;
	//mask_res.resize(pict_data->n_pix);

	Q10File mask_1{ QString("%1/Mask_%2.q10").arg(IMYA_DIR1).arg(pict_data->name), pict_data };
	Q10File mask_2{ QString("%1/Mask_%2.q10").arg(IMYA_DIR2).arg(pict_data->name), pict_data };
	if (!mask_1.open() || !mask_2.open())
		LOG_AND_RETURN("Ошибка открытия файлов с масками пикселях!", LOGIC_ERROR);

	if (!BKOIMath::mergeMaskFromQ10Frame(mask_res, mask_1))
		LOG_AND_RETURN("Ошибка применения маски для первой серии!", LOGIC_ERROR);
	if (!BKOIMath::mergeMaskFromQ10Frame(mask_res, mask_2))
		LOG_AND_RETURN("Ошибка применения маски для второй серии!", LOGIC_ERROR);

	mask_1.close();
	mask_2.close();

	Q10File def_mask_1{ QString("%1/defect_%2.q10").arg(IMYA_DIR1).arg(pict_data->name), pict_data };
	if (def_mask_1.open())
	{
		if (!BKOIMath::mergeMaskFromQ10Frame(mask_res, def_mask_1))
			LOG_AND_RETURN("Ошибка применения маски дефектов для первой серии!", LOGIC_ERROR);
		def_mask_1.close();
	}
	else
		toProtocol("Ошибка открытия файла с маской дефектов для первой серии! Маска дефектов не применяется.");

	Q10File def_mask_2{ QString("%1/defect_%2.q10").arg(IMYA_DIR2).arg(pict_data->name), pict_data };
	if (def_mask_2.open())
	{
		if (!BKOIMath::mergeMaskFromQ10Frame(mask_res, def_mask_2))
			LOG_AND_RETURN("Ошибка применения маски дефектов для второй серии!", LOGIC_ERROR);
		def_mask_2.close();
	}
	else
		toProtocol("Ошибка открытия файла с маской дефектов для второй серии! Маска дефектов не применяется.");

	// DEBUG
	quint32 n_masked_pix = std::count_if(mask_res.begin(), mask_res.end(), [](QChar pix){
		return (pix != 0);
	});
	toProtocol(QString("Число маскированных пикселей равно %1 (%2% кадра)").arg(n_masked_pix).arg(100. * n_masked_pix / pict_data->n_pix, 0, 'G', 4));

	Q10File combined_mask{ QString("%1/out_mask_%2.q10").arg(IMYA_DIR2).arg(pict_data->name), pict_data };
	if (!combined_mask.open(true))
		LOG_AND_RETURN("Ошибка создания файла с суммарной маской для серий!", LOGIC_ERROR);
	auto combined_dest = combined_mask.get_subframe(0);
	std::fill(combined_dest.begin(), combined_dest.end(), 0);
	std::transform(mask_res.cbegin(), mask_res.cend(), combined_dest.begin(), [](QChar flag) -> short { 
		return (flag == 0) ? 0 : 1000;
	});
	combined_mask.close();
	// END DEBUG

	MapFile map_avg_1{ QString("%1/MO_%2.map").arg(IMYA_DIR1).arg(pict_data->name), pict_data };
	MapFile map_avg_2{ QString("%1/MO_%2.map").arg(IMYA_DIR2).arg(pict_data->name), pict_data };
	if (!map_avg_1.open() || !map_avg_2.open())
		LOG_AND_RETURN("Ошибка открытия файлов с данными МО!", LOGIC_ERROR);

	const QString mo_visual_fn = QString("%1/mo_failed_%2.q10").arg(IMYA_DIR2).arg(pict_data->name);
	Q10File mo_visual{ mo_visual_fn, pict_data };
	if (!mo_visual.open(true))
		LOG_AND_RETURN("Ошибка создания файла с точками несравнениия MO!", LOGIC_ERROR);
	auto out_mo_frame_ptr = mo_visual.get_subframe_data_ptr(0);

	MapFile::DataElement* avg1_data = map_avg_1.get_data_ptr();
	MapFile::DataElement* avg2_data = map_avg_2.get_data_ptr();

	MapFile map_sd_1{ QString("%1/SKO_%2.map").arg(IMYA_DIR1).arg(pict_data->name), pict_data };
	MapFile map_sd_2{ QString("%1/SKO_%2.map").arg(IMYA_DIR2).arg(pict_data->name), pict_data };
	if (!map_sd_1.open() || !map_sd_2.open())
		LOG_AND_RETURN("Ошибка открытия файлов с данными СКО!", LOGIC_ERROR);

	MapFile::DataElement* sd1_data = map_sd_1.get_data_ptr();
	MapFile::DataElement* sd2_data = map_sd_2.get_data_ptr();

	std::fill(mo_visual.get_subframe(0).begin(), mo_visual.get_subframe(0).end(), 0);
	for (quint32 i_pix = 0; i_pix < pict_data->n_pix; ++i_pix)
	{
		if (!mask_res[i_pix] && (qFabs(avg1_data[i_pix] - avg2_data[i_pix]) > sd1_data[i_pix] * MO))
		{
			out_mo_frame_ptr[i_pix] = 1000;
			MOerr++;

			// DEBUG OUTPUT, nb: filmviewer adds +1/+1 to coords
			//if (i_pix > 0 * pict_data->string_length)
			//{
			//	const int idx_ii = i_pix / pict_data->string_length;
			//	const int idx_jj = i_pix % pict_data->string_length;

			//	toProtocol(QString("(%4, %5): MO ЭТ = %1, ЭКСП = %2, дельта = %3")
			//		.arg(avg1_data[i_pix], 0, 'G', 4)
			//		.arg(avg2_data[i_pix], 0, 'G', 4)
			//		.arg(sd1_data[i_pix] * MO, 0, 'G', 4)
			//		.arg(idx_ii).arg(idx_jj));
			//}
		}
	}

	mo_visual.close();
	map_avg_1.close();
	map_avg_2.close();
	toProtocol(QString("Количество ошибок сравнения МО равно %1 (%2% кадра)").arg(MOerr).arg(100. * MOerr / pict_data->n_pix, 0, 'G', 4));
	toProtocol(QString("Кадр с отметками ошибок несравнения МО сохранён в '%1'").arg(mo_visual_fn));

	toProtocol("Сравниваем СКО");

	const QString sko_visual_fn = QString("%1/sko_failed_%2.q10").arg(IMYA_DIR2).arg(pict_data->name);
	Q10File sko_visual{ sko_visual_fn, pict_data };
	if (!sko_visual.open(true))
		LOG_AND_RETURN("Ошибка создания файла с точками несравнениия СКО!", LOGIC_ERROR);
	auto out_sko_frame_ptr = sko_visual.get_subframe_data_ptr(0);

	std::fill(sko_visual.get_subframe(0).begin(), sko_visual.get_subframe(0).end(), 0);
	for (quint32 i_pix = 0; i_pix < pict_data->n_pix; ++i_pix)
	{
		/// 
		if (!mask_res[i_pix] && (qFabs(sd1_data[i_pix] - sd2_data[i_pix]) > (SKO * sd1_data[i_pix] / std::sqrt(static_cast<double>(n_etalon_files)))))
			//if (!mask_res[i_pix] && (((sd1_data[i_pix] / sd2_data[i_pix]) > SKO) || ((sd2_data[i_pix] / sd1_data[i_pix]) > SKO)))
		{
			out_sko_frame_ptr[i_pix] = 1000;
			SKOerr++;

			// DEBUG OUTPUT, nb: filmviewer adds +1/+1 to coords
			//if (i_pix > 0 * pict_data->string_length)
			//{
			//	const int idx_ii = i_pix / pict_data->string_length;
			//	const int idx_jj = i_pix % pict_data->string_length;

			//	toProtocol(QString("(%4, %5): СКО ЭТ = %1, ЭКСП = %2, дельта = %3")
			//		.arg(sd1_data[i_pix], 0, 'G', 4)
			//		.arg(sd2_data[i_pix], 0, 'G', 4)
			//		.arg(SKO * sd1_data[i_pix] / std::sqrt(static_cast<double>(n_etalon_files)), 0, 'G', 4)
			//		.arg(idx_ii).arg(idx_jj));
			//}
		}
	}
	sko_visual.close();
	map_sd_1.close();
	map_sd_2.close();
	toProtocol(QString("Количество ошибок сравнения СКО равно %1 (%2% кадра)").arg(SKOerr).arg(100. * SKOerr / pict_data->n_pix, 0, 'G', 4));
	toProtocol(QString("Кадр с отметками ошибок несравнения СКО сохранён в '%1'").arg(sko_visual_fn));

	toProtocol("Сравниваем массивы мёртвых пикселей");
	Q10File dead_1{ QString("%1/DeadPixel_%2.q10").arg(IMYA_DIR1).arg(pict_data->name), pict_data };
	Q10File dead_2{ QString("%1/DeadPixel_%2.q10").arg(IMYA_DIR2).arg(pict_data->name), pict_data };
	if (!dead_1.open() || !dead_2.open())
		LOG_AND_RETURN("Ошибка открытия файлов с данными о мёртвых пикселях!", LOGIC_ERROR);

	Q10File::DataElement* dd1_data = dead_1.get_data_ptr();
	Q10File::DataElement* dd2_data = dead_2.get_data_ptr();
	for (quint32 i_pix = 0; i_pix < pict_data->n_pix; ++i_pix)
	{
		if ( !mask_res[i_pix] && (dd1_data[i_pix] != dd2_data[i_pix]))
			DEADerr++;
		
	}
	dead_1.close();
	dead_2.close();
	toProtocol(QString("Количество ошибок сравнения мёртвых пикселей равно %1 (%2% кадра)").arg(DEADerr).arg(100. * DEADerr / pict_data->n_pix, 0, 'G', 4));

	return ((MOerr <= NESRAV_MO) && (SKOerr <= NESRAV_SKO) && (DEADerr <= NESRAV_MERTV)) ? SUCCESS : LOGIC_ERROR;
}


void MApplication::GetVideoFromFile(QString fname, QLinkedList<VideoCadrInfo*>& vect)
{
	BKOIInfDescriptor& bkoi_desc = *get_current_bkoi_desc();

	QFile file(fname);
	if (!file.open(QIODevice::ReadOnly))
	{
		toProtocol(QString("Ошибка чтения файла %1").arg(fname));
		return;
	}
	QByteArray ba = file.readAll();
	file.close();// считали весь файлик в ba

	//QLinkedList<VideoCadrInfo*> tmp_vect; //создали темповский вектор
	QString tmp_str = "";
	if (!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, vect)) //загоняем в темповский вектор инфу из файлика ba
	{
		toProtocol(QString("Ошибка преобразования файла %1").arg(fname));
		return;
	} //тут кончается конвертация
}


int MApplication::VYVESTI_VCH(QString SOOBSHHENIE)
{
	infToFile(SOOBSHHENIE, false);
	return SUCCESS;
}


int MApplication::KONTROL_INF_KADRA(int KADR_NACH, int KADR_KON, 
	QVariantList TIP_INF1, QVariantList ETALON1, int CHBN)
{
	checkFrameReceive();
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

	if(cur_mode.isEmpty())
		throw std::logic_error("Не задан режим приема МКПА. Контроль невозможен.");


	if((KADR_NACH > KADR_KON) || (KADR_NACH <= 0) || (frame_count < KADR_KON))
		throw std::logic_error((QString("Задано для обработки недопустимое число кадров с %1 по %2 ") + 
								"при числе принятых кадров %3")
								.arg(KADR_NACH).arg(KADR_KON).arg(frame_count).toStdString().c_str()
								);

	if(ETALON1.isEmpty())
		throw std::logic_error("Ошибка: массив эталонов пуст");

	int five_errors_byte = 0, bytes_in_str = par_rez[1];
		
	checkFramesCount(cur_mode, frame_count, KADR_NACH);
	checkFramesCount(cur_mode, frame_count, KADR_KON);

	const int max_err_show = 10;
	QMap<QString, int> chbn_map;
	for(auto itr(TIP_INF1.begin()), end(TIP_INF1.end()); itr != end; ++itr)
		chbn_map.insert(itr->toString().toUpper(), 0);

	for(int i = KADR_NACH - 1, end = KADR_KON; i < end; ++i)
	{
		
		toProtocol(QString("Обработка кадра №%1").arg(i + 1));

		for(auto itr(TIP_INF1.begin()), end(TIP_INF1.end()); itr != end; ++itr)
		{
			QByteArray vals;
			QList<FrameInf> receive_frames;
			(frame_source == MKI) 
						? (*getModuleReference<MKIModule>())->getMKIReceiveFrames(receive_frames)
						: (*getModuleReference<MKPRMModule>())->getReceiveFramesByTh(receive_frames);

			MKPRMModuleDevice::vectx3 receive_frames_v3;
			if(frame_source == MKPRM)
				receive_frames_v3 = (*getModuleReference<MKPRMModule>())->getReceiveFrames();

			QString ctrl_type = itr->toString().toUpper();
			toProtocol(QString("Контроль %1: ").arg(ctrl_type));
			/******************************************************ДТК******************************************************
			****************************************************************************************************************/
			if(ctrl_type == "ДТК")
			{
				if((MKI == frame_source) || (MKPRM_TH == frame_source))
				{
					WORD val = receive_frames[i].getDTKData();
					vals.push_back(BYTE(val >> 8));
					vals.push_back(BYTE(val));
				}
				else
					vals = receive_frames_v3[i][par_rez[0] - 1];
			}
			/******************************************************КФК******************************************************
			****************************************************************************************************************/
			if(ctrl_type == "КФК")
			{
				if((MKI == frame_source) || (MKPRM_TH == frame_source))
					vals = receive_frames[i].getKFKData();
				else
				{
					for(int j = par_rez[14]; j < par_rez[14] + par_rez[15]; ++j)
					{
						vals.push_back(receive_frames_v3[i][j - 1][par_rez[16] - 1]);
						vals.push_back(receive_frames_v3[i][j - 1][par_rez[16]]);
					}
				}
			}
			/******************************************************ПСП******************************************************
			****************************************************************************************************************/
			if(ctrl_type == "ПСП")//следующий байт за КФК
			{
				int end_str = par_rez[14] + par_rez[15] - 1;
				if((MKI == frame_source) || (MKPRM_TH == frame_source))
				{
					FrameTcpReceiver& ftr = (*getModuleReference<MKIModule>())->getFrameReceiver();
					QList<QByteArray> ba_list = (frame_source == MKI) 
								? ftr.getFrameStrs(i + 1, par_rez[14], end_str, QString())
								: (*getModuleReference<MKPRMModule>())->getFrameStrs(i, 0, 
																		end_str, QString());
					for(int j = 0; j < ba_list.count(); ++j)
						vals.push_back(ba_list[j][par_rez[16] + 1]);
				}
				else
				{
					for(int j = par_rez[14]; j < end_str; ++j)
						vals.push_back(receive_frames_v3[i][j - 1][par_rez[16] + 1]);
				}
			}
			/**********************************************КВИТ_СЧЗК || КВИТ_КПИ********************************************
			****************************************************************************************************************/
			if((ctrl_type == "КВИТ_СЧЗК") || (ctrl_type == "КВИТ_КПИ"))
			{
				int par_index = (ctrl_type == "КВИТ_СЧЗК") ? 12 : 13;
				if((MKI == frame_source) || (MKPRM_TH == frame_source))
				{
					FrameTcpReceiver& ftr = (*getModuleReference<MKIModule>())->getFrameReceiver();
					QList<QByteArray> ba_list = (frame_source == MKI) 
								? ftr.getFrameStrs(i + 1, 0, par_rez[0] - 1, QString())
								: (*getModuleReference<MKPRMModule>())->getFrameStrs(i, 0, 
																	par_rez[0] - 1, QString());
					for(int j = 0; j < ba_list.count(); ++j)
						vals.push_back(ba_list[j][par_rez[par_index] - 1]);
				}
				else
				{
					for(int j = par_rez[10] ; j < par_rez[10] + par_rez[11]; ++j)
						vals.push_back(receive_frames_v3[i][j - 1][par_rez[par_index] - 1]);
				}
			}

			/******************************************************СЧБК*****************************************************
			****************************************************************************************************************/
			if(ctrl_type == "СЧБК")
			{
				if((MKI == frame_source) || (MKPRM_TH == frame_source))
					vals = receive_frames[i].getSCHBKFullByteArray();
				else
				{
					if(cur_mode != "ПИ15")
					{
						QByteArray tmp_vals = receive_frames_v3[i][par_rez[20] - 1];
						vals = tmp_vals.mid(par_rez[22] - 1,  par_rez[23]);
					}
					else
					{
						for(int j = 0, end = par_rez[0]; j < end; ++j)
							vals.push_back(receive_frames_v3[i][j][par_rez[22] - 1]);
					}
				}
			}
			/******************************************************СЧБИ*****************************************************
			****************************************************************************************************************/
			if(ctrl_type == "СЧБИ")
			{
				if((MKI == frame_source) || (MKPRM_TH == frame_source))
					vals = receive_frames[i].getSCHBIStr();
				else
					vals = receive_frames_v3[i][par_rez[17] - 1];
			}
			/******************************************************ЦБК******************************************************
			****************************************************************************************************************/
			if(ctrl_type == "ЦБК")
			{
				
				QList<QByteArray> ba_list;
				if((frame_source == MKI) || (frame_source == MKPRM_TH))
				{
					FrameTcpReceiver& ftr = (*getModuleReference<MKIModule>())->getFrameReceiver();
					ba_list = (frame_source == MKI) 
								? ftr.getFrameStrs(i + 1, 0, par_rez[0] - 1, QString())
								: (*getModuleReference<MKPRMModule>())->getFrameStrs(i, 0, 
																	par_rez[0] - 1, QString());
				}
				else
					ba_list = receive_frames_v3[i];

				int startStr = par_rez[6] - 1;
				int endStr = startStr + par_rez[7] - 1;

				if(cur_mode == "ВТФ")	
				{
					for(int j = startStr; j < endStr; ++j)
					{
						for(int k = 0; k < 8; ++k)
						{
							int byte_ind = par_rez[8] + 2 + k * 74;
							for(int ind = 0; ind < 64; ++ind)
								vals.push_back(ba_list[j][byte_ind - 1 + ind]);
						}
					}
				}
				else
				{
					for(int j = startStr; j < endStr; ++j)
						for(int ind = 0; ind < 64; ++ind)
								vals.push_back(ba_list[j][par_rez[8] - 1 + ind]);
				}
			}
			int cur_CHBN = 0, err_bytes = 0;
			QString compare_res = "";
			for(int ind = 0, et_ind = -1; ind < vals.count(); ++ind)
			{
				if(ETALON1.count() <= (++et_ind))
					et_ind = 0;
				BYTE val = BYTE(vals[ind]);
				BYTE et = BYTE(ETALON1[et_ind].toUInt());
				if(val != et)
				{
					cur_CHBN += (std::bitset<8>(et) ^ std::bitset<8>(val)).count();
					if(++err_bytes <= max_err_show)
					{
						res = LOGIC_ERROR;
						compare_res += QString("\nБайт №%1 зн. 0x%2, эт. 0x%3")
										.arg(ind + 1)
										.arg(BYTE(vals[ind]), 2, 16, QChar('0'))
										.arg(ETALON1[et_ind].toUInt(), 2, 16, QChar('0'));
					}
				}
			}
			int tmp_chbn = chbn_map.value(ctrl_type) + cur_CHBN;
			chbn_map.insert(ctrl_type, tmp_chbn);

			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				toProtocol(QString("Результат проверки %1: Ошибка").arg(ctrl_type));
			}
			else
				toProtocol(QString("Результат проверки %1: Успех").arg(ctrl_type));
		}
	}
	for(auto itr(chbn_map.begin()), end(chbn_map.end()); itr != end; ++itr)
	{
		if(itr.value() > CHBN)
			throw std::logic_error(QString("Превышено допустимое ЧБН %1 (%2 вместо %3)")
			.arg(itr.key())
			.arg(itr.value())
			.arg(CHBN).toStdString().c_str()
			);
	}
	

	return res;
}


int MApplication::SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM)
{
	checkFrameReceive();
	int res = SUCCESS;

	std::vector<std::map<int, MsgParam> > et1;
	std::vector<std::map<int, MsgParam> > et2;
	MsgDataCompareClass mdcc;

	if (FAJL_ETALON != "~")
	{
		if (FAJL_ETALON.trimmed().isEmpty())
			throw std::logic_error("Пустое имя файла эталона");

		if (!FAJL_ETALON.contains(QRegExp("^\\w\\:.*")))
			FAJL_ETALON = QCoreApplication::applicationDirPath() +
			((FAJL_ETALON.at(0) != '/') ? "/" : "") + FAJL_ETALON;

		QFile file(FAJL_ETALON);

		if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
			throw std::logic_error(QString("Невозможно открыть файл %1").arg(FAJL_ETALON).toLocal8Bit());

		mdcc.etalonFromXml(file.readAll(), et1, et2);
		file.close();

		if (et1.empty() && et2.empty())
			throw std::logic_error("Массив целей эталона пуст");


	}
	
	if(!PUT_K_KADRAM.contains(QRegExp("^\\w\\:.*")))
			PUT_K_KADRAM = QCoreApplication::applicationDirPath() + 
				((PUT_K_KADRAM.at(0) != '/') ? "/"  : "") + PUT_K_KADRAM;

	QDir dir(PUT_K_KADRAM);
	if(!dir.exists())
		throw std::logic_error(QString("Отсутствует директория %1")
									.arg(PUT_K_KADRAM).toLocal8Bit());

	
	typedef MessagesData MD;
	QList<int> compare_params = QList<int>() << MD::SHST << MD::DLST 
											<< MD::AZST << MD::DAZST
											<< MD::T_OBN << MD::PD;

	typedef MessagesData_2 MD2;
	QList<int> compare_params_2 = QList<int>() << MD2::SHST << MD2::DLST << MD2::T_OBN_S;

	QVector<std::map<int, MsgParam> > tmp_et1;
	tmp_et1 = tmp_et1.fromStdVector(et1);

	QVector<std::map<int, MsgParam> > tmp_et2;
	tmp_et2 = tmp_et2.fromStdVector(et2);


	QStringList files = dir.entryList(QStringList() << "*.bin", QDir::NoDotAndDotDot | QDir::Files);
	int unknown_aims_count = 0, find_aims_count = 0;
	int unknown_aims_count_2 = 0, find_aims_count_2 = 0;

	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	foreach(const QString& fname, files)
	{
		MessagesData msgs_data1;
		MessagesData_2 msgs_data2;
		toProtocol(QString("Обработка файла %1").arg(fname));
		QCoreApplication::processEvents(QEventLoop::EventLoopExec);
		Sleep(1);
		std::string str_std = codec->fromUnicode(dir.absolutePath() + "/" + fname);
		if(catchMessagesFromOneFrame(str_std, &msgs_data1, &msgs_data2))
		{
			toProtocol(QString("Ошибка обработки файла %1").arg(fname));
			res = OTHER_ERROR;
		}



		for(auto itr(msgs_data1.data.begin()), end(msgs_data1.data.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цели 1-го типа:"));

			bool find = false;
			int ind_for_remove = -1;
			for(auto et_itr(tmp_et1.begin()), et_end(tmp_et1.end()); et_itr != et_end; ++et_itr)
			{
				QString cmp_str = mdcc.compareData(compare_params, *et_itr, *itr);
				if(find = cmp_str.isEmpty())
				{
					ind_for_remove = std::distance(tmp_et1.begin(), et_itr);
					break;
				}
			}
			if(!find)
			{
				++unknown_aims_count;
				toProtocol(QString("Обнаружена цель №%1 отсутствующая в эталоне.\nДанные цели: %2").arg(itr->at(MD::N_CEL).i_val)
										.arg(mdcc.msgToString(*itr, compare_params)));
				res = OTHER_ERROR;
			}
			else
			{
				++find_aims_count;
				toProtocol(QString("Обнаружена цель №%1 \nДанные цели: %2").arg(itr->at(MD::N_CEL).i_val)
										.arg(mdcc.msgToString(*itr, compare_params)));
				tmp_et1.remove(ind_for_remove);
			}
		}


		for (auto itr(msgs_data2.data.begin()), end(msgs_data2.data.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цели 2-го типа:"));


			bool find = false;
			int ind_for_remove = -1;
			for (auto et_itr(tmp_et2.begin()), et_end(tmp_et2.end()); et_itr != et_end; ++et_itr)
			{
				QString cmp_str = mdcc.compareData(compare_params_2, *et_itr, *itr);
				if (find = cmp_str.isEmpty())
				{
					ind_for_remove = std::distance(tmp_et2.begin(), et_itr);
					break;
				}
			}
			if (!find)
			{
				++unknown_aims_count_2;
				toProtocol(QString("Обнаружена цель №%1 отсутствующая в эталоне.\nДанные цели: %2").arg(itr->at(MD2::N_CEL).i_val)
					.arg(mdcc.msgToString(*itr, compare_params_2, true)));
				res = OTHER_ERROR;
			}
			else
			{
				++find_aims_count_2;
				toProtocol(QString("Обнаружена цель №%1 \nДанные цели: %2").arg(itr->at(MD2::N_CEL).i_val)
					.arg(mdcc.msgToString(*itr, compare_params_2, true)));
				tmp_et2.remove(ind_for_remove);
			}
		}

	}
	toProtocol("------------------------------------------------------------------------------------");
	toProtocol(QString("Цели 1-го типа:"));
	if (!tmp_et1.isEmpty())
	{
		res = OTHER_ERROR;
		toProtocol("Список целей, которые не были обнаружены:");
		for (auto itr(tmp_et1.begin()), end(tmp_et1.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цель №%1. \nДанные цели: %2").arg((*itr)[MD::N_CEL].i_val)
				.arg(mdcc.msgToString(*itr, compare_params)));
		}
	}

	toProtocol(QString("Отчет по целям: всего - %1; обнаружено - %2; не обнаружено - %3;"\
		" неожидаемых - %4").arg(find_aims_count + unknown_aims_count)
		.arg(find_aims_count)
		.arg(tmp_et1.count())
		.arg(unknown_aims_count));

	toProtocol("------------------------------------------------------------------------------------");
	toProtocol(QString("Цели 2-го типа:"));


	if(!tmp_et2.isEmpty())
	{
		res = OTHER_ERROR;
		toProtocol("Список целей, которые не были обнаружены:");
		for(auto itr(tmp_et2.begin()), end(tmp_et2.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цель №%1. \nДанные цели: %2").arg((*itr)[MD2::N_CEL].i_val)
										.arg(mdcc.msgToString(*itr, compare_params_2, true)));
		}
	}

	toProtocol(QString("Отчет по целям: всего - %1; обнаружено - %2; не обнаружено - %3;"\
								" неожидаемых - %4").arg(find_aims_count_2 + unknown_aims_count_2)
													.arg(find_aims_count_2)
													.arg(tmp_et2.count())
													.arg(unknown_aims_count_2));
	return res;
}


void fill_data(const std::vector<double>& src, fftw::Value_array& dest)
{
	if (src.size() != dest.size())
		throw std::exception("Array size mismatch!");

	std::transform(src.cbegin(), src.cend(), dest.as_std(), [](const double val){
		return fftw::stdcomplex{ val, 0 };
	});

	//std::transform(src.cbegin(), src.cend(), &dest[0], [](const uint16_t val){
	//	return fftw::complex{ static_cast<double>(val), 0 };
	//});
}


std::vector<double> get_magnitudes(fftw::Value_array& src, uint32_t num_freq = 0)
{
	std::vector<double> ret;
	if (num_freq == 0)
		num_freq = src.size();

	ret.reserve(num_freq);

	std::transform(&(src.as_std()[0]), &(src.as_std()[0]) + num_freq, std::back_inserter(ret), [](const fftw::stdcomplex& val){
		return std::abs(val);
	});

	return std::move(ret);
}


int MApplication::POSTR_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS, int N_KADR_SERIYA)
{
	checkFrameReceive();
	const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZHIM) };
	if (pict_data == nullptr)
		LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

	if (N_STR >= pict_data->string_count)
		LOG_AND_RETURN("Выбранный номер строки выходит за пределы кадра!", ARGUMENT_ERROR);

	//проверяем существует ли путь к папке
	if (!FrameConverter::checkDirPath(IMYA_DIR))
		LOG_AND_RETURN(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR), LOGIC_ERROR);

	const QString FRAME_NAME_MASK = QString("*frame*%1.q10").arg(pict_data->name);// "*.q10";
	
	QStringList frames_to_process = getMatchingFilenames(IMYA_DIR, FRAME_NAME_MASK);
	if (frames_to_process.empty())
		LOG_AND_RETURN("Ошибка: не найдены кадры для обработки", LOGIC_ERROR);

	bool saveEachSpectrum = false;
	bool useAllFiles = (N_KADR_SERIYA <= 0);
	if (N_KADR_SERIYA == 1)
	{
		toProtocol("Производится вычисление спектров отдельных кадров в серии");
		saveEachSpectrum = useAllFiles = true;
	}
	

	QByteArray mask = getEffectiveMaskForFrames(IMYA_DIR, IMYA_FAJLA_GAS, pict_data);

	// Инициализация ФФТ
	fftw::Value_array in{ N_OTS }, out{ N_OTS };
	static const char WISDOM_CACHE[] = "fftwisdom.bin";

	if (fftw::Wisdom::load_from_filename(WISDOM_CACHE))
		toProtocol("Загрузка кэша FFT прошла успешно");
	else
		toProtocol("Кэш не найден");

	toProtocol("Оптимизация плана FFT");
	fftw::Plan_1d plan{ N_OTS, in, out, FFTW_FORWARD, FFTW_MEASURE };
	fftw::Wisdom::save_to_filename(WISDOM_CACHE);
	//plan.execute();
	toProtocol("План FFT создан");


	// Параметры для расчёта спектра
	static const double fT_cadr = 4.104;
	const double fFs = 2 * pict_data->n_pix / fT_cadr;
	const double fTpix = 1 / fFs;
	const double f_step = fFs / 2 / N_OTS; // !!!! 
	int out_N = N_OTS / 2;

	bool save_ok = true;


	// Цикл по мини-сериям кадров
	int block_idx = 0, block_stride = useAllFiles ? frames_to_process.size() : N_KADR_SERIYA;
	for (QStringList frames_batch = frames_to_process.mid(block_idx, block_stride); !frames_batch.empty(); 
		block_idx += block_stride, frames_batch = frames_to_process.mid(block_idx, block_stride))
	{
		if (frames_batch.empty() || frames_batch.size() != block_stride)
			break;

		QByteArray local_mask = mask;

		toProtocol("Вычисление СКО и МО");
		std::unique_ptr<FrameSeriesMath> pMath;
		if (useAllFiles)
			pMath = std::make_unique<FrameSeriesMath>(IMYA_DIR, FRAME_NAME_MASK, pict_data);
		else
			pMath = std::make_unique<FrameSeriesMath>(frames_batch, pict_data);

		pMath->process();

		const QStringList& files = pMath->get_files();
		const qint32 n_files = pMath->n_files();
		toProtocol(QString("Обработано файлов: %1").arg(n_files));

		auto TMP_SRED = pMath->get_avg();
		auto TMP_SKO = pMath->get_sd();

		// Выбрасываем пиксели с 0 СКО
		quint64 nDead = 0;
		//if (!BKOIMath::applySDToMask(TMP_SKO, local_mask, &nDead))
		//	LOG_AND_RETURN("Ошибка расчёта маски по СКО пикселей!", LOGIC_ERROR);
		toProtocol(QString("Исключено пикселей с 0 СКО: %1").arg(nDead));

		// Проверяем, что нам хватит данных для набора запрошенного числа пикселей
		int count_mark = std::count(local_mask.begin() + N_STR * pict_data->string_length, local_mask.end(), 0); 
		if (count_mark < N_OTS)
			LOG_AND_RETURN("Недостаточно эффективных пикселей. Измените номер строки или число отсчетов.", LOGIC_ERROR);

		Spectrum spc(out_N, f_step);
		const qreal* p_avg_data = TMP_SRED.data();
//#pragma omp parallel for
		for (int i = 0; i < n_files; ++i)
		{
			const QString& tmp_fname = files.at(i);

			std::vector<double> synth_str;
			synth_str.resize(N_OTS);

			Q10File frame{ tmp_fname, pict_data };
			if (!frame.open(false))
			{
				toProtocol(QString("Кадр %1: ошибка чтения!").arg(tmp_fname));
				continue;
			}
			else
				toProtocol(QString("Кадр %1: обработка...").arg(tmp_fname));

			for (int subframe_idx = 0; subframe_idx < frame.get_n_subframes(); subframe_idx++)
			{
				quint32 synth_ind = 0, pix_idx;
				Q10File::DataElement* subframe_data = frame.get_subframe_data_ptr(subframe_idx);
				for (pix_idx = N_STR * pict_data->string_length; (pix_idx < pict_data->n_pix) && (synth_ind < N_OTS); pix_idx++)
				{
					if (!local_mask[pix_idx])
						synth_str[synth_ind++] = p_avg_data[pix_idx] - static_cast<double>(subframe_data[pix_idx]);
				}

				///////////////////////////// FFT
#pragma omp critical
				{
					fill_data(synth_str, in);
					plan.execute();
					out.normalize();
					auto res = get_magnitudes(out, out_N);
					if (saveEachSpectrum)
					{
						Spectrum single_spc(out_N, f_step);
						single_spc.add_partial(res);

						//toProtocol(QString("Кадр %1: power = %2...").arg(tmp_fname).arg(dbg_spc.getPower(5000.0, 35000.0)));
						//dbg_spc.normalize();
						//toProtocol(QString("Кадр %1: Npower = %2...").arg(tmp_fname).arg(dbg_spc.getPower(5000.0, 35000.0)));
						QString bin_spectrum = QString("%1/fft_%2_%3.bin").arg(IMYA_DIR).arg(pict_data->name).arg(i);
						QString csv_spectrum = QString("%1/fft_%2_%3.csv").arg(IMYA_DIR).arg(pict_data->name).arg(i); // math.get_series_suffix()

						if (!single_spc.save(bin_spectrum))
						{
							toProtocol(QString("Ошибка сохранения данных спектра кадра '%1' в файл '%2'!").arg(tmp_fname).arg(bin_spectrum));
							save_ok = false;
						}
						else
							toProtocol(QString("Данные спектра кадра '%1' сохранёны в файл '%2'").arg(tmp_fname).arg(bin_spectrum));

						//if (!single_spc.saveCsv(csv_spectrum))
						//{
						//	toProtocol(QString("Ошибка сохранения данных спектра кадра '%1' в файл '%2'!").arg(tmp_fname).arg(csv_spectrum));
						//	save_ok = false;
						//}
						//else
						//	toProtocol(QString("Csv-данные спектра кадра '%1' сохранены в файл '%2'").arg(tmp_fname).arg(csv_spectrum));
					}
					else
						spc.add_partial(res);

					//Spectrum dbg_spc(out_N, f_step);
					//dbg_spc.add_partial(res);
				}
			}
		}


		if (!saveEachSpectrum)
		{
			//toProtocol(QString("Series: power = %1, N=%2").arg(spc.getPower(5000.0, 35000.0)).arg(spc.getN()));
			spc.normalize();
			//toProtocol(QString("Series: Npower = %1").arg(spc.getPower(5000.0, 35000.0)));

			QString spc_suffix = useAllFiles ? "-ALL" : QString("_%1").arg(block_idx / block_stride);
			QString bin_spectrum = QString("%1/fft_%2%3.bin").arg(IMYA_DIR).arg(pict_data->name).arg(spc_suffix);
			QString csv_spectrum = QString("%1/fft_%2%3.csv").arg(IMYA_DIR).arg(pict_data->name).arg(spc_suffix); // math.get_series_suffix()

			if (!spc.save(bin_spectrum))
			{
				toProtocol(QString("Ошибка сохранения данных спектра в файл '%1'!").arg(bin_spectrum));
				save_ok = false;
			}
			else
				toProtocol(QString("Данные спектра сохранёны в файл '%1'").arg(bin_spectrum));

			if (!spc.saveCsv(csv_spectrum))
			{
				toProtocol(QString("Ошибка сохранения данных спектра в файл '%1'!").arg(csv_spectrum));
				save_ok = false;
			}
			else
				toProtocol(QString("Csv-данные спектра сохранены в файл '%1'").arg(csv_spectrum));

		}
	}

	int skipped_frames = frames_to_process.size() - block_idx;
	if (skipped_frames)
		toProtocol(QString("ВНИМАНИЕ: не вместилось в полную подсерию и пропущено кадров из обработки: %1 шт.").arg(skipped_frames));

	return save_ok ? SUCCESS : LOGIC_ERROR;
}


int MApplication::SRAVN_SPEKTR_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MIN_CHAST, double MAX_CHAST, double OTL)
{
	try
	{
		const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZHIM) };
		if (pict_data == nullptr)
			LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

		Spectrum s1(QString("%1/fft_%2-ALL.bin").arg(IMYA_DIR1).arg(pict_data->name));
		Spectrum s2(QString("%1/fft_%2-ALL.bin").arg(IMYA_DIR2).arg(pict_data->name));

		const double FREQ_EPSILON = 1E-3;
		if (std::abs(s1.getResolution() - s2.getResolution()) > FREQ_EPSILON)
			throw std::exception("У спектров различается шаг частоты!");

		if (s1.get().size() != s2.get().size())
			toProtocol("Разрешение спектров различается!");

		double s1_power{ s1.getPower(MIN_CHAST, MAX_CHAST) }, s2_power{ s2.getPower(MIN_CHAST, MAX_CHAST) };
		toProtocol(QString("Спектральная мощность в полосе (%1÷%2) Гц: серия 1 = %3, серия 2 = %4")\
			.arg(MIN_CHAST, 0, 'g', 5)\
			.arg(MAX_CHAST, 0, 'g', 5)\
			.arg(s1_power, 0, 'f', 6)\
			.arg(s2_power, 0, 'f', 6));

		double power_diff = std::abs((s1_power - s2_power) / s1_power * 100.);
		toProtocol(QString("Разница мощности: %1%").arg(power_diff, 0, 'g', 3));
		return (power_diff < OTL) ? SUCCESS : LOGIC_ERROR;
	}
	catch (const std::exception& e)
	{
		LOG_AND_RETURN(QString("Ошибка обработки спектра: %1").arg(e.what()), LOGIC_ERROR);
	}
}

int MApplication::POSTR_SPEKTR_SI_BAO(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS)
{

	return POSTR_SPEKTR_SI_BAO_ETALON(IMYA_DIR, REZHIM, IMYA_FAJLA_GAS, N_STR, N_OTS, -1);
}

int MApplication::SRAVN_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA)
{
	checkFrameReceive();

	const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZHIM) };
	if (pict_data == nullptr)
		LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

	QString exp_series_fn = QString("%1/fft_%2-ALL.bin").arg(IMYA_DIR_EKSPERIMENT).arg(pict_data->name);
	toProtocol(QString("Загрузка файла спектра экспериментальной серии: %1").arg(exp_series_fn));

	Spectrum s_experimental(exp_series_fn);
	double exp_power{ s_experimental.getPower(MIN_CHAST, MAKS_CHAST) };
	double exp_res{ s_experimental.getResolution() };

	auto et_data = ProcessSingleFFTs(exp_res, IMYA_DIR_ETALON, pict_data, MIN_CHAST, MAKS_CHAST);
	double avg_et = std::get<0>(et_data), sd_et = std::get<1>(et_data);

	toProtocol(QString("Спектральная мощность эталонной серии в диапазоне (%1÷%2) Гц: МО = %3, СКО = %4")\
		.arg(MIN_CHAST, 0, 'g', 5)\
		.arg(MAKS_CHAST, 0, 'g', 5)\
		.arg(avg_et, 0, 'f', 6)\
		.arg(sd_et, 0, 'f', 6));

	toProtocol(QString("Спектральная мощность экспериментальной серии в диапазоне (%1÷%2) Гц = %3")\
		.arg(MIN_CHAST, 0, 'g', 5)\
		.arg(MAKS_CHAST, 0, 'g', 5)\
		.arg(exp_power, 0, 'f', 6));

	double power_delta = std::abs(exp_power - avg_et);
	double sigma_offs = power_delta / sd_et;
	toProtocol(QString("Экспериментальная мощность в пределах %1 сигма").arg(sigma_offs, 0, 'f', 4));

	return (sigma_offs < N_SIGMA)? SUCCESS : LOGIC_ERROR;
}

int MApplication::SRAVN_SPEKTR_SI_BAO_ETALON2(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA)
{
	checkFrameReceive();

	const PictStruct* pict_data{ get_current_bkoi_desc()->getPictParams(REZHIM) };
	if (pict_data == nullptr)
		LOG_AND_RETURN("Неверный тип режима кадра!", ARGUMENT_ERROR);

	auto et_data = ProcessSingleFFTs(0, IMYA_DIR_ETALON, pict_data, MIN_CHAST, MAKS_CHAST);
	double avg_et = std::get<0>(et_data), sd_et = std::get<1>(et_data), res_et = std::get<2>(et_data);

	toProtocol(QString("Спектральная мощность эталонной серии в диапазоне (%1÷%2) Гц: МО = %3, СКО = %4")\
		.arg(MIN_CHAST, 0, 'g', 5)\
		.arg(MAKS_CHAST, 0, 'g', 5)\
		.arg(avg_et, 0, 'f', 6)\
		.arg(sd_et, 0, 'f', 6));

	auto exp_data = ProcessSingleFFTs(res_et, IMYA_DIR_EKSPERIMENT, pict_data, MIN_CHAST, MAKS_CHAST);
	double avg_exp = std::get<0>(exp_data), sd_exp = std::get<1>(exp_data);

	toProtocol(QString("Спектральная мощность эталонной серии в диапазоне (%1÷%2) Гц: МО = %3, СКО = %4")\
		.arg(MIN_CHAST, 0, 'g', 5)\
		.arg(MAKS_CHAST, 0, 'g', 5)\
		.arg(avg_et, 0, 'f', 6)\
		.arg(sd_et, 0, 'f', 6));

	toProtocol(QString("Спектральная мощность экспериментальной серии в диапазоне (%1÷%2) Гц: МО = %3, СКО = %4")\
		.arg(MIN_CHAST, 0, 'g', 5)\
		.arg(MAKS_CHAST, 0, 'g', 5)\
		.arg(avg_exp, 0, 'f', 6)\
		.arg(sd_exp, 0, 'f', 6));

	double power_delta = std::abs(avg_exp - avg_et);
	double sigma_offs = power_delta / sd_et;
	toProtocol(QString("Экспериментальная мощность в пределах %1 сигма").arg(sigma_offs, 0, 'f', 4));

	return (sigma_offs < N_SIGMA) ? SUCCESS : LOGIC_ERROR;
}

// МО, СКО, шаг по частоте
std::tuple<double, double, double> MApplication::ProcessSingleFFTs(double ref_resolution, QString et_path, const PictStruct* pict_data, double freq_min, double freq_max)
{
	const QString SPECTRUM_NAME_MASK = QString("fft_%1_*.bin").arg(pict_data->name);

	QStringList et_spectrums = getMatchingFilenames(et_path, SPECTRUM_NAME_MASK);
	if (et_spectrums.empty())
		throw std::exception("Ошибка: не найдены файлы спектра");

	toProtocol(QString("Обнаружено %1 файлов спектра").arg(et_spectrums.size()));

	double avg_et = 0.0, sd_et = 0.0, own_resolution = 0.0;
	for (const QString& et_spectrum : et_spectrums)
	{
		toProtocol(QString("Обработка файла спектра %1").arg(et_spectrum));

		Spectrum s_etal(et_spectrum);

		if (own_resolution == 0.0)
			own_resolution = s_etal.getResolution();
		else if (own_resolution != s_etal.getResolution())
			throw std::exception("Различный шаг по частоте в рамках серии!");

			const double FREQ_EPSILON = 1E-3;
		if ((ref_resolution != 0.0) && (std::abs(s_etal.getResolution() - ref_resolution) > FREQ_EPSILON))
			throw std::exception("У спектров различается шаг частоты!");

		double et_power{ s_etal.getPower(freq_min, freq_max) };
		toProtocol(QString("Спектральная мощность фрагмента серии = %3").arg(et_power, 0, 'f', 6));

		avg_et += et_power;
		sd_et += et_power * et_power;
	}

	int n_spectrums = et_spectrums.count();

	avg_et /= static_cast<double>(n_spectrums);
	sd_et = std::sqrt(static_cast<double>(sd_et - avg_et * avg_et * n_spectrums) / static_cast<double>(n_spectrums - 1));

	return std::make_tuple(avg_et, sd_et, own_resolution);
}

void MApplication::checkFrameReceive()
{
	MKIModuleDevice* mki_dev = *getModuleReference<MKIModule>();
	if (mki_dev == NULL)
		throw std::exception("Нет модуля МКИ");

	if (mki_dev->getFrameReceiver().getNeedReceiveFrames())
		throw std::exception("Выполнение оператора запрещено: идет прием кадров.");
}


int MApplication::RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS)
{
	kia_fr_thread.read_write_frames(PUT, CHIS_CVS);
	if (!kia_fr_thread.isRunning())
	{ 
		toProtocol("Начало приёма кадров с РЦВС");
		kia_fr_thread.start();
	}
	else
	{
		toProtocol("Приём кадров с РЦВС уже запущен");
		return LOGIC_ERROR;
	}
	
	return SUCCESS;
}

int	 MApplication::RCVS_STOP_PRIYOM_CVS()
{
	if (kia_fr_thread.isRunning())
	{
		kia_fr_thread.set_if_thred_was_stoped(true);
		kia_fr_thread.quit();
		kia_fr_thread.wait();
		toProtocol("Приём кадров с РЦВС был остановлен");
	}
	else
		toProtocol("Приём кадров с РЦВС был остановлен ранее");
	return SUCCESS;
}

int	 MApplication::RCVS_OPROS(int& REZ)
{

	if (kia_fr_thread.is_thr_connected())
	{
		if (kia_fr_thread.isRunning())
		{
			REZ = 1;
		}
		else if (!kia_fr_thread.isRunning())
		{
			REZ = 0;
		}
	}
	else
		REZ = 2;
	toProtocol(QString("РЦВС находится в состоянии %1").arg(REZ));
	return SUCCESS;
}

int MApplication::VKLYUCHIT_NI_RTRCVS()
{
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_NI_RTRCVS()
{
	return SUCCESS;
}

int MApplication::ISPOLZOVAT_NI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4)
{
	return SUCCESS;
}

int MApplication::VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ)
{
	return SUCCESS;
}

int MApplication::ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT)
{
	return SUCCESS;
}

int MApplication::DOSTAVKA_RTRCVS(QString DOSTAVKA)
{
	return SUCCESS;
}
