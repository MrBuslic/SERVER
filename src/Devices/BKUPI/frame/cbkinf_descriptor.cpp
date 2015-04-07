#include "cbkinf_descriptor.h"
#include <algorithm>
#include <application.h>

bool FrameInf::checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str)
{
	int cur_CHBN = 0;
	for(int j = par_rez[14] - 1, end = par_rez[14] + par_rez[15] - 1; j < end; ++j)
	{
		BYTE val = receive_inf[j * par_rez[1] + par_rez[16] - 1];
		cur_CHBN += 8 - std::bitset<8>(val).count();
		kfk.push_back(val);
	}
	ret_str = QString("\nКонтроль КФК: число бит несравнения %1").arg(cur_CHBN);
	return (!cur_CHBN);
}

bool FrameInf::checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str)
{
	BYTE val1 = receive_inf[(par_rez[0] - 1) * par_rez[1]];
	BYTE val2 = receive_inf[(par_rez[0] - 1) * par_rez[1] + 1];
	dtk = (WORD(val1) << 8) | val2;
	bool res = (dtk == 0x0FF0);

	ret_str = !res ? QString("\nКонтроль ДТК: НЕ НОРМА первый байт 0x%2 второй байт 0x%3")
								.arg(val1, 2, 16, QChar('0'))
								.arg(val2, 2, 16, QChar('0')).toStdString().c_str()
				  : "\nКонтроль ДТК: НОРМА";
	return res;
}

QString FrameInf::fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, \
	bool is_pi15, bool imit_inf, QString& err_str)
{
	int bytes_in_str = par_rez[1], str_count = par_rez[0]; 
	QString ret_str = "";

	if(!checkDTK(receive_inf, par_rez, ret_str))
		err_str += ret_str;

	QString tmp_str = "";
	if(!checkKFK(receive_inf, par_rez, tmp_str))
		err_str += tmp_str;

	ret_str += tmp_str;

	tmp_str.clear();
	firstStr.resize(bytes_in_str);
	std::copy(receive_inf.begin(), receive_inf.begin() + bytes_in_str, firstStr.begin());
		
	secondStr.resize(bytes_in_str);
	std::copy(receive_inf.begin() + bytes_in_str, receive_inf.begin() + \
				bytes_in_str * 2, secondStr.begin());

	ret_str += fetchDataAndFindKvit(receive_inf, par_rez);
	
	if(!fetchDataSCHBK(receive_inf, par_rez, is_pi15, tmp_str))
		err_str += tmp_str;

	ret_str += tmp_str;

	/*for(int j = par_rez[2] - 1; j < par_rez[2] + par_rez[3] - 1; ++j)
		for(int k = par_rez[4] - 1, end = par_rez[5] + par_rez[4] - 1; k < end; ++k)
			sp.push_back(receive_inf[bytes_in_str * j + k]);*/

	if(imit_inf)
	{
		for(int j = par_rez[6] - 1, end_j = par_rez[6] + par_rez[7] - 1; (j < end_j); ++j)
		{
			int start = par_rez[8] - 1;
			int ind = (j * (bytes_in_str)) + start;
			if((ind + 64) >= receive_inf.count())
				break;

			for(int k = ind, end_k = ind + 64; k < end_k; ++k)
			{
				WORD first = WORD(receive_inf[k]) << 8;
				WORD word = first | WORD(receive_inf[++k]);

				cbk_imit_inf.push_back(word);
			}
		}
			
	}
	is_empty = false;
	return ret_str;
}

QString FrameInf::fetchDataAndFindKvit(const QByteArray& receive_inf, const QList<int>& par_rez)
{
	find_kvits = 0;
	QString ret_str = "";
	int bytes_in_str = par_rez[1], str_count = par_rez[0]; 

	for(int i = 0; i < str_count; ++i)
	{
		BYTE schzk_val = receive_inf[bytes_in_str * i + par_rez[12] - 1];
		if(schzk_val == 0x0f)
		{
			find_kvits |= NET_SCHZK;
			ret_str += "\nнайдена квитация НЕТ_СЧЗК";
		}
		if(schzk_val == 0xf0)
		{
			find_kvits |= DA_SCHZK; 
			ret_str += "\nнайдена квитация ДА_СЧЗК";
		}
		BYTE kpi_val = receive_inf[bytes_in_str * i + par_rez[13] - 1];
		if(kpi_val == 0x0f)
		{
			find_kvits |= NET_KPI; 
			ret_str += "\nнайдена квитация НЕТ_КПИ";
		}
		if(kpi_val == 0xf0)
		{
			find_kvits |= DA_KPI; 
			ret_str += "\nнайдена квитация ДА_КПИ";
		}

		kvit.push_back(schzk_val);
		kvit.push_back(kpi_val);
	}
	is_empty = false;
	return ret_str;
}

