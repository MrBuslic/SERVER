#include "application.h"
#include "OmnibusASN.h"
#pragma warning (push, 0)
#include "OKReader.h"
#include <boost/assign/list_of.hpp>
#include <numeric>
#include "unmbkoi.h"
#pragma warning (pop)
class OKFormer
{
	typedef QMap<int/*Подадр*/, QPair<int/*макс слово*/, QVariantList/*Полученный ответ*/> > SUBADR_DESC;
	typedef QMap<int/*Адр*/,  SUBADR_DESC> ADR_DESC;
	typedef QVector<const OKDesc const*> OKS_TABLE;

public:
	//Сгруппировать сигналы
	void FormGroupQuery(const QVariantList& NOMER1)
	{
		for(int i = 0; i < NOMER1.count();  ++i)
		{
			//Прочитать таблицу, вытащить адрес, подадрес, количество считываемых слов данных
			OKS_TABLE::value_type desc = cntrl.getDescByNom(NOMER1[i].toInt());
			groups[desc->get<0>()][desc->get<1>()].first = max(groups[desc->get<0>()][desc->get<1>()].first, desc->get<2>());
			oks.push_back(desc);
		}
	}
	void GetOKData(MApplication* mapp, const OMNIBUSModuleDevice& dev_mko)
	{
		//Получаем данные для всех групп ОК
		ADR_DESC::const_iterator adrs = groups.constBegin();
		for(; adrs != groups.constEnd(); ++adrs)
		{
			SUBADR_DESC::const_iterator sadrs = (*adrs).constBegin();
			for(; sadrs != (*adrs).constEnd(); ++sadrs)
			{
				//Сформировать команду для чтения заданного ОК
				if(mapp->CHTENIE_AB(adrs.key(), sadrs.key(), sadrs.value().first, dev_mko.hasTPOConnected()) > 0)
					throw std::exception("Ошибка чтения ОК");

				//Дождаться прихода ответа
				groups[adrs.key()][sadrs.key()].second = dev_mko.Data_Received();
			}
		}
	}
	void FormResultVector(QVariantList* IMYA_MASSIVA)
	{
		for(int i = 0; i < oks.count(); ++i)
		{
			//Если слов пришло меньше чем ожидали
			if(groups[oks[i]->get<0>()][oks[i]->get<1>()].second.size() < oks[i]->get<2>())
				throw std::exception(QString("Получено %1 слов, ожидалось %2. Адрес %3 подадрес %4").arg(groups[oks[i]->get<0>()][oks[i]->get<1>()].second.size()).
																									 arg(oks[i]->get<2>()).
																									 arg(oks[i]->get<0>()).
																									 arg(oks[i]->get<1>()).toLocal8Bit());
			
			unsigned short val = groups[oks[i]->get<0>()/*адр*/][oks[i]->get<1>()/*подадр*/].second[oks[i]->get<2>() - 1/*индекс слова*/].toInt();
			std::pair<unsigned short, unsigned short> bits = oks[i]->get<3>().bits;

			val = val <<  (15 - oks[i]->get<3>().bits.second);
			val = val >> ((15 - oks[i]->get<3>().bits.second) + oks[i]->get<3>().bits.first);
			
			//Проверяем на допустимые значения
			if(!oks[i]->get<3>().conts.empty())
			{
				if(std::find_if(oks[i]->get<3>().conts.begin(), oks[i]->get<3>().conts.end(), (&bl::_1)->*&OK_CONSTANT::m_const == val) == oks[i]->get<3>().conts.end())
					throw std::exception(QString("Получена запрещенная комбинация %1 по адресу %2/%3 в битах %4-%5 %6 слова").
												 arg(val).arg(oks[i]->get<0>()).arg(oks[i]->get<1>()).
												 arg(oks[i]->get<3>().bits.first).arg(oks[i]->get<3>().bits.second).arg(oks[i]->get<2>()).toLocal8Bit());
			}

			IMYA_MASSIVA->push_back(val);
		}
	}
	void FormOKK(QVariantList& res)
	{
		for(int i = 0; i < oks.count(); ++i)
		{
			//Если слов пришло меньше чем ожидали
			if(groups[oks[i]->get<0>()][oks[i]->get<1>()].second.size() < oks[i]->get<2>())
				throw std::exception(QString("Получено %1 слов, ожидалось %2. Адрес %3 подадрес %4").arg(groups[oks[i]->get<0>()][oks[i]->get<1>()].second.size()).
																									 arg(oks[i]->get<2>()).
																									 arg(oks[i]->get<0>()).
																									 arg(oks[i]->get<1>()).toLocal8Bit());
			
			res << groups[oks[i]->get<0>()/*адр*/][oks[i]->get<1>()/*подадр*/].second[oks[i]->get<2>() - 1/*индекс слова*/];
		}
	}
	bool checkOKK(const QVariantList& znach)
	{
		bool res = true;
		auto itr = znach.constBegin();
		QString msg = "";

		for(int i = 0; i < oks.count(); ++i)
		{
			//Если слов пришло меньше чем ожидали
			if(groups[oks[i]->get<0>()][oks[i]->get<1>()].second.size() < oks[i]->get<2>())
				throw std::exception(QString("Получено %1 слов, ожидалось %2. Адрес %3 подадрес %4").arg(groups[oks[i]->get<0>()][oks[i]->get<1>()].second.size()).
																									 arg(oks[i]->get<2>()).
																									 arg(oks[i]->get<0>()).
																									 arg(oks[i]->get<1>()).toLocal8Bit());
			
			unsigned short val = groups[oks[i]->get<0>()/*адр*/][oks[i]->get<1>()/*подадр*/].second[oks[i]->get<2>() - 1/*индекс слова*/].toInt();
			if(val != itr->toInt())
			{
				msg += QString("Ошибка сранения ОКК. Адрес %1 подадрес %2. Ожидалось %3, получено %4\r\n").	arg(oks[i]->get<0>()).
																											arg(oks[i]->get<1>()).
																											arg(itr->toInt()).
																											arg(val);
				res = false;
			}
			++itr;
		}
		if(!res)
			throw std::exception(msg.toLocal8Bit());

		return res;
	}
private:
	OKController cntrl;
	ADR_DESC groups;
	OKS_TABLE oks;

};

bool checkVariants(const QVariant& v1, const QVariant& v2)
{
	return v1.toInt() < v2.toInt();
}

bool checkVariantsInts(const QVariant& v1, const int& v2)
{
	return v1.toInt() < v2;
}

int MApplication::NOMER_OK_impl(QVariantList IMYA, QVariantList& NOMER)
{
    return NOT_IMPLEMENTED;
}

int MApplication::IMYA_OK_impl(QVariantList NOMER, QVariantList& IMYA)
{
    return NOT_IMPLEMENTED;
}

int MApplication::CHTENIE_OK_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)//+
{
	/* IMYA_MASSIVA - имя массива для записи значений ОК
	 * NOMER1 - условные номера ОК для чтения
	 */
	int res = 0;

	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

		OKFormer frm;

		frm.FormGroupQuery(NOMER1);
		frm.GetOKData(this, *(*tmp_handler));
		frm.FormResultVector(&IMYA_MASSIVA);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}
	return res;
}

int CheckLists(const QVariantList& A, const QVariantList& B)
{
	return A == B ? 0 : LOGIC_ERROR;
}

int MApplication::FormKeyVal(const QVariantList& src, QVariantList* K, QVariantList* V)
{

	for(auto itr = src.constBegin(); itr != src.constEnd(); ++itr)
	{
		K->append(itr->toList().at(0));
		V->append(itr->toList().at(1));
	}

	return 0;
}

QVariantList MApplication::getOKKData(const QVariantList& NOMER1)
{
	OMNIBUSModule& omnibus_handler = getModuleReference<OMNIBUSModule>();

	OKFormer frm;
	//Проверка на допустимость номеров ОК
	OKController::checkOKNumsValid(NOMER1);
	//Передача ТПО номеров ОК
	omnibus_handler.SendDir(QList<QVariant>() << OMNIBUSModuleDevice::READ_OK, NOMER1, 2000);
			
	return (*omnibus_handler)->Data_Received();
}

int MApplication::KONTROL(const QVariantList& NOM1_ZNACH1, int  (MApplication::*Former)  (const QVariantList&, QVariantList*, QVariantList*), 
														   int  (MApplication::*Executer)(QVariantList&, QVariantList),
														   int (*Comp)(const QVariantList&, const QVariantList&))
{
	QVariantList keys;
	QVariantList vals;
	QVariantList res_vals;

	int res = 0;

	if(res = (this->*Former)(NOM1_ZNACH1, &keys, &vals))
		return res;

	if(res = (this->*Executer)(res_vals, keys))
		return res;

	return (Comp)(res_vals, vals);
}

int MApplication::KONTROL_OK_impl(QVariantList NOM1_ZNACH1)//+
{
	int res = SUCCESS;

	try
	{
		res = KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OK, &CheckLists);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}

	return res;
}
int MApplication::CHTENIE_OKK_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	int res = 0;
	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

		OKFormer frm;

		frm.FormGroupQuery(NOMER1);
		frm.GetOKData(this, *(*tmp_handler));
		
		frm.FormOKK(IMYA_MASSIVA);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}

	return res;
}

int MApplication::KONTROL_OKK_impl(QVariantList NOM1_ZNACH1)//+
{
	int res = 0;

	try
	{
		QVariantList keys;
		QVariantList vals;

		FormKeyVal(NOM1_ZNACH1, &keys, &vals);

		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

		OKFormer frm;
		frm.FormGroupQuery(keys);
		frm.GetOKData(this, *(*tmp_handler));

		if(!frm.checkOKK(vals))
			res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}
	return res;
}
int MApplication::CHTENIE_OK_CO_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)//+
{
	int res = 0;
	try
	{
		IMYA_MASSIVA = getOKKData(NOMER1);
		//В первых десяти битах - номер ОК
		for(int i = 0; i < IMYA_MASSIVA.size(); ++i)
			IMYA_MASSIVA[i] = IMYA_MASSIVA[i].toInt() >> 10;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}
	return res;
}
int MApplication::KONTROL_OK_CO_impl(QVariantList NOM1_ZNACH1)//+
{
	int res = 0;
	try
	{
		res = KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OK_CO, &CheckLists);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}
	return res;
}
int MApplication::CHTENIE_OKK_CO_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	int res = 0;
	try
	{
		for(int i = 0; i < NOMER1.size(); ++i)
			NOMER1[i] = NOMER1[i].toInt() | 0x400;

		IMYA_MASSIVA = getOKKData(NOMER1);

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}
	return res;
}

int MApplication::KONTROL_OKK_CO_impl(QVariantList NOM1_ZNACH1)
{
	int res = 0;
	try
	{
		res = KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OKK_CO, &CheckLists);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = LOGIC_ERROR;
	}
	return res;
}

