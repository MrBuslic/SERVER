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
	pfi.getM23ForBV(int_bv, ProcessFrameInf::M23, mchi_inf);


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
			if(mpi.data_type == MchiParInf::INT)
				err_str += mchi_desc.compareWithLimit<quint64>(val, et_val[1], mpi.err, mpi);

			if(mpi.data_type == MchiParInf::DOUBLE)
				err_str += mchi_desc.compareWithLimit<double>(val, et_val[1], mpi.err, mpi);

			if(mpi.data_type == MchiParInf::UTC)
				err_str += mchi_desc.compareUTC(val, et_val[1].toString(), 
								QString::fromStdString(mpi.name), QString::fromStdString(mpi.desc));
		}
		else
		{
			if((mpi.st_bit > 15) || (mpi.end_word > 32) || (mpi.end_word < mpi.st_word) 
								 || (mpi.st_word > mpi.end_word) || (mpi.st_bit < 0) 
								 || (mpi.st_word < 0))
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

QList<WORD> createPacketHeader(BYTE num)
{
	QList<WORD> ret_list;
	WORD first = 0x0104;//пофигу что

	//номер пакета | длина пакета в 16-разрядных словах, без учета стартовой последовательности , максимальная длина 127 слов.
	WORD second = (WORD(num) << 8) | 0x6d;//109
	
	BYTE len = 0;
	switch(num)
	{
		case 1: len = 12; break;
		case 6: len = 32; break;
		case 7: len = 60; break;//0x68(104) + 1 контрольная сумма
		//case 17: len = 56; break;

	}
	first |= len;

	WORD time1 = 0, time2 = 0;
	ret_list << first << second << time1 << time2;
	return ret_list;
}

WORD createFrameHeader(BYTE num)
{
	WORD first = 0x8000 | (WORD(num) << 6);
	
	BYTE len = 0;
	switch(num)
	{
		case 1: len = 12; break;
		case 6: len = 32; break;
		case 7: len = 60; break;
		case 17: len = 56; break;

	}
	first |= len;
	return first;
}

int MApplication::KONTROL_MASSIVA_VCH_impl(QString BV, QString IMYA_MASSIVA, QVariantList NOM1_ZNACH1, QVariant& TIP_OSHIBKI)
{
	int res = SUCCESS;
	IMYA_MASSIVA.replace("М", "M");//заменяем русскую на англ, если что
	int m_ind = static_cast<int>(BU_Data::NameResolver::GetId(IMYA_MASSIVA)) - 1;
	
	/*QString cur_mode = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->get_mode() : (*getModuleReference<MKPRMModule>())->get_mode();
	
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
	int int_bv = 0;
	if((BV.toUpper() == "ТБВ") || (BV.toUpper() == "СЕЙЧАС"))
		int_bv = int(signalObj->get_Monitor()->TBV()) / 4;
	else 
		int_bv = decode_bv_to_tick(BV);

	QList<int> m_num_list = QList<int>() << m_ind;
	QStringList str_list, bv_list;
	FrameInf::M_ARR_DATA vals;
	if(!pfi.getFullMArrayBeforeBV(0, int_bv, m_num_list, vals, bv_list, str_list))
		res = LOGIC_ERROR;
	
	if(!vals.count())
	{
		TIP_OSHIBKI = MArray::ABSENT_ARRAY;
		throw std::logic_error(QString("Отсутствуют данные массива №%1 в принятых данных для заданного БВ").arg(m_ind + 1).toStdString());
	}

	toFrameLog(QString("БВ для запрашиваемого массива %1")
		.arg(bv_list.first()));*/

	/*foreach(const QString& str, str_list)
		toFrameLog(str);*/
	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	FrameInf::M_ARR_DATA vals;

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

	QMap<WORD, WORD> m6_arr;
	for(int i = 0; i < 21; ++i)
	{
		int num = i * 32;
		m6_arr.insert(num, 0x0600 + i + 1);
		for(int j = num + 1; j < num + 32; ++j)
			m6_arr.insert(j, j);
	}
	QList<int> ttt;
	ttt << 1 << 6 << 7 << 17;
	for(int i =0; i < m6_arr.count(); ++i)
	{
		if(i == 1)
		{
			m6_arr[i] = 0x9C3E;
			QList<WORD> tmp = createPacketHeader(1);
			for(int j = 0; j < 4; ++j)
				m6_arr[++i] = tmp[j];

			m6_arr[6] = createFrameHeader(1);//12
			m6_arr[18] = createFrameHeader(6);//32 + ind
			m6_arr[51] = createFrameHeader(7);//60 + ind + ind
			WORD KS = 0;
			for(int j = 2; j < 113; ++j)
			{
				if(j %32)
					KS += m6_arr[j];
			}
			m6_arr[113] =KS;
		}
		if(i && !(i % 128))
			m6_arr[i] = 0x9C3E;

	}

	vals.insert(5, m6_arr);
	QMap<WORD, WORD> m_arr_data = vals.values().first();
	QString compare_res = "";
	if(!m_arr_data.isEmpty())
	{
		if(m_ind == ProcessFrameInf::M6)//долбанный ТМЦИ УКП >___<
		{
			UkpDataChecker::convertStrEtalons(et_map);
			UkpDataChecker&  ukp_checker = pfi.getUkpChecker();
			compare_res = pfi.compareUkpData(et_map, m_arr_data);
		}
		else
		{
			MArray::ERR_TYPE err_t;
			compare_res = pfi.compareData(m_arr_data, et_map, m_ind, err_t);
			TIP_OSHIBKI = static_cast<int>(err_t);
		}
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
		if(arrID == ProcessFrameInf::M6)//долбанный ТМЦИ УКП >___<
		{
			UkpDataChecker::convertStrEtalons(et_map);
			UkpDataChecker&  ukp_checker = pfi.getUkpChecker();
			compare_res = pfi.compareUkpData(et_map, m_arr_data);
		}
		else
		{
			MArray::ERR_TYPE err_t;
			compare_res = pfi.compareData(m_arr_data, et_map, arrID, err_t);
		}
		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
		if(arrID == ProcessFrameInf::M6)//долбанный ТМЦИ УКП >___<
		{
			UkpDataChecker::convertStrEtalons(et_map);
			UkpDataChecker&  ukp_checker = pfi.getUkpChecker();
			compare_res = pfi.compareUkpData(et_map, ufk_map);
		}
		else
		{
			MArray::ERR_TYPE err_t_ufk;
			toProtocol("Сравнение массива УФК c массивом эталонов");
			compare_res = pfi.compareData(ufk_map, et_map, arrID, err_t_ufk);
		}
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

	int ufkLen = ufkData.length(), mkoLen = mkoData.length();
	if (ufkLen != mkoLen)
	{
		retFlag = false;
		toProtocol(QString("Несравнение длин массивов: УФК = %1 слов, МКО = %2 слов")\
			.arg(ufkLen).arg(mkoLen));
	}

	retFlag &= KONTROL_MASSIVA(NOM1_ZNACH1, mkoData, "МКО");
	retFlag &= KONTROL_MASSIVA(NOM1_ZNACH1, ufkData, "УФК");
	
	if ((ufkLen == 0) || (mkoLen == 0))
	{
		toProtocol("Один или оба массива пустые, поэлементное сравнение не выполняется!");
		return LOGIC_ERROR;
	}

	int maxLen = max(ufkLen, mkoLen);
	for (int i = 0; i < maxLen; ++i)
	{
		if (i > ufkLen - 1)
		{
			toProtocol(QString("Элемент %1 выходит за пределы массива УФК").arg(i+1));
			continue;
		}

		if (i > mkoLen - 1)
		{
			toProtocol(QString("Элемент %1 выходит за пределы массива МКО").arg(i+1));
			continue;
		}

		QVariant ufkVal = ufkData.at(i);
		QVariant mkoVal = mkoData.at(i);
		if (!ufkVal.isValid())
		{
			toProtocol(QString("Элемент %1 не зафиксирован при регистрации массива УФК").arg(i+1));
			continue;
		}

		if (!mkoVal.isValid()) // это, по идее, не должно срабатывать. Т.к. если мы получили массив, то он полный
		{
			toProtocol(QString("Элемент %1 не зафиксирован при регистрации массива МКО").arg(i+1));
			continue;
		}

		int ufkIntVal = ufkVal.toInt(), mkoIntVal = mkoVal.toInt();
		if (ufkIntVal != mkoIntVal) 
		{
			// у юзера нумерация элементов с 1
			toProtocol(QString("Элемент %1 различается в массивах: УФК = 0x%2, МКО = 0x%3")\
				.arg(i+1).arg(ufkIntVal, 4, 16, QChar('0')).arg(mkoIntVal, 4, 16, QChar('0')));

			retFlag = false;
		}
	}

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
	enum KB_NUM_EVENTS {OK = 0,  KU = 2, NSHS = 4, CHIS = 5, MIRPK = 6};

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


	QMap<WORD, QString> mirpk_map;
	mirpk_map.insert(1, "Контрольный код");
	mirpk_map.insert(2, "Значение расчетного текущего ускорения в ССК (проекция на ось Х, км/с2)");
	mirpk_map.insert(4, "Значение расчетного текущего ускорения в ССК (проекция на ось Y, км/с2)");
	mirpk_map.insert(6, "Значение расчетного текущего ускорения в ССК (проекция на ось Z, км/с2)");
	mirpk_map.insert(8, "Слово состояния ТМ ОДУ");
	mirpk_map.insert(9, "Время последнего включения/выключения ТМ ОДУ по шкале UTC+3h (мл. слово)");
	mirpk_map.insert(11, "Время последнего включения/выключения ТМ ОДУ по шкале UTC+3h (ст. слово)");
	mirpk_map.insert(13, "Время последнего выключения ДДУ по шкале UTC+3h(мл. слово)");
	mirpk_map.insert(15, "Время последнего выключения ДДУ по шкале UTC+3h(мл. слово)");
	mirpk_map.insert(20, "Значение расчетного среднего ускорения в J2000 (проекция на ось Х, км/с2)");
	mirpk_map.insert(17, "Значение расчетного среднего ускорения в J2000 (проекция на ось Y, км/с2)");
	mirpk_map.insert(19, "Значение расчетного среднего ускорения в J2000 (проекция на ось Z, км/с2)");
	mirpk_map.insert(21, "Значение реализованного приращения скорости в ССК (проекция на ось Х, км/с)");
	mirpk_map.insert(23, "Значение реализованного приращения скорости в ССК (проекция на ось Y, км/с)");
	mirpk_map.insert(25, "Значение реализованного приращения скорости в ССК (проекция на ось Z, км/с)");
	mirpk_map.insert(27, "Контрольная сумма");

	QMap<WORD, QString> nshs_map;
	nshs_map.insert(2, "Признак режима стартового кода");
	nshs_map.insert(13, "Отсутствие \«Рабочей ориентации\»");
	nshs_map.insert(15, "Признак максимальной минимизации электропотребления МЦА");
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
	nshs_map.insert(27, "Отсутствие обмена с БКУ УКП");

	int ok_count = 0;
	auto key_list = m_arr_data.keys();
	for(int key_ind = 1, n(key_list.count()); key_ind < n; ++key_ind)
	{
		WORD ind = m_arr_data.value(key_list[key_ind]);
		if(!(key_ind % 31))//пропускаме индентификатор
		{
			++key_ind;//пропускаем после индентификатор КБ
			continue;
		}
		BYTE ev_num = ind >> 13;
		switch(ev_num)
		{
			case OK:
			{
				ok_data += QString("ОК №%1(%2) ").arg(ind & 0x0FFF).arg((ind & 0x1000) != 0);
				if(!(++ok_count % 16))
					ok_data += "\n";
			}
			break;
			case KU:
			{
				ku_data += QString("КУ №%1-%2\n")
					.arg((ind & 0x1F00) >> 8)
					.arg(ind & 0xFF);
			}
			break;
			case NSHS:
			{
				int nshs_num = ind & 0x1FFF;
				QString tmp_str = (nshs_num < 16) ? "УКП" : "МЦА";
				if(nshs_num > 32)
					nshs_data +=  QString("НШС №%1(неизвестный НШС)\n").arg(nshs_num);

				nshs_data += QString("НШС №%1(%2)\n").arg(nshs_num).arg(nshs_map.value(ind & 0x0FFF, "Резерв"));
			}
			break;
			case MIRPK:
			{
				if(!(ind & 0x1fff))
				{
					mirpk_data += "МИРПК БКУ УКП";
					auto mirpk_keys = mirpk_map.keys();
					int prev_i = 0;
					for(auto itr(mirpk_map.begin()), end(mirpk_map.end()); itr != end; ++itr)
					{
						int cur_ind = key_ind + itr.key();
						quint32 val = 0;
						mirpk_data += itr.value();
						if( ((cur_ind + 1) < n) && ((itr.key() - prev_i) > 1) )
						{
							val = ( (quint32(m_arr_data.value(key_list[cur_ind])) << 16) 
									| quint32(m_arr_data.value(key_list[cur_ind + 1]))
									);
				
							mirpk_data += QString(" (0x%1)\n").arg(val, 4, 16, QChar('0'));
						}
						else
						{
							val = m_arr_data.value(key_list[cur_ind]);

							mirpk_data += QString(" (0x%1)\n").arg(val, 2, 16, QChar('0'));
						}
					}
					key_ind += 27;
				}
				else
					mirpk_data += "Неизвестный формат индентификатора МИРПК\n";
			}
			break;
			
			case CHIS:
				{
					chis_data += QString("ЧИС №%1(%2) ном. раз. %3 \n").arg(ind & 0xFF).arg((ind & 0x1000) != 0).arg((ind & 0x0F00) >> 8);
				}
				break;
			default:
			{
				toProtocol("Неверный признак события ");
			}
			break;
		}
	}
	
	if(!ok_data.isEmpty())
		toProtocol("Изменения ОК:\n" + ok_data);

	if(!chis_data.isEmpty())
		toProtocol("Изменения ЧИС:\n" + chis_data);
	
	if(!nshs_data.isEmpty())
		toProtocol("Изменения НШС:\n" + nshs_data);
	
	if(!mirpk_data.isEmpty())
		toProtocol("Изменения МИРПК:\n" + mirpk_data);
	
	if(!ku_data.isEmpty())
		toProtocol("Изменения КУ:\n" + ku_data);

	return res;
}


int MApplication::ZAPROS_PRINYATYX_MD_CBK_impl(QString TBV_NACH, QString TBV_KON)
{
	int res = SUCCESS;
	int start_bv = decode_bv_to_tick(TBV_NACH);
	int end_bv = decode_bv_to_tick(TBV_KON);
	if(start_bv > end_bv)
	{
		toProtocol("ТБВ начала диапазона превышает ТБВ окончания диапазона");
		return LOGIC_ERROR;
	}

	ProcessFrameInf& pfi = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->getCBKInfDescriptor() : \
		(*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	QList<int> m_num_list;

	for(int i = ProcessFrameInf::M1; i < ProcessFrameInf::M_FINISH; ++i)
		m_num_list.push_back(i);
	
	QStringList str_list, bv_list;
	FrameInf::M_ARR_DATA vals;
	if(!pfi.getFullMArrayBeforeBV(start_bv, end_bv, m_num_list, vals, bv_list, str_list))
		res = LOGIC_ERROR;
	

	foreach(const QString& str, str_list)
		toProtocol(str);

	return res;
}
///проконсультироваться
static QVariantList stepsFromDescr(const QString& src)
{
	QVariantList ret;
	QStringList parts = src.split(",");
	for (auto it = parts.constBegin(); it != parts.constEnd(); ++it)
	{
		QString part = *it;
		if (part.contains("-"))
		{
			QStringList range = part.split("-");
			if (range.length() != 2)
				return QVariantList();

			int start = range[0].toInt();
			int end   = range[1].toInt();

			if ((start == 0) || (end == 0))
				return QVariantList();

			for (int num = start; num <= end; ++num)
				ret << num;
		}
		else
		{
			int num = part.toInt();

			if (num == 0)
				return QVariantList();

			ret << num;
		}
	}
	return ret;
}


int MApplication::CIKLOGRAMMA_VCH_KONTROL_impl(QString IMYA, QString SHAGI)
{
	QVariantList steps = stepsFromDescr(SHAGI);
	if (steps.empty())
		LOG_AND_RETURN("Неверный формат списка шагов", ARGUMENT_ERROR);
	
	ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor()
												 : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	ctrlVCH.setMcaDescMap(pfi.getMCADescMap());

	return !ctrlVCH.readData(IMYA, steps);
}

int MApplication::CIKLOGRAMMA_VCH_STOP_impl()
{
	ctrlVCH.stopCheck();
	
	return SUCCESS;
}

int MApplication::CIKLOGRAMMA_VCH_OPROS_impl()
{
	return !ctrlVCH.isRunning();
}

int MApplication::CIKLOGRAMMA_VCH_SHAGI_OPROS_impl(QString SHAGI)
{
	QVariantList steps = stepsFromDescr(SHAGI);
	if (steps.empty())
		LOG_AND_RETURN("Неверный формат списка шагов", ARGUMENT_ERROR);

	//обернул чтобы количество не было равно NOT_IMPLEMENTED
	return (ctrlVCH.stepsErrorCount(steps) > 0)? LOGIC_ERROR : SUCCESS;
	
}