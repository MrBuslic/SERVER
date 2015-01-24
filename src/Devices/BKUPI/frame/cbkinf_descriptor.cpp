#include "cbkinf_descriptor.h"


QString FrameInf::checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez)
{
	int cur_CHBN = 0;
	for(int j = par_rez[14] - 1, end = par_rez[14] + par_rez[15] - 1; j < end; ++j)
	{
		BYTE val = receive_inf[j * par_rez[1] + par_rez[16] - 1];
		cur_CHBN += 8 - std::bitset<8>(val).count();
		kfk.push_back(val);
	}
	return QString("\nКонтроль КФК: число бит несравнения %1").arg(cur_CHBN);
}

QString FrameInf::checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez)
{
	BYTE val1 = receive_inf[(par_rez[0] - 1) * par_rez[1]];
	BYTE val2 = receive_inf[(par_rez[0] - 1) * par_rez[1] + 1];
	dtk = (WORD(val1) << 8) | val2;
	if(dtk != 0x0FF0)
		return QString("\nКонтроль ДТК: НЕ НОРМА первый байт 0x%2 второй байт 0x%3")
								.arg(val1, 2, 16, QChar('0')).arg(val2, 2, 16, QChar('0')).toStdString().c_str();
	else
		return "\nКонтроль ДТК: НОРМА";
}
QString FrameInf::fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, bool imit_inf)
{
	int bytes_in_str = par_rez[1], str_count = par_rez[0]; 
	QString ret_str = "";

	ret_str += checkDTK(receive_inf, par_rez);
	ret_str += checkKFK(receive_inf, par_rez);

	firstStr.resize(bytes_in_str);
	std::copy(receive_inf.begin(), receive_inf.begin() + bytes_in_str, firstStr.begin());
		
	secondStr.resize(bytes_in_str);
	std::copy(receive_inf.begin() + bytes_in_str, receive_inf.begin() + bytes_in_str * 2, secondStr.begin());

	ret_str += fetchDataAndFindKvit(receive_inf, par_rez);
	ret_str += fetchDataSCHBK(receive_inf, par_rez, is_pi15);
	
	/*for(int j = par_rez[2] - 1; j < par_rez[2] + par_rez[3] - 1; ++j)
		for(int k = par_rez[4] - 1, end = par_rez[5] + par_rez[4] - 1; k < end; ++k)
			sp.push_back(receive_inf[bytes_in_str * j + k]);*/

	if(imit_inf)
	{
		for(int j = par_rez[6] - 1, end_j = par_rez[6] + par_rez[7] - 1; (j < end_j); ++j)
		{
			int start = par_rez[8] - 1;
			int ind = (j * (bytes_in_str)) + start;

			for(int k = ind, end_k = ind + 64; k < end_k; ++k)
			{
				WORD word = (WORD(receive_inf[bytes_in_str * j + k]) << 8) | BYTE(receive_inf[bytes_in_str * j + k]);
				cbk_imit_inf.push_back(word);
			}
		}
			
	}
	is_empty = false;
	return ret_str;
}