int MApplication::CHTENIE_ARU_MBK02_impl(int NOM, QString LIN, int& IMYA)
{
	try
	{
		bool tpo_flag;
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		USTANOVIT_OBMEN_MKO(1);

		tpo_flag = (*tmp_handler)->hasTPOConnected();
		
		int znach = LIN == "основная" ? 0x504D : 0x504E; //запуск АЦП??
		QVariantList sdn;
		sdn << QVariant(QVariantList() << 0 << znach);
		tmp_handler.ExecuteFromList("УМПВН-02", sdn, tpo_flag);

		Sleep(10);//так и написано в прил. 1

		tmp_handler.ExecuteFromList("ОКЛКА6-02", QVariantList(), tpo_flag);

		if ((KONTROL_OS(0x1000)&&KONTROL_OS(0x1100)) != SUCCESS)
			return LOGIC_ERROR;

		if(KONTROL_SD(5, 0x5061+(LIN != "основная")) != SUCCESS)
			return LOGIC_ERROR;
		
		tmp_handler.ExecuteFromList("ОК3Р732-02", QVariantList(), tpo_flag);

		if ((KONTROL_OS(0x1000)&&KONTROL_OS(0x1100)) != SUCCESS)
			return LOGIC_ERROR;

		if (QueryMKOBuf().count() < NOM)
		{
			toProtocol("Прочитано недостаточно данных");
			return LOGIC_ERROR;
		}
		unsigned int wd = QueryMKOBuf().at(NOM-1).toUInt();

		if (wd & 0xF000) //12-15 разряд
		{
			toProtocol("Наличие \"1\" в неинформационных разрядах");
			return LOGIC_ERROR;
		}

		bool tmp = (LIN != "основная");
		if ((tmp != ((wd & 0x800)!=0)) && (tmp == ((wd & 0x400)!=0))) //разрады линии должны соответствовать
		{
			toProtocol("несоответствие каналу входов");
			return LOGIC_ERROR;
		}
		IMYA = wd & 0x3FF;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}

//std::tuple<int, int> MApplication::Get_OKA_MBK07()
//{
//
//}

int MApplication::CHTENIE_OKA_MBK07_impl()
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	bool tpo_flag = (*omni)->hasTPOConnected();
	omni.ExecuteFromList("ОК2МБК07-07", QVariantList(), tpo_flag);

	int osVal = get_OS();
	if (osVal & 0xFEFF != 3800)
		return LogAndReturn("Неожидаемое ОС при чтении ОКА МБК07", LOGIC_ERROR);

	QVariantList reply = QueryMKOBuf();
	if (reply.length() < 2)
		return LogAndReturn("Короткий ответ МБК07", LOGIC_ERROR);

	int reply_w0 = reply[0].toInt() & 0x0FFF, reply_w1 = reply[1].toInt() & 0x0FFF;
	toProtocol(QString("ОКА МБК07: 0х%1, 0х%2")\
		.arg(reply_w0, 0, 16)
		.arg(reply_w1, 0, 16));

	return SUCCESS;
}
int MApplication::KONTROL_OKA_MBK07_impl(QString PAR)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	bool tpo_flag = (*omni)->hasTPOConnected();
	omni.ExecuteFromList("ОК2МБК07-07", QVariantList(), tpo_flag);

	int osVal = get_OS();
	if (osVal & 0xFEFF != 3800)
		return LogAndReturn("Неожидаемое ОС при чтении ОКА МБК07", LOGIC_ERROR);

	QVariantList reply = QueryMKOBuf();
	if (reply.length() < 2)
		return LogAndReturn("Короткий ответ МБК07", LOGIC_ERROR);

	int reply_w0 = reply[0].toInt() & 0x0FFF, reply_w1 = reply[1].toInt() & 0x0FFF;

	// Определение контролируемых значений
	enum controlMode
	{
		Pow_1    = (1<<0),
		Pow_2    = (1<<1),
		Pow_Both = Pow_1 | Pow_2
	};

	static std::map<QString, controlMode> modeMap = boost::assign::map_list_of\
		("контроль_07Мщ1ОКА", Pow_1)
		("контроль_07Мщ2ОКА", Pow_2)
		("контроль_07Мщ1ОКАи07Мщ2ОКА", Pow_Both);

	auto modePar = modeMap.find(PAR);
	if (modePar == modeMap.end())
		return LogAndReturn(QString("Неверное название режима %1").arg(PAR), ARGUMENT_ERROR);
	controlMode mode = modePar->second;

	// Расчёт цены деления
	const double MAX_OKA = 5.004, MIN_OKA = 0.504;
	static double measurementTick = MAX_OKA / static_cast<double>(1 << 12 - 1);

	double Pow_FSMU = reply_w0 * measurementTick, Pow_FSVU = reply_w1 * measurementTick;

	// ...
	bool errFlag = false;
	auto checkFn = [&](double val){ return ((val > MIN_OKA) && (val < MAX_OKA)); } ;
	if ((mode & Pow_1) && (!checkFn(Pow_FSMU)))
	{
		toProtocol(QString("Значение мощности ФСМУ НЕ НОРМА: %1").arg(Pow_FSMU));
		errFlag = true;
	}

	if ((mode & Pow_2) && (!checkFn(Pow_FSVU)))
	{
		toProtocol(QString("Значение мощности ФСВУ НЕ НОРМА: %1").arg(Pow_FSMU));
		errFlag = true;
	}

	return errFlag ? LOGIC_ERROR : SUCCESS;
}

int MApplication::KONTROL_OKA_BECH_E_impl()
{
	bool okFlag = true;
	try
	{
		OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
		bool tpo_flag = (*omni)->hasTPOConnected();
		omni.ExecuteFromList("ОКБЭЧ-05", QVariantList(), tpo_flag);

		Sleep(100); //todo FIXME
		int osVal = get_OS();
		if (osVal & 0xFEFF != 0x2800)
			return LogAndReturn("Неожидаемое ОС при чтении ОКА БЭЧ", LOGIC_ERROR);

		QVariantList reply = QueryMKOBuf();
		if (reply.length() < 8)
			return LogAndReturn("Неожиданная длина ответной посылки", LOGIC_ERROR);

		for (int i=4; i<8; i++)
		{
			short replyWord = static_cast<short>(reply[i].toInt());
			if (replyWord & 0x8000)
			{
				toLog(QString("Неисправность АЦП №%1").arg(i-4));
				okFlag = false;
			}
			if (replyWord & 0x3800)
			{
				toLog(QString("Ненулевые символы в разрядах 12 - 14 СД №%1").arg(i));
				okFlag = false;
			}
		};
		if (!okFlag)
			return LogAndReturn(QString("СД 4-7: 0x%1, 0x%2, 0x%3, 0x%4").arg(reply[4].toInt(), 0, 16).arg(reply[5].toInt(), 0, 16).arg(reply[6].toInt(), 0, 16).arg(reply[7].toInt(), 0, 16), LOGIC_ERROR);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	};


	return SUCCESS;
}


int MApplication::check_kiak(QString IMYA, bool tpo_flag)
{
	KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(IMYA));
	if (itr == kiak_commands.end())
	{
		toProtocol(tr("Выполнение невозможно. Команда не найдена"));
		return LOGIC_ERROR;
	}

	if(!check_kiak_words(itr->first, 0xFFFF))
		return LOGIC_ERROR;


	if(itr->second.get<2>() == 29)//если матричная команда (подадрес = 29)
	{
		ZAPIS_AB(itr->second.get<1>(), 17, QVariantList() << 0x200D << 0x210D << 0x220D, tpo_flag);
		ZAPIS_AB(itr->second.get<1>(), 17, QVariantList() << 0x200E << 0x210E << 0x220E, tpo_flag);
	}
	else
	{
		ZAPIS_AB(4, 17, QVariantList() << 0x300E << 0x310E << 0x320E, tpo_flag);
		ZAPIS_AB(4, 17, QVariantList() << 0x300D << 0x310D << 0x320D, tpo_flag);
	}

	if(!check_kiak_words(itr->first, 0xFF00))
		return LOGIC_ERROR;

	return 0;

}

bool MApplication::check_kiak_words(int nom, int mask)
{
	bool res = true;

	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
		bool tpo_flag = (*tmp_handler)->hasTPOConnected();
		KIAK_COMMANDS::iterator itr = kiak_commands.find(nom);
		if (itr == kiak_commands.end())
		{
			toProtocol(tr("Выполнение невозможно. Команда не найдена"));
			return false;
		}
	
		INT_VECT tmp_vect = itr->second.get<3>();
		if(CHTENIE_AB(itr->second.get<1>(), itr->second.get<2>(), tmp_vect.size()*2, tpo_flag))
		{
			toProtocol(tr("Выполнение невозможно. Ошибка чтения данных по МКО."));
			return false;
		}

		QVariantList sd = (*tmp_handler)->Data_Received();
		for (int i =0; i<tmp_vect.size(); i++)
		{
			if(sd.at(2*i).toInt() != sd.at(2*i+1).toInt())
			{
				toProtocol(QString("Несравнение ответов основного и резервного выходов МВКУ: \n   0x%1 0x%2").arg(sd.at(2*i).toInt(),4,16,QChar('0')).arg(sd.at(2*i+1).toInt(),4,16,QChar('0')));
				res = false;
			}
			else
			{
				if(sd.at(2*i).toInt()!=(tmp_vect[i]&mask))
				{
					toProtocol(QString("Несравнение ответов МВКУ с эталоном: \n   0x%1 0x%2").arg(sd.at(2*i).toInt(),4,16,QChar('0')).arg(tmp_vect[i]&mask,4,16,QChar('0')));
					res = false;
				}
			}

		}

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = false;
	}
	return res;
}
int MApplication::KONTROL_KIAK_impl(QString IMYA) 
{
	MDSModule* mds_handler;
	try
	{
		mds_handler = &getModuleReference<MDSModule>();
	}
	catch(std::exception& err)
	{
		if (!ask_user("ЦБК включен?"))
			return LOGIC_ERROR;
	}
	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
		bool tpo_flag = (*tmp_handler)->hasTPOConnected();
		if((*tmp_handler)->getController((*tmp_handler)->getSourceChannel()) != NULL)
		{
			toProtocol(tr("Выполнение невозможно. МКПА - КШ"));
			return LOGIC_ERROR;
		}

		if(mds_handler && (!mds_handler->checkCBKtelemetry()))
		{
			toProtocol(tr("Выполнение невозможно. ЦБК выключен"));
			return LOGIC_ERROR;
		}

		return check_kiak(IMYA, tpo_flag);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}
int MApplication::KONTROL_KIAK_NEP_impl(QString IMYA)
{
	MDSModule* mds_handler = nullptr;
	try
	{
		mds_handler = &getModuleReference<MDSModule>();
	}
	catch(std::exception& err)
	{
		if (!ask_user("ЦБК включен?"))
			return LOGIC_ERROR;
	}
	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
		bool tpo_flag = (*tmp_handler)->hasTPOConnected();
		if((*tmp_handler)->getController((*tmp_handler)->getSourceChannel()) != NULL)
		{
			toProtocol(tr("Выполнение невозможно. МКПА - КШ"));
			return LOGIC_ERROR;
		}

		if(mds_handler && (!mds_handler->checkCBKtelemetry()))
		{
			toProtocol(tr("Выполнение невозможно. ЦБК выключен"));
			return LOGIC_ERROR;
		}

		return check_kiak(IMYA, tpo_flag);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}


