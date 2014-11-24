#include "Application.h"
#include "mchi_descriptor.hpp"

#include "MonXChgStates.h"

using namespace XChgMon;

int MApplication::CIKLOGRAMMA_SBROS_BV_impl()
{
	getMonitor()->resetOnboardTimeTracker();
	return SUCCESS;
};

int MApplication::OZHIDANIE_BV_impl(QString BV, int TAJMAUT)
{
	int parsed_bv = get_bv_seconds(BV);

	Counter counter;
	counter.start("с");
	while (counter.elapsed() < TAJMAUT)
	{
		if (latest_bv * 4 > parsed_bv)
		{
			return SUCCESS;
		}
		Sleep(20);
		QApplication::processEvents();
	}
	LOG_AND_RETURN("Превышено максимальное время ожидания", LOGIC_ERROR);
}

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

int MApplication::CIKLOGRAMMA_KONTROL_impl(QString IMYA, QString SHAGI)
{
	QVariantList steps = stepsFromDescr(SHAGI);
	if (steps.empty())
		LOG_AND_RETURN("Неверный формат списка шагов", ARGUMENT_ERROR);

	return getMonitor()->startCyclogram(IMYA, steps) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_STOP_impl()
{
	return getMonitor()->stopCyclogram() ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_OPROS_impl()
{
	return getMonitor()->isRunningCyclogram() ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_SHAGI_OPROS_impl(QString SHAGI)
{
	QVariantList steps = stepsFromDescr(SHAGI);
	if (steps.empty())
		LOG_AND_RETURN("Неверный формат списка шагов", ARGUMENT_ERROR);

	return getMonitor()->getCyclogramStepsState(steps) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CIKLOGRAMMA_SOOBSHHENIYA_impl()
{
	QVariantList msgs;
	bool ok = getMonitor()->getCyclogramResult(msgs);
	/*for (auto it = msgs.begin(); it != msgs.end(); ++it)
	{
		toProtocol((*it).toString());
	}*/
	return ok ? SUCCESS : LOGIC_ERROR;
}

static QString CheckMkoMsgDescr(const QVariantList& data)
{
	for (auto messageIt = data.begin(); messageIt != data.end(); ++messageIt)
	{
		if (messageIt->type() != QVariant::List)
			return "Аргумент не является списком!";

		QVariantList rawMessageMatchData = messageIt->toList();

		for (auto dataIt = rawMessageMatchData.begin(); dataIt != rawMessageMatchData.end(); ++dataIt)
		{
			if (dataIt->type() != QVariant::List)
				return "Элемент корневого списка не является списком!";

			QVariantList rawWordMatchData = dataIt->toList();
			switch (rawWordMatchData.size())
			{
			case 4:
				if (rawWordMatchData.at(3).type() != QVariant::Int)
					return "Элемент №4 в описании СД не является целым числом";
			case 3:
				if (rawWordMatchData.at(2).type() != QVariant::Int)
					return "Элемент №3 в описании СД не является целым числом";
			case 2:
				if (rawWordMatchData.at(1).type() != QVariant::Int)
					return "Элемент №2 в описании СД не является целым числом";
				if (rawWordMatchData.at(0).type() != QVariant::Int)
					return "Элемент №1 в описании СД не является целым числом";
				break;
			default:
				throw std::invalid_argument("Неверное описание слова данных");
			}
		}
	}
	
	return "";
}

int MApplication::USTANOVIT_NPK_MKO_impl(int& ID, int LINIYA, 
	int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, 
	int DLIT, QVariantList MASS1)
{
	static const int SWD_VALID_ZEROFLAGS = 0x0FFF0000; // из монитора
	
	return USTANOVIT_NPK_MKO_OS_impl(ID, LINIYA, ADR, PADR, NAPR,
		BV_NACHALO, BV_KONEC, DLIT, MASS1, SWD_VALID_ZEROFLAGS);
}

int MApplication::USTANOVIT_NPK_MKO_OS_impl(int& ID, int LINIYA, 
	int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, 
	int DLIT, QVariantList MASS1, int OS)
{
	QString err = CheckMkoMsgDescr(MASS1);
	if (!err.isEmpty())
	{
		LOG_AND_RETURN(QString("Неверный формат массива слов: %1").arg(err), 
			ARGUMENT_ERROR);
	}

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	ID = -1;
	mon->setupMkoXChgWatch(LINIYA, ADR, PADR,
		get_bv_seconds_double(BV_NACHALO), get_bv_seconds_double(BV_KONEC), 
		static_cast<double>(DLIT), MASS1, NAPR, OS, ID);

	if (ID == -1)
	{
		LOG_AND_RETURN("Ошибка монитора МКО при установке НПК", ARGUMENT_ERROR);
	}

	toProtocol(QString("Идентификатор операции контроля: %1").arg(ID));
	return SUCCESS;
}

int MApplication::SNYAT_NPK_MKO_impl(int ID)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool res;
	int state; 
	mon->terminateMkoXChgWatch(ID, res, state);

	XChgState xs_state = static_cast<XChgState>(state);
	toProtocol(QString("Состояние обмена %1 на момент снятия контроля: %2")\
		.arg(ID).arg(XChgStateNameResolver::getStateDescr(xs_state)));

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::DA_NPK_MKO_impl(int ID)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int state;

	mon->getXChgState(ID, state);

	XChgState xs_state = static_cast<XChgState>(state);
	toProtocol(QString("Состояние обмена %1: %2")\
		.arg(ID).arg(XChgStateNameResolver::getStateDescr(xs_state)));

	return (xs_state == XS_Seen) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::NET_NPK_MKO_impl(int ID)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int state;

	mon->getXChgState(ID, state);

	XChgState xs_state = static_cast<XChgState>(state);
	toProtocol(QString("Состояние обмена %1: %2")\
		.arg(ID).arg(XChgStateNameResolver::getStateDescr(xs_state)));

	return ((xs_state == XS_NotSeen) || (xs_state == XS_None)) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::POLUCHIT_SD_NPK_MKO_impl(int ID, QVariant& DANNYE)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	bool res;

	DANNYE.clear();

	mon->getMkoXChgMatchedMessages(ID, res, DANNYE);
	return res ? SUCCESS : LOGIC_ERROR;
}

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

	const ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	ProcessFrameInf::CBK_DATA_M cbk_data = pfi.getSortCBKData();
			
	int int_bv = decode_bv(BV);
	if(cbk_data.isEmpty())
		throw std::logic_error("Отсутствуют данные массива ВЧ");

	if(!cbk_data.contains(int_bv))
		throw std::logic_error("Отсутствуют данные для заданного БВ");

	auto bv_cbk_data = cbk_data[int_bv];

	if(!bv_cbk_data->contains(ProcessFrameInf::M23))
		throw std::logic_error("Отсутствует информация МЧИ кадре");

	QMap<WORD, WORD>* mchi_inf = bv_cbk_data->value(ProcessFrameInf::M23);
		
	std::copy(mchi_inf->begin(), mchi_inf->end(), std::back_inserter(word_list));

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
	QRegExp rx("^М(\\d{1,2})$");
	int tmp_ind = rx.indexIn(IMYA_MASSIVA);
	if(tmp_ind == -1)
		throw std::logic_error("Неверное имя массива");

	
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
	
	const ProcessFrameInf& pfi = (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getCBKInfDescriptor() : (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	ProcessFrameInf::CBK_DATA_M cbk_data = pfi.getSortCBKData();
	
	int int_bv = decode_bv(BV);
	if(cbk_data.isEmpty())
	{
		TIP_OSHIBKI = MArray::ABSENT_ARRAY;
		throw std::logic_error("Отсутствуют данные массива ВЧ");
	}
	auto keys = cbk_data.keys();
	if(!cbk_data.contains(int_bv))
	{
		TIP_OSHIBKI = MArray::ABSENT_ARRAY;
		throw std::logic_error("Отсутствуют данные для заданного БВ");
	}
	auto bv_cbk_data = cbk_data.value(int_bv);
	
	int m_ind = rx.cap(1).toInt() - 1;

	QString compare_res = "";
	if(bv_cbk_data && bv_cbk_data->contains(m_ind))
	{
		MArray::ERR_TYPE err_t;
		compare_res = pfi.compareData(bv_cbk_data->value(m_ind), &et_map, m_ind, err_t);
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

int MApplication::KONTROL_MASSIVA_UFK_VCH_impl(QString IMYA_MASSIVA, QString BV, QVariantList NOM1_ZNACH1)
{
	int res = SUCCESS;
	QRegExp rx("^М(\\d{1,2})$");
	int tmp_ind = rx.indexIn(IMYA_MASSIVA);
	if(tmp_ind == -1)
		throw std::logic_error("Неверное имя массива");

	QString cur_mode = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->get_mode() : \
		(*getModuleReference<MKPRMModule>())->get_mode();
	if(cur_mode.isEmpty())
		throw std::logic_error("Режим приема МКПА не установлен. Контроль невозможен");

	const ProcessFrameInf& pfi = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->getCBKInfDescriptor() : \
		(*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	ProcessFrameInf::CBK_DATA_M cbk_data = pfi.getSortCBKData();
	
	int int_bv = decode_bv(BV);

	if(cbk_data.isEmpty())
		throw std::logic_error("Отсутствуют данные массива ВЧ");

	if(!cbk_data.contains(int_bv))
		throw std::logic_error("Отсутствуют данные для заданного БВ");

	auto bv_cbk_data = cbk_data.value(int_bv);

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	
	int arrID = rx.cap(1).toInt();
	QVariantList arrData;
	double rawSeconds = get_bv_seconds_double(BV);
	mon->getMArray_MBK04(arrData, arrID, rawSeconds);
	arrID -= 1;

	QMap<WORD, WORD> ufk_map;//Перегоняем данные УФК

	if(ufk_map.isEmpty())
		throw std::logic_error("Отсутствуют данные УФК");

	for(auto itr(arrData.begin()), end(arrData.end()); itr != end; ++itr)
	{
		int nom = std::distance(arrData.begin(), itr);
		ufk_map.insert(nom, itr->toInt());
	}

	toProtocol("Сравнение массива ВЧ c массивом УФК");
	QString compare_res = "";
	if(bv_cbk_data && bv_cbk_data->contains(arrID))
	{
		MArray::ERR_TYPE err_t;
		compare_res = pfi.compareData(bv_cbk_data->value(arrID), &ufk_map, arrID, err_t);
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
		compare_res = pfi.compareData(bv_cbk_data->value(arrID), &et_map, arrID, err_t);

		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
		MArray::ERR_TYPE err_t_ufk;
		toProtocol("Сравнение массива УФК c массивом эталонов");
		compare_res = pfi.compareData(&ufk_map, &et_map, arrID, err_t_ufk);

		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
	}
	return res;
}