int FrameInf::getFindKvit()
{
	return find_kvits;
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

QString FrameInf::fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, 
	bool is_pi15)
{
	QVector<quint8> one_vals_vect;
	one_vals_vect << 0xF0 << 0xE0 << 0xD0 << 0xB0 << 0x70 << 0xF1 << 0xF2 << 0xF4 << 0xF8;
	QVector<quint8> zero_vals_vect;
	zero_vals_vect << 0x0F << 0x0E << 0x0D << 0x0B << 0x07 << 0x1F << 0x2F << 0x4F << 0x8F;

	QVector<quint8> find_zero_vect;
	find_zero_vect << 0x00 << 0x01 << 0x02 << 0x04 << 0x08
				  << 0x10 << 0x20 << 0x40 << 0x80;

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
	auto data_itr = std::find_if(schbk_arr.begin(), schbk_arr.end(), 
									[&find_zero_vect](const BYTE& val)
										{return !find_zero_vect.contains(quint8(val));}
								);

	if(data_itr == schbk_arr.end())
		return "\nНе найдено начало СЧБК.";

	int len = -1;
	for(auto itr = data_itr; itr != schbk_arr.end(); ++itr)
	{
		BYTE val = *itr;
		BYTE val2 = *(++itr);
		if(((len+=2) == 32) && val && val2)
			return "\nПревышение допустимой длины СЧБК.";

		bool res1 = !one_vals_vect.contains(val) && !zero_vals_vect.contains(val);
		bool res2 = !one_vals_vect.contains(val2) && !zero_vals_vect.contains(val2);
		if(res1 || res2)
		{
			schbk = 0;
			return QString("\nОшибка символа СЧБК. Получен %1. Требуется 0x0f или 0xf0")
						.arg(res1 ? val : val2);
		}

		schbk = (schbk << 1) + one_vals_vect.contains(val2);
		schbk = (schbk << 1) + one_vals_vect.contains(val);

		if(len == 31)
			break;
	}
	schbk_len = len;

	return QString("\nНайдено СЧБК: 0x%1").arg(schbk, 8, 16, QChar('0'));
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
	
QString ProcessFrameInf::getINFCBK(const QByteArray& frame_data, QVector<QByteArray>& cbk_inf_arr, bool& not_full)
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
						throw QString("Ошибка : нулевая информация ЦБК в более чем одной строке(допустимо только в ПИ15)");*/

					is_null = true;
					cbk_frame_inf.clear();
				}
				else if(find_zero || pi8)
				{
					int tmp_ind = cbk_frame_inf.size();
					cbk_frame_inf.resize(tmp_ind + 64);
					std::copy(frame_data.begin() + byte_ind, frame_data.begin() + byte_ind + 64, cbk_frame_inf.begin() + tmp_ind);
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
						std::copy(frame_data.begin() + byte_ind, frame_data.begin() + byte_ind + 64, cbk_frame_inf.begin() + tmp_ind);
					}
				}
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
void ProcessFrameInf::sortCBKInfToArrays(const QByteArray& cbk_arr_list, QMap<int, QMap<WORD, WORD>* >* frame_data, int block_count, QString& err_str)
{
	try
	{
		int M1_count = 0;
		prev_bv = -1;
		for(auto arr_itr(cbk_arr_list.begin()), arr_end(cbk_arr_list.end()); arr_itr != arr_end; ++arr_itr)
		{
			BYTE first = *arr_itr;
			BYTE second = *(++arr_itr);
			WORD cur_word = second | (WORD(first) << 8);//first  | (WORD(second) << 8);

			if(cur_word && m_id_arr.contains(cur_word))
			{
				QPair<int, int> msg_info = m_id_arr.value(cur_word);

				int m_ind = msg_info.first, msg_num = msg_info.second - 1;

				QMap<WORD, WORD>* M_data = frame_data->contains(m_ind) ? frame_data->value(m_ind) : new QMap<WORD, WORD>();

				if((m_ind == M1) && (msg_num == 0))//текущее бортовое время из массива М1
				{
					++M1_count;
					BYTE bv_first = *(arr_itr + 1);
					BYTE bv_second = *(arr_itr + 2);
					int tbv = bv_second | (WORD(bv_first) << 8);
					/*if(M1_count > 1 && block_count)
					{
						//err_str += "\nОшибка: недопустимо более 1 массива спец информации в одной порции информации ЦБК";
						break;
					}
					if(prev_bv == tbv)
					{
						//err_str += "\nОшибка: недопустимо одинаковое ТБВ в разных порциях инф";
						break;
					}*/
					
					if(!frame_data->isEmpty() && (block_count == 1))
					{
						sort_cbk_array_data.contains(prev_bv) ? mergeCBKInfMaps(sort_cbk_array_data.value(prev_bv), frame_data, err_str) : sort_cbk_array_data.insert(prev_bv, frame_data);
						frame_data = new M_ARR_DATA;
						err_str += "\nОшибка: нет пустой строки между порциями информации(режим ПИ8, ВТФ)";
					}
					if((prev_bv != -1) && (prev_bv != tbv) &&  ((prev_bv + 1) != tbv))
						continue;

					prev_bv = tbv;
					QTime time = QTime(0,0,0,0).addSecs(prev_bv * 4);
					err_str += "\nБлок информации ЦБК";
					err_str += QString("\nБортовое время: %1 (0x%2).").arg(time.toString("hh:mm:ss")).arg(prev_bv, 4, 16, QChar('0'));
				}
				if(prev_bv == -1)
					continue;

				int ind = ((first == 2) || (first == 3)) ? (M_data->end() - 1).key() : msg_num * 32;
					
				M_data->insert(ind, cur_word);
				for(int j = 0; j < 31; ++j)//первые 2 байта индентификатор
				{
					BYTE data_first = *(++arr_itr);
					BYTE data_second = *(++arr_itr);
					M_data->insert(++ind, WORD(data_second | (WORD(data_first) << 8)));
				}
				frame_data->insert(m_ind, M_data);
			}
			else
			{
				//arr_itr += 62;//31 слово пропускаем
				//if(cur_word != 0)
				//{
				//	int i = 0;
				//	while((i < 62) && (arr_itr != arr_end))
				//	{
				//		++arr_itr;
				//		++i;
				//	}
				//	//err_str += QString("\nОшибка: неизвестный индентификатор 0x%1").arg(cur_word, 4, 16, QChar('0'));
				//	arr_itr += 62;//31 слово пропускаем
				//}
			}
		}
		if(!frame_data->isEmpty())
		{
			err_str += "\nМассивы блока данных: ";
			for(auto itr(frame_data->begin()), end(frame_data->end()); itr != end; ++itr)
			{
				int ind = itr.key();
				auto tmp_msgs = itr.value();
				int need_msgs = getArrayNeedMsgs(ind);
				QString m_arr_str = "";
				if(!tmp_msgs->isEmpty())
				{
					QList<WORD> keys = tmp_msgs->keys();
					int n = keys.count() / 32;
					if((ind == M2) || (ind == M3))
						m_arr_str += QString("(принято %1 сообщ.)").arg(n);
					else
					{
						if(n != need_msgs)
						{
							m_arr_str += "(отсутствуют ";
							for(int i = 0; i < need_msgs; ++i)
							{
								if(!keys.contains(i * 32))
									m_arr_str += QString("%1,").arg(i + 1);

							}
							m_arr_str.chop(1);
							m_arr_str += " сообщ.)";
						}
					}
				}
				err_str += QString("М%1%2 ").arg(itr.key() + 1).arg(m_arr_str);
			}
		}
		if(prev_bv >= 0)
			sort_cbk_array_data.contains(prev_bv) ? mergeCBKInfMaps(sort_cbk_array_data.value(prev_bv), frame_data, err_str) : sort_cbk_array_data.insert(prev_bv, frame_data);
	}
	catch(std::exception& e)
	{
		QString hh = e.what();
		hh = "";
	}
	catch (...)
	{
		int ss = 10;
	}
}
QString ProcessFrameInf::compareData(QMap<WORD, WORD>* m_map, QMap<int, QVariant>* et_map, int M_num, MArray::ERR_TYPE& err_type) const
{
	MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] : MArray("", "Отсутствует описание"); 
	QString ret_str = m_arr_desc.compare(m_map, et_map, err_type);
	return ret_str.isEmpty() ? "" : ret_str = QString("Массив M%1(%2)").arg(M_num + 1).arg(m_arr_desc.getDesc()) + ret_str;
}