int MApplication::NACHAT_KONTROL_AI_impl()
{
	try
	{
		ADSModule& tmp_ads = getModuleReference<ADSModule>();
		MN8Module& tmp_mn8 = getModuleReference<MN8Module>();
		(*tmp_mn8)->start_measuring();
		tmp_ads.switch_to_device(1)->start_measuring();
		tmp_ads.switch_to_device(2)->start_measuring();
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

int MApplication::KONTROL_AI_impl(QVariantList NOMER1) 
{
	try
	{
		INT_VECT ads_vect;
		INT_VECT mn8_vect;
		if (NOMER1.count() == 0)
		{
			toProtocol("Список для контроля пуст");
			return ARGUMENT_ERROR;
		}
		for (int i = 0; i< NOMER1.count(); i++)
		{
			KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(NOMER1[i].toString()));
			if (itr == kiak_commands.end())
			{
				toProtocol(tr("Выполнение невозможно. Команда не найдена"));
				return LOGIC_ERROR;
			}
			ads_vect.insert(ads_vect.begin(), itr->second.get<4>().begin(), itr->second.get<4>().end());
			ads_vect.insert(ads_vect.begin(), itr->second.get<6>().begin(), itr->second.get<6>().end());
		}
		KIAK_COMMANDS::iterator itr= kiak_commands.find(get_num_by_name(NOMER1[0].toString()));
		bool await_flag = (itr->first<401 || itr->first>416)/*если не КУУКП*/||getModuleReference<STUFFModule>().MVKU_Poll();
		int ads_num = (itr->first<1000)?2:1; // <1000 - релейные комманды, остальные - матричные
		int tmp_empty_ads = (ads_num==1)?2:1;
		ADSModule& tmp_ads = getModuleReference<ADSModule>();
		MN8Module& tmp_mn8 = getModuleReference<MN8Module>();
		while( !(*tmp_mn8)->get_received_flag() && !(*tmp_mn8)->get_time_ended() )
		{
			Sleep(100);
			QApplication::processEvents();
		}
		boost::shared_ptr<ADSModuleDevice> empty_ads_dev = tmp_ads.switch_to_device(tmp_empty_ads);
		boost::shared_ptr<ADSModuleDevice> ads_dev = tmp_ads.switch_to_device(ads_num);
		empty_ads_dev->get_data();
		bool empty_ads_flag = empty_ads_dev->get_data_changed();
		ads_dev->get_data();
		bool ai_flag = ads_dev->get_data_changed();
		if (!await_flag)
			if(!ai_flag)
			{
				toProtocol("Отсутствие АИ при отсутствии БС от УКП");
				return SUCCESS;
			}
			else
			{
				toProtocol("Наличие АИ при отсутствии БС от УКП");
				return LOGIC_ERROR;
			}
		else
			if(!ai_flag)
			{
				toProtocol("Отсутствие АИ");
				return LOGIC_ERROR;
			}
			else
			{	
				INT_VECT& tmp_vect = itr->second.get<5>();
				INT_VECT& tmp_vect2 = itr->second.get<7>();
				QList<int> tmp_plus_chan;
				QList<int> tmp_minus_chan;
				if (tmp_vect.size() > 0)
					tmp_minus_chan << tmp_vect[0];
				if (tmp_vect.size() > 1)
					tmp_plus_chan << tmp_vect[1];

				if (tmp_vect2.size() > 0)
					tmp_minus_chan << tmp_vect2[0];
				if (tmp_vect2.size() > 1)
					tmp_plus_chan << tmp_vect2[1];
				//toProtocol("Дошли до проверок");
				bool success_flag = true;
				bool ads_flag = ads_dev->check_data(ads_vect);
				success_flag &= ads_flag;
				if (!ads_flag)
				{
					QStringList tmp_list = ads_dev->get_err_list();
					//toProtocol(QString("размер списка адс - %1").arg(tmp_list.count()));
					for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
						toProtocol(*itr);

					toProtocol("Неверная информация на целевом АДС");
				}
				if(empty_ads_flag)
					toProtocol("Наличие информации на пустом АДС");
				success_flag &= !empty_ads_flag;
				bool mn8_flag = (*tmp_mn8)->check_data(tmp_plus_chan,tmp_minus_chan);
				if(!mn8_flag)
				{
					QStringList tmp_list = (*tmp_mn8)->get_err_list();
					//toProtocol(QString("размер списка мн8и - %1").arg(tmp_list.count()));
					for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
						toProtocol(*itr);

					toProtocol("Неверная информация на МН8И");
				}
				success_flag &= mn8_flag;

				return success_flag ? SUCCESS: LOGIC_ERROR;
				///проверка через мн8и
			}

	}
	catch(AI_Err& err)
	{
		toProtocol(QString("%1 код ошибки: %2").arg(err.what()).arg(err.code));
		return LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}

int MApplication::KONTROL_ZAPROS_impl(int N) 
{
	try
	{
		if (RAZRESHIT_PRERYV(QVariantList() << 8) != SUCCESS)
		{
			toProtocol("Не удалось установить разрешение прерывания");
			return LOGIC_ERROR;
		}
		getModuleReference<FOIModule>().kont_zapros(N);
		if (RAZRESHIT_PRERYV(QVariantList()) != SUCCESS)
		{
			toProtocol("Не удалось снять разрешение прерывания");
			return LOGIC_ERROR;
		}

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
};

///В РАЗРАБОТКЕ
int MApplication::KONTROL_SM_impl(QString IMYA_SM, QString L, double MIN, int T)
{

	bool err_flag = false;

	RFSWModule& tmp_handler = getModuleReference<RFSWModule>();
	static const std::map<QString, std::pair<int, int> > portMap = boost::assign::map_list_of\
		("СМ3", std::make_pair(1,1))
		("СМ4", std::make_pair(2,2))
		("СМ5", std::make_pair(3,3));

	auto portInfo = portMap.find(IMYA_SM);
	if (portInfo == portMap.end())
		return LogAndReturn("Контроль_СМ: неожиданное значение имени", LOGIC_ERROR);

	tmp_handler.switchPort(0, portInfo->second.first);
	tmp_handler.switchPort(1, portInfo->second.second);

	QString offline_line = "резервной";
	OSC5ModuleDevice::channels osc_chan, osc_chan_offline;
	OSC5ModuleDevice::sources osc_sync, osc_sync_offline;
	MSModuleDevice::channel ms_chan, ms_chan_offline;
	if (!L.compare("Р"))
	{
		offline_line     = "основной";
		ms_chan          = MSModuleDevice::CH_2;
		osc_chan         = OSC5ModuleDevice::CH_2;
		ms_chan_offline  = MSModuleDevice::CH_1;
		osc_chan_offline = OSC5ModuleDevice::CH_1;
		osc_sync         = OSC5ModuleDevice::CHAN_2;
		osc_sync_offline = OSC5ModuleDevice::CHAN_1;
	}
	else
	{
		ms_chan          = MSModuleDevice::CH_1;
		osc_chan         = OSC5ModuleDevice::CH_1;
		ms_chan_offline  = MSModuleDevice::CH_2;
		osc_chan_offline = OSC5ModuleDevice::CH_2;
		osc_sync         = OSC5ModuleDevice::CHAN_1;
		osc_sync_offline = OSC5ModuleDevice::CHAN_2;
	};

	//Настройка ОСЦ5
	OSC5ModuleDevice* osc_handler = getModuleReference<STUFFModule>().getOSC("СМ");
	///////////////////////////Начальные параметры//////////////////////////////////////////
	ViReal64 dt		= 5e-9; //Период дискретизации
	ViReal64 delay	= 6e-6; //Время измерения, предшествующее приходу синхрособытия 
	ViReal64 ev_lvl	= 2.0; //Уровень запускающего события
	ViReal64 time   = 20e-6; //Время измерения
	const ViInt32 pulse	= 20e-6 / 5e-9; //Количество регистрируемых отсчетов
	const int input_range = 10; //диапазон входного сигнала ± 10 В в обоих каналах
	////////////////////////////////////////////////////////////////////////////////////////

	osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, input_range, dt, time, delay);
	osc_handler->setConfigTrigger(false, osc_sync_offline, OSC5ModuleDevice::PULSE_FRONT, ev_lvl);

	/////////////////////////////4) Установить инструмент МС/////////////////////////////////
	MSModuleDevice* ms_module = (*getModuleReference<MSModule>());
	MSModuleDevice::channel dbg_chan = MSModuleDevice::CH_ALL;
	MSModuleDevice::syncSlope dbg_slope = MSModuleDevice::SLOPE_UP;
	//ms_module->set_input(ms_chan, MSModuleDevice::SLOPE_DOWN, true, false);
	ms_module->set_input(dbg_chan, dbg_slope, false, false);
	ms_module->config_IRQ(MSModuleDevice::CH_ALL, true); //ms_chan
	ms_module->allow_input(true);

	/////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////5)Запустить ОСЦ5////////////////////////////////////////////
	osc_handler->startMeasure();
	Sleep(5000);
	if(osc_handler->statusReady(osc_chan_offline))
	{
		ViReal64 t0 = 0; //Время начала измерений относительно момента синхронизации в секундах
		ViReal64 buff[pulse];//Массив результатов измерений
		osc_handler->readWaveform(osc_chan_offline, &t0, &dt, pulse, buff);
		OSC5ModuleDevice::par_map ev_calc_values = osc_handler->calculateValues(buff, dt, delay, pulse); 
		double pulse_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_WIDTH).toDouble();
		double high_lvl = ev_calc_values.value(OSC5ModuleDevice::HIGH_LEVEL).toDouble();
		toProtocol(QString("Неожидаемый сигнал на %1 линии %2, длительность %3, уровень %4")\
			.arg(offline_line).arg(IMYA_SM).arg(pulse_width).arg(high_lvl));
		err_flag = true;
	}
	else
		toProtocol(QString("Ожидаемое отсутствие сигнала на %1 линии %2").arg(offline_line).arg(IMYA_SM));
	/////////////////////////////////////////////////////////////////////////////////////////
	osc_handler->stopMeasure();	//6

	//////////////////7)Установить в ОСЦ5 те же параметры что и в п. 3///////////////////////
	osc_handler->setConfigTrigger(false, osc_sync, OSC5ModuleDevice::PULSE_FRONT, ev_lvl);

	/////////////////////////////////////////////////////////////////////////////////////////

	std::vector<long long int> msTimeStamps;
	msTimeStamps.reserve(T);

	std::vector<OSC5ModuleDevice::par_map> oscMeasurements;
	oscMeasurements.reserve(T);

	osc_handler->startMeasure(); //9
	ms_module->start(true); // FIXME: reset timer?

	for (time_t t = getTimeStamp(), endTime = getTimeStamp() + T; t < endTime; t = getTimeStamp())
	{
		if (ms_module->is_ready(ms_chan))
		{
			msTimeStamps.push_back(ms_module->getTime(ms_chan));
			ms_module->reset_IRQ();   // сброс флагов прерываний - новый цикл измерений
		}

		if (osc_handler->statusReady(osc_chan))
		{
			OSC5ModuleDevice::par_map ev_calc_values;
			ViReal64 buff[pulse];
			ViReal64 t0 = 0; 
			osc_handler->readWaveform(osc_chan, &t0, &dt, pulse, buff);
			oscMeasurements.push_back(osc_handler->calculateValues(buff, dt, delay, pulse));
			osc_handler->stopMeasure();

			osc_handler->startMeasure(); // новый цикл измерений
		}
		
		Sleep(20);
	}

	ms_module->config_IRQ(MSModuleDevice::CH_ALL, false);
	ms_module->allow_input(false);

	//if ((msTimeStamps.size() == 0) || (oscMeasurements.size() == 0))
	//	return LogAndReturn(QString("Отсутствие %1 на %2 линии").arg(IMYA_SM).arg(L), LOGIC_ERROR);
	toProtocol(QString("DEBUG: получено измерений от МС: %1, от ОСЦ: %2").arg(msTimeStamps.size()).arg(oscMeasurements.size()));

	if (msTimeStamps.size() < 2)
		return LogAndReturn(QString("Чтение меток МС: получено %1 измерений %2 на %3 линии")\
		.arg(msTimeStamps.size())\
		.arg(IMYA_SM)\
		.arg(L), LOGIC_ERROR);

	if (oscMeasurements.size() < 2)
		return LogAndReturn(QString("Чтение результатов ОСЦ: получено %1 измерений %2 на %3 линии")\
		.arg(oscMeasurements.size())\
		.arg(IMYA_SM)\
		.arg(L), LOGIC_ERROR);

	//14)
	for (auto it = msTimeStamps.begin(); it != msTimeStamps.end() - 1; ++it)
	{
		long long delta = (*(it+1) - *it);
		if (delta > 1.5E6)
			toProtocol("МС: Пропущена секундная метка");
		else if (delta < 0.8E6)
			toProtocol("МС: Лишняя секундная метка");

		if (abs(delta - 1E6) > 2)
			err_flag = true;
	}

	//15)
	for (auto it = oscMeasurements.begin(); it != oscMeasurements.end(); ++it)
	{
		size_t num = it - oscMeasurements.begin();
		OSC5ModuleDevice::par_map ev_calc_values = *it;

		double high_lvl = ev_calc_values.value(OSC5ModuleDevice::HIGH_LEVEL).toDouble();
		if((high_lvl  < MIN) && (high_lvl > 5))
		{
			toProtocol(QString("Измерение %1: Амплитуда %2 НЕ НОРМА").arg(num).arg(IMYA_SM));
			err_flag = true;
		}
		double front_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_RT).toDouble();
		if(front_width > 150e-9)
		{
			toProtocol(QString("Измерение %1: Фронт %2 НЕ НОРМА").arg(num).arg(IMYA_SM));
			err_flag = true;
		}
		double tail_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_FT).toDouble();
		if(tail_width > 150e-9)
		{
			toProtocol(QString("Измерение %1: Срез %2 НЕ НОРМА").arg(num).arg(IMYA_SM));
			err_flag = true;
		}
	}

	if (!err_flag)
		LogAndReturn(QString("Амплитуда, фронт, срез, длительность %1 НОРМА").arg(IMYA_SM), SUCCESS);

	return LOGIC_ERROR;
}
int MApplication::check_arr(QList<int> arr)
{
	int slovo=0;
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	int tmp_size = arr.count();
	SErrorLog::Instance().writeln("///////Стыковка////////");
	for (int i = 0; i< tmp_size; i++)
	{
		(*vvk_handler)->switch_chan_on(EI, arr.at(i));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(arr.at(i)).arg(tmp));
		slovo = slovo << 1;
		if ((tmp > 0) && (tmp <= 500))
			slovo += 1;
		(*vvk_handler)->switch_chan_off(EI, arr.at(i));
	}
	SErrorLog::Instance().writeln("///////////////////////");
	return slovo;
}


