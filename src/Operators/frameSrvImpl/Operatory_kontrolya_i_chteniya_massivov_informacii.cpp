#include <application.h>
#include <mchi_descriptor.hpp>

int MApplication::KONTROL_MCHI_impl(QString BV, QString REZHIM, QVariantList NOM_PAR1_ZNACH1)
{
	int res = SUCCESS;
	Mchi_Descriptor mchi_desc;
	if(!mchi_desc.readXML())
		throw std::logic_error(("Ошибка чтения файла описателя массивов МЧИ: " + mchi_desc.getErrStr()).toLocal8Bit().data());

	auto mchi_inf_map = mchi_desc.getMCHIInf();

	std::map<std::string, QPair<int, float> > desc_word_num_map;

	QString cur_mode = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->get_mode() : (*getModuleReference<MKPRMModule>())->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");
	
	if(REZHIM != cur_mode)
		throw std::logic_error(QString("Текущий режим приема МКПА \"%1\" не соответствует входному значению \"%2\". Контроль невозможен").arg(cur_mode).arg(REZHIM).toStdString());
	
	QString err_str = "";
	QMap<WORD, WORD> et_map;
	QVariantList word_list;

	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	
	int int_bv = decode_bv_to_tick(BV);
	QMap<WORD, WORD> mchi_inf;
	pfi.getMArrayForBV(int_bv, ProcessFrameInf::M23, mchi_inf);

	if(!mchi_inf.isEmpty())
		throw std::logic_error("Отсутствуют данные массива МЧИ для заданного БВ");

	std::copy(mchi_inf.begin(), mchi_inf.end(), std::back_inserter(word_list));

	foreach(QVariant nom_znach, NOM_PAR1_ZNACH1)
	{
		QVariantList et_val = nom_znach.toList();
		if(et_val.count() < 2)
			throw std::logic_error("Неправильный формат входных дынных: массив эталона не соотвествует [КЛЮЧ, ЗНАЧЕНИЕ]");

		WORD num = et_val[0].toUInt();
		if(mchi_inf_map.find(num) == mchi_inf_map.end())
		{
			toProtocol(QString("Неправильный номер параметра %1(допустимые значение от 1 до %2)").arg(num).arg(mchi_inf_map.size()));
			res = ARGUMENT_ERROR;
			continue;
		}
		MchiParInf mpi = mchi_inf_map[num];

		if(mpi.msg_num  < 0 || mpi.msg_num  > 15)
		{
			toProtocol(QString("Неправильный номер сообщения %1(допустимые значение от 1 до 16)").arg(mpi.msg_num  + 1));
			res = OTHER_ERROR;
			continue;
		}
		int start_ind = mpi.msg_num * 32;
		if(word_list.count() < start_ind)
		{
			toProtocol(QString("Количества принятых данных для параметра %1 недостаточно. Проверка невозможна").arg(num).arg(mchi_inf_map.size()));
			res = OTHER_ERROR;
			continue;
		}
		if((mpi.st_word == -1) || (mpi.end_word == -1))
		{
			toProtocol(QString("Не заданы номер слова в описании параметра №%1(%2)").arg(num).arg(QString().fromStdString(mpi.name)));
			res = OTHER_ERROR;
			continue;
		}

		if((mpi.st_bit == -1) || (mpi.end_bit == -1))
		{
			quint64 val = 0;
			bool two_msg = (mpi.st_word > mpi.end_word);
			int tmp_end_word = two_msg ? 32 + mpi.end_word : mpi.end_word;
			for(int i = mpi.st_word, j = 0; i <= mpi.end_word; ++i, ++j)
			{
				quint64 tmp = WORD(word_list[i +start_ind].toInt());
				val = val | tmp << (16 * j);
				if(two_msg && (i == 32))//пропускаем первое слово следующего сообщения
					++i;
			}
			err_str += (mpi.is_int) ? mchi_desc.compareWithLimit<quint64>(val, et_val[1], mpi.err, mpi) : mchi_desc.compareWithLimit<double>(val, et_val[1], mpi.err, mpi);
		}
		else
		{
			if((mpi.st_bit > 15) || (mpi.end_word > 32) || (mpi.end_word < mpi.st_word) || (mpi.st_word > mpi.end_word) || (mpi.st_bit < 0) || (mpi.st_word < 0))
			{
				toProtocol(QString("Не правильно заданы номера бит в описании параметра №%1(%2)").arg(num).arg(QString().fromStdString(mpi.name)));
				res = OTHER_ERROR;
				continue;
			}
			else
			{
				WORD val = WORD(word_list[mpi.st_word + start_ind].toUInt());
				val = val << (15 - mpi.end_bit);
				val = val >> (15 - mpi.end_bit + mpi.st_bit);
				err_str += mchi_desc.compareWithLimit<WORD>(val, et_val[1], mpi.err, mpi);
			}
		}
	}
	if(!err_str.isEmpty())
	{
		toProtocol(err_str);
		return LOGIC_ERROR;
	}
	
	return SUCCESS;
}