QString ProcessFrameInf::compareData(QMap<WORD, WORD>* m_map, QMap<WORD, WORD>* et_map, int M_num, MArray::ERR_TYPE& err_type) const
{
	MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] : MArray("", "Отсутствует описание"); 

	QMap<int, QVariant> tmp_et_map;
	for(auto itr(et_map->begin()), end(et_map->end()); itr != end; ++itr)
		tmp_et_map.insert(itr.key(), QVariant(itr.value()));

	QString ret_str = m_arr_desc.compare(m_map, &tmp_et_map, err_type, true);

	return ret_str.isEmpty() ? "" : ret_str = QString("Массив M%1(%2)").arg(M_num + 1).arg(m_arr_desc.getDesc()) + ret_str;
}

void ProcessFrameInf::clearData()
{
	try
	{
		frames_inf.clear();
		not_full = false;
		prev_bv = 0;
		for(auto itr(sort_cbk_array_data.begin()), end(sort_cbk_array_data.end()); itr != end; ++itr)
		{
			for(auto i_itr(itr.value()->begin()), i_end(itr.value()->end()); i_itr != i_end; ++i_itr)
				delete i_itr.value();

			delete itr.value();
		}
		sort_cbk_array_data.clear();
	}
	catch (...)
	{
		int ss = 10;
	}
}