bool FrameInf::checkDataSCHBK(const QByteArray& in_schbk_arr, const QList<int>& par_rez, 
		QString& ret_str, DWORD& ret_schbk, int& ret_len)
{
	QVector<quint8> one_vals_vect;
	one_vals_vect << 0xF0 << 0xE0 << 0xD0 << 0xB0 << 0x70 << 0xF1 << 0xF2 << 0xF4 << 0xF8;
	QVector<quint8> zero_vals_vect;
	zero_vals_vect << 0x0F << 0x0E << 0x0D << 0x0B << 0x07 << 0x1F << 0x2F << 0x4F << 0x8F;

	QVector<quint8> find_zero_vect;
	find_zero_vect << 0x00 << 0x01 << 0x02 << 0x04 << 0x08
		<< 0x10 << 0x20 << 0x40 << 0x80;

	int bytes_in_str = par_rez[1], str_count = par_rez[0], schbk_byte = par_rez[22] - 1; 

	auto data_itr = std::find_if(in_schbk_arr.begin(), in_schbk_arr.end(), 
		[&find_zero_vect](const BYTE& val)
	{return !find_zero_vect.contains(quint8(val));}
	);

	if(data_itr == in_schbk_arr.end())
	{
		//ret_str = "\nНе найдено начало СЧБК.";
		return true;
	}
	ret_len = 0;

	int len = -1;
	for(auto itr = data_itr; itr != in_schbk_arr.end(); ++itr)
	{
		BYTE val = *itr;
		BYTE val2 = *(++itr);
		if(((len+=2) == 32) && val && val2)
		{
			ret_str = "\nПревышение допустимой длины СЧБК.";
			return false;
		}
		bool res1 = !one_vals_vect.contains(val) && !zero_vals_vect.contains(val);
		bool res2 = !one_vals_vect.contains(val2) && !zero_vals_vect.contains(val2);
		if(res1 || res2)
		{
			ret_schbk = 0;
			ret_str = QString("\nОшибка символа СЧБК. Получен %1. Требуется 0x0f или 0xf0").arg(res1 ? val : val2);
			return false;
		}

		ret_schbk = (ret_schbk << 1) + one_vals_vect.contains(val2);
		ret_schbk = (ret_schbk << 1) + one_vals_vect.contains(val);

		if(len == 31)
			break;
	}
	ret_len = len;
	ret_str = QString("\nНайдено СЧБК: 0x%1").arg(ret_schbk, 8, 16, QChar('0'));
	return true;
}

bool FrameInf::fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, 
	bool is_pi15, QString& ret_str)
{
	int bytes_in_str = par_rez[1], str_count = par_rez[0], schbk_byte = par_rez[22] - 1; 

	if(!is_pi15)
	{
		schbk_arr.resize(32);
		std::copy(receive_inf.begin() + schbk_byte, receive_inf.begin() + schbk_byte + 32, 
					schbk_arr.begin());
	}
	else
	{
		for(int i = 0; i < str_count; ++i)
			schbk_arr.push_back(receive_inf[bytes_in_str * i + schbk_byte]);
	}
	return checkDataSCHBK(schbk_arr, par_rez, ret_str, schbk, schbk_len);
}

QString ProcessFrameInf::setModeParams(QString mode, QList<int> params)
{
	if(modes.contains(mode))
	{
		bkoi_desc.setMode(mode);
		par_rez = params;
		return setMode(mode);
	}
	else
		return QString("Ошибка: неизвестный режим %1").arg(mode);
}
	