int MApplication::KONTROL_MASSIVA_VCH_impl(QString BV, QString IMYA_MASSIVA, QVariantList NOM1_ZNACH1, QVariant& TIP_OSHIBKI)
{
	int res = SUCCESS;
	int m_ind = static_cast<int>(BU_Data::NameResolver::GetId(IMYA_MASSIVA)) - 1;
	
	QString cur_mode = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->get_mode() : (*getModuleReference<MKPRMModule>())->get_mode();
	
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	if(!NOM1_ZNACH1.count())
		throw std::logic_error("Пустой эталон");

	QMap<int, QVariant> et_map;
	foreach(QVariant nom_znach, NOM1_ZNACH1)
	{
		QVariantList val = nom_znach.toList();
		if(val.count() < 2)
			toProtocol(QString("Значение пропущено. Неправильный формат входных данных: не соотвествует [КЛЮЧ, ЗНАЧЕНИЕ]"));
		else
		{
			WORD nom = val[0].toUInt() - 1;
			if(nom < 0)
				toProtocol(QString("Значение эталона %1 пропущено. Неверный номер слова %2. Номера слов начинаются с 1").arg(val[1].toULongLong()).arg(nom));
			else
				et_map.insert(nom, val[1]);
		}
	}
	
	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	int int_bv = decode_bv_to_tick(BV);
	QMap<WORD, WORD> m_arr_data;
	pfi.getMArrayForBV(int_bv, m_ind, m_arr_data);
	QString compare_res = "";
	if(!m_arr_data.isEmpty())
	{
		MArray::ERR_TYPE err_t;
		compare_res = pfi.compareData(m_arr_data, et_map, m_ind, err_t);
		TIP_OSHIBKI = static_cast<int>(err_t);
	}
	else
	{
		TIP_OSHIBKI = MArray::ABSENT_ARRAY;
		throw std::logic_error(QString("Отсутствуют данные массива №%1 в принятых данных для заданного БВ").arg(m_ind + 1).toStdString());
	}
	if(!compare_res.isEmpty())
	{
		toProtocol(compare_res);
		res = LOGIC_ERROR;
	}

	return res;
}