const ProcessFrameInf::CBK_DATA_M& ProcessFrameInf::getSortCBKData() const
{
	return sort_cbk_array_data;
}

QString ProcessFrameInf::fetchAnotherData(const QByteArray& receive_inf, FrameInf& fi, bool imit_inf)
{
	QString ret_str = fi.fetchAndCheck(receive_inf, par_rez, (cur_mode == "ПИ15"), imit_inf);
	frames_inf.push_back(fi);
	return ret_str;
}
const QList<FrameInf>& ProcessFrameInf::getReceiveData()
{
	return frames_inf;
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
void ProcessFrameInf::mergeCBKInfMaps(QMap<int, QMap<WORD, WORD>* >* main_map, const QMap<int, QMap<WORD, WORD>* >* add_map, QString& err_str)
{
	int max_err = 5, i = -1;
	for(auto itr(add_map->begin()), end(add_map->end()); itr != end; ++itr)
	{
		int ind = itr.key();
		if(main_map->contains(ind))
		{
			QMap<WORD, WORD>* tmp_map = main_map->value(ind);

			for(auto m_itr(itr.value()->begin()), m_end(itr.value()->end()); m_itr != m_end; ++m_itr)
			{
				/*if(i == max_err)
					err_str += QString("\nДостигнуто максимальное количество ошибок!");

				if(tmp_map->contains(m_itr.key()) && (++i < max_err))
					err_str += QString("\nОшибка слово №%1 уже присутствует в массиве %2").arg(m_itr.key()).arg(ind);
				else*/
				//if(!tmp_map->contains(m_itr.key()))
				tmp_map->insert(m_itr.key(), m_itr.value());
			}
			main_map->insert(ind, tmp_map);
			//delete itr.value();
		}
		else
			main_map->insert(ind, itr.value());
	}
}

QString ProcessFrameInf::fetchCBKInf(const QByteArray& receive_inf)
{
	QString ret_str = "";
	QVector<QByteArray> cbk_inf_arr;
	QString err = getINFCBK(receive_inf, cbk_inf_arr, not_full);
	if(!err.isEmpty())
		return "\n" + err;
	else
	{
		int cbk_inf_blocks_in_frame = cbk_inf_arr.count();
		/*if(cbk_inf_blocks_in_frame > 2)
			ret_str += QString("\nОшибка: количество блоков с информацией ЦБК превышает максимально допустимое количество - 2, полученное - %1").arg(cbk_inf_arr.count());
			*/
		for(auto itr(cbk_inf_arr.begin()), end(cbk_inf_arr.end()); itr != end; ++itr)
		{
			ProcessFrameInf::M_ARR_DATA* frame_data = (not_full && !sort_cbk_array_data.isEmpty()) 
															? sort_cbk_array_data.value(prev_bv) 
															: new M_ARR_DATA;
			sortCBKInfToArrays(*itr, frame_data, cbk_inf_blocks_in_frame, ret_str);
		}
		cbk_inf_arr.clear();
	}
	return ret_str;
}

void ProcessFrameInf::getMArrayForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map) const
{
	auto cbk_inf = sort_cbk_array_data;
	ret_map.clear();
	auto itr = cbk_inf.find(tbv), end(cbk_inf.end());
	if(itr == end)
		return;

	for(; itr != end; ++itr)
	{
		M_ARR_DATA*  bv_inf = itr.value();
		if(!bv_inf->contains(m_num))
			break;

		QMap<WORD, WORD>* m_map = bv_inf->value(m_num);

		if(ret_map.isEmpty())
			ret_map = *m_map;
		else
		{
			for(auto itr(m_map->begin()), end(m_map->end()); itr != end; ++itr)
			{
				if(ret_map.contains(itr.key()))
					return;

				ret_map.insert(itr.key(), itr.value());
			}
		}
	}
	
}

BKOIInfDescriptor& ProcessFrameInf::getBKOIDesc()
{
	return bkoi_desc;
}