QString ProcessFrameInf::getINFCBK(const QByteArray& frame_data, \
									QVector<QByteArray>& cbk_inf_arr, bool& not_full)
{
	try
	{
		int byteNum = par_rez[8], startStr = par_rez[6], bytesInStr = par_rez[1], endStr = par_rez[7];
		QByteArray cbk_frame_inf;
			
		bool find_zero = false, is_null = false;
		if((cur_mode == "ПИ15") || (cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"))
		{	
			QVector<BYTE> cbk_byte_inf;
			int byte_ind = (byteNum - 1 + (startStr - 1) * bytesInStr);

			bool pi8 = ((cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"));
				
			for(int j = startStr - 1, end_j = startStr + endStr - 1; j < end_j; ++j)
			{	
				if(!WORD(WORD(frame_data[byte_ind] <<8) | (frame_data[byte_ind + 1])))
				{
					find_zero = true;
					if(!cbk_frame_inf.isEmpty())
						cbk_inf_arr.push_back(cbk_frame_inf);

					/*if(pi8 && is_null)
						throw QString("Ошибка : нулевая информация ЦБК в более чем одной \
						строке(допустимо только в ПИ15)");*/

					is_null = true;
					cbk_frame_inf.clear();
				}
				else if(find_zero || pi8)
				{
					int tmp_ind = cbk_frame_inf.size();
					cbk_frame_inf.resize(tmp_ind + 64);
					std::copy(frame_data.begin() + byte_ind, frame_data.begin() + byte_ind + 64, \
								cbk_frame_inf.begin() + tmp_ind);
				}

				byte_ind += bytesInStr;
			}
			
			if(!find_zero && !pi8)
				throw QString("Не найдено строк без информации ЦБК.");

			if(!cbk_frame_inf.isEmpty())//если информация ЦБК не закончилась
			{
				cbk_inf_arr.push_back(cbk_frame_inf);
				if(!pi8)
					not_full = true;
			}
		}
		if(cur_mode == "ВТФ")
		{
			for(int j = startStr - 1, end_j = startStr + endStr - 1; j < end_j; ++j)
				for(int k = 0; k < 8; ++k)			
				{
					int byte_ind = (byteNum - 1 + j * bytesInStr + 2 + k * 74);//самый первый индекс

					if(!WORD((WORD(frame_data[byte_ind]) << 8) | (frame_data[byte_ind + 1])))
					{
						find_zero = true;
						if(!cbk_frame_inf.isEmpty())
							cbk_inf_arr.push_back(cbk_frame_inf);
							
						/*if(is_null)
							throw QString("Нулевая информация ЦБК в более чем одной строке");*/
							
						is_null = true;
						cbk_frame_inf.clear();
					}
					else/* if(find_zero)*/
					{
						is_null = false;
						int tmp_ind = cbk_frame_inf.size();
						cbk_frame_inf.resize(tmp_ind + 64);
						std::copy(frame_data.begin() + byte_ind, frame_data.begin() + byte_ind + 64, \
									cbk_frame_inf.begin() + tmp_ind);
					}
				}

			if(!cbk_frame_inf.isEmpty())//если информация ЦБК не закончилась
				cbk_inf_arr.push_back(cbk_frame_inf);
		}
	}
	catch(const QString& str)
	{
		return str;
	}
	if(cbk_inf_arr.isEmpty())
		return QString("Отсутствует информация ЦБК в кадре");

	return "";
}

void ProcessFrameInf::sortCBKInfToArrays(const QByteArray& cbk_arr_list, FrameInf::CBK_DATA_M& cbk_data, \
	int block_count, QString& inf_str)
{
	try
	{
		/*QString f_name = QCoreApplication::applicationDirPath() + "/CBK_ARR.bin";
		QFile frame_file2(f_name);
		if(frame_file2.open(QIODevice::WriteOnly))
		{
			frame_file2.write(cbk_arr_list);
			frame_file2.close();
		}*/

		int M1_count = 0;
		FrameInf::M_ARR_DATA bv_frame_data;
		for(int i = 0, n = cbk_arr_list.count(); i < n; i += 64)
		{
			BYTE first = cbk_arr_list[i];
			if((i + 1) == n)
				break;

			BYTE second = cbk_arr_list[i + 1];
			WORD cur_word = second | (WORD(first) << 8);//first  | (WORD(second) << 8);

			if(cur_word && m_id_arr.contains(cur_word))
			{
				QPair<int, int> msg_info = m_id_arr.value(cur_word);

				int m_ind = msg_info.first, msg_num = msg_info.second - 1;

				QMap<WORD, WORD> M_data = bv_frame_data.contains(m_ind) 
												? bv_frame_data.value(m_ind) 
												: QMap<WORD, WORD>();

				if((m_ind == M1) && (msg_num == 0))//текущее бортовое время из массива М1
				{
					++M1_count;
					
					if((i + 3) >= n)
						break;

					BYTE bv_first = cbk_arr_list[i + 2];
					BYTE bv_second = cbk_arr_list[i + 3];
					int tbv = bv_second | (WORD(bv_first) << 8);
					if(!bv_frame_data.isEmpty() && (block_count == 1) && (prev_bv >= 0))
					{
						
						if(cbk_data.contains(prev_bv))
							mergeCBKInfMaps(bv_frame_data, cbk_data.value(prev_bv));

						cbk_data.insert(prev_bv, bv_frame_data);

						bv_frame_data = FrameInf::M_ARR_DATA();

						if(!M_data.isEmpty())
							M_data = QMap<WORD, WORD>();
					}

					prev_bv = tbv;
					QTime time = QTime(0,0,0,0).addSecs(prev_bv * 4);
					inf_str += "\nБлок информации ЦБК";
					inf_str += QString("\nБортовое время: %1 (0x%2).")
						.arg(time.toString("hh:mm:ss"))
						.arg(prev_bv, 4, 16, QChar('0'));
				}
				if(prev_bv == -1)
					continue;
		
				int ind = ((first == 2) || (first == 3)) ? M_data.count() : msg_num * 32;
					
				M_data.insert(ind, cur_word);
				for(int j = 2; j < 64; ++j)//первые 2 байта индентификатор
				{
					if((i + j + 1) >= n)
						break;

					BYTE data_first = cbk_arr_list[i + j];
					BYTE data_second = cbk_arr_list[i + (++j)];
					M_data.insert(++ind, WORD(data_second | (WORD(data_first) << 8)));
				}
				bv_frame_data.insert(m_ind, M_data);
			}
		}
		if(!bv_frame_data.isEmpty())
		{
			inf_str += "\nМассивы блока данных: ";
			for(auto itr(bv_frame_data.begin()), end(bv_frame_data.end()); itr != end; ++itr)
			{
				int ind = itr.key();
				auto tmp_msgs = itr.value();
				int need_msgs = getArrayNeedMsgs(ind);
				QString m_arr_str = "";
				if(!tmp_msgs.isEmpty())
				{
					QList<WORD> keys = tmp_msgs.keys();
					int n = keys.count() / 32;
					if((ind == M2) || (ind == M3))
						m_arr_str += QString("(принято %1 сообщ.)").arg(n);
					else
					{
						if(n != need_msgs)
						{
							m_arr_str += "(принято ";
							for(int i = 0; i < n; ++i)
								m_arr_str += QString("%1,").arg((keys[i * 32] / 32) + 1);

							m_arr_str.chop(1);
							m_arr_str += " сообщ.)";
						}
					}
				}
				inf_str += QString("М%1%2 ").arg(itr.key() + 1).arg(m_arr_str);
			}
		}
		if(prev_bv >= 0)
		{
			if(cbk_data.contains(prev_bv))
				mergeCBKInfMaps(bv_frame_data, cbk_data.value(prev_bv));

			cbk_data.insert(prev_bv, bv_frame_data);
		}
	}
	catch(std::exception& e)
	{
		emit toProtocol(QString("Ошибка в sortCBKInfToArrays: %1").arg(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Неизвестная ошибка при обработке инф. ЦБК");
	}
}
QString ProcessFrameInf::compareData(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, \
									 int M_num, MArray::ERR_TYPE& err_type) const
{
	MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] 
													  : MArray("", "Отсутствует описание"); 
	QString ret_str = m_arr_desc.compare(m_map, et_map, err_type);
	return ret_str.isEmpty() ? ret_str : QString("Массив M%1(%2)")
														.arg(M_num + 1)
														.arg(m_arr_desc.getDesc()) 
										+ ret_str;
}

QString ProcessFrameInf::compareData(const QMap<WORD, WORD>& m_map, const QMap<WORD, WORD>& et_map, \
									int M_num, MArray::ERR_TYPE& err_type) const
{
	MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] 
													  : MArray("", "Отсутствует описание"); 

	QMap<int, QVariant> tmp_et_map;
	for(auto itr(et_map.begin()), end(et_map.end()); itr != end; ++itr)
		tmp_et_map.insert(itr.key(), QVariant(itr.value()));

	QString ret_str = m_arr_desc.compare(m_map, tmp_et_map, err_type, true);

	return ret_str.isEmpty() ? ret_str : QString("Массив M%1(%2)")
											.arg(M_num + 1)
											.arg(m_arr_desc.getDesc()) 
										+ ret_str;
}

void ProcessFrameInf::clearData()
{
	QMutexLocker lock(&mutex);
	frames_inf.clear();
	prev_bv = -1;
}

void ProcessFrameInf::getSortCBKData(int tbv, FrameInf::M_ARR_DATA& ret_inf)
{
	QMutexLocker lock(&mutex);
	auto end = frames_inf.end();
	auto itr = std::find_if(frames_inf.begin(), end, 
								[tbv](const FrameInf& fi){return fi.containsTBV(tbv);}
						   );
	if(itr != end)
	{
		ret_inf = itr->getCBKInf().value(tbv);
		//ищем в след кадре эту же временную метку
		if((++itr != end) && itr->containsTBV(tbv))
			mergeCBKInfMaps(ret_inf, itr->getCBKInf().value(tbv));
	}
}

void ProcessFrameInf::getReceiveData(QList<FrameInf>& list)
{
	list.clear();
	QMutexLocker lock(&mutex);
	std::copy(frames_inf.begin(), frames_inf.end(), std::back_inserter(list));
}

QString ProcessFrameInf::setMode(const QString& mode)
{
	CBK_INF_XMLParser xml_parser;
	QString err_str = "";
	mca_desc_map = xml_parser.getFrameDescription(mode, err_str);
	m_id_arr = xml_parser.getIDMap();
	m_msg_count = xml_parser.getMsgsCountMap();
	cur_mode = mode;
	return err_str;
}
void ProcessFrameInf::mergeCBKInfMaps(QMap<int, QMap<WORD, WORD> >& main_map, \
									  const QMap<int, QMap<WORD, WORD> >& add_map) const
{
	for(auto itr(add_map.begin()), end(add_map.end()); itr != end; ++itr)
	{
		int ind = itr.key();
		if(main_map.contains(ind))
		{
			QMap<WORD, WORD> tmp_map = main_map.value(ind);

			for(auto m_itr(itr.value().begin()), m_end(itr.value().end()); m_itr != m_end; ++m_itr)
				tmp_map.insert(m_itr.key(), m_itr.value());

			main_map.insert(ind, tmp_map);
		}
		else
			main_map.insert(ind, itr.value());
	}
}

QString ProcessFrameInf::fetchCBKInf(const QByteArray& receive_inf, FrameInf& fi)
{
	QString ret_str = "", err_str = "";
	QVector<QByteArray> cbk_inf_arr;
	err_str = getINFCBK(receive_inf, cbk_inf_arr, not_full);

	if(err_str.isEmpty())
	{
		int cbk_inf_blocks_in_frame = cbk_inf_arr.count();
		FrameInf::CBK_DATA_M cbk_data;
		for(auto itr(cbk_inf_arr.begin()), end(cbk_inf_arr.end()); itr != end; ++itr)
			sortCBKInfToArrays(*itr, cbk_data, cbk_inf_blocks_in_frame, ret_str);
		
		fi.setCBKInf(cbk_data);
	}
	else
	{
		QString tmp_str = err_str;
		if(!ret_str.isEmpty())
			tmp_str += "\n" + ret_str;
		//emit toProtocol(err_str);
		return tmp_str;
	}

	return ret_str;
}

QString ProcessFrameInf::fetchInf(const QByteArray& receive_inf, bool need_sync, bool imit_inf)
{
	FrameInf fi;
	QString ret_str = "", err_str = "";
	ret_str += fetchCBKInf(receive_inf, fi);
	ret_str += "\n" + fi.fetchAndCheck(	receive_inf, 
										par_rez, 
										(cur_mode == "ПИ15"), 
										imit_inf, 
										err_str
									  );
	QString inf_str = "";
	if((cur_mode == "ПИ8") || (cur_mode == "ПИ15"))
	{
		QString bkoi_str = "";
		bool bkoi_res = getBKOIDesc().checkTextInf(receive_inf, bkoi_str);
		inf_str += "\n-------------Результат анализа информации БКОИ-------------\n";
		inf_str += bkoi_res ? "\nУСПЕШНО: ошибок анализа нет." : bkoi_str;
		inf_str += "\n-----------------------------------------------------------\n";
	}

	ret_str += "\n" + inf_str;
	if(!err_str.isEmpty())
		emit toProtocol(err_str);

	QMutexLocker lock(&mutex);
	frames_inf.push_back(fi);
	emit frameReceived(&frames_inf[frames_inf.size() - 1], need_sync);
	return ret_str;
}

QList<int> ProcessFrameInf::getBVList()
{
	QMutexLocker lock(&mutex);
	QList<int> bv_list;
	std::for_each(frames_inf.begin(), frames_inf.end(), 
						[&bv_list](FrameInf fi){bv_list.append(fi.getBVList());}
				 );

	return QSet<int>::fromList(bv_list).toList();
}

bool ProcessFrameInf::getFullMArrayBeforeBV(int tbv1, int tbv2, QList<int> num_list, 
	FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list)
{
	QMutexLocker lock(&mutex);

	if(!frames_inf.size())
	{
		toProtocol("Отсутствуют принятые кадры.");
		return false;
	}

	auto end_itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
							[tbv2](const FrameInf& fi) {return fi.getBVList().contains(tbv2);}
							);

	auto start_itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
							[tbv1](const FrameInf& fi) {return fi.getBVList().contains(tbv1);}
							);

	/*if((start_itr == frames_inf.end()) && (end_itr == frames_inf.end()))
	{
		ret_str_list.push_back("Отсутствует БВ для обеих границ заданного интервала");
		return false;
	}*/
	int start_bv_rec = -1, end_bv_rec = -1;
	if(tbv1 == 0)
	{
		QList<int> vals = (frames_inf.begin())->getBVList();
		tbv1 = vals.first();
		start_itr = frames_inf.begin();
	}
	else
	{
		if(start_itr == frames_inf.end())
		{
			int old_tbv = tbv1;
			QList<int> vals = (frames_inf.begin())->getBVList();
			int start_tbv = vals.first();
			//поиск следующего кадра с предыдущим дискретом БВ
			if((start_tbv < tbv1) && (tbv1 < vals.last()))
			{
				do
				{
					++tbv1;
					start_itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
								[tbv1](const FrameInf& fi) {return fi.getBVList().contains(tbv1);}
								);
				}
				while((frames_inf.end() != start_itr) && (tbv1 < tbv2));
			}
			else
			{
				start_itr = frames_inf.begin();
				tbv1 = start_tbv;
			}
			ret_str_list.push_back(QString("Отсутствует заданное БВ %1 контроль c %2")
						.arg(QTime(0,0,0,0).addSecs(old_tbv * 4).toString("hh:mm:ss"))
						.arg(QTime(0,0,0,0).addSecs(tbv1 * 4).toString("hh:mm:ss")));
		}
	}
	if(end_itr == frames_inf.end())
	{
		int old_tbv = tbv2;
		QList<int> vals = (frames_inf.end() - 1)->getBVList();
		int end_tbv = vals.last();
		//поиск следующего кадра с предыдущим дискретом БВ
		if(end_tbv > tbv2)
		{
			do
			{
				--tbv2;
				end_itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
							[tbv2](const FrameInf& fi) {return fi.getBVList().contains(tbv2);}
							);
			}
			while((frames_inf.end() != end_itr) && (tbv1 < tbv2));
			if(frames_inf.end() != end_itr)
				++end_itr;
		}
		else
			tbv2 = end_tbv;

		ret_str_list.push_back(QString("Отсутствует заданное БВ %1 контроль до %2")
					.arg(QTime(0,0,0,0).addSecs(old_tbv * 4).toString("hh:mm:ss"))
					.arg(QTime(0,0,0,0).addSecs(tbv2 * 4).toString("hh:mm:ss")));
	}
	else
		++end_itr;

	ret_map.clear();
	foreach(int m_num, num_list)
	{
		auto itr = start_itr;
		QMap<WORD, WORD> tmp_arr, ret_arr;
		bool first = true;
		
		while(itr != end_itr)
		{
			int cur_bv_ind = 0;
			QList<int> cur_bv_list = itr->getBVList();
			auto cbk_inf = itr->getCBKInf();
			auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();
			if(first)
			{
				cbk_itr = cbk_inf.find(tbv1);
				cur_bv_ind = std::distance(cbk_inf.begin(), cbk_itr);
				first = false;
			}
			if(itr == end_itr - 1)
			{
				if(end_itr != frames_inf.end())
				{
					int ind = itr->getBVList().indexOf(tbv2);
					if(ind >= 0)
						end = cbk_inf.begin() + itr->getBVList().indexOf(tbv2) + 1;
				}
			}
			for(; cbk_itr != end; ++cbk_itr)
			{
				FrameInf::M_ARR_DATA  bv_inf = cbk_itr.value();

				if(!bv_inf.contains(m_num))
					continue;

				QMap<WORD, WORD> m_map = bv_inf.value(m_num);

				if(tmp_arr.isEmpty())
				{
					start_bv_rec = cur_bv_list.at(cur_bv_ind);
					tmp_arr = m_map;
				}
				else
				{
					for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
					{
						//если появились данные которые уже есть
						if(tmp_arr.contains(itr.key()))
						{
							//проверка что массив полностью собран
							if(tmp_arr.count() == (getArrayNeedMsgs(m_num) * 32))
							{
								ret_arr = tmp_arr;
								end_bv_rec = cur_bv_list.at(cur_bv_ind);
							}
							tmp_arr.clear();//данные старой порции удаляем
						}
			
						tmp_arr.insert(itr.key(), itr.value());
					}
				}
			}
			if(tmp_arr.count() >= (getArrayNeedMsgs(m_num) * 32))
			{
				ret_arr = tmp_arr;
				end_bv_rec = cur_bv_list.at(cur_bv_ind);
				tmp_arr.clear();
			}
			++itr;
			++cur_bv_ind;
		}
		if(!ret_arr.isEmpty())
		{
			QString ret_str = "";
			ret_str += QString("Массив М%1\n").arg(m_num + 1);
			int i = 0;
			for(auto itr(ret_arr.begin()), end(ret_arr.end()); itr != end; ++itr)
			{
				if((i > 0) && (i % 4))
					ret_str += "\t";

				QString tmp_str_val = QString("%1 ").arg(itr.value(), 4, 16, QChar('0'));
				ret_str += "0x" + tmp_str_val;
				if(++i == 32)
				{
					ret_str += "\n";
					i = 0;
				}
			}
			ret_str_list.push_back(ret_str);
			ret_map.insert(m_num, ret_arr);
		}
		if(end_bv_rec != -1)
		{
			QString tmp = "";
			if(start_bv_rec != end_bv_rec)
			{
				tmp = QString("%1 - %2")
				.arg(QTime(0,0,0,0).addSecs(start_bv_rec * 4).toString("hh:mm:ss"))
				.arg(QTime(0,0,0,0).addSecs(end_bv_rec* 4).toString("hh:mm:ss"));
			}
			else
				tmp = QTime(0,0,0,0).addSecs(start_bv_rec * 4).toString("hh:mm:ss");

			tbv.push_back(tmp);
		}
		else
			tbv.push_back("");
	}
	return true;
}