int MApplication::KONTROL_MASSIVA_UFK_VCH_impl(QString BV, QString IMYA_MASSIVA, QVariantList NOM1_ZNACH1)
{
	int res = SUCCESS;
	int arrID = static_cast<int>(BU_Data::NameResolver::GetId(IMYA_MASSIVA)) - 1;

	QString cur_mode = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->get_mode() : \
		(*getModuleReference<MKPRMModule>())->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	ProcessFrameInf& pfi = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->getCBKInfDescriptor() : \
		(*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	QVariantList arrData;
	double rawSeconds = get_bv_seconds_double(BV);
	commonLib::MonAppl* mon = signalObj->get_Monitor();
	mon->getMArray_MBK04_Full(arrData, arrID + 1, rawSeconds);

	QMap<WORD, WORD> ufk_map;//Перегоняем данные УФК

	
	for(auto itr(arrData.begin()), end(arrData.end()); itr != end; ++itr)
	{
		int nom = std::distance(arrData.begin(), itr);
		ufk_map.insert(nom, itr->toInt());
	}

	if(ufk_map.isEmpty())
		throw std::logic_error("Отсутствуют данные УФК");

	
	int int_bv = decode_bv_to_tick(BV);
	QMap<WORD, WORD> m_arr_data;
	pfi.getMArrayForBV(int_bv, arrID, m_arr_data);

	toProtocol("Сравнение массива ВЧ c массивом УФК");
	QString compare_res = "";
	if(!m_arr_data.isEmpty())
	{
		MArray::ERR_TYPE err_t;
		compare_res = pfi.compareData(m_arr_data, ufk_map, arrID, err_t);
	}
	else 
		throw std::logic_error(QString("Отсутствуют данные массива №%1"
		" в принятых данных для заданного БВ")\
		.arg(arrID + 1).toStdString());

	if(!compare_res.isEmpty())
	{
		toProtocol(compare_res);
		res = LOGIC_ERROR;
	}

	if(!NOM1_ZNACH1.isEmpty())//Если заданы эталоны, сравниваем каждый массив с эталонами
	{
		QMap<int, QVariant> et_map;//Перегоняем эталоны
		foreach(QVariant nom_znach, NOM1_ZNACH1)
		{
			QVariantList val = nom_znach.toList();
			if(val.count() < 2)
				toProtocol(QString("Значение пропущено. Неправильный формат "
				"входных данных: не соотвествует [КЛЮЧ, ЗНАЧЕНИЕ]"));
			else
			{
				WORD nom = val[0].toUInt() - 1;
				if(nom < 0)
					toProtocol(QString("Значение эталона %1 пропущено. Неверный номер слова %2. Номера слов начинаются с 1").arg(val[1].toULongLong()).arg(nom));
				else
					et_map.insert(nom, val[1]);
			}
		}

		toProtocol("Сравнение массива ВЧ c массивом эталонов");
		MArray::ERR_TYPE err_t;
		compare_res = pfi.compareData(m_arr_data, et_map, arrID, err_t);

		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
		MArray::ERR_TYPE err_t_ufk;
		toProtocol("Сравнение массива УФК c массивом эталонов");
		compare_res = pfi.compareData(ufk_map, et_map, arrID, err_t_ufk);

		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
	}
	return res;
}


static QString DumpArrayToHexString(const QVariantList& data)
{
	QString strvals;
	for (auto it = data.constBegin(); it != data.constEnd(); ++it)
	{
		int idx = std::distance(data.constBegin(), it);

		if ((idx % 16) == 0)
			strvals += QString("\n @%1 | ").arg(idx+1, 4, 10, QChar('0')); // перенос каждые 16 СД, нумеруем с 1
		else if ((idx % 4) == 0)
			strvals += " "; // двойной пробел между группами в 4 СД

		if (it->isValid())
			strvals += QString("%1 ").arg(it->toInt(), 4, 16, QChar('0'));
		else
			strvals += QString("**** ");
	}
	return strvals;
}

//////////////////////////////////////////////////////////////////////////

bool MApplication::KONTROL_MASSIVA(const QVariantList& refValues, const QVariantList& data,
	const QString& arrName)
{
	if (data.empty())
	{
		toProtocol(QString("%1: От монитора получен пустой массив!").arg(arrName));
		return false;
	}

	// DEBUG INFO!
	toProtocol(QString("Массив %1:%2")\
		.arg(arrName).arg(DumpArrayToHexString(data)));

	bool retFlag = true;
	for (auto it = refValues.constBegin(); it != refValues.constEnd(); ++it)
	{
		QVariantList tmp = it->toList();
		int idx = tmp.at(0).toInt();
		int refVal = tmp.at(1).toInt();

		if (idx < 1)
		{
			retFlag = false;
			toProtocol(QString("Недопустимый номер элемента: #%1!").arg(idx));
			continue;
		}

		if ((idx - 2) > data.size()) // входная нумерация с 1!
		{
			retFlag = false;
			toProtocol(QString("Элемент #%1 находится за пределами полученного массива!").arg(idx));
			continue;
		}

		const QVariant& elem = data.at(idx - 1); // входная нумерация с 1!
		if (!elem.isValid())
		{
			retFlag = false;
			toProtocol(QString("Элемент #%1 не был зарегистрирован при получении массива!").arg(idx));
			continue;
		}

		int realVal = elem.toInt();
		if (refVal != realVal) 
		{
			retFlag = false;
			toProtocol(QString("Несравнение элемента #%1: эталон = 0x%2, значение = 0x%3")\
				.arg(idx).arg(refVal, 0, 16).arg(realVal, 0, 16));
		}
	}

	return retFlag;
}


bool MApplication::KONTROL_MASSIVA_ZNACH(const QString& BV, const QVariantList& refValues,
	const BU_Data::DataArrayId arrId)
{
	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList data;
	commonLib::MonAppl* mon = signalObj->get_Monitor();
	mon->getMArray_MKO(data, static_cast<int>(arrId), rawSeconds);

	if (data.empty())
	{
		toProtocol("От монитора получен пустой массив!");
		return false;
	}

	// DEBUG INFO!
	toProtocol(QString("Массив:%1")\
		.arg(DumpArrayToHexString(data)));

	// DEBUG INFO!
	toProtocol(QString("Массив (значения):\n%1")\
		.arg(BU_Data::ArrayDescriptionsHolder::DumpArray(arrId, data)));

	QString strvals;
	bool ok = BU_Data::ArrayDescriptionsHolder::VerifyValues(arrId, data, refValues, strvals);
	if (!ok)
	{
		toProtocol(strvals);
		return false;
	}

	return true;
}

int MApplication::KONTROL_MASSIVA_MKO_impl(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	int arrID = M.remove(0, 1).toInt();	 // отрезаем букву М

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList arrData;
	commonLib::MonAppl* mon = signalObj->get_Monitor();
	mon->getMArray_MKO(arrData, arrID, rawSeconds);

	QVariantList NOM_ZNACH_inc;
	for (auto it = NOM1_ZNACH1.begin(); it != NOM1_ZNACH1.end(); ++it)
	{
		QVariantList tmp = it->toList();
		tmp[0].setValue(tmp.at(0).toInt() + 1);
		NOM_ZNACH_inc.push_back(tmp);
	}

	return KONTROL_MASSIVA(NOM_ZNACH_inc, arrData, M + " МКО") ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_MASSIVA_MKO_ZNACH_impl(QString BV, QString IMYA, QVariantList NOM1_ZNACH1)
{
	BU_Data::DataArrayId arrId = BU_Data::NameResolver::GetId(IMYA);
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, arrId) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_MASSIVA_UFK_impl(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	int arrID = M.remove(0, 1).toInt();	 // отрезаем букву М

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList arrData;
	commonLib::MonAppl* mon = signalObj->get_Monitor();
	mon->getMArray_MBK04(arrData, arrID, rawSeconds);

	return KONTROL_MASSIVA(NOM1_ZNACH1, arrData, M + " УФК") ? SUCCESS : LOGIC_ERROR;
}

int MApplication::SRAVNIT_MASSIV_MKO_UFK_impl(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	int arrID = M.remove(0, 1).toInt();	 // отрезаем букву М

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList mkoData, ufkData;
	commonLib::MonAppl* mon = signalObj->get_Monitor();
	mon->getMArray_MBK04(ufkData, arrID, rawSeconds);
	mon->getMArray_MKO(mkoData, arrID, rawSeconds);

	bool retFlag = true;

	retFlag &= KONTROL_MASSIVA(NOM1_ZNACH1, mkoData, "МКО");
	retFlag &= KONTROL_MASSIVA(NOM1_ZNACH1, ufkData, "УФК");
	
	QStringList compare_list;
	
	retFlag &= compare_MKO_UFK(mkoData, ufkData);
	
	foreach(QString msg, compare_list)
		toProtocol(msg);

	return retFlag ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_TM_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::M7) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_SM_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::M5) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_IM_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::M8) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_MIRPK_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_MIRPK) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_TMCI_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_MCI) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_UPR_INF_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_UPR_INF) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_NAVIGACIYA_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_NAVIG) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_ORIENTACIYA_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_ORIENT) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_VREMYA_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_VREMYA) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_UKP_KORREKCII_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::UKP_KORR) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_ASN_NAVIGACIYA_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	return KONTROL_MASSIVA_ZNACH(BV, NOM1_ZNACH1, BU_Data::ASN_NAVIG) ? SUCCESS : LOGIC_ERROR;
}

