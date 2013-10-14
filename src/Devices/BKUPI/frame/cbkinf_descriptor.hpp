#ifndef CBKINF_DESCRIPTOR_HPP
#define CBKINF_DESCRIPTOR_HPP

#include "frame_inf_xmlparser.hpp"

struct ProcessFrameInfModeParams
{
public:
	ProcessFrameInfModeParams(int start_str = 0, int end_str = 0, int byte_num = 0, int bytes_in_str = 0) 
		: startStr(start_str), endStr(end_str), byteNum(byte_num), bytesInStr(bytes_in_str)
	{}
	int startStr;
	int endStr;
	int byteNum;
	int bytesInStr;
};

class ProcessFrameInf
{
public:
	ProcessFrameInf()
	{
		/*mode_params_map.insert("ПИ15", ModeParams(2, 3135, 5, 2396));
		mode_params_map.insert("ПИ8", ModeParams(2, 4, 4, 636));
		mode_params_map.insert("ВТФ", ModeParams(2, 14, 5, 592));*/
		modes << "ПИ8" << "ПИ15" << "ВТФ" << "ПИ8_БРТК";
	}
	~ProcessFrameInf()
	{
		clearSortArray();
	}
	typedef QMap<int, QMap<int, QMap<WORD, WORD>* >* > CBK_DATA_M;//бортовое время, номер массива, номер слова, слово
	enum M_Arrays {M1 = 0, M2, M3, M4, M5, M6, M7, M8, M9, M10, M11, M12, M13, M14, M15, M16, M17, M18, M19, M20, M21, M22, M23, M24, M25, M26, M27, M28};
	QString setModeParams(QString mode, ProcessFrameInfModeParams params)
	{
		if(modes.contains(mode))
			mode_params_map.insert(mode, params);
		else
			QString("Ошибка: неизвестный режим %1").arg(mode);

		return "";
	}
	QString setMode(QString mode)
	{
		m_id_arr.clear();
		mca_desc_map.clear();
		
		if(!modes.contains(mode))
				return QString("Ошибка: неизвестный режим %1").arg(mode);
	
		if(!mode_params_map.contains(mode))
			return QString("Ошибка: отсутствуют параметры для режима %1").arg(mode);

		cur_pars = mode_params_map[mode];

		CBK_INF_XMLParser xml_parser;
		QString err_str = "";
		mca_desc_map = xml_parser.getFrameDescription(mode, err_str);
		m_id_arr = xml_parser.getIDMap();

		return err_str;
	}
	QVector<QVector<WORD> > getINFCBK(const QVector<QVector<WORD> >& receive_frames, QString cur_mode, QStringList& msg)
	{
		QVector<QVector<WORD> > cbk_inf_list;
		try
		{
			QVector<WORD> cbk_frame_inf;
			
			bool find_zero = false, is_null = false;
			QList<int> cur_mode_params = QList<int>() << 2 << 3135 << 5 << 2396;
			if((cur_mode == "ПИ15") || (cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"))
			{
				QVector<BYTE> cbk_byte_inf;
				int byte_ind = (cur_pars.byteNum - 1 + (cur_pars.startStr - 1) * cur_pars.bytesInStr);
				int calc_start_sd = byte_ind/2;
				bool flag = ((byte_ind % 2) != 0), find_zero = false, pi8 = ((cur_mode == "ПИ8") || (cur_mode == "ПИ8_БРТК"));

				for(int i = 0, end = receive_frames.count(); i < end; ++i)
				{
					QVector<WORD> frame_data = receive_frames[i];
				
					int start_sd = calc_start_sd;
					for(int j = cur_pars.startStr - 1, end_j = cur_pars.startStr + cur_pars.endStr - 1; j < end_j; ++j)
					{	
						//WORD hh = (WORD(BYTE(frame_data[start_sd])) << 8) | BYTE(frame_data[start_sd + 1] >> 8);
						if(!(BYTE(frame_data[start_sd]) | BYTE(frame_data[start_sd + 1] >>8)))
						{
							find_zero = true;
							if(!cbk_frame_inf.isEmpty())
								cbk_inf_list.push_back(cbk_frame_inf);

							if(pi8 && is_null)
								throw std::logic_error("Нулевая информация ЦБК в более чем одной строке");
							
							is_null = true;
							cbk_frame_inf.clear();
						}
						else if(find_zero)
						{
							if(flag)
							{
								QVector<WORD> need_arr = removeBoundaryBytes(frame_data, start_sd, start_sd + 33);//сдвигаем массив на байт, откидывая лишние
								std::copy(need_arr.begin(), need_arr.end(), std::back_inserter(cbk_frame_inf));
							}
							else
								std::copy(frame_data.begin() + start_sd, frame_data.begin() + start_sd + 32, std::back_inserter(cbk_frame_inf));
						}

						start_sd += cur_pars.bytesInStr/2;
					}
				}
				if(!find_zero)
					throw QString("Не найдено строк без информации ЦБК.");
			}
			if(cur_mode == "ВТФ")
			{
				for(auto itr(receive_frames.begin()), end(receive_frames.end()); itr != end; ++itr)
				{
					QVector<WORD> frame_data = *itr;
					
					for(int j = cur_pars.startStr - 1, end_j = cur_pars.startStr + cur_pars.endStr - 1; j < end_j; ++j)
						for(int k = 0; k < 8; ++k)			
						{
							int byte_ind = (cur_pars.byteNum -1 + j * cur_pars.bytesInStr + 2 + k * 74);
							int start_sd = byte_ind/2;

							if(!(BYTE(frame_data[start_sd]) | BYTE(frame_data[start_sd + 1] >>8)))
							{
								find_zero = true;
								if(!cbk_frame_inf.isEmpty())
									cbk_inf_list.push_back(cbk_frame_inf);

								if(is_null)
									throw std::logic_error("Нулевая информация ЦБК в более чем одной строке");
							
								is_null = true;
								cbk_frame_inf.clear();
							}
							else if(find_zero)
							{
								if(byte_ind % 2)
								{
									QVector<WORD> need_arr = removeBoundaryBytes(frame_data, start_sd, start_sd + 33);//сдвигаем массив на байт, откидывая лишние
									std::copy(need_arr.begin(), need_arr.end(), std::back_inserter(cbk_frame_inf));
								}
								else
									std::copy(frame_data.begin() + start_sd, frame_data.begin() + start_sd + 32, std::back_inserter(cbk_frame_inf));
							}

						}
				}
			}
			if(!find_zero)
					throw QString("Не найдено строк без информации ЦБК.");

			if(!cbk_frame_inf.isEmpty())//если в последнем кадре информация ЦБК не закончилась, соберем и её
				cbk_inf_list.push_back(cbk_frame_inf);
		}
		catch(QString str)
		{
			msg.push_back(str);
		}
		return cbk_inf_list;
	}
	CBK_DATA_M sortCBKInfToArrays(const QVector<QVector<WORD> >& cbk_arr_list)
	{
		CBK_DATA_M ret_data;
		int tbv = 0;

		foreach(QVector<WORD> arr, cbk_arr_list)
		{
			QMap<int, QMap<WORD, WORD>* >* frame_data = new QMap<int, QMap<WORD, WORD>* >();
			for(auto arr_itr(arr.begin()), arr_end(arr.end()); arr_itr != arr_end; ++arr_itr)
			{
				WORD cur_word = *arr_itr;

				if(cur_word && m_id_arr.contains(cur_word))
				{
					QPair<int, int> msg_info = m_id_arr.value(cur_word);

					int m_ind = msg_info.first, msg_num = msg_info.second - 1;

					QMap<WORD, WORD>* M_data = frame_data->contains(m_ind) ? frame_data->value(m_ind) : new QMap<WORD, WORD>();

					if((m_ind == M1) && (msg_num == 0))//текущее бортовое время из массива М1
						tbv = *(arr_itr + 1);

					int ind = ((m_ind == M2) || (m_ind == M3)) ? (M_data->end() - 1).key() : msg_num * 32;
					
					M_data->insert(ind, cur_word);
					for(int j = 0; j < 31; ++j)
						M_data->insert(++ind,*(++arr_itr));

					frame_data->insert(m_ind, M_data);
				}
			}
			ret_data.contains(tbv) ? mergeCBKInfMaps(ret_data.value(tbv), frame_data) : ret_data.insert(tbv, frame_data);
		}
		return ret_data;
	}
	QVector<WORD> removeBoundaryBytes(QVector<WORD>& word_arr, int st_ind, int end_ind)
	{
		QVector<WORD> out_arr;

		BYTE first_part = BYTE(*(word_arr.begin() + st_ind));
		for(auto itr = word_arr.begin() + st_ind + 1, end = word_arr.begin() + end_ind; itr != end; ++itr)
		{
			out_arr << (WORD(first_part << 8) | BYTE(WORD(*itr) >> 8));
			first_part = BYTE(*itr);
		}
		return out_arr;
	}
	QString compareData(QMap<WORD, WORD>* m_map, QMap<WORD, WORD>* et_map, int M_num)
	{
		MArray m_arr_desc  = mca_desc_map.contains(M_num) ? mca_desc_map[M_num] : MArray("", "Отсутствует описание"); 

		QString ret_str = m_arr_desc.compare(m_map, et_map);

		return ret_str.isEmpty() ? "" : ret_str = QString("Массив M%1(%2)").arg(M_num + 1).arg(m_arr_desc.getDesc()) + ret_str;
	}
	void clearSortArray()
	{
		for(auto itr(sort_cbk_array_data.begin()), end(sort_cbk_array_data.end()); itr != end; ++itr)
		{
			for(auto i_itr(itr.value()->begin()), i_end(itr.value()->end()); i_itr != i_end; ++i_itr)
				delete i_itr.value();
			
			delete itr.value();
		}
	}
	void saveCBKData(CBK_DATA_M cbk_array_data)
	{
		sort_cbk_array_data = cbk_array_data;
	}
	const CBK_DATA_M& getSortCBKData()
	{
		return sort_cbk_array_data;
	}
private:
	void mergeCBKInfMaps(QMap<int, QMap<WORD, WORD>* >* main_map, const QMap<int, QMap<WORD, WORD>* >* add_map)
	{
		for(auto itr(add_map->begin()), end(add_map->end()); itr != end; ++itr)
		{
			int ind = itr.key();
			if(main_map->contains(ind))
			{
				QMap<WORD, WORD>* tmp_map = main_map->value(ind);

				for(auto m_itr(itr.value()->begin()), m_end(itr.value()->end()); m_itr != m_end; ++m_itr)
					tmp_map->insert(m_itr.key(), m_itr.value());

				main_map->insert(ind, tmp_map);
			}
			else
				main_map->insert(ind, itr.value());
		}
	}
	CBK_DATA_M sort_cbk_array_data;
	QMap<QString, ProcessFrameInfModeParams> mode_params_map;
	ProcessFrameInfModeParams cur_pars;
	MCA_DESC_MAP mca_desc_map;
	QMap<int, QPair<int, int> > m_id_arr;//Массив связи номера массива М с типом индентификатора(ИД/ИДП) и номером слова;
	QStringList modes;
};
#endif