void ProcessFrameInf::getMArrayForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map)
{

	QMutexLocker lock(&mutex);
	auto itr = std::find_if(frames_inf.begin(), frames_inf.end(), \
							[tbv](const FrameInf& fi) {return fi.getBVList().contains(tbv);}
	
					);

	bool first = true;
	while(itr != frames_inf.end())
	{
		auto cbk_inf = itr->getCBKInf();
		auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();
		if(first)
		{
			cbk_itr = cbk_inf.find(tbv);
			first = false;
		}
		for(; cbk_itr != end; ++cbk_itr)
		{
			FrameInf::M_ARR_DATA& bv_inf = cbk_itr.value();

			if(!bv_inf.contains(m_num))
				continue;

			QMap<WORD, WORD> m_map = bv_inf.value(m_num);

			if(ret_map.isEmpty())
				ret_map = m_map;
			else
			{
				for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
				{
					if(ret_map.contains(itr.key()))
						return;
			
					ret_map.insert(itr.key(), itr.value());
				}
			}
		}
	}
}

BKOIInfDescriptor& ProcessFrameInf::getBKOIDesc()
{
	return bkoi_desc;
}

void ProcessFrameInf::getM23ForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map)
{

	QMutexLocker lock(&mutex);
	auto itr = frames_inf.begin();
	while(itr != frames_inf.end())
	{
		auto cbk_inf = itr->getCBKInf();
		auto cbk_itr = 	cbk_inf.begin(), end = cbk_inf.end();

		for(; cbk_itr != end; ++cbk_itr)
		{
			FrameInf::M_ARR_DATA  bv_inf = cbk_itr.value();

			if(!bv_inf.contains(m_num))
				continue;

			QMap<WORD, WORD> m_map = bv_inf.value(m_num);
			if(m_map.contains(2) && m_map.contains(3))
			{
				if(!ret_map.isEmpty())
					return;

				quint32 bv = ((quint32(m_map[3]) << 16) + m_map[2]);//в секундах, а не дискретах
				if((tbv * 4) == bv)
					ret_map = m_map;
			}
			else if(!ret_map.isEmpty())
			{
				for(auto itr(m_map.begin()), end(m_map.end()); itr != end; ++itr)
				{
					if(ret_map.contains(itr.key()))
						return;

					ret_map.insert(itr.key(), itr.value());
				}
			}
		}
	}
}