//////////////////////////////////////////////////////////////////////////

QVariantList MApplication::GetValues(QString BV, QString M, bool isMBK04, bool makeFormatted)
{
	M.replace(QChar('М'), QChar('M')); // кириллицу на латиницу
	
	BU_Data::DataArrayId arrId = BU_Data::NameResolver::GetId(M);

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList data;
	commonLib::MonAppl* mon = signalObj->get_Monitor();
	if (isMBK04)
		mon->getMArray_MBK04(data, static_cast<int>(arrId), rawSeconds);
	else
		mon->getMArray_MKO(data, static_cast<int>(arrId), rawSeconds);

	if (data.empty())
	{
		throw std::runtime_error("От монитора получен пустой массив!");
	}

	if (!makeFormatted)
		return data;

	return BU_Data::ArrayDescriptionsHolder::DumpArrayValues(arrId, data);
}

int MApplication::CHTENIE_MASSIVA_MKO_SD_impl(QString BV, QString M, QVariantList& vals)
{
	vals.clear();
	vals = GetValues(BV, M, false, false);
	return SUCCESS;
}

int MApplication::CHTENIE_MASSIVA_MKO_impl(QString BV, QString M, QVariantList& vals)
{
	vals.clear();
	vals = GetValues(BV, M, false, true);
	return SUCCESS;
}

