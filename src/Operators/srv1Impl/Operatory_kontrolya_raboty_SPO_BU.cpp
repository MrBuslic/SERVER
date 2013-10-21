#include "Application.h"

//class ProcessMCHI
//{
//public:
//	ProcessMCHI(){};
//private:
//	QString compareMCHI(QVariantList et_list)
//	{
//		QString ret_str = "";
//
//		QMap<QString, double> file_data;
//
//		for(QVariantList::iterator itr(et_list.begin()), end(et_list.end()); itr != end; ++itr)
//		{
//			QVariantList et_one_val = itr->toList();
//			if(et_one_val.count() < 3)
//			{
//				ret_str+= QString("Ошибка во входных данных: элемент №%1 массива эталонов неправильной длинны %2 вместо 3").arg(std::distance(et_list.begin(), itr)).arg(et_one_val.count());
//				continue;
//			}
//			int et_ind = et_one_val[0].toInt();
//			double et = et_one_val[1].toDouble();
//			double et_err = et_one_val[2].toDouble();
//
//			if((et_ind < 0) && (et_ind >= desc_word_list.count()))
//			{
//				ret_str+= QString("Ошибка: нет описания параметра №1").arg(et_ind);
//				continue;
//			}
//			boost::tuple<WORD, WORD, WORD, WORD, QString, double> desc_data = desc_word_list[et_ind];
//			
//			QString param_name = desc_data.get<4>();
//			WORD sd_num = desc_data.get<0>(), sd_count = desc_data.get<1>();
//				
//			if(sd_count)
//			{
//				unsigned long long tmp = 0;
//
//				if(cbk_data.count() >= (sd_num + sd_count))
//					ret_str += QString("Ошибка число слов параметра %1 вышло за границу массива слов информации ЦБК(кол-во. слов %1, последний индекс параметра %2")
//										.arg(param_name).arg(cbk_data.count()).arg(sd_num + sd_count);
//				else
//					for(int i = 0; i < sd_count; ++i)
//						tmp = (tmp | cbk_data[sd_num + i]) << 16;
//
//				double err = desc_data.get<5>();
//				if(err)
//				{
//					double cbk_val = double(tmp);
//					if(((cbk_val - err) <= et) && (et >= (cbk_val + err)))
//						ret_str += QString("Ошибка значение параметра %1 вышло за допуск: действ. знач. %2; эталон %3; погрешность %4")
//										.arg(param_name).arg(cbk_val, 0, 'E', 3).arg(et, 0, 'E', 3).arg(err, 0, 'E', 3);
//				}
//				else
//				{
//					unsigned long long et_ull = unsigned long long(et);
//					if(tmp != et_ull)
//						ret_str += QString("Ошибка значение параметра %1 вышло за допуск: действ. знач. 0x%2; эталон 0x%3").arg(param_name).arg(tmp, 0, 16).arg(et_ull, 0, 16);
//				}
//			}
//			else
//			{
//				WORD bit_num = desc_data.get<2>(), bit_count = desc_data.get<3>();
//
//				WORD cbk_word = cbk_data[sd_num], max_val = bit_num + bit_count;
//				if(max_val > 16)
//					ret_str += QString("Ошибка: параметр %1 - выход за пределы слова (номер бита %1 количество бит под значение %2)").arg(param_name).arg(bit_num).arg(bit_count);
//				else
//				{
//					cbk_word = cbk_word <<  (16 - max_val);
//					cbk_word = cbk_word >> (16 - max_val + bit_num);
//						
//					if(cbk_word != et)
//						ret_str += QString("Ошибка значение параметра %1 вышло за допуск: действ. знач. 0x%2; эталон 0x%3").arg(param_name).arg(cbk_word, 0, 16).arg(et);
//				}
//			}
//		}
//	}
//	/*QString compareMCHI(QString f_name, QString checkpoint)
//	{
//		QString ret_str = "";
//
//		QMap<QString, double> file_data;
//
//		for(QMap<QString, double>::const_iterator itr(file_data.begin()), end(file_data.end()); itr != end; ++itr)
//		{
//			QString param_name = itr.key();
//			if(desc_word_map.contains(param_name))
//			{
//				QPair<int, double> param_desc = desc_word_map[param_name];
//
//				WORD sd_num = WORD(param_desc.first & 0xfff0) >> 4;
//				WORD sd_count = param_desc.first & 0xf;
//
//				
//				if(sd_count)
//				{
//					unsigned long long tmp = 0;
//
//					if(cbk_data.count() >= (sd_num + sd_count))
//						ret_str += QString("Ошибка число слов параметра %1 вышло за границу массива слов информации ЦБК(кол-во. слов %1, последний индекс параметра %2")
//											.arg(param_name).arg(cbk_data.count()).arg(sd_num + sd_count);
//					else
//						for(int i = 0; i < sd_count; ++i)
//							tmp = (tmp | cbk_data[sd_num + i]) << 16;
//
//					double err = param_desc.second;
//					if(err)
//					{
//						double cbk_val = double(tmp), et = itr.value();
//						if(((cbk_val - err) <= et) && (et >= (cbk_val + err)))
//							ret_str += QString("Ошибка значение параметра %1 вышло за допуск: действ. знач. %2; эталон %3; погрешность %4")
//											.arg(param_name).arg(cbk_val, 0, 'E', 3).arg(et, 0, 'E', 3).arg(err, 0, 'E', 3);
//					}
//					else
//					{
//						unsigned long long et = unsigned long long(itr.value());
//						if(tmp != et)
//							ret_str += QString("Ошибка значение параметра %1 вышло за допуск: действ. знач. 0x%2; эталон 0x%3").arg(param_name).arg(tmp, 0, 16).arg(et, 0, 16);
//					}
//				}
//				else
//				{
//					WORD word = WORD(param_desc.first >> 16);
//					WORD bit_num = word & 0xf, bit_count = WORD(word & 0xfff0) >> 4;
//
//					WORD cbk_word = cbk_data[sd_num], max_val = bit_num + bit_count;
//					if(max_val > 16)
//						ret_str += QString("Ошибка: параметр %1 - выход за пределы слова (номер бита %1 количество бит под значение %2)").arg(param_name).arg(bit_num).arg(bit_count);
//					else
//					{
//						cbk_word = cbk_word <<  (16 - max_val);
//						cbk_word = cbk_word >> (16 - max_val + bit_num);
//						
//						WORD et = WORD(itr.value());
//
//						if(cbk_word != et)
//							ret_str += QString("Ошибка значение параметра %1 вышло за допуск: действ. знач. 0x%2; эталон 0x%3").arg(param_name).arg(cbk_word, 0, 16).arg(et, 0, 16);
//					}
//				}
//			}
//			else
//				ret_str += QString("Ошибка неизвестный параметр %1.").arg(param_name);
//		}
//
//	}*/
//	QVector<WORD> cbk_data;
//	///количество слов, номер слова, номер бита в слове, количество занимаемых бит, название, допуск
//	QList<boost::tuple<WORD, WORD, WORD, WORD, QString, double> > desc_word_list;
//};