CtrlVchClass::CtrlVchClass(QObject* parent) : QObject(parent)
{
	header_str =	"\n*** ------------- *** КОНТРОЛЬ ЦИКЛОГРАММЫ ВЧ *** ------------- *** ";
	end_str =		"*** ------------- *** ----------------------- *** ------------- *** ";
}

bool CtrlVchClass::checkData(const VchEventData& vch_data, ProcessFrameInf& pfi, QString& ret_str)
{
	ret_str += header_str;

	bool tmp_res = true;
	const VchEventData::M_CI_ET& etalon = vch_data.getVCHData();

	FrameInf::M_ARR_DATA values;
	QStringList tbv;
	QStringList res_list;

	if(!pfi.getFullMArrayBeforeBV(vch_data.getStartBV(), vch_data.getStopBV(), etalon.keys(), values, tbv, res_list))
	{
		ret_str += "\nОшибка при сборе исходных данных.";
		tmp_res = false;
	}
	else
	{
		for(auto et_itr(etalon.begin()), et_end(etalon.end());  et_itr != et_end; ++et_itr)
		{
			int ind = et_itr.key();
			if(!values.contains(ind))
			{
				ret_str += QString("\nОтсутствет массив М%1").arg(ind + 1);
				tmp_res = false;
				continue;
			}
			MArray::ERR_TYPE err;
			QString compare_res = pfi.compareData(values.value(ind), et_itr.value(), ind, err);
			if(!compare_res.isEmpty())
			{
				ret_str += "\n" + compare_res;
				tmp_res = false;
				continue;
			}
			/*else
			{
				ret_str += QString*("\n" + "Контроль массива М%1 - успех");
			}*/
		}
	}
		
	ret_str += QString("\n==== Пункт %1 (%2) - %3\n%4")
						.arg(vch_data.getEvNum())
						.arg(vch_data.getDesc())
						.arg(tmp_res ? "УСПЕХ" : "ОШИБКА")
						.arg(end_str);
	return tmp_res;
}