int MApplication::CHTENIE_MASSIVA_UFK_SD_impl(QString BV, QString M, QVariantList& vals)
{
	vals.clear();
	vals = GetValues(BV, M, true, false);
	return SUCCESS;
}

int MApplication::CHTENIE_MASSIVA_UFK_impl(QString BV, QString M, QVariantList& vals)
{
	vals.clear();
	vals = GetValues(BV, M, true, true);
	return SUCCESS;
}

int MApplication::SOBYTIYA_KB_VCH_impl(QString BV, QString VID)
{
	int res = SUCCESS;
	const int start_pos = 1;
	int int_bv = decode_bv_to_tick(BV);
	enum KB_NUM_EVENTS {OK = 0, KU = 1, NSHS_CHIS = 2, MIRPK = 3};

	QString cur_mode = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->get_mode() : \
		(*getModuleReference<MKPRMModule>())->get_mode();

	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");
	ProcessFrameInf& pfi = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->getCBKInfDescriptor() : \
		(*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	QMap<WORD, WORD> m_arr_data;
	if(cur_mode == "ПИ8")
	{
		QMap<WORD, WORD> tmp_map;
		pfi.getMArrayForBV(int_bv,  ProcessFrameInf::M1, tmp_map);
		WORD key = tmp_map.key(0xF880, 0);
		if(key)
		{
			for(auto itr(tmp_map.find(key)), end(itr + 32); itr != end && itr != tmp_map.end(); ++itr)
				m_arr_data.insert(itr.key(), itr.value());
		}
	}
	else
		pfi.getMArrayForBV(int_bv, ProcessFrameInf::M2, m_arr_data);

	if(m_arr_data.isEmpty())
		throw std::logic_error("Отсутствуют данные КБ в принятых данных для заданного БВ");

	QString ok_data = "", ku_data = "", chis_data = "", nshs_data = "", mirpk_data = "";

	QMap<WORD, QString> nshs_map;
	nshs_map.insert(16, "Принят недостоверный ИМ БКУ УКП");
	nshs_map.insert(17, "Принят недостоверный МИРПК БКУ УКП");
	nshs_map.insert(18, "Отказ БУП ОНА БКУПИ");
	nshs_map.insert(19, "Отказ АСН");
	nshs_map.insert(20, "Отказ БАО-В");
	nshs_map.insert(21, "Отказ БКОИ");
	nshs_map.insert(22, "Отказ БАО");
	nshs_map.insert(23, "Отказ БРТК");
	nshs_map.insert(24, "Отказ СОТР");
	nshs_map.insert(25, "Повторное включение ЦБК (после тяжелого сбоя)");

	int ok_count = 0;
	for(auto itr(m_arr_data.begin() + start_pos), end(m_arr_data.end()); itr != end; ++itr)
	{
		
		WORD ind = itr.value();
		if(!ind)//если нулевое слово то конец сообщения
		{
			++itr;//пропускаем после индентификатор КБ
			continue;
		}
		BYTE ev_num = ind >> 13;
		switch(ev_num)
		{
			case OK:
			{
				ok_data += QString("ОК №%1(%2)").arg(ind & 0x1FFF).arg(ind & 0x2000);
				if(++ok_count % 10)
					ok_data += "\n";
			}
			break;
			case KU:
				ku_data += QString("КУ №%1(№мод. %2)\n").arg(ind & 0x3E).arg(ind & 0x1FF);
			break;
			case MIRPK:
			{
				if(!(ind >> 13))
				{
					mirpk_data += "МИРПК БКУ УКП";
					itr += 27;
				}
				else
					mirpk_data += "Неизвестный формат индентификатора МИРПК";
			}
			break;
			default:
			{
				if(ind & 0x2000)//если 1 то ЧИС иначе НШС
					chis_data += QString("ЧИС №%1(факт. зн. разр. %2, номер разр. %3").arg(ind & 0xFF).arg(ind & 0x1000).arg(ind & 0x0F00);
				else
					nshs_data += nshs_map.value(ind & 0x1FFF, "Неизвестный НШС");
			}
			break;
		}
	}
	
	if(!ok_data.isEmpty())
		toProtocol("Изменения ОК: " + ok_data);

	if(!chis_data.isEmpty())
		toProtocol("Изменения ЧИС: " + chis_data);
	
	if(!nshs_data.isEmpty())
		toProtocol("Изменения НШС: " + nshs_data);
	
	if(!mirpk_data.isEmpty())
		toProtocol("Изменения МИРПК: " + mirpk_data);
	
	if(!ku_data.isEmpty())
		toProtocol("Изменения КУ: " + ku_data);

	return res;
}