int MApplication::KONTROL_STYKOVKI_BKUPI_impl(int ETALON1, int ETALON2)
{
	try
	{
		//был бы физический смысл - сделал бы enum. а так....
		static QList<int> first_arr = QList<int>() << 59 << 67 << 65 << 69 << 68 << 60 << 66 << 64 << 62 << 63 << 61 << 10;
		static QList<int> second_arr = QList<int>() << 61 << 63 << 62 << 64 << 66 << 60 << 68 << 69 << 65 << 67 << 59 << 9;
		static QMap<int, QString> msg_map;
		msg_map.insert(0, "ЕК51, РХ125");
		msg_map.insert(1, "ЕК42, РХ7");
		msg_map.insert(2, "ЕК43, РХ5");
		msg_map.insert(3, "ЕК67, РХ101");
		msg_map.insert(4, "ЕК66, РХ128");
		msg_map.insert(5, "ЕК44, РХ120");
		msg_map.insert(6, "27В комм, РХ102");
		msg_map.insert(7, "ЕК47, РХ126");
		msg_map.insert(8, "ЕК48, РХ127");
		msg_map.insert(9, "ЕК54, РХ6");
		msg_map.insert(10, "ЕК46, РХ124");
		msg_map.insert(11, "27В некомм, РХ102");
		
		VVKModule& vvk_handler = getModuleReference<VVKModule>();
		IS4Module& is4_handler = getModuleReference<IS4Module>();
		(*is4_handler)->prepare_for_r();
		(*vvk_handler)->config_r();
		(*vvk_handler)->switch_chan_on(SUM, 9);
		bool res = true;
		int first_res = check_arr(first_arr);
		if (first_res != ETALON1)
		{
			toProtocol(QString("СЛОВО1 не равно ЭТАЛОН1: %1 %2").arg(first_res).arg(ETALON1));
			for (int i = 0; i< 16; i++)
				if ((first_res & (2 << i)) != (ETALON1 & (2 << i)))
					toProtocol(QString("Разряд %1 разъем %2").arg(i).arg(msg_map.value(i, "не используется")));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(SUM, 9);
		(*vvk_handler)->switch_chan_on(SUM, 10);
		int second_res = check_arr(second_arr);
		if (second_res != ETALON2)
		{
			toProtocol(QString("СЛОВО2 не равно ЭТАЛОН2: %1 %2").arg(second_res).arg(ETALON2));
			for (int i = 0; i< 16; i++)
				if ((second_res & (2 << i)) != (ETALON2 & (2 << i)))
					toProtocol(QString("Разряд %1 разъем %2").arg(i).arg(msg_map.value(i, "не используется")));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(SUM, 10);
		(*is4_handler)->stop_process();
		return res ? SUCCESS : LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

bool MApplication::check_map(styk_map& _map, int _ETALON)
{
	bool res = true;
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	int tmp_size = _map.count();
	for (int i = 0; i< tmp_size; i++)
	{
		if ((_ETALON & i) != 0)
		{
			(*vvk_handler)->switch_chan_on(SUM, _map[i].in1);
			(*vvk_handler)->switch_chan_on(EI, _map[i].in2);
			double tmp = (*is4_handler)->get_value();
			SErrorLog::Instance().writeln(QString::number(tmp));
			toLog(QString("каналы %1 %2 %3Ом").arg(_map[i].in1).arg(_map[i].in2).arg(tmp));
			if ((tmp <0)||(tmp > 500))
			{
				toProtocol(QString("Нет КС жгута %1").arg(_map[i].msg));
				res = false;
			}
			(*vvk_handler)->switch_chan_off(SUM, _map[i].in1);
			(*vvk_handler)->switch_chan_off(EI, _map[i].in2);
		}
	}
	return res;
}

int MApplication::KONTROL_STYKOVKI_PUOP_impl(int ETALON1, int ETALON2)
{
	bool res = true;


	styk_map map1;
	styk_map map2;

	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();

	map1.insert(0,	styk_str(1,	2,	"ЕП45"));
	map1.insert(1,	styk_str(3,	4,	"ЕК53"));
	map1.insert(2,	styk_str(5,	6,	"27 некоммутируемое"));
	map1.insert(3,	styk_str(7,	8,	"27 коммутируемое"));
	map1.insert(4,	styk_str(11, 12,	"ЕК42"));
	map1.insert(5,	styk_str(13, 14,	"ЕК67"));
	map1.insert(6,	styk_str(15, 16,	"ЕК43"));
	map1.insert(7,	styk_str(17, 18,	"ЕК64"));
	map1.insert(8,	styk_str(19, 20,	"ЕП26"));
	map1.insert(9,	styk_str(21, 22,	"ЕП27"));
	map1.insert(10,	styk_str(23, 24,	"ЕК54"));
	map1.insert(11, styk_str(25, 26,	"ЕФ51"));
	map1.insert(12,	styk_str(27, 28,	"ЕК44"));
	map1.insert(13,	styk_str(29, 30,	"ЕК46"));
	map1.insert(14,	styk_str(31, 32,	"ЕК47"));
	map1.insert(15,	styk_str(33, 34,	"ЕП22"));

	map2.insert(0,	styk_str(35,	36,	"ЕП23"));
	map2.insert(1,	styk_str(37,	38,	"ЕП24"));
	map2.insert(2,	styk_str(39,	40,	"ЕК31"));
	map2.insert(3,	styk_str(41,	42,	"ЕП28"));
	map2.insert(4,	styk_str(43,	44,	"ЕП30"));
	map2.insert(5,	styk_str(45,	46,	"ЕП29"));
	map2.insert(6,	styk_str(47,	48,	"ЕП10"));
	map2.insert(7,	styk_str(49,	50,	"ЕП11"));
	map2.insert(8,	styk_str(51,	52,	"ЕП48"));
	map2.insert(9,	styk_str(53,	54,	"ЕФ52"));
	map2.insert(10,	styk_str(55,	56,	"ЕФ125"));
	map2.insert(11,	styk_str(57,	58,	"ЕФ126"));

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	res &= check_map(map1, ETALON1);
	res &= check_map(map2, ETALON2);

	(*is4_handler)->stop_process();

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::int_KONTROL_ZAPROS(int T, const QVariantList& intSet1, const QVariantList& intSet2) 
{
 	if ((T<=10) || (T>36000))
	{
		toProtocol("Неверный диапазон Т");
		return ARGUMENT_ERROR;
	};

	ZADAT_DANNYE(1, 11, QVariantList() << T);
	if (SUCCESS != RAZRESHIT_PRERYV(intSet1))
	{
		toProtocol("Ошибка установки маски (1)");
		return LOGIC_ERROR;
	};

	(*getModuleReference<OMNIBUSModule>())->waitIRQ(0, (T+1) * 1000);

	if (SUCCESS != RAZRESHIT_PRERYV(intSet2))
	{
		toProtocol("Ошибка установки маски (2)");
		return LOGIC_ERROR;
	};

	return SUCCESS;
};

int MApplication::KONTROL_ZAPROS0_impl(int T) 
{
	if ((T<=10) || (T>36000))
	{
		toProtocol("Неверный диапазон Т");
		return ARGUMENT_ERROR;
	}
	OmnibusASN omnibus_ASN;

	auto& omni_handler = getModuleReference<OMNIBUSModule>();
	omni_handler.send_directive("ZAPROS_0", QList<QVariant>() << T << 0x0A0A);
	bool res = omnibus_ASN.waitASN(T*1000);
	toProtocol(omnibus_ASN.get_string());
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_ZAPROS5_impl(int T)
{
	return int_KONTROL_ZAPROS(T, QVariantList() << 1 << 5,  QVariantList() << 1);
}

//int MApplication::KONTROL_OOCH_impl(int N, int T, int DOP, QString IMYA) {return NOT_IMPLEMENTED;}
//int MApplication::KONTROL_SOCH_impl(int N, int T, int DOP, QString IMYA) {return NOT_IMPLEMENTED;}
//int MApplication::KONTROL_DZCH_impl(int N, int T, int DOP, QString IMYA) {return NOT_IMPLEMENTED;}
int MApplication::KONTROL_FSHV_impl(int T, int DOP) 
{
	if ((T <= 30) || (T > 50000) || (DOP <= 0) || (DOP > 500000))
		return LogAndReturn("Неверные аргументы", ARGUMENT_ERROR);

	if ((*getModuleReference<OMNIBUSModule>())->getController(CHANNEL_2) != NULL)
		return LogAndReturn("Выполнение невозможно. МКПА - контроллер шины", LOGIC_ERROR);

	std::bitset<32> tele = (int)(*getModuleReference<CBKModule>())->getTele();

	QList<QString> chans;
	chans << "ВП1" << "ВП2" << "ВП3" << "ВП4";
	bool cbkAtLeastOneVMOn = false;
	for (auto it = chans.begin(); it!= chans.end(); ++it)
		cbkAtLeastOneVMOn |= tele.test((*getModuleReference<CBKModule>())->get_Chan(*it));

	if (!cbkAtLeastOneVMOn)
		return LogAndReturn("ЦБК выключен, выполнение невозможно", LOGIC_ERROR);

	std::vector<double> deltaList;
	int tmp = getTimeStamp();
	for (time_t currTime = tmp, endTime = tmp + T; currTime < endTime; currTime = getTimeStamp())
	{
		static const int internalLoopTime = 12;
		int intLoopStart = currTime;
		while (getTimeStamp() < intLoopStart + internalLoopTime)
		{
			if (int res = CHTENIE_AB_TPO(5, 1, 10))
				return LogAndReturn("Ошибка чтения данных", res);

			if ((get_OS() & SWD1553_SRQ) == 0)
			{
				if (getTimeStamp() > intLoopStart + internalLoopTime)
					return LogAndReturn("Нет запроса на обслуживание от БЭЧ", LOGIC_ERROR);
				else 
				{
					Sleep(1000);
					continue;
				}
			};

			QVariantList data = QueryMKOBuf();
			if (data.length() < 4)
				return LogAndReturn("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

			int sd2 = data[1].toInt();
			if ((sd2 & 0x1) == 0)
			{
				if (getTimeStamp() > intLoopStart + internalLoopTime)
				{
					int sd4 = data[3].toInt();
					if (sd4 & 0x8000)
						return LogAndReturn("Нет прихода СМ от АСН на БЭЧ", LOGIC_ERROR);
					else
						return LogAndReturn("Нет информации от ФШВ БЭЧ", LOGIC_ERROR);
				}
				else 
				{
					Sleep(1000);
					/// !! - нет сброса таймера - ср.: след. оператор
					continue;
				}
			};
			break; // все проверки прошли - выполняем обработку дальше
		};

		QVariantList data = QueryMKOBuf();
		if (data.length() < 5)
			return LogAndReturn("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

		WORD sd3 = data[2].toInt();
		WORD sd4 = data[3].toInt();
		int diffCode = (sd4 & 0x7FF) << 16 | sd3;
		double timeCode = 0.1E-6 * diffCode;

		deltaList.push_back(timeCode);
	}

	auto minmax = std::minmax_element(deltaList.begin(), deltaList.end());
	double deltaToCompare = (*minmax.second - *minmax.first) / 2;
	assert(deltaToCompare > 0);
	if (deltaToCompare > (DOP * 1E-6)) 
		return LogAndReturn(QString("Расхождение шкал: доп=%1 мкс, полуразность=%2").arg(DOP * 1E-6).arg(deltaToCompare), LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::KONTROL_FINIK_impl(int T, QString SM, int DOP) 
{
	int signMod = 2;
	if (!SM.compare("плюс"))
		signMod = 1;
	else if (!SM.compare("минус"))
		signMod = -1;
	else if (!SM.compare("без_знака"))
		signMod = 0;

	if ((T <= 10) || (T > 50000) || (DOP <= 0) || (DOP > 135000000) || (signMod == 2))
		return LogAndReturn("Неверные аргументы", ARGUMENT_ERROR);

	if ((*getModuleReference<OMNIBUSModule>())->getController(CHANNEL_2) != NULL)
		return LogAndReturn("Выполнение невозможно. МКПА - контроллер шины", LOGIC_ERROR);

	std::bitset<32> tele = (int)(*getModuleReference<CBKModule>())->getTele();

	QList<QString> chans;
	chans << "ВП1" << "ВП2" << "ВП3" << "ВП4";
	bool cbkAtLeastOneVMOn = false;
	for (auto it = chans.begin(); it!= chans.end(); ++it)
		cbkAtLeastOneVMOn |= tele.test((*getModuleReference<CBKModule>())->get_Chan(*it));

	if (!cbkAtLeastOneVMOn)
		return LogAndReturn("ЦБК выключен, выполнение невозможно", LOGIC_ERROR);

	typedef std::pair<DWORD, int> measureRes;	// храним время по точному таймеру, код расхождения
	QList<measureRes> measureHistory;

	for (time_t currTime = getTimeStamp(), endTime = getTimeStamp() + T; currTime < endTime; currTime = getTimeStamp())
	{
		static const int internalLoopTime = 6;
		int intLoopStart = currTime;
		while (getTimeStamp() < intLoopStart + internalLoopTime)
		{
			if (int res = CHTENIE_AB_TPO(5, 1, 10))
				return res;

			if ((get_OS() & SWD1553_SRQ) == 0)
			{
				if (getTimeStamp() > intLoopStart + internalLoopTime)
					return LogAndReturn("Нет информации от ФИНИК", LOGIC_ERROR);
				else 
				{
					Sleep(1000);
					// FIXME: проверить, действительно ли надо сбрасывать время цикла
					// см. предыдущий оператор
					//intLoopStart = timestamp(); // заново ждём 6 секунд
					continue;
				}
			};

			QVariantList data = QueryMKOBuf();
			if (data.length() < 2)
				return LogAndReturn("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

			int sd2 = data[1].toInt();
			if ((sd2 & 0x2) == 0)
			{
				if (getTimeStamp() > intLoopStart + internalLoopTime)
					return LogAndReturn("Нет информации от ФИНИК БЭЧ", LOGIC_ERROR);
				else 
				{
					Sleep(1000);
					continue;
				}
			};
			break; // все проверки прошли - выполняем обработку дальше
		};

		QVariantList data = QueryMKOBuf();
		if (data.length() < 10)
			return LogAndReturn("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

		WORD SD9 = data[8].toInt();
		WORD SD10 = data[9].toInt();
		int diffCode = (SD10 & 0x7FF) << 16 | SD9;

		measureHistory.push_back(std::make_pair(timeGetTime(), diffCode));
	};

	// чтение выполнено, обсчитываем
  bool errFlag = false;
	for (int i = 0; i < measureHistory.size() - 1; ++i) // п. 13, итерация по парам
	{
		auto measure1 = measureHistory.at(i);
		auto measure2 = measureHistory.at(i+1);

		DWORD msecDelta = std::get<0>(measure2) - std::get<0>(measure1);
		int   codeDelta = std::get<1>(measure2) - std::get<1>(measure1);

		if (msecDelta <= 6000)
		{
			if ( abs(codeDelta - 208640 * signMod) > DOP ) //FIXME	- "вычесть из разности 208640*СМ"
			{
				toProtocol(QString("Значения таймера: %1 мс, %2 мс; коды расхождения: %3, %4, разность %5")\
					.arg(std::get<0>(measure1)).arg(std::get<0>(measure2))\
					.arg(std::get<1>(measure1)).arg(std::get<1>(measure2))\
					.arg(codeDelta));
				errFlag = true;
			}
		}
		else if ((msecDelta > 6000) && (msecDelta < 10000))
		{
			if ( abs(codeDelta - 2 * 208640 * signMod) > 2 * DOP ) //FIXME	- "вычесть из разности 208640*СМ"
			{
				toProtocol(QString("Пропущено одно измерение") + \
					QString("Значения таймера: %1 мс, %2 мс; коды расхождения: %3, %4, разность %5")\
					.arg(std::get<0>(measure1)).arg(std::get<0>(measure2))\
					.arg(std::get<1>(measure1)).arg(std::get<1>(measure2))\
					.arg(codeDelta));
				errFlag = true;
			}
		}
		else if (msecDelta >= 10000)
		{
			{
				toProtocol(QString("Пропущено более одного измерения кода расхождения.") +	\
					QString("Значения таймера: %1 мс, %2 мс; коды расхождения: %3, %4, разность %5")\
					.arg(std::get<0>(measure1)).arg(std::get<0>(measure2))\
					.arg(std::get<1>(measure1)).arg(std::get<1>(measure2))\
					.arg(codeDelta));
				errFlag = true;
			}
		}
		else
		{
			return LogAndReturn(QString("Неожиданное значение интервала - %1").arg(msecDelta), LOGIC_ERROR);
		};
	};

	return errFlag ? LOGIC_ERROR : SUCCESS;
}

int MApplication::KONTROL_OS_impl(int ZNACHENIE)
{
	try
	{
		if (!get_exchange_flag())
		{
			toProtocol("Информация обмена недостоверна");
			return LOGIC_ERROR;
		}
		if (get_OS() == 0xFF)
		{
			toProtocol("Отсутствие ответного слова");
			return LOGIC_ERROR;
		}
		if (get_OS() != ZNACHENIE)
		{
			toProtocol(QString("Несравнение ответного слова: ожидалось 0x%1, пришло 0x%2").arg(ZNACHENIE, 4, 16, QChar('0')).arg(get_OS(), 4, 16, QChar('0')));
			return LOGIC_ERROR;
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}
int MApplication::KONTROL_SD_impl(int NOMER, int ZNACHENIE)
{
	try
	{
		if (!get_exchange_flag())
		{
			toProtocol("Информация обмена недостоверна");
			return LOGIC_ERROR;
		}
		if (NOMER > QueryMKOBuf().count())
		{
			toProtocol("Заданный номер СД превышает число СД в обмене");
			return LOGIC_ERROR;
		}
		if (QueryMKOBuf().at(NOMER-1).toInt() != ZNACHENIE)
		{
			toProtocol("Несравнение слова данных");
			return LOGIC_ERROR;
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}
int MApplication::KONTROL_NET_OS_impl()
{
	try
	{
		if (!get_exchange_flag())
		{
			toProtocol("Информация обмена недостоверна");
			return LOGIC_ERROR;
		}
		if (get_OS() != 0xFF)
		{
			toProtocol("Был ответ абонента");
			return LOGIC_ERROR;
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return 0;
}
int MApplication::RAZRESHIT_PRERYV_impl(QVariantList N1) 
{
	bool res = SUCCESS;
	try
	{
		std::bitset<8> mask = 2;//первое прерывание всегда нужно
		for (int i = 0; i<N1.count(); i++)
			mask.set(N1.at(i).toInt());
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("PRERYV", QVariantList() << mask.to_ullong());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return res;

}
int MApplication::PODKLYUCHIT_VYX_BRTK_impl(int VYX) 
{
	int res = SUCCESS;
	try
	{
		RFSWModule& tmp_handler = getModuleReference<RFSWModule>();
		tmp_handler.switchPort(1,4);
		tmp_handler.switchPort(2,4);
		tmp_handler.switchPort(3,VYX);
		tmp_handler.switchPort(4,VYX);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
int MApplication::KONTROL_VYX_BRTK_impl()
{
	int res = SUCCESS;
	try
	{
		QVariantList ok_values;
		if(SUCCESS != CHTENIE_OK(ok_values, QVariantList() << 225 << 226 << 228))
			throw std::logic_error("Контроль отменен, ошибка чтения ОКов");
		if ((ok_values[0].toInt() + ok_values[1].toInt()) != 1)
			throw std::logic_error("Контроль отменен, МБК04 выключен. НЕ НОРМА");
		if (ok_values[2] != 1)
			throw std::logic_error("Контроль отменен, несоответствие режима МБК04. НЕ НОРМА");

		//-------------------------------------------------------> Контроль ОК
		OSC5ModuleDevice* osc_handler = getModuleReference<STUFFModule>().getOSC("СМ");
		/////////////////////////////////Начальные параметры//////////////////////////////////////////
		ViReal64 dt		= 200e-9; //Период дискретизации
		ViReal64 delay	= 6e-6; //Время измерения, предшествующее приходу синхрособытия 
		ViReal64 ev_lvl	= 1.0; //Уровень запускающего события
		const ViInt32 pulse	= 1024; //Количество регистрируемых отсчетов
		ViReal64 time   = dt*1024; //Время измерения
		const int input_range = 10; //диапазон входного сигнала ± 10 В в обоих каналах
		//////////////////////////////////////////////////////////////////////////////////////////////
		const QString table_name = "table0";//имя таблицы с эталонами

		osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, input_range, dt, time,delay);//Настройки
		
		//////////////////////////////////////////////////////////ИЗМЕРЕНИЯ ДЛЯ ФРОНТА//////////////////////////////////////////////////////////
		osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_FRONT, ev_lvl);
		osc_handler->startMeasure();
		
		Sleep(1000 * time);

		ViReal64 t0 = 0; //Время начала измерений относительно момента синхронизации в секундах
		ViReal64 buff[pulse];//Массив результатов измерений
		osc_handler->readWaveform(OSC5ModuleDevice::CH_2, &t0, &dt, pulse, buff);//Чтение данных по второму канала (тактовых импульсов)
		OSC5ModuleDevice::par_map calc_values = osc_handler->calculateValues(buff, dt, delay, pulse);		//Расчет ТИ
		double rt_val = calc_values.value(OSC5ModuleDevice::N_RT).toInt() * dt; //Середина фронта ТИ в мкс
		
		osc_handler->readWaveform(OSC5ModuleDevice::CH_1, &t0, &dt, pulse, buff);//Чтение данных по первому канала (импульсов информации)
		OSC5ModuleDevice::par_map ev_calc_values = osc_handler->calculateValues(buff, dt, delay, pulse); 
		double ev_rt_val = ev_calc_values.value(OSC5ModuleDevice::N_RT).toInt() * dt; //Середина фронта информации в мкс
		
		std::fill(buff, buff + pulse, 0);

		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////ИЗМЕРЕНИЯ ДЛЯ СРЕЗА//////////////////////////////////////////////////////////

		osc_handler->setConfigTrigger(false,OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_TAIL, ev_lvl);
		osc_handler->startMeasure();
		
		Sleep(1000 * time);

		osc_handler->readWaveform(OSC5ModuleDevice::CH_2, &t0, &dt, pulse, buff);
		calc_values = osc_handler->calculateValues(buff, dt, delay, pulse);		//Расчет ТИ
		double rt_val2 = calc_values.value(OSC5ModuleDevice::N_FT).toInt() * dt; //Середина среза ТИ в мкс
		
		std::fill(buff, buff + pulse, 0);

		osc_handler->readWaveform(OSC5ModuleDevice::CH_1, &t0, &dt, pulse, buff);//Чтение данных по первому канала (импульсов информации)
		ev_calc_values = osc_handler->calculateValues(buff, dt, delay, pulse);
		double ev_ft_val = ev_calc_values.value(OSC5ModuleDevice::N_FT).toInt() * dt;//Середина среза информации в мкс
	
		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		//Заполнение списка данных подлежащих сравнению с эталонами
		EtalonsReader::etalon_map values;
	
		values.insert(EtalonsReader::ZERO_LEVEL,   calc_values.value(OSC5ModuleDevice::ZERO_LEVEL)); //Уровень лог. "0"
		values.insert(EtalonsReader::HIGH_LEVEL,   calc_values.value(OSC5ModuleDevice::HIGH_LEVEL)); //Уровень лог. "1"
		values.insert(EtalonsReader::PULSE_RT,     calc_values.value(OSC5ModuleDevice::PULSE_RT)); //Длительность фронта
		values.insert(EtalonsReader::PULSE_FT,     calc_values.value(OSC5ModuleDevice::PULSE_FT)); //Длительность среза
		values.insert(EtalonsReader::CLOCK_WIDTH,  calc_values.value(OSC5ModuleDevice::PULSE_WIDTH)); //Длительность тактовых импульсов

		values.insert(EtalonsReader::RT_CLOCK_DEL, (abs(ev_rt_val - rt_val))); //Задержка фронта относительно фронта ТИ
		values.insert(EtalonsReader::FT_CLOCK_DEL, (abs(ev_ft_val - rt_val2))); //Задержка среза относительно фронта ТИ
		values.insert(EtalonsReader::PULSE_WIDTH,  ev_calc_values.value(OSC5ModuleDevice::PULSE_WIDTH)); //Длительность импульса данных

		QString compare_res = EtalonsReader(osc_handler->path_to_etalons).compareValuesList(table_name, values);
		if(!compare_res.isEmpty())
			throw std::logic_error(compare_res.toUtf8());
	}
	catch(std::logic_error err)
	{
		res = LOGIC_ERROR;
		toProtocol(err.what());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
	}
	return res;
}

int MApplication::KONTR_SINXR_BKOI_impl(int VX) 
{
	int res = SUCCESS;
	try
	{
		OSC5ModuleDevice* osc_handler = getModuleReference<STUFFModule>().getOSC("БКОИ");
		MBKOIModule& mbkoi_module = getModuleReference<MBKOIModule>();
		/////////////////////////////////Начальные параметры//////////////////////////////////////////
		ViReal64 dt		= 5e-9; //Период дискретизации
		ViReal64 delay	= 1e-6; //Время измерения, предшествующее приходу синхрособытия
		ViReal64 ev_lvl	= 1.5; //Уровень запускающего события
		ViReal64 time	= 2e-3; //Время измерения
		ViInt32 size	= time/dt;//Количество регистрируемых отсчетов
		const int input_range = 10; //диапазон входного сигнала ± 10 В в обоих канала
		//////////////////////////////////////////////////////////////////////////////////////////////

		const QString table_name = "table1";
		QString regime;

		QVariantList ok_list;
		if(SUCCESS != CHTENIE_OK(ok_list, QVariantList() << 225 << 226 << 227 << 228 << 229))
			throw std::logic_error("Контроль отменен, ошибка чтения ОКов.");

		if((ok_list[0].toInt() + ok_list[1].toInt()) != 1)
			throw std::logic_error("Контроль отменен, МБК04 выключен. НЕ НОРМА");

		if(((ok_list[2].toInt() + ok_list[3].toInt()) != 1) || (ok_list[4].toInt() != 0))
			throw std::logic_error("Режим МБК04 не ПИ15 и не ПИ8.");

		int int_reg = (ok_list[2].toInt() == 1) ? 15 : 8;
		regime = QString("PI%1").arg(int_reg);
		toProtocol(QString("Контроль импульсов на БКОИ в режиме ПИ%1").arg(int_reg));

		
		mbkoi_module.connectExits(UNMBKOI_SIGNAL_TI + VX, UNMBKOI_SIGNAL_SS + VX);//Подключение ТИ заданного входа импульсов синхронизации к входу первого канала ОСЦ5, СИ - к входу второго канала.

		osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, input_range, dt, time, delay);
		osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_1, OSC5ModuleDevice::PULSE_FRONT, ev_lvl);
		
		////////////////////////////////////////////////НТИ////////////////////////////////////////////////
		OSC5ModuleDevice::par_map nti_calc_values = osc_handler->readOSC5Vals(OSC5ModuleDevice::CH_1, delay, dt, 0.1, size, "ТИ");
		
		bool nti = !nti_calc_values.isEmpty();

		int ti_n_rt = 0, ti_n_ft = 0;
		if(nti)
		{	
			QString compare_res = osc_handler->compareGeneralEtalons(nti_calc_values, table_name, regime+"/ТИ", VX, true, dt, true);
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
			ti_n_rt = nti_calc_values.value(OSC5ModuleDevice::N_RT).toInt();
			ti_n_ft = nti_calc_values.value(OSC5ModuleDevice::N_FT).toInt();
		}
		else
		{
			res = LOGIC_ERROR;
			toProtocol("Отсутствие ТИ");
		}
		///////////////////////////////////////////////////////////////////////////////////////////////////

		////////////////////////////////////////////////НСИ////////////////////////////////////////////////
		osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_FRONT, ev_lvl);
		
		OSC5ModuleDevice::par_map nsi_calc_values = osc_handler->readOSC5Vals(OSC5ModuleDevice::CH_2, delay, dt, 1, size, "СИ");
		
		bool nsi = !nsi_calc_values.isEmpty();
		if(nsi)
		{
			 QString compare_res = osc_handler->compareGeneralEtalons(nsi_calc_values, table_name, regime+"/СИ", VX);
			 if(!compare_res.isEmpty())
			 {
				 toProtocol(compare_res);
				 res = LOGIC_ERROR;
			 }
		}
		else
		{
			res = LOGIC_ERROR;
			toProtocol("Отсутствие СИ");
		}
		///////////////////////////////////////////////////////////////////////////////////////////////////

		if(nti && nsi)
		{
			QString compare_res = osc_handler->calcDelay(nsi_calc_values, ti_n_rt, dt, size, ev_lvl, VX, table_name, regime+"/СИ");
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
		}
		mbkoi_module.connectExits(UNMBKOI_SIGNAL_TI + VX, UNMBKOI_SIGNAL_KS + VX);//Подключение КИ(кадровый импульс) заданного входа к каналу 2 ОСЦ5

		////////////////////////////////////////////////НКИ////////////////////////////////////////////////
		OSC5ModuleDevice::par_map nki_calc_values = osc_handler->readOSC5Vals(OSC5ModuleDevice::CH_2, delay, dt, 5, size, "КИ");
		
		bool nki = !nki_calc_values.isEmpty();
		if(nki)
		{
			QString compare_res = osc_handler->compareGeneralEtalons(nki_calc_values, table_name, regime+"/КИ",VX);
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
		}
		else
		{
			res = LOGIC_ERROR;
			toProtocol("Отсутствие КИ");
		}
		///////////////////////////////////////////////////////////////////////////////////////////////////
		
		if(nti && nki)
		{
			QString compare_res = osc_handler->calcDelay(nki_calc_values, ti_n_rt, dt, size, ev_lvl, VX, table_name, regime+"/КИ");
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
		}
		mbkoi_module.connectExits(UNMBKOI_SIGNAL_TI + VX, UNMBKOI_SIGNAL_SR + VX);//Подключение СР заданного входа импульсов синхронизации к входу второго канала ОСЦ5.
	
		////////////////////////////////////////////////НСР////////////////////////////////////////////////
		OSC5ModuleDevice::par_map nsr_calc_values = osc_handler->readOSC5Vals(OSC5ModuleDevice::CH_2, delay, dt, 5, size, "СР");
		
		bool nsr = !nsr_calc_values.isEmpty();
		if(nsr)
		{
			QString compare_res = osc_handler->compareGeneralEtalons(nsr_calc_values, table_name, regime+"/СР", VX, false);
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
		}
		else
		{
			res = LOGIC_ERROR;
			toProtocol("Отсутствие СР");
		}
		///////////////////////////////////////////////////////////////////////////////////////////////////
		
		if(nti && nsr)
		{	
			QString compare_res = osc_handler->calcDelay(nsr_calc_values, ti_n_rt, dt, size, ev_lvl, VX, table_name, regime+"/СР");
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
			//Запускающим событием выставляется срез импульса (остальные настройки сохраняются)
			osc_handler->setConfigTrigger(false,OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_TAIL, ev_lvl);
			osc_handler->startMeasure();

			compare_res = osc_handler->calcDelay(nsr_calc_values, ti_n_ft, dt, size, ev_lvl, VX, table_name, regime+"/СР", false);
			if(!compare_res.isEmpty())
			{
				toProtocol(compare_res);
				res = LOGIC_ERROR;
			}
		}
		
		/*if(nki && nsi)
		{
			// 20)подключить КИ к входу 1-го канала ОСЦ5, СИ - второго канала;
			osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_1, OSC5ModuleDevice::PULSE_FRONT, ev_lvl);

			OSC5ModuleDevice::par_map ch1_calc_values = osc_handler->readOSC5Vals(OSC5ModuleDevice::CH_1, delay, dt, 5, size, "ОСЦ5");

			if(!nki_calc_values.isEmpty())
			{
				OSC5ModuleDevice::par_map ch2_calc_values = osc_handler->readOSC5Vals(OSC5ModuleDevice::CH_2, delay, dt, 0, size, "ОСЦ5");

				int rt_shift = abs(ch2_calc_values.value(OSC5ModuleDevice::N_RT).toInt() - ch1_calc_values.value(OSC5ModuleDevice::N_RT).toInt());
				int ft_shift = abs(ch2_calc_values.value(OSC5ModuleDevice::N_FT).toInt() - ch1_calc_values.value(OSC5ModuleDevice::N_FT).toInt());
					
				if(!((rt_shift > 12) || (ft_shift > 12)))
				{
					res = LOGIC_ERROR;
					toProtocol(QString("Несовпадение КИ %1 с первым СИ %1").arg(VX));
				}
			}
			else
			{
				res = LOGIC_ERROR;
				toProtocol("Нет информации с ОСЦ5");
			}
		}*/
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	//Если где-то произошла ошибка то выдать не норма
	return res;
}

int MApplication::KONTROL_TM_CBK_impl(QVariantList IMYA1_ZNACHENIE1)	
{
	int res = SUCCESS;
	try
	{
		std::bitset<32> tele = (int)(*getModuleReference<CBKModule>())->getTele();
		for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
		{
			QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
			QString chanName = item.at(0).toString();
			bool chanState = item.at(1).toBool();

			int chan = (*getModuleReference<CBKModule>())->get_Chan(chanName);

			//res |= (tele.test(chan) != item.at(1).toBool());
			if (tele.test(chan) != chanState)
			{
				toProtocol(QString("ТМ ЦБК %1 НЕ НОРМА: полученное значение - %2, ожидаемое зачение - %3").arg(chanName).arg(tele.test(chan)).arg(chanState));
				res =  LOGIC_ERROR;
			};
			/*
			if (tele.test(chan) == chanState)
			{
				toProtocol(QString("ТМ ЦБК %1 НЕ НОРМА: полученное значение - %2, ожидаемое зачение - %3").arg(chanName).arg(!tele.test(chan)).arg(chanState));
				res =  LOGIC_ERROR;
			};*/
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return res;
}

int MApplication::KONTROL_TM_14R732_impl(QVariantList IMYA1_ZNACHENIE1)
{
	int res = 0;
	try
	{
		LKAModule& lka = getModuleReference<LKAModule>();
		lka.switchDevice("ЛКА 14Р732");
		std::bitset<32> tele = (int)(*lka)->getTele();
		for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
		{
			QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
			int chan = (*lka)->get_Chan(item.at(0).toString());

			res |= tele.test(chan) != item.at(1).toBool();
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return res;
}

int MApplication::KONTROL_TM_14R733_impl(QVariantList IMYA1_ZNACHENIE1)
{
	int res = 0;
	try
	{
		LKAModule& lka = getModuleReference<LKAModule>();
		lka.switchDevice("ЛКА 14Р733");
		std::bitset<32> tele = (int)(*lka)->getTele();
		for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
		{
			QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
			int chan = (*lka)->get_Chan(item.at(0).toString());

			res |= tele.test(chan) != item.at(1).toBool();
		}
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return res;
}

int MApplication::KONTROL_TM_ONA_impl(QVariantList IMYA1_ZNACHENIE1) 
{
	static std::map<QString, int> ONA_TMChans = boost::assign::map_list_of\
		("РБ_ТМ", 1)
		("РЗ_ТМ", 2)
		("ФБ_ТМ", 3);

	try
	{
		//[](){[](){}();[](){[](){[](){}();}();}();}();
		QMap<QString, int> argmap;
		QVariantListToQMapStringToInt(IMYA1_ZNACHENIE1, &argmap);
		
		auto& lka = getModuleReference<LKAModule>();
		lka.switchDevice("ЛКА 14Р732");  // этот ЛКА находится на том же МДС, что и ОНА
		std::bitset<32> tele = (int)(*lka)->getTele();

		bool teleOK = true;
		for (auto it = argmap.begin(); it != argmap.end(); ++it)
		{
			auto chanInfo = ONA_TMChans.find(it.key());
			if (chanInfo == ONA_TMChans.end())
				throw std::invalid_argument("Недопустимое имя канала");
			bool teleChanFail = (tele.at(chanInfo->second) != (it.value() & 1));
			if (teleChanFail)
				toProtocol(QString("ТМ ОНА %1 НЕ НОРМA").arg(chanInfo->first));
			teleOK &= teleChanFail;
		};

		return teleOK ? SUCCESS : LOGIC_ERROR;
	}
	catch(const std::exception& err)
	{
		return LogAndReturn(QString(typeid(err).name()) + ". " + err.what());
	};
}

int MApplication::KONTROL_GSCH_14R733_impl(int NK, QVariantList K1)
{
	int res = SUCCESS;
	try
	{
		//////////////////////////////////////Контроль включения УПИ//////////////////////////////////////
		QVariantList ok_list;

		ok_list << QVariant(QVariantList() << 513 << 0)
				<< QVariant(QVariantList() << 521 << 0)
				<< QVariant(QVariantList() << 529 << 0)
				<< QVariant(QVariantList() << 537 << 0);

		if(KONTROL_OK(ok_list) != SUCCESS)
			throw std::logic_error("УПИ 14Р733 выключено или неисправно. НЕ НОРМА");

		ok_list.clear();

		ok_list << QVariant(QVariantList() << 582 << 1) 
				<< QVariant(QVariantList() << 598 << 1)
				<< QVariant(QVariantList() << 614 << 1)
				<< QVariant(QVariantList() << 630 << 1);
		
		if(KONTROL_OK(ok_list) != SUCCESS)
			throw std::logic_error("Не установлен режим РБК в УПИ 14Р733. НЕ НОРМА");
		//////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////Блокировка заданных каналов ГСЧ/////////////////////////////////
		int _word = 0; //слово данных СДблкгсч
		QString channels_str = "";//Список блокируемых каналов
		foreach(QVariant val, K1)
		{
			_word += 1 << val.toInt();
			channels_str += val.toString() + ",";
		}
		channels_str.chop(1);
		_word = _word << 4;

		if(VYDAT_TPO_SP("БЛКГСЧ1-06", QVariantList() << QVariant(QVariantList() << 1 << (_word + (_word << 8) ) ) ) != SUCCESS)
		{
			res = LOGIC_ERROR; 
			toProtocol("Ошибка выдачи команды блокировки ГСЧ.");
		}
		if(res == SUCCESS)
		{
			toProtocol(QString("Каналы ГСЧ %1 заблокированы").arg(channels_str));
			//////////////////////////////////////////////////////////////////////////////////////////////////
			////////////////////////////////Задание СПО УПИ режима контроля ГСЧ///////////////////////////////
			if(VYDAT_TPO_KOM(0x32A1,QVariantList() << 0x0C00 << 0 << 0 << 0x0C00 << 0 << 0) != SUCCESS)
			{
				res = LOGIC_ERROR; 
				toProtocol("Ошибка выдачи команды СПО УПИ.");
			}
			//////////////////////////////////////////////////////////////////////////////////////////////////
			if(res == SUCCESS)
			{
				//Подключение выхода ГСЧ с канала УПИ с номером НК к модулю контроля ПУОП принятие информации и контроль принятой информации//
				GSCHModule& gsch_module = getModuleReference<GSCHModule>();
				bool gsch_res = (*gsch_module)->check_gsch(NK);
				toProtocol(QString("Подключен выход %1 канала ГСЧ").arg(NK));
				if(!gsch_res)
				{
					res = LOGIC_ERROR; 
					toProtocol("Статистический контроль ГСЧ НЕ НОРМА");
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////Снятие блокировку каналов ГСЧ///////////////////////////////////
		if(VYDAT_TPO_SP("БЛКГСЧ1-06",QVariantList() << QVariant(QVariantList() << 1 << 0 ) ) != SUCCESS)
			throw std::logic_error("Ошибка отмены блокировки");

		toProtocol("Разблокировка каналов ГСЧ НОРМА");
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception &err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
int MApplication::KONTROL_NALICHIYA_GSCH_impl(int NALICHIE, int NK, QVariantList K1)
{
	int res = SUCCESS;
	try
	{
	//////////////////////////////////////Контроль включения УПИ//////////////////////////////////////
		QVariantList ok_list;

		ok_list << QVariant(QVariantList() << 513 << 0)
				<< QVariant(QVariantList() << 521 << 0)
				<< QVariant(QVariantList() << 529 << 0)
				<< QVariant(QVariantList() << 537 << 0);

		if(KONTROL_OK(ok_list) != SUCCESS)
			throw std::logic_error("УПИ 14Р733 выключено или неисправно. НЕ НОРМА");

		ok_list.clear();

		ok_list << QVariant(QVariantList() << 582 << 1) 
				<< QVariant(QVariantList() << 598 << 1)
				<< QVariant(QVariantList() << 614 << 1)
				<< QVariant(QVariantList() << 630 << 1);
		
		if(KONTROL_OK(ok_list) != SUCCESS)
			throw std::logic_error("Не установлен режим РБК в УПИ 14Р733. НЕ НОРМА");
		//////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////Блокировка заданных каналов ГСЧ/////////////////////////////////
		int _word = 0; //слово данных СДблкгсч
		QString channels_str = "";//Список блокируемых каналов
		foreach(QVariant val, K1)
		{
			_word += 1 << val.toInt();
			channels_str += val.toString() + ",";
		}
		channels_str.chop(1);
		_word = _word << 4;

		if(VYDAT_TPO_SP("БЛКГСЧ1-06", QVariantList() << QVariant(QVariantList() << 1 << (_word + (_word << 8) ) ) ) != SUCCESS)
		{
			res = LOGIC_ERROR; 
			toProtocol("Ошибка выдачи команды блокировки ГСЧ.");
		}
		if(res == SUCCESS)
		{
			toProtocol(QString("Каналы ГСЧ %1 заблокированы").arg(channels_str));
			//////////////////////////////////////////////////////////////////////////////////////////////////
			////////////////////////////////Задание СПО УПИ режима контроля ГСЧ///////////////////////////////
			if(VYDAT_TPO_KOM(0x32A1,QVariantList() << 0x0C00 << 0 << 0 << 0x0C00 << 0 << 0) != SUCCESS)
			{
				res = LOGIC_ERROR; 
				toProtocol("Ошибка выдачи команды СПО УПИ.");
			}
			//////////////////////////////////////////////////////////////////////////////////////////////////
			if(res == SUCCESS)
			{
				//Подключение выхода ГСЧ с канала УПИ с номером НК к модулю контроля ПУОП принятие информации и контроль принятой информации//
				GSCHModule& gsch_module = getModuleReference<GSCHModule>();
				bool high_lvl = (*gsch_module)->check_gsch(NK, 1000, false);
				toProtocol(QString("Подключен выход %1 канала ГСЧ").arg(NK));
				if((high_lvl && NALICHIE) || (!high_lvl && !NALICHIE))
				{
					res = LOGIC_ERROR; 
					QString tmp_str = "";
					foreach(QVariant tmp_val, K1)
						tmp_str += tmp_val.toString() + ",";
					tmp_str.chop(1);
					toProtocol(QString("Контроль наличия ГСЧ на выходе %1 при заблокированных %2").arg(NK).arg(tmp_str));
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////
		//////////////////////////////////Снятие блокировку каналов ГСЧ///////////////////////////////////
		if(VYDAT_TPO_SP("БЛКГСЧ1-06",QVariantList() << QVariant(QVariantList() << 1 << 0 ) ) != SUCCESS)
			throw std::logic_error("Ошибка отмены блокировки");

		toProtocol("Разблокировка каналов ГСЧ НОРМА");
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception &err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	return res;
}
int MApplication::KONTROL_BS_RX120_impl() 
{
	KP50Module& kp50_handler = getModuleReference<KP50Module>();
	//kp50_handler.check_Uout_on_channel(KPCHANNEL_2, 10, 50);
	bool errFlag = false;
	auto chan2_v = (*kp50_handler)->get_uout(KPCHANNEL_2);
	auto chan3_v = (*kp50_handler)->get_uout(KPCHANNEL_3);
	if ((chan2_v < 10) || (chan3_v < 10))
	{
		toProtocol(QString("Выходное напряжение коммутируемых шин отсутствует или не в норме, канал 2 = ") + chan2_v + ", канал 3 = " + chan3_v);
		errFlag = true;
	}
	bool chan2_state = (*kp50_handler)->get_chan_state(KPCHANNEL_2);
	bool chan3_state = (*kp50_handler)->get_chan_state(KPCHANNEL_3);
	if ( (!chan2_state) || (!chan3_state))
	{
		errFlag = true;
		QString out = "Не подключены коммутируемые шины ";
		if (!chan2_state)
			out += "К1 ";
		if (!chan3_state)
			out += "К2 ";
		toProtocol(out);
	}

	if (errFlag)
		return LOGIC_ERROR;

	ADSModule& ads_handler = getModuleReference<ADSModule>();
	ads_handler.switch_to_device(1);
	if (!(*ads_handler)->check_vect_imm(boost::assign::list_of(97)(98)(113))) //3)	Проконтролировать состояние входов 97, 98, 113 инструмента АДС128
	{
		toProtocol("Контроль БС на РХ120 НЕ НОРМА");
		return LOGIC_ERROR;
	};

	return SUCCESS;
}
int MApplication::KONTROL_PIROPATRONOV_impl(int SPP_NIZH, int SPP_VERX, int SIZ)
{
	bool res = true;
	static QList <int> tmp_list = QList<int>() << 115 << 116 << 117 << 118 << 123 << 124 << 125 << 126;
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();

	(*is4_handler)->prepare_for_r_is();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 110/*корпус БКУПИ*/);
	for (int i =0; i<tmp_list.count(); i++)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SIZ*1000))
		{
			toProtocol(QString("Сопротивление изоляции меньше нормы (канал %1 %2Ом)").arg(tmp_list.at(i)).arg(tmp));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, 110/*корпус БКУПИ*/);

	Sleep(100);

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+1));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp < 0) || (tmp > 10000))
		{
			toProtocol(QString("Нить ПП оборвана"));
			res = false;
		}
		else if ((tmp > SPP_VERX) || (tmp < SPP_NIZH))
			{
				toProtocol(QString("Сопротивление ПП не в пределах нормы (канал %1 %2Ом)").arg(tmp_list.at(i)).arg(tmp));
				res = false;
			}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+1));
	}
	(*is4_handler)->stop_process();
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_TERMODATCHIKOV_impl(int SPP_NIZH, int SPP_VERX, int SIZ)
{
	bool res = true;
	static QList <int> tmp_list = QList<int>() << 18 << 19 << 21 << 22 << 24 << 25 << 27 << 28 << 30 << 31 << 33 << 34;
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();

	(*is4_handler)->prepare_for_r_is();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 110/*корпус БКУПИ*/);
	for (int i =0; i<tmp_list.count(); i++)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SIZ*1000))
		{
			toProtocol(QString("Сопротивление изоляции меньше нормы (канал %1 %2Ом)").arg(tmp_list.at(i)).arg(tmp));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, 110/*корпус БКУПИ*/);

	Sleep(100);

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+1));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp < 0) || (tmp > 10000))
		{
			toProtocol(QString("Цепь термодатчика оборвана (канал %1)").arg(tmp_list.at(i)));
			res = false;
		}
		else if ((tmp > SPP_VERX) || (tmp < SPP_NIZH))
			{
				toProtocol(QString("Сопротивление цепи термодатчика не в пределах нормы (канал %1 %2Ом)").arg(tmp_list.at(i)).arg(tmp));
				res = false;
			}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+1));
	}
	(*is4_handler)->stop_process();
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_NAGREVATELEJ_impl(int SPP_NIZH, int SPP_VERX, int SIZ)
{
	bool res = true;
	static QList <int> tmp_list = QList<int>() << 41 << 45 << 42 << 46 << 43 << 47 << 44 << 48;
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();

	(*is4_handler)->prepare_for_r_is();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 110/*корпус БКУПИ*/);
	for (int i =0; i<tmp_list.count(); i++)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SIZ*1000))
		{
			toProtocol(QString("Сопротивление изоляции меньше нормы (канал %1 %2Ом)").arg(tmp_list.at(i)).arg(tmp));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, 110/*корпус БКУПИ*/);

	Sleep(100);

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+1));
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp < 0) || (tmp > 10000))
		{
			toProtocol(QString("Цепь нагревателя оборвана (канал %1)").arg(tmp_list.at(i)));
			res = false;
		}
		else if ((tmp > SPP_VERX) || (tmp < SPP_NIZH))
			{
				toProtocol(QString("Сопротивление цепи нагревателя не в пределах нормы (канал %1 %2Ом)").arg(tmp_list.at(i)).arg(tmp));
				res = false;
			}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+1));
	}
	(*is4_handler)->stop_process();
	return res ? SUCCESS : LOGIC_ERROR;
}


int MApplication::PRIZNAK_KOM_BKUPI_impl(int NOMER_KOMANDY)
{
	KIAK_COMMANDS::iterator itr = kiak_commands.find(NOMER_KOMANDY);
	if (itr == kiak_commands.end())
	{
		toProtocol(tr("Команда не найдена"));
		return 2;//по прил. 1
	}
	if ((itr->second.get<8>() & 4)/*признак внутренней*/ == 0)
		return SUCCESS;
	else
		return 1;//по прил. 1
}

int MApplication::REZHIM_ZAPROS6_impl(int N) 
{
	return NOT_IMPLEMENTED;
}

int MApplication::KONTROL_CHASTOTY_impl(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2) 
{
	if ((N<10) || (N>100) || 
		(!(QList<int>() << 1 << 10 << 100).contains(T)) ||
		(DOP1<2) || (DOP1>4) ||
		(DOP2<1) || (DOP2>10))
			return LogAndReturn("Ошибка в значениях аргументов", ARGUMENT_ERROR);

	try
	{
#pragma region RBStdTest
		auto& rbstd = getModuleReference<RBStdModule>();
		if (!(*rbstd)->GetPowerState(RBStdModuleDevice::Mode_Ch1))
		{
			toProtocol("Стандарт частоты не включен. Выполнение невозможно");
			return DRIVER_ERROR;
		};

		for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
		{
			if (!(*rbstd)->GetChannelState(chan))
			{
				toProtocol("Выходы стандарта частоты не подключены. Выполнение невозможно");
				return DRIVER_ERROR;
			}
		};
#pragma endregion 
#pragma region comparatorTest
		auto& rrc = getModuleReference<RRC101Module>();
		RRC001Result value;
		try
		{
			value = (*rrc)->GetMeasure();
		}
		catch (const RRC101_Err& err)
		{
			(*rrc)->SetAccumMode(RRC101ModuleDevice::RRC101_AccumOff);
			Sleep(500);
			(*rrc)->SetFreqMode(Freq_5MHz);
			Sleep(2000);

			try
			{
				value = (*rrc)->GetMeasure();
			}
			catch (const RRC101_Err& err)
			{
				return LogAndReturn("Компаратор Ч7-1014 неисправен, отсутствуют обмены", DRIVER_ERROR);
			}
		};

		std::vector<DWORD> timestamps;
		/* Параметры проверки */
		static const int NUM_CHECKS = 10;
		static const float REF_MSEC = 1000;
		static const float MAX_VARIANCE = 0.1;

		for (int i=0; i<NUM_CHECKS; ++i)
		{
			value = (*rrc)->GetMeasure();
			DWORD timestamp = timeGetTime();
			//OutputDebugString((boost::wformat(L"Read: %E @ %i\n") % value.m_Freq % timestamp).str().c_str());
			timestamps.push_back(timestamp);
		}

		for (int i=0; i<NUM_CHECKS-1; ++i)
		{
			DWORD delta = (timestamps[i+1] - timestamps[i]);
			if ((delta > REF_MSEC * (1 + MAX_VARIANCE) ) || (delta < REF_MSEC * (1 - MAX_VARIANCE)))
				return LogAndReturn("Неисправность Ч7-1014. Нарушение периода выдачи информации (Устройства не прогреты?)", DRIVER_ERROR);
		}

		if (value.m_iFreqMode != Freq_5MHz)
		{
			toLog("Неверный код частоты с Ч7-1014. Установка кода частоты");
			(*rrc)->SetFreqMode(Freq_5MHz);
			Sleep(1500);
			value = (*rrc)->GetMeasure();
			if (value.m_iFreqMode != Freq_5MHz)
				return LogAndReturn("Код частоты в Ч7-1014 не устанавливается", DRIVER_ERROR);
		};
#pragma endregion

#pragma region measurement
		std::vector<double> measurements;
		measurements.reserve(N*T);

		for (int i = 0; i < N*T; ++i)
			measurements.push_back((*rrc)->GetMeasure().m_Freq);

		double freqMean = std::accumulate(measurements.begin(), measurements.end(), 0.0f) / double(measurements.size());
		// TODO: Если задано ИМЯ1, то запомнить ООЧ в переменной или элементе массива ИМЯ1
		IMYA1 = freqMean;

		toProtocol(QString().sprintf("Среднее относительное отклонение частоты = %E", freqMean));

		std::vector<double> measureBuckets;
		measureBuckets.reserve(N);
		
		// TODO: validate iterator math
		for (auto bucketStart = measurements.begin(); bucketStart != measurements.end(); bucketStart += T) 
			measureBuckets.push_back( 
				std::accumulate(bucketStart, bucketStart + T, 0.0f) / double(T)
				);

		std::vector<double> avgBuckets;
		avgBuckets.reserve(N-1);
		for (int i = 0; i < N-1; ++i)
			avgBuckets.push_back(pow(measureBuckets[i+1] - measureBuckets[i], 2));

		double quadMean = sqrt( std::accumulate(avgBuckets.begin(), avgBuckets.end(), 0.0f) / double((N-1) * 2) );
		// TODO: Если задано ИМЯ2, то запомнить СОЧ в переменной или элементе массива ИМЯ2
		IMYA2 = quadMean;
#pragma endregion

		toProtocol(QString().sprintf("Относительное среднеквадратическое двухвыборочное отклонение частоты = %E", quadMean));
		
		QString msg = "Среднее относительное отклонение частоты "; 
		if (fabs(freqMean) >= double(DOP1 * 1E-10)) //  * 1000
			return LogAndReturn(msg + "НЕ НОРМА", LOGIC_ERROR);
		else
			toProtocol(msg + "НОРМА");

		msg = "Относительное среднеквадратическое двухвыборочное отклонение частоты ";
		if (fabs(quadMean) >= double(DOP2 * 1E-11)) // * 100
			return LogAndReturn(msg + "НЕ НОРМА", LOGIC_ERROR);
		else
			toProtocol(msg + "НОРМА");

		return SUCCESS;
	}
	catch(std::exception& err)
	{
		return LogAndReturn(QString(typeid(err).name()) + ". " + err.what(), DRIVER_ERROR);
	}
}