void CtrlVchClass::ctrlData(ProcessFrameInf& pfi, int bv)
{
	
	QMutexLocker lock(&mtx);
	if(vch_ev_list.isEmpty())
		return;


	int first_bv = vch_ev_list.begin()->getStopBV();
	if(bv < first_bv)
		return;

	bool last_skip = false;

	///Если бортовое время ушло дальше пункта циклограммы
	VchEventData itr = vch_ev_list.takeFirst();
	while(bv > first_bv)
	{
		QString ret_str = header_str;
		ret_str += QString("==== Пункт %1 (%2) - ПРОПУЩЕН\nБортовое время %3(кол. дискрет %4) "\
							"превысило ожидаемое %5(кол. дискрет %6)\n%7")
							.arg(itr.getEvNum())
							.arg(itr.getDesc())
							.arg(QTime(0,0,0,0).addSecs(bv * 4).toString("hh:mm:ss"))
							.arg(bv)
							.arg(QTime(0,0,0,0).addSecs(first_bv * 4).toString("hh:mm:ss"))
							.arg(first_bv)
							.arg(end_str);
		
		steps_res.insert(itr.getEvNum(), 1);

		toProtocol(ret_str);
		if(!vch_ev_list.isEmpty())
		{
			itr = vch_ev_list.takeFirst();
			first_bv = itr.getStopBV();
		}
		else
		{
			last_skip = true;
			break;
		}
	}

	QString ret_str = "";
	if(!last_skip)
		steps_res.insert(itr.getEvNum(), !checkData(itr, pfi, ret_str));
	
	QList<int> vals = steps_res.values();
	int count_err = std::accumulate(vals.begin(), vals.end(),  0);

	if(vch_ev_list.isEmpty())
		ret_str += QString("\n\nКонтроль циклограммы %1 - завершен. %2НОРМА")
						.arg(name).arg(count_err ? "НЕ " : "");

	toProtocol(ret_str);
}