int MApplication::KONTROL_MCHI_impl(QString BV, QVariantList NOM_KT1_FAJL1)
{

	/*
		std::map<название параметра, QPair<индекс слова, допуск> >
		индекс слова: 16-19 биты - номер бита в слове, 20 - 23 биты - количество занимаемых бит в слове
	*/
	std::map<std::string, QPair<int, float> > desc_word_num_map;

	

	return NOT_IMPLEMENTED;
}

int MApplication::KONTROL_MASSIVA_VCH_impl(QString IMYA_MASSIVA, QString BV, QVariantList NOM1_ZNACH1)
{
	int res = SUCCESS;
	if(!QRegExp("^M\\d$").exactMatch(IMYA_MASSIVA))
		throw std::logic_error("Неверное имя массива");

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	QMap<WORD, WORD> et_map;
	foreach(QVariant nom_znach, NOM1_ZNACH1)
	{
		QVariantList val = nom_znach.toList();
		if(val.count() < 2)
			throw std::logic_error("Неправильный формат входных дынных: массив эталона не соотвествует [КЛЮЧ, ЗНАЧЕНИЕ]");

		WORD nom = val[0].toUInt();
		WORD znach = val[1].toUInt();
		et_map.insert(nom, znach);
	}
	
	ProcessFrameInf pfi = mkprm_dev->getCBKInfDescriptor();
	ProcessFrameInf::CBK_DATA_M cbk_data = pfi.getSortCBKData();
	
	int int_bv = decode_bv(BV);
	if(cbk_data.isEmpty())
		throw std::logic_error("Отсутствуют данные массива ВЧ");

	if(!cbk_data.contains(int_bv))
		throw std::logic_error("Отсутствуют данные для заданного БВ");

	auto bv_cbk_data = cbk_data.value(int_bv);
	
	int m_ind = IMYA_MASSIVA.right(1).toInt();

	QString compare_res = "";
	if(bv_cbk_data && bv_cbk_data->contains(m_ind))
		compare_res = pfi.compareData(bv_cbk_data->value(m_ind), &et_map, m_ind);
	
	else 
		return LOGIC_ERROR;

	if(!compare_res.isEmpty())
	{
		toProtocol(compare_res);
		res = LOGIC_ERROR;
	}

	return res;
}