bool CtrlVchClass::readData(const QString& fname, const QVariantList& steps)
{
	QMutexLocker lock(&mtx);
	//для новой циклограммы очищаем список результатов и сбрасывается счетчик пунктов
	steps_res.clear();
	vch_ev_list.clear();
	
	ResourceLoader res_loader;
	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QFile file(fname);
	if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		toProtocol(QString("Ошибка открытия файла %1:\n%2").arg(file.fileName()).arg(file.errorString()));
		return false;
	}
	QString res_data_str = file.readAll();
	file.close();
			
	if (res_data_str.isEmpty())
		return false;

	int size = res_data_str.size();
	std::wstringstream dataStream;
	dataStream.write(res_data_str.toStdWString().c_str(), size);

	using namespace boost::property_tree;
	try
	{
		read_xml(dataStream, pt);
		auto doc = pt.get_child(L"document");

		BOOST_FOREACH(const wptree::value_type& par_inf, doc)
		{
			if(par_inf.first.compare(L"step"))
				continue;
			
			int step_num = par_inf.second.get<int>(L"<xmlattr>.num", -1);

			if(!steps.contains(step_num))
				continue;

			QString start_bv = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.start_bv", L""));
			QString stop_bv = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.stop_bv", L""));
			QString desc = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.desc", L""));

			VchEventData::M_CI_ET arr_data;

			BOOST_FOREACH(const wptree::value_type& mNode, par_inf.second)
			{
				if(mNode.first.compare(L"m"))
					continue;

				int m_num = mNode.second.get<int>(L"<xmlattr>.num", 0) - 1;
				QMap<int, QVariant> m_arr_data;

				BOOST_FOREACH(const wptree::value_type& valNode, mNode.second)
				{
					if(valNode.first.compare(L"etalon"))
						continue;

					int word_num = valNode.second.get<int>(L"<xmlattr>.word", 0) - 1;
					QString value = QString().fromStdWString(valNode.second.get<std::wstring>(L"<xmlattr>.value", L""));

					WordInf::TYPES et_type = WordInf::WORD_TYPE;
					int et_flags = 0;
					
					if(desc_map.contains(m_num))
					{
						et_type = desc_map.value(m_num).getWordType(word_num);

						if(et_type == WordInf::WORD_TYPE)
							et_flags =  desc_map.value(m_num).getWordFlags(word_num);
					}

					addEtValsByType(value, et_type, m_arr_data, word_num, et_flags);
				}

				arr_data.insert(m_num, m_arr_data);
			}

			unsigned short start_bv_word = QTime(0,0,0,0).secsTo(QTime::fromString(start_bv, "hh:mm:ss")) / 4;
			unsigned short stop_bv_word = QTime(0,0,0,0).secsTo(QTime::fromString(stop_bv, "hh:mm:ss")) / 4;

			vch_ev_list.push_back(VchEventData(arr_data, start_bv_word, stop_bv_word, step_num,  
									QString("БВ(%1-%2) %3").arg(start_bv).arg(stop_bv).arg(desc)));
		}
		return true;
	}
	catch(const std::exception& ex)
	{
		toProtocol(ex.what());
		return false;
	}
	return true;
}

void CtrlVchClass::stopCheck()
{	
	QMutexLocker lock(&mtx);

	if(vch_ev_list.isEmpty())
		toProtocol(QString("Контроль циклограммы %1 - УЖЕ завершен.").arg(name));
	else
	{
		vch_ev_list.clear();
		QList<int> vals = steps_res.values();
		int count_err = std::accumulate(vals.begin(), vals.end(),  0);
		toProtocol(QString("Контроль циклограммы %1 - прерван. \nТекущий результат проверки %2НОРМА")
						.arg(name).arg(count_err ? "НЕ " : ""));
	}		
}

int CtrlVchClass::stepsErrorCount(const QVariantList& steps)
{
	QMutexLocker lock(&mtx);

	if(steps_res.isEmpty())
	{
		toProtocol("Результаты проверки циклограммы отсутствуют. Возможно оператор ЦИКЛОГРАММА_ВЧ_КОНТРОЛЬ не запускался");
		return false;
	}

	int res = 0;

	foreach(const QVariant& step, steps)
	{
		int ind = step.toInt();
		if(!steps_res.contains(ind))
		{
			toProtocol(QString("Результат проверки пункта %1 отсутствует.").arg(ind));
			++res;
		}
		else
			res += steps_res.value(ind);
	}

	return res;
}

void CtrlVchClass::addEtValsByTypeOnlyWords(const QString& val, WordInf::TYPES type, 
						QMap<WORD, WORD>& m_arr_data, int arr_ind, int flags)
{
	/*{DOUBLE_WORD = 1, SHIFT_WORDS= 2, IND=4};
	enum TYPES {DOUBLE_TYPE = 0, FLOAT_TYPE, WORD_TYPE, UTC_TYPE, };)*/
	QMap<WORD, WORD> ret_vals;
	switch(type)
	{
		case WordInf::FLOAT_TYPE :
		case WordInf::DOUBLE_TYPE :
		{
			bool is_f = (type == WordInf::FLOAT_TYPE);
			unsigned short* s = &(is_f  ? WordInf::convert_ints<float>(val.toFloat()).s[0]
										: WordInf::convert_ints<double>(val.toDouble()).s[0]);
			int len = is_f ? 2 : 4;

			for(int i = 0; i < len; ++i)
				m_arr_data.insert(arr_ind + i, s[i]);
		}
		break;
		case WordInf::UTC_TYPE :
		{
			BU_Data::BUDate tmp(QDateTime::fromString(val, "yyyy.MM.dd hh:mm:ss"));
			m_arr_data.insert(arr_ind, tmp.word0());
			m_arr_data.insert(arr_ind + 1, tmp.word1());
		}
		break;
		case WordInf::BV_TYPE :
		{
			unsigned short bv = QTime(0,0,0,0).secsTo(QTime::fromString(val, "hh:mm:ss")) / 4;
			m_arr_data.insert(arr_ind, bv);
		}
		break;
		case WordInf::WORD_TYPE:
		default :
		{
			int base = (QRegExp("^(0x){0,1}[0-9a-fA-F]+$").exactMatch(val)) ? 16 : 10;
			
			quint32 u_val = val.toUInt(0, base);
			if(flags & WordInf::SHIFT_WORDS)
				u_val = (u_val >> 16) | (u_val << 16);

			if(flags & WordInf::DOUBLE_WORD)
				m_arr_data.insert(arr_ind++, u_val >> 16);

			m_arr_data.insert(arr_ind, quint16(u_val));
		}
	};
}


void CtrlVchClass::addEtValsByType(const QString& val, WordInf::TYPES type, 
						QMap<int, QVariant>& m_arr_data, int arr_ind, int flags)
{
	QMap<WORD, WORD> ret_vals;
	switch(type)
	{
		case WordInf::FLOAT_TYPE :
		case WordInf::DOUBLE_TYPE :
		{
			bool is_f = (type == WordInf::FLOAT_TYPE);
			m_arr_data.insert(arr_ind, is_f ? val.toFloat() : val.toDouble());
		}
		break;
		case WordInf::UTC_TYPE :
		case WordInf::BV_TYPE : 
			m_arr_data.insert(arr_ind, val);	
		break;
		case WordInf::WORD_TYPE:
		default :
		{
			QString tmp = val.trimmed();
			int base = (tmp.contains(QRegExp("[(0x)A-F, a-f]"))) ? 16 : 10;		
			tmp.remove("0x");
			quint32 u_val = tmp.toUInt(0, base);
			m_arr_data.insert(arr_ind, u_val);
		}
	};
}


void ReadFramesThread::run()
{
	while(working)
	{
		Sleep(wait_time);
		QMutexLocker lock(&mtx);
		QString fname = files.takeFirst();
		working = !files.isEmpty();
		QFile file(QString("%1/%2").arg(dir_path).arg(fname));
		if(!file.open(QIODevice::ReadOnly))
		{
			emit toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}
		if(file.size() > 0xA00000)
			toProtocol("Размер файла превышает допустимые 10 МБайт");

		if(((file.size() == 0x2500) && (mode != "ВТФ")) 
			|| ((file.size() == 0x72A700) && (mode != "ПИ15"))
			||((file.size() == 0x0EE8) && (mode != "ПИ8")))
		{
			emit toProtocol(QString("Размер файла %1 не соответствует режиму").arg(file.fileName()));
		}
		QByteArray ba = file.readAll();
		file.close();

		if(ba.isEmpty())
			emit toProtocol(QString("Ошибка: открытия файла %1").arg(file.fileName()));

		if(pfi)
		{
			emit infToFile(pfi->fetchInf(ba, false, false));
			emit infToFile(QString("Прочитан файл %1").arg(file.fileName()));
		}
		else
			toProtocol(QString("Ошибка: не задан обработчик кадровой информации!\n" \
						"Обработка кадра %1 невозможна.").arg(file.fileName()));
	}
}