int MApplication::KONTROL_MASSIVA_UFK_VCH_impl(QString IMYA_MASSIVA, QString BV, QVariantList NOM1_ZNACH1)
{
	int res = SUCCESS;
	if(!QRegExp("^M\\d$").exactMatch(IMYA_MASSIVA))
		throw std::logic_error("Неверное имя массива");

	MKPRMModuleDevice* mkprm_dev = *getModuleReference<MKPRMModule>();
	QString cur_mode = mkprm_dev->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	ProcessFrameInf pfi = mkprm_dev->getCBKInfDescriptor();
	ProcessFrameInf::CBK_DATA_M cbk_data = pfi.getSortCBKData();
	
	int int_bv = decode_bv(BV);

	if(cbk_data.isEmpty())
		throw std::logic_error("Отсутствуют данные массива ВЧ");

	if(!cbk_data.contains(int_bv))
		throw std::logic_error("Отсутствуют данные для заданного БВ");

	auto bv_cbk_data = cbk_data.value(int_bv);

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int arrID = IMYA_MASSIVA.remove(0, 1).toInt();	 // отрезаем букву М

	QVariantList arrData;
	mon->getMArray_MBK04(arrData, arrID, int_bv);

	QMap<WORD, WORD> ufk_map;//Перегоняем данные УФК

	if(ufk_map.isEmpty())
		throw std::logic_error("Отсутствуют данные УФК");

	for(auto itr(arrData.begin()), end(arrData.end()); itr != end; ++itr)
	{
		int nom = std::distance(arrData.begin(), itr);
		ufk_map.insert(nom, itr->toInt());
	}

	toProtocol("Сравнение массива ВЧ c массивом УФК");
	QString compare_res = mkprm_dev->getCBKInfDescriptor().compareData(bv_cbk_data->value(arrID), &ufk_map, arrID);;
	if(!compare_res.isEmpty())
	{
		toProtocol(compare_res);
		res = LOGIC_ERROR;
	}
	if(!NOM1_ZNACH1.isEmpty())//Если заданы эталоны, сравниваем каждый массив с эталонами
	{
		QMap<WORD, WORD> et_map;//Перегоняем эталоны
		foreach(QVariant nom_znach, NOM1_ZNACH1)
		{
			QVariantList val = nom_znach.toList();
			WORD nom = val[0].toUInt();
			WORD znach = val[1].toUInt();
			et_map.insert(nom, znach);
		}

		toProtocol("Сравнение массива ВЧ c массивом эталонов");
		compare_res = mkprm_dev->getCBKInfDescriptor().compareData(bv_cbk_data->value(arrID), &et_map, arrID);

		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}

		toProtocol("Сравнение массива УФК c массивом эталонов");
		compare_res = mkprm_dev->getCBKInfDescriptor().compareData(&ufk_map, &et_map, arrID);

		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
	}
	return res;
}
