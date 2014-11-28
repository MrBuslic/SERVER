#include "application.h"
#include "OmnibusASN.h"

#pragma warning (push, 0)
#include "OKReader.h"
#include "etalons_reader.h"

#include "unmbkoi.h"

#include <numeric>
#include <boost/assign/list_of.hpp>
#pragma warning (pop)

#include "BU_DataTypes.hpp"
#include <QDateTime>

class AB_BUSY : public std::exception
{
public:
	AB_BUSY(const char* msg) : std::exception(msg){}
};

class OKFormer
{
	typedef QMap<int/*Подадр*/, QPair<int/*макс слово*/, QVariantList/*Полученный ответ*/> > SUBADR_DESC;
	typedef QMap<int/*Адр*/,  SUBADR_DESC> ADR_DESC;

public:
	//Сгруппировать сигналы
	void FormGroupQuery(const QVariantList& NOMER1)
	{
		for(int i = 0; i < NOMER1.count();  ++i)
		{
			//Прочитать таблицу, вытащить адрес, подадрес, количество считываемых слов данных
			OKS_TABLE::value_type desc = cntrl.getDescByNom(NOMER1[i].toInt());
			groups[desc->get<0>()][desc->get<1>()].first = 
				OKController().getMaxWordNumber(desc->get<0>(), desc->get<1>());
				//max(groups[desc->get<0>()][desc->get<1>()].first, desc->get<2>());
			oks.push_back(desc);
		}
	}
	void GetOKData(MApplication* mapp, const OMNIBUSModule& dev_mko)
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
				groups[adrs.key()][sadrs.key()].second = (*dev_mko)->Data_Received();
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
			if(val == 0xFFFF)
				throw AB_BUSY(QString("Устройство с адресом %1 выключено").arg(oks[i]->get<0>()).toLocal8Bit());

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
	const OKS_TABLE& getOKs() const
	{
		return oks;
	};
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

int MApplication::NOMER_OK_impl(QVariantList IMYA1, QVariantList& NOMER)
{
	for (auto it = IMYA1.begin(); it != IMYA1.end(); ++it)
	{
		try
		{
			NOMER.push_back(QVariant(OKController().getOKNumber(it->toString())));
		}
		catch (const std::exception& e)
		{
			LOG_AND_RETURN(e.what(), LOGIC_ERROR);
		}
	}
	return SUCCESS;
}

int MApplication::IMYA_OK_impl(QVariantList NOMER1, QVariantList& IMYA)
{
	for (auto it = NOMER1.begin(); it != NOMER1.end(); ++it)
	{
		try
		{
			IMYA.push_back(QVariant(OKController().getOKName(it->toInt())));
		}
		catch (const std::exception& e)
		{
			LOG_AND_RETURN(e.what(), LOGIC_ERROR);
		}
	}
	return SUCCESS;
}

int MApplication::CHTENIE_OK_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)//+
{
	/* IMYA_MASSIVA - имя массива для записи значений ОК
	 * NOMER1 - условные номера ОК для чтения
	 */
	int res = 0;

	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

	OKFormer frm;

	frm.FormGroupQuery(NOMER1);
	frm.GetOKData(this, tmp_handler);
	try
	{
		frm.FormResultVector(&IMYA_MASSIVA);
	}
	catch(const AB_BUSY& err)
	{
		res = 99;
		toProtocol(err.what());
	}

	return res;
}

int CheckLists(const QVariantList& A, const QVariantList& B)
{
	if(A == B)
		return SUCCESS;

	QString etalon = "";
	for(auto i = 0; i < B.size(); ++i)
	{
		etalon += QString("%1, ").arg(B.at(i).toInt());
	}
	etalon.chop(2);

	QString keys = "";
	for(auto i = 0; i < A.size(); ++i)
	{
		keys += QString("%1, ").arg(A.at(i).toInt());
	}
	keys.chop(2);


	throw std::exception(QString("Несравнение ОК. Ожидался массив [%1], принят [%2]").arg(etalon).arg(keys).toStdString().c_str());
	return A == B ? SUCCESS : LOGIC_ERROR;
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
	OKController().checkOKNumsValid(NOMER1);
	//Передача ТПО номеров ОК
	omnibus_handler.send_directive("READ_OK", QList<QVariant>() << NOMER1);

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

	res = KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OK, &CheckLists);

	return res;
}
int MApplication::CHTENIE_OKK_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	int res = 0;
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

	OKFormer frm;

	frm.FormGroupQuery(NOMER1);
	frm.GetOKData(this, tmp_handler);
	
	frm.FormOKK(IMYA_MASSIVA);

	return res;
}

int MApplication::KONTROL_OKK_impl(QVariantList NOM1_ZNACH1)//+
{
	int res = 0;

	QVariantList keys;
	QVariantList vals;

	FormKeyVal(NOM1_ZNACH1, &keys, &vals);

	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

	OKFormer frm;
	frm.FormGroupQuery(keys);
	frm.GetOKData(this, tmp_handler);

	if(!frm.checkOKK(vals))
		res = LOGIC_ERROR;

	return res;
}
int MApplication::CHTENIE_OK_CO_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)//+
{
	int res = 0;

	IMYA_MASSIVA = getOKKData(NOMER1);
	//В первых десяти битах - номер ОК
	for(int i = 0; i < IMYA_MASSIVA.size(); ++i)
		IMYA_MASSIVA[i] = IMYA_MASSIVA[i].toInt() >> 10;

	return res;
}
int MApplication::KONTROL_OK_CO_impl(QVariantList NOM1_ZNACH1)//+
{
	return KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OK_CO, &CheckLists);
}
int MApplication::CHTENIE_OKK_CO_impl(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	int res = 0;
	for(int i = 0; i < NOMER1.size(); ++i)
		NOMER1[i] = NOMER1[i].toInt() | 0x400;

	IMYA_MASSIVA = getOKKData(NOMER1);

	return res;
}

int MApplication::KONTROL_OKK_CO_impl(QVariantList NOM1_ZNACH1)
{
	return KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OKK_CO, &CheckLists);
}

int MApplication::CHTENIE_ARU_MBK02_impl(int NOM, QString LIN, int& IMYA)
{
	bool tpo_flag;
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	USTANOVIT_OBMEN_MKO(1);

	tpo_flag = tmp_handler.hasTPOConnected();
	
	int znach = LIN == "основная" ? 0x500D : 0x500E; //запуск АЦП??
	QVariantList sdn;
	sdn << QVariant(QVariantList() << 0 << znach);
	tmp_handler.ExecuteFromList("УМПВН-02", sdn, tpo_flag);

	Sleep(10);//так и написано в прил. 1

	tmp_handler.ExecuteFromList("ОКЛКА6-02", QVariantList(), tpo_flag);

	if ((KONTROL_OS(0x1000)&&KONTROL_OS(0x1100)) != SUCCESS)
		return LOGIC_ERROR;

	KONTROL_SD_impl(3, 0x5001+(LIN != "основная"), 0xFF3F);
	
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

	return SUCCESS;
}

int MApplication::CHTENIE_OKA_MBK07_impl(QVariantList& OKA_MBK)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	bool tpo_flag = omni.hasTPOConnected();
	omni.ExecuteFromList("ОК2МБК07-07", QVariantList(), tpo_flag);

	/*int osVal = get_OS();//закоментил по просьбе Вовы
	if ((osVal & 0xFEFF) != 0x3800)
		LOG_AND_RETURN("Неожидаемое ОС при чтении ОКА МБК07", LOGIC_ERROR);*/

	QVariantList reply = QueryMKOBuf();
	if (reply.length() < 2)
		LOG_AND_RETURN("Короткий ответ МБК07", LOGIC_ERROR);

	int reply_w0 = reply[0].toInt() & 0x0FFF, reply_w1 = reply[1].toInt() & 0x0FFF;
	toProtocol(QString("ОКА МБК07: 0х%1, 0х%2")\
		.arg(reply_w0, 0, 16)
		.arg(reply_w1, 0, 16));

	OKA_MBK.push_back(reply_w0);
	OKA_MBK.push_back(reply_w1);

	return SUCCESS;
}

int MApplication::KONTROL_OKA_MBK07_impl(QString PAR)
{
	QVariantList oka;
	if (CHTENIE_OKA_MBK07_impl(oka) != SUCCESS)
		LOG_AND_RETURN("Ошибка чтения ОКА МБК07", LOGIC_ERROR);

	int reply_w0 = oka[0].toInt();
	int reply_w1 = oka[1].toInt();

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
		LOG_AND_RETURN(QString("Неверное название режима %1").arg(PAR), ARGUMENT_ERROR);
	controlMode mode = modePar->second;

	// Расчёт цены деления
	const double MAX_OKA = 3.3, MIN_OKA = 0.1;
	static double measurementTick = MAX_OKA / static_cast<double>((1 << 12) - 1);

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
		toProtocol(QString("Значение мощности ФСВУ НЕ НОРМА: %1").arg(Pow_FSVU));
		errFlag = true;
	}

	return errFlag ? LOGIC_ERROR : SUCCESS;
}

int MApplication::KONTROL_OKA_BECH_E_impl()
{
	bool okFlag = true;

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	bool tpo_flag = omni.hasTPOConnected();
	omni.ExecuteFromList("ОКБЭЧ-05", QVariantList(), tpo_flag);

	Sleep(100); //todo FIXME
	int osVal = get_OS();
	if ((osVal & 0xFEFF) != 0x2800)
		LOG_AND_RETURN("Неожидаемое ОС при чтении ОКА БЭЧ", LOGIC_ERROR);

	QVariantList reply = QueryMKOBuf();
	if (reply.length() < 8)
		LOG_AND_RETURN("Неожиданная длина ответной посылки", LOGIC_ERROR);

	for (int i=4; i<8; i++)
	{
		short replyWord = static_cast<short>(reply[i].toInt());
		if (replyWord & 0x8000)
		{
			toProtocol(QString("Неисправность АЦП №%1").arg(i-4));
			okFlag = false;
		}
		if (replyWord & 0x3800)
		{
			toProtocol(QString("Ненулевые символы в разрядах 12 - 14 СД №%1").arg(i));
			okFlag = false;
		}
	};

	if ((reply[4].toInt() & 0x3800) == 0)
	{
		double K2w = static_cast<double>(reply[4].toInt() & 0x0FFF);
		double U2w = (K2w - 922) / 3;
		if ((U2w > 247.33) || (U2w < 12.36))
		{
			okFlag = false;
			toProtocol(QString("Напряжение второй гармоники не входит в рабочий диапазон: %1 мВ").arg(U2w));
		}
		else
			toProtocol("Напряжение второй гармоники НОРМА");
	}


	if ((reply[5].toInt() & 0x3800) == 0)
	{
		double Kt = static_cast<double>(reply[5].toInt() & 0x0FFF);
		double t = 118.22 - 81 * Kt / 2048;

		toProtocol(QString("Температура БЭЧ: %1 град. С").arg(t));
	}

	if ((reply[6].toInt() & 0x3800) == 0)
	{
		double Kst = static_cast<double>(reply[6].toInt() & 0x0FFF);
		double Ust = Kst * 10 / 2048;
		if ((Ust > 9.770625) || (Ust < 2.24109375))
		{
			okFlag = false;
			toProtocol(QString("Управляющее напряжение генератора не входит в рабочий диапазон: %1 В").arg(Ust));
		}
		else
			toProtocol("Управляющее напряжение генератора НОРМА");
	}

	if ((reply[7].toInt() & 0x3800) == 0)
	{
		double Kft = static_cast<double>(reply[7].toInt() & 0x0FFF);
		double Uft = Kft * 10 / 2048;
		if ((Uft > 6.9970703125) || (Uft < 2.055546875))
		{
			okFlag = false;
			toProtocol(QString("Ток фотопреобразователя не входит в рабочий диапазон: %1 В").arg(Uft));
		}
		else
			toProtocol("Ток фотопреобразователя НОРМА");
	}

	if (!okFlag)
		LOG_AND_RETURN(QString("СД 4-7: 0x%1, 0x%2, 0x%3, 0x%4").arg(reply[4].toInt(), 0, 16).arg(reply[5].toInt(), 0, 16).arg(reply[6].toInt(), 0, 16).arg(reply[7].toInt(), 0, 16), LOGIC_ERROR);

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

	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	bool tpo_flag = tmp_handler.hasTPOConnected();
	KIAK_COMMANDS::iterator itr = kiak_commands.find(nom);
	if (itr == kiak_commands.end())
	{
		toProtocol(tr("Выполнение невозможно. Команда не найдена"));
		return false;
	}

	INT_VECT tmp_vect = itr->second.get<3>();
	CHTENIE_AB(itr->second.get<1>(), itr->second.get<2>(), tmp_vect.size()*2, tpo_flag);

	QVariantList sd = (*tmp_handler)->Data_Received();
	for (size_t i =0; i<tmp_vect.size(); i++)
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

	return res;
}
int MApplication::KONTROL_KIAK_impl(QString IMYA) 
{
	MDSModule* mds_handler = nullptr;
	try
	{
		mds_handler = &getModuleReference<MDSModule>();
	}
	catch(std::exception& err)
	{
		toProtocol(err.what());
		if (!ask_user("ЦБК включен?"))
			return LOGIC_ERROR;
	}

	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	bool tpo_flag = tmp_handler.hasTPOConnected();
	if((*tmp_handler)->getController((*tmp_handler)->getSourceChannel()) != NULL)
	{
		toProtocol(tr("Выполнение невозможно. МКПА - КШ"));
		return LOGIC_ERROR;
	}

	CBKModule& cbk_handler = getModuleReference<CBKModule>();
	if(mds_handler && ( ((*cbk_handler)->getTele() & 0xFE) == 0xFE) )
	{
		toProtocol(tr("Выполнение невозможно. ЦБК выключен"));
		return LOGIC_ERROR;
	}

	return check_kiak(IMYA, tpo_flag);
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
		toProtocol(err.what());
		if (!ask_user("ЦБК выключен?"))
			return LOGIC_ERROR;
	}
	OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();
	bool tpo_flag = tmp_handler.hasTPOConnected();
	if(tpo_flag)
	{
		toProtocol(tr("Выполнение невозможно. МКПА - не КШ"));
		return LOGIC_ERROR;
	}

	if(mds_handler && (mds_handler->checkCBKtelemetry()))
	{
		toProtocol(tr("Выполнение невозможно. ЦБК включен"));
		return LOGIC_ERROR;
	}

	return check_kiak(IMYA, tpo_flag);
}


int MApplication::KONTROL_ZAPROS_impl(int N) 
{
	RAZRESHIT_PRERYV_impl(QVariantList() << N);
	getModuleReference<OMNIBUSModule>().SendDir(QVariantList() << 0x33 << 1 << (1 << N), QVariantList(), 3000);//todo timeout fix
	bool tmp_flag = getModuleReference<FOIModule>().kont_zapros(N);
	RAZRESHIT_PRERYV_impl(QVariantList());

	return tmp_flag ? SUCCESS : LOGIC_ERROR;
};

///В РАЗРАБОТКЕ
int MApplication::KONTROL_SM_impl(QString IMYA_SM, QString L, double MIN, int T, int DOP)
{

	bool err_flag1 = false, err_flag2 = false;

	RFSWModule& tmp_handler = getModuleReference<RFSWModule>();
	static const std::map<QString, std::pair<int, int> > portMap = boost::assign::map_list_of\
		("СМ3", std::make_pair(1,1))
		("СМ4", std::make_pair(2,2))
		("СМ5", std::make_pair(3,3));

	auto portInfo = portMap.find(IMYA_SM);
	if (portInfo == portMap.end())
		LOG_AND_RETURN("Контроль_СМ: неожиданное значение имени", LOGIC_ERROR);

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

	MSModuleDevice* ms_module = (*getModuleReference<MSModule>());
	//Настройка ОСЦ5
	OSC5ModuleDevice* osc_handler = getModuleReference<STUFFModule>().getOSC("СМ");
	osc_handler->reset();
	
	///////////////////////////Начальные параметры//////////////////////////////////////////
	OSC5Options op = ms_module->getSMOSC5OptionsByFile("osc5_options.ini");
	ViInt32 pulse	= ViInt32(op.time/op.dt); //Количество регистрируемых отсчетов
	////////////////////////////////////////////////////////////////////////////////////////

	osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, op.input_range, op.dt, op.time, op.delay);
	osc_handler->setConfigTrigger(false, osc_sync_offline, OSC5ModuleDevice::PULSE_FRONT, op.ev_lvl);
	osc_handler->setCalcParams(op);
	/////////////////////////////4) Установить инструмент МС/////////////////////////////////
	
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
		boost::shared_array<ViReal64> buff(new ViReal64[pulse]);//Массив результатов измерений
		osc_handler->readWaveform(osc_chan_offline, &t0, &op.dt, pulse, buff.get());
		OSC5ModuleDevice::par_map ev_calc_values = osc_handler->calculateValues(buff.get()); 
		double pulse_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_WIDTH).toDouble();
		double high_lvl = ev_calc_values.value(OSC5ModuleDevice::HIGH_LEVEL).toDouble();
		toProtocol(QString("Неожидаемый сигнал на %1 линии %2, длительность %3, уровень %4")\
			.arg(offline_line).arg(IMYA_SM).arg(pulse_width).arg(high_lvl));
		err_flag1 = true;
	}
	else
		toProtocol(QString("Ожидаемое отсутствие сигнала на %1 линии %2").arg(offline_line).arg(IMYA_SM));
	/////////////////////////////////////////////////////////////////////////////////////////
	osc_handler->stopMeasure();	//6
	osc_handler->reset();
	//////////////////7)Установить в ОСЦ5 те же параметры что и в п. 3///////////////////////
	osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, op.input_range, op.dt, op.time, op.delay);
	osc_handler->setConfigTrigger(false, osc_sync, OSC5ModuleDevice::PULSE_FRONT, op.ev_lvl);
	osc_handler->setCalcParams(op);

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
			boost::shared_array<ViReal64> buff(new ViReal64[pulse]);
			ViReal64 t0 = 0; 
			osc_handler->readWaveform(osc_chan, &t0, &op.dt, pulse, buff.get());
			oscMeasurements.push_back(osc_handler->calculateValues(buff.get()));
			osc_handler->stopMeasure();

			osc_handler->startMeasure(); // новый цикл измерений
		}
		
		Sleep(20);
	}

	ms_module->config_IRQ(MSModuleDevice::CH_ALL, false);
	ms_module->allow_input(false);

	//if ((msTimeStamps.size() == 0) || (oscMeasurements.size() == 0))
	//	LOG_AND_RETURN(QString("Отсутствие %1 на %2 линии").arg(IMYA_SM).arg(L), LOGIC_ERROR);
	//toProtocol(QString("DEBUG: получено измерений от МС: %1, от ОСЦ: %2").arg(msTimeStamps.size()).arg(oscMeasurements.size()));

	//if (msTimeStamps.size() < 2)
	//	LOG_AND_RETURN(QString("Чтение меток МС: получено %1 измерений %2 на %3 линии")\
	//	.arg(msTimeStamps.size())\
	//	.arg(IMYA_SM)\
	//	.arg(L), LOGIC_ERROR);

	//if (oscMeasurements.size() < 2)
	//	LOG_AND_RETURN(QString("Чтение результатов ОСЦ: получено %1 измерений %2 на %3 линии")\
	//	.arg(oscMeasurements.size())\
	//	.arg(IMYA_SM)\
	//	.arg(L), LOGIC_ERROR);

	//13)
	if (oscMeasurements.empty() && msTimeStamps.empty())
		LOG_AND_RETURN(QString("Отсутствие %1 на %2 линии. Контроль НЕ НОРМА").arg(IMYA_SM).arg(L), DRIVER_ERROR);

	if (oscMeasurements.empty())
		LOG_AND_RETURN("Ошибка МКПА, ОСЦ5 неисправен или неверно настроен.", DRIVER_ERROR);

	if (msTimeStamps.empty())
		LOG_AND_RETURN("Ошибка МКПА, МС неисправен или неверно настроен.", DRIVER_ERROR);

	//14)
	for (auto it = msTimeStamps.begin(); it != msTimeStamps.end() - 1; ++it)
	{
		long long delta = (*(it+1) - *it);
		if ((delta > (1E6 + DOP)) || (delta < (1E6 - DOP)))
		{
			toProtocol(QString("Период СМ не норма, значение: %1").arg(delta));
			err_flag2 = true;
		}

		if (delta > (1E6 + DOP))
			toProtocol("Наличие лишних СМ");
		else if (delta < (1E6 - DOP))
			toProtocol("Наличие пропущенных СМ");
	}

	//15)
	for (auto it = oscMeasurements.begin(); it != oscMeasurements.end(); ++it)
	{
		size_t num = it - oscMeasurements.begin();
		OSC5ModuleDevice::par_map ev_calc_values = *it;

		double high_lvl = ev_calc_values.value(OSC5ModuleDevice::HIGH_LEVEL).toDouble();
		if ((high_lvl  < MIN) && (high_lvl > 5))
		{
			toProtocol(QString("Измерение %1: Амплитуда %2 НЕ НОРМА == %3").arg(num).arg(IMYA_SM).arg(high_lvl));
			err_flag2 = true;
		}
		double front_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_RT).toDouble();
		if (front_width > 150e-9)
		{
			toProtocol(QString("Измерение %1: Фронт %2 НЕ НОРМА == %3").arg(num).arg(IMYA_SM).arg(front_width));
			err_flag2 = true;
		}
		double tail_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_FT).toDouble();
		if (tail_width > 500e-9)
		{
			toProtocol(QString("Измерение %1: Срез %2 НЕ НОРМА == %3").arg(num).arg(IMYA_SM).arg(tail_width));
			err_flag2 = true;
		}
		double pulse_width = ev_calc_values.value(OSC5ModuleDevice::PULSE_WIDTH).toDouble();
		if ((pulse_width > 5e-6) || (pulse_width < 3e-6))
		{
			toProtocol(QString("Измерение %1: Длительность %2 НЕ НОРМА == %3").arg(num).arg(IMYA_SM).arg(pulse_width));
			err_flag2 = true;
		}
	}

	if (!err_flag2)
		toProtocol(QString("Амплитуда, фронт, срез, длительность %1 НОРМА").arg(IMYA_SM));

	return (err_flag1 || err_flag2) ? LOGIC_ERROR : SUCCESS;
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

	getModuleReference<OMNIBUSModule>().waitIRQ(0, (T+1) * 1000);

	if (SUCCESS != RAZRESHIT_PRERYV(intSet2))
	{
		toProtocol("Ошибка установки маски (2)");
		return LOGIC_ERROR;
	};

	return SUCCESS;
};

int MApplication::KONTROL_ZAPROS0_impl(int T, int VREM_OZH, int DOPUSK, int KONTROL_VREMENI_MKO) 
{
	if ((T<=10) || (T>36000))
	{
		toProtocol("Неверный диапазон Т");
		return ARGUMENT_ERROR;
	}
	

	auto& omni_handler = getModuleReference<OMNIBUSModule>();
	omni_handler.send_directive("ZAPROS_0", QList<QVariant>() << T << DOPUSK);

	OmnibusASN omnibus_ASN(omni_handler);
	omnibus_ASN.waitASN((T+VREM_OZH)*1000, KONTROL_VREMENI_MKO==1);
	
	return SUCCESS;
}

int MApplication::KONTROL_ZAPROS5_impl(int T, int DOPUSK, QString PRIZNAK_FSHV, QString PRIZNAK_FINIK)
{
	//enum ControlMode
	//{
	//	Control_Default = 0,
	//	Control_Present,
	//	Control_Absent,
	//	Control_None
	//};
	//
	//auto ModeNameToEnum = [](const QString& ModeName) -> ControlMode
	//{
	//	static std::map<QString, ControlMode> conv = boost::assign::map_list_of
	//		("наличие", Control_Present)
	//		("отсутствие", Control_Absent)
	//		("не_контролировать", Control_None);
	//	ControlMode ret = Control_Default;
	//	auto it = conv.find(ModeName);
	//	if (it != conv.end())
	//		ret = it->second;
	//	return ret;
	//};

	//ControlMode fshv = ModeNameToEnum(PRIZNAK_FSHV);
	//ControlMode finik = ModeNameToEnum(PRIZNAK_FINIK);
	//bool err_flag = false, inCycleError = false;

	//if ((fshv == Control_Default) || (fshv == Control_Default) ||
	//	(T <= 10) || (T > 36000) || 
	//	(DOPUSK <= 10) || (DOPUSK > 36000)
	//	)
	//	LOG_AND_RETURN("Неверные аргументы", LOGIC_ERROR);

	////////////////////////////////////////////////////////////////////////////////////////////

	//if (RAZRESHIT_PRERYV(QVariantList() << 1 << 5) != SUCCESS) // 1
	//	LOG_AND_RETURN("Ошибка установки маски", LOGIC_ERROR);

	//std::vector<DWORD> time_bech, time_fshv, time_finik; // 3 - timeGetTime() возвращает миллисекунды

	//auto& omni_handler = getModuleReference<OMNIBUSModule>();

	//BackCounter cnt;
	//cnt.start(T + 1, "c");
	//while (cnt.elapsed() > 0) //2
	//{ 
	//	if (omni_handler.waitIRQ(5, 10000))	 // 7
	//	{
	//		 auto buf = QueryMKOBuf();
	//		 WORD word1 = buf[1].toInt();
	//		 if ((word1 & 0x1) && (fshv != Control_None))
	//		 {

	//		 }
	//	}
	//	else
	//		LOG_AND_RETURN("Нет ответа от ТПО", LOGIC_ERROR);
	//}

	//if (RAZRESHIT_PRERYV(QVariantList() << 1) != SUCCESS)	//9
	//	LOG_AND_RETURN("Ошибка установки маски", LOGIC_ERROR);

	//for (int i = 0; i < time_bech.size() - 1; ++i) // 10
	//{
	//	DWORD delta = abs(time_bech[i + 1] - time_bech[i]);
	//	if (delta > 1000 + DOPUSK)
	//	{
	//		toProtocol(QString("Превышен допуск интервала между временными отметками БЭЧ: %1, %2")
	//			.arg(static_cast<float>(time_bech[i]) / 1000)
	//			.arg(static_cast<float>(time_bech[i + 1]) / 1000)
	//			);
	//		err_flag = true;
	//	}
	//}

	//if (fshv == Control_Absent)	// 11
	//	toProtocol(inCycleError ? "Неожидаемое наличие признака ФШВ. НЕ НОРМА" : "Ожидаемое отсутствие признака ФШВ. НОРМА");

	//if (finik == Control_Absent) // 12
	//	toProtocol(inCycleError ? "Неожидаемое наличие признака ФИНИК. НЕ НОРМА" : "Ожидаемое отсутствие признака ФИНИК. НОРМА");

	//// 13
	//if (fshv == Control_Present)
	//{
	//	bool fshv_flag = false;
	//	if (time_fshv.empty())
	//		toProtocol("Отсутствие признака ФШВ на всём времени контроля");
	//	else
	//		for (int i = 0; i < time_fshv.size() - 1; ++i) // 10
	//		{
	//			DWORD delta = abs(time_fshv[i + 1] - time_fshv[i]);
	//			if (delta > 10000 + DOPUSK)
	//			{
	//				toProtocol(QString("Превышен допуск интервала между временными отметками ФШВ: %1, %2")
	//					.arg(static_cast<float>(time_fshv[i]) / 1000)
	//					.arg(static_cast<float>(time_fshv[i + 1]) / 1000)
	//					);
	//				fshv_flag = true;
	//			}
	//		}
	//		if (!fshv_flag)
	//			toProtocol("Контроль наличия признака ФШВ НОРМА");

	//		err_flag |= fshv_flag;
	//}

	//// 14
	//if (finik == Control_Present)
	//{
	//	bool finik_flag = false;
	//	if (time_finik.empty())
	//		toProtocol("Отсутствие признака ФИНИК на всём времени контроля");
	//	else
	//		for (int i = 0; i < time_finik.size() - 1; ++i) // 10
	//		{
	//			DWORD delta = abs(time_finik[i + 1] - time_finik[i]);
	//			if (delta > 4000 + DOPUSK)
	//			{
	//				toProtocol(QString("Превышен допуск интервала между временными отметками ФИНИК: %1, %2")
	//					.arg(static_cast<float>(time_finik[i]) / 1000)
	//					.arg(static_cast<float>(time_finik[i + 1]) / 1000)
	//					);
	//				finik_flag = true;
	//			}
	//		}
	//		if (!finik_flag)
	//			toProtocol("Контроль наличия признака ФИНИК НОРМА");

	//		err_flag |= finik_flag;
	//}

	//return err_flag ? LOGIC_ERROR : SUCCESS;
return NOT_IMPLEMENTED;
	//////////////////////////////////////////////////////////////////////////////////////////

	//return int_KONTROL_ZAPROS(T, QVariantList() << 1 << 5,  QVariantList() << 1);
}

//int MApplication::KONTROL_OOCH_impl(int N, int T, int DOP, QString IMYA) {return NOT_IMPLEMENTED;}
//int MApplication::KONTROL_SOCH_impl(int N, int T, int DOP, QString IMYA) {return NOT_IMPLEMENTED;}
//int MApplication::KONTROL_DZCH_impl(int N, int T, int DOP, QString IMYA) {return NOT_IMPLEMENTED;}
int MApplication::KONTROL_FSHV_impl(int T, int DOP) 
{
	if ((T <= 30) || (T > 50000) || (DOP <= 0) || (DOP > 500000))
		LOG_AND_RETURN("Неверные аргументы", ARGUMENT_ERROR);

	if ((*getModuleReference<OMNIBUSModule>())->getController(CHANNEL_2) != NULL)
		LOG_AND_RETURN("Выполнение невозможно. МКПА - контроллер шины", LOGIC_ERROR);

	std::bitset<32> tele = (int)(*getModuleReference<CBKModule>())->getTele();

	QList<QString> chans;
	chans << "ВП1" << "ВП2" << "ВП3" << "ВП4";

	bool cbkAtLeastOneVMOn = false;
	for (auto it = chans.begin(); it!= chans.end(); ++it)
		cbkAtLeastOneVMOn |= !tele.test((*getModuleReference<CBKModule>())->get_Chan(*it));

	if (!cbkAtLeastOneVMOn)
		LOG_AND_RETURN("ЦБК выключен, выполнение невозможно", LOGIC_ERROR);

	std::vector<double> deltaList;
	time_t tmp = getTimeStamp();

	for (time_t currTime = tmp, endTime = tmp + T; currTime < endTime; currTime = getTimeStamp())
	{
		static const int internalLoopTime = 12;
		bool no_zpr = true;
		time_t intLoopStart = currTime;
		while (getTimeStamp() < intLoopStart + internalLoopTime)
		{
			CHTENIE_AB_TPO_impl(5, 1, 10);

			QVariantList data = QueryMKOBuf();
			if (data.length() < 4)
				LOG_AND_RETURN("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR)

			int sd2 = data[1].toInt();
			if ((sd2 & 0x1) == 0)
			{
				Sleep(1000);
				continue;
			};

			if ((get_OS() & SWD1553_SRQ) == 0)
				toProtocol("Не выставлен бит запроса на обслуживание ФШВ в ответном слове");

			no_zpr = false;
			break; // все проверки прошли - выполняем обработку дальше
		};

		QVariantList data = QueryMKOBuf();
		if (data.length() < 5)
			LOG_AND_RETURN("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

		if (no_zpr)
		{
			WORD sd4 = data[3].toInt();
			if (sd4 & 0x8000)
				LOG_AND_RETURN("Нет прихода СМ от АСН на БЭЧ", LOGIC_ERROR)
			else
			LOG_AND_RETURN("Нет информации от ФШВ БЭЧ", LOGIC_ERROR);
		}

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
		LOG_AND_RETURN(QString("Расхождение шкал: доп=%1 мкс, полуразность=%2").arg(DOP * 1E-6).arg(deltaToCompare), LOGIC_ERROR);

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
		LOG_AND_RETURN("Неверные аргументы", ARGUMENT_ERROR);

	if ((*getModuleReference<OMNIBUSModule>())->getController(CHANNEL_2) != NULL)
		LOG_AND_RETURN("Выполнение невозможно. МКПА - контроллер шины", LOGIC_ERROR);

	std::bitset<32> tele = (int)(*getModuleReference<CBKModule>())->getTele();

	QList<QString> chans;
	chans << "ВП1" << "ВП2" << "ВП3" << "ВП4";
	bool cbkAtLeastOneVMOn = false;
	for (auto it = chans.begin(); it!= chans.end(); ++it)
		cbkAtLeastOneVMOn |= !tele.test((*getModuleReference<CBKModule>())->get_Chan(*it));

	if (!cbkAtLeastOneVMOn)
		LOG_AND_RETURN("ЦБК выключен, выполнение невозможно", LOGIC_ERROR);

	typedef std::pair<DWORD, int> measureRes;	// храним время по точному таймеру, код расхождения
	QList<measureRes> measureHistory;

	for (time_t currTime = getTimeStamp(), endTime = getTimeStamp() + T; currTime < endTime; currTime = getTimeStamp())
	{
		static const int internalLoopTime = 6 * 2; //период для ЭРТИ = 2 периода
		bool no_zpr = true;
		time_t intLoopStart = currTime;
		while (getTimeStamp() < intLoopStart + internalLoopTime)
		{
			CHTENIE_AB_TPO_impl(5, 1, 10);

			QVariantList data = QueryMKOBuf();
			if (data.length() < 2)
				LOG_AND_RETURN("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

			int sd2 = data[1].toInt();
			if ((sd2 & 0x2) == 0)
			{
				Sleep(1000);
				continue;
			};
			if ((get_OS() & SWD1553_SRQ) == 0)
				toProtocol("Не выставлен бит запроса на обслуживание ФИНИК в ответном слове");
			no_zpr = false;
			break; // все проверки прошли - выполняем обработку дальше
		};

		if (no_zpr)
			LOG_AND_RETURN("Нет информации от ФИНИК БЭЧ", LOGIC_ERROR)

		QVariantList data = QueryMKOBuf();
		if (data.length() < 10)
			LOG_AND_RETURN("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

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
			LOG_AND_RETURN(QString("Неожиданное значение интервала - %1").arg(msecDelta), LOGIC_ERROR);
		};
	};

	return errFlag ? LOGIC_ERROR : SUCCESS;
}

int MApplication::KONTROL_OS_impl(int ZNACHENIE)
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

	return SUCCESS;
}
int MApplication::KONTROL_SD_impl(int NOMER, int ZNACHENIE, int MASKA)
{
	if(MASKA == 0)
		MASKA = 0xFFFF;

	if (!get_exchange_flag())
		throw std::exception("Информация обмена недостоверна");

	if (NOMER > QueryMKOBuf().count())
		throw std::exception("Заданный номер СД превышает число СД в обмене");

	if (((QueryMKOBuf().at(NOMER-1).toInt() & MASKA) >> 0) != (ZNACHENIE & MASKA))
		throw std::exception("Несравнение слова данных с маской.");

	return SUCCESS;
}
int MApplication::KONTROL_NET_OS_impl()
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

	return SUCCESS;
}
int MApplication::RAZRESHIT_PRERYV_impl(QVariantList N1) 
{
	bool res = SUCCESS;

	if((N1.length() == 1) && (N1.at(0) == 1))
		getModuleReference<OMNIBUSModule>().start_command_control();
	else
		getModuleReference<OMNIBUSModule>().stop_command_control();

	std::bitset<16> mask = 2;//первое прерывание всегда нужно
	for (int i = 0; i<N1.count(); i++)
		mask.set(N1.at(i).toInt());

	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("PRERYV", QVariantList() << mask.to_ullong());

	return res;

}
int MApplication::PODKLYUCHIT_VYX_BRTK_impl(int VYX, QString SREDSTVO) 
{
	int res = SUCCESS;

	RFSWModule& tmp_handler = getModuleReference<RFSWModule>();
	if((SREDSTVO != "ОСЦ") && (SREDSTVO != "КПРМ"))
		throw std::logic_error(QString("Неверный параметр %1 ожидаются ОСЦ, КПРМ").arg(SREDSTVO).toLocal8Bit().data());

	if(SREDSTVO == "ОСЦ")
	{
		tmp_handler.switchPort(1, 4);
		tmp_handler.switchPort(2, 4);
		tmp_handler.switchPort(5, 1);
		tmp_handler.switchPort(6, 1);
	}
	else if(SREDSTVO == "КПРМ")
	{
		tmp_handler.switchPort(5, 2);
		tmp_handler.switchPort(6, 2);
	}
	tmp_handler.switchPort(3,VYX);
	tmp_handler.switchPort(4,VYX);

	return res;
}
int MApplication::KONTROL_VYX_BRTK_impl(QVariantList& IMYA_MASSIVA_ZAPISI, QVariantList MASSIV_MIN1, QVariantList MASSIV_MAKS1)
{
	int res = SUCCESS;

	QVariantList ok_values;
	CHTENIE_OK_impl(ok_values, QVariantList() << 225 << 226 << 228);
	if ((ok_values[0].toInt() + ok_values[1].toInt()) != 1)
		throw std::logic_error("Контроль отменен, МБК04 выключен.");
	if (ok_values[2] != 1)
		throw std::logic_error("Контроль отменен, несоответствие режима МБК04.");

	//-------------------------------------------------------> Контроль ОК
	OSC5ModuleDevice* osc_handler = getModuleReference<STUFFModule>().getOSC("СМ");
	osc_handler->reset();
	/////////////////////////////////Начальные параметры//////////////////////////////////////////
	OSC5Options op = (static_cast<OSCSTUFFModuleDevice*>(*getModuleReference<STUFFModule>()))->getBRTKOSC5OptionsByFile("osc5_options.ini");
	const ViInt32 pulse	= ViInt32(op.time/op.dt); //Количество регистрируемых отсчетов
	//////////////////////////////////////////////////////////////////////////////////////////////
	osc_handler->setCalcParams(op);
	const QString table_name = "table0";//имя таблицы с эталонами
	osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, op.input_range, op.dt, op.time, op.delay);//Настройки
	
	//////////////////////////////////////////////////////////ИЗМЕРЕНИЯ ДЛЯ ФРОНТА//////////////////////////////////////////////////////////
	osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_FRONT, op.ev_lvl);
	osc_handler->startMeasure();

	int i = 0;
	const int interval = 100, max_interval = 1500;
	while(!osc_handler->statusReady(OSC5ModuleDevice::CH_BOTH))
	{
		Sleep(interval);
		i += interval;
		if(i == max_interval)
			throw std::logic_error(QString("Ошибка готовности данных ОСЦ5 : превышен интервал ожидания (%1 мс) готовности данных (запускающее событие фронт)")
				   .arg(max_interval).toLocal8Bit().data());
	}

	osc_handler->stopMeasure();
	ViReal64 t0 = 0; //Время начала измерений относительно момента синхронизации в секундах
	boost::shared_array<ViReal64> buff(new ViReal64[pulse]);//Массив результатов измерений
	std::fill(buff.get(), buff.get() + pulse, 0);
	osc_handler->readWaveform(OSC5ModuleDevice::CH_1, &t0, &op.dt, pulse, buff.get());//Чтение данных по второму канала (тактовых импульсов
	/*QFile ti1_file("ti1.txt");
	ti1_file.open(QIODevice::WriteOnly | QIODevice::Text);
	for(int i = 0; i < pulse; ++i)
		ti1_file.write(QString("\n%1").arg(buff[i]).toLocal8Bit());
	ti1_file.close();*/
	OSC5ModuleDevice::par_map calc_values = osc_handler->calculateValues(buff.get());		//Расчет ТИ
	double rt_val = calc_values.value(OSC5ModuleDevice::N_RT).toInt() * op.dt; //Середина фронта ТИ в мкс
	

	std::fill(buff.get(), buff.get() + pulse, 0);
	osc_handler->readWaveform(OSC5ModuleDevice::CH_2, &t0, &op.dt, pulse, buff.get());//Чтение данных по первому канала (импульсов информации)
	/*QFile inf1_file("inf1.txt");
	inf1_file.open(QIODevice::WriteOnly | QIODevice::Text);
	for(int i = 0; i < pulse; ++i)
		inf1_file.write(QString("\n%1").arg(buff[i]).toLocal8Bit());
	inf1_file.close();*/

	OSC5ModuleDevice::par_map ev_calc_values = osc_handler->calculateValues(buff.get()); 
	double ev_rt_val = ev_calc_values.value(OSC5ModuleDevice::N_RT).toInt() * op.dt; //Середина фронта информации в мкс
	
	////////////////////////////////////////////////////ТАКТОВЫЕ ИМПУЛЬСЫ//////////////////////////////////////////////////////////////
	EtalonsReader::etalon_map ti_et_values;
	ti_et_values.insert(EtalonsReader::PULSE_WIDTH, calc_values.value(OSC5ModuleDevice::PULSE_WIDTH).toDouble() / 1e-9);//длительность на уровне
	ti_et_values.insert(EtalonsReader::ZERO_LEVEL,calc_values.value(OSC5ModuleDevice::ZERO_LEVEL)); //Уровень лог. "0"
	ti_et_values.insert(EtalonsReader::HIGH_LEVEL,calc_values.value(OSC5ModuleDevice::HIGH_LEVEL)); //Уровень лог. "1"
	ti_et_values.insert(EtalonsReader::PULSE_RT,calc_values.value(OSC5ModuleDevice::PULSE_RT).toDouble() / 1e-9); //Длительность фронта
	ti_et_values.insert(EtalonsReader::PULSE_FT,calc_values.value(OSC5ModuleDevice::PULSE_FT).toDouble() / 1e-9); //Длительность среза
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////ИМПУЛЬСЫ ИНФОРМАЦИИ///////////////////////////////////////////////////////////
	EtalonsReader::etalon_map inf_et_values;
	inf_et_values.insert(EtalonsReader::ZERO_LEVEL,ev_calc_values.value(OSC5ModuleDevice::ZERO_LEVEL)); //Уровень лог. "0"
	inf_et_values.insert(EtalonsReader::HIGH_LEVEL,ev_calc_values.value(OSC5ModuleDevice::HIGH_LEVEL)); //Уровень лог. "1"
	inf_et_values.insert(EtalonsReader::PULSE_RT,ev_calc_values.value(OSC5ModuleDevice::PULSE_RT).toDouble() / 1e-9); //Длительность фронта
	inf_et_values.insert(EtalonsReader::RT_CLOCK_DEL, (abs(ev_rt_val - rt_val) / 1e-9)); //Задержка фронта относительно фронта ТИ
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////ИЗМЕРЕНИЯ ДЛЯ СРЕЗА//////////////////////////////////////////////////////////

	osc_handler->setConfigTrigger(false,OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_TAIL, op.ev_lvl);
	osc_handler->startMeasure();

	i = 0;
	while(!osc_handler->statusReady(OSC5ModuleDevice::CH_BOTH))
	{
		Sleep(interval);
		i += interval;
		if(i == max_interval)
			throw std::logic_error(QString("Ошибка готовности данных ОСЦ5 : превышен интервал ожидания (%1 мс) готовности данных (запускающее событие фронт)")
				   .arg(max_interval).toLocal8Bit().data());
	}

	osc_handler->stopMeasure();
	std::fill(buff.get(), buff.get() + pulse, 0);
	osc_handler->readWaveform(OSC5ModuleDevice::CH_1, &t0, &op.dt, pulse, buff.get());
	/*QFile ti2_file("ti2.txt");
	ti2_file.open(QIODevice::WriteOnly | QIODevice::Text);
	for(int i = 0; i < pulse; ++i)
		ti2_file.write(QString("\n%1").arg(buff[i]).toLocal8Bit());
	ti2_file.close();*/
	calc_values = osc_handler->calculateValues(buff.get());		//Расчет ТИ
	double rt_val2 = calc_values.value(OSC5ModuleDevice::N_RT).toInt() * op.dt; //Середина среза ТИ в мкс
	
	std::fill(buff.get(), buff.get() + pulse, 0);
	osc_handler->readWaveform(OSC5ModuleDevice::CH_2, &t0, &op.dt, pulse, buff.get());//Чтение данных по первому канала (импульсов информации)
	/*QFile inf2_file("inf2.txt");
	inf2_file.open(QIODevice::WriteOnly | QIODevice::Text);
	for(int i = 0; i < pulse; ++i)
		inf2_file.write(QString("\n%1").arg(buff[i]).toLocal8Bit());
	inf2_file.close();*/
	ev_calc_values = osc_handler->calculateValues(buff.get());
	double ev_ft_val = ev_calc_values.value(OSC5ModuleDevice::N_FT).toInt() * op.dt;//Середина среза информации в мкс

	///////////////////////////////////////////////////////ИМПУЛЬСЫ ИНФОРМАЦИИ///////////////////////////////////////////////////////////	
	inf_et_values.insert(EtalonsReader::PULSE_FT,ev_calc_values.value(OSC5ModuleDevice::PULSE_FT).toDouble() / 1e-9); //Длительность среза
	inf_et_values.insert(EtalonsReader::FT_CLOCK_DEL, (abs(ev_ft_val - rt_val2) / 1e-9)); //Задержка среза относительно фронта ТИ
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////////Сбор данных в массив//////////////////////////////////////////////////
	typedef EtalonsReader::ParamData et_pd; //boost::tuple<QString/*имя*/, QString/*размерность*/, double/*значение*/>
	QList<et_pd> vals_data;
	
	vals_data << et_pd("длительность тактовых импульсов", "нc", ti_et_values.value(EtalonsReader::PULSE_WIDTH).toDouble());
	vals_data << et_pd("длительность фронта тактовых импульсов", "нc", ti_et_values.value(EtalonsReader::PULSE_RT).toDouble());
	vals_data << et_pd("длительность среза тактовых импульсов", "нc", ti_et_values.value(EtalonsReader::PULSE_FT).toDouble());
	vals_data << et_pd("уровень логического «0» тактовых импульсов", "В", ti_et_values.value(EtalonsReader::ZERO_LEVEL).toDouble());
	vals_data << et_pd("уровень логической «1» тактовых импульсов", "В", ti_et_values.value(EtalonsReader::HIGH_LEVEL).toDouble());

	vals_data << et_pd("длительность фронта импульсов информации", "нc", inf_et_values.value(EtalonsReader::PULSE_RT).toDouble());
	vals_data << et_pd("длительность среза импульсов информации", "нc", inf_et_values.value(EtalonsReader::PULSE_FT).toDouble());
	vals_data << et_pd("задержка фронта импульсов информации относительно фронта тактовых импульсов", "нc", inf_et_values.value(EtalonsReader::RT_CLOCK_DEL).toDouble());
	vals_data << et_pd("задержка среза импульсов информации относительно фронта тактовых импульсов ", "нc", inf_et_values.value(EtalonsReader::FT_CLOCK_DEL).toDouble());
	vals_data << et_pd("уровень логического «0» импульсов информации", "В", inf_et_values.value(EtalonsReader::ZERO_LEVEL).toDouble());
	vals_data << et_pd("уровень логической «1» импульсов информации", "В", inf_et_values.value(EtalonsReader::HIGH_LEVEL).toDouble());
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	/////////////////////////////////////Формирование выходного массива////////////////////////////////////////////
	QString vals_data_msg;
	IMYA_MASSIVA_ZAPISI.clear();
	for(QList<et_pd>::const_iterator itr(vals_data.begin()), end(vals_data.end()); itr != end; ++itr)
	{
		IMYA_MASSIVA_ZAPISI << itr->get<2>();
		vals_data_msg += QString("\n%1 : %2 %3").arg(itr->get<0>()).arg(itr->get<2>()).arg(itr->get<1>());
	}
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////Сравнение данных с эталонами/////////////////////////////////////////////
	QString compare_res = "";
	if((MASSIV_MIN1.count() == 11) && (MASSIV_MAKS1.count() == 11))
	{
		for(int i = 0; i < 11; ++i)
		{
			et_pd val_data = vals_data[i];
			if(!EtalonsReader::compareTwoValues<double>(val_data.get<2>(), MASSIV_MIN1[i], MASSIV_MAKS1[i], true, true))
			{
				compare_res += QString("\nОшибка: уход за допуски параметра \"%1\" значение эталона от: %2  до %3, %4, действ. знач. %5;")
										.arg(val_data.get<0>())
										.arg(MASSIV_MIN1[i].toDouble())
										.arg(MASSIV_MAKS1[i].toDouble())
										.arg(val_data.get<1>())
										.arg(val_data.get<2>()
									  );
			}
		}
	}
	else
	{
		compare_res = EtalonsReader(osc_handler->path_to_etalons).compareValuesList(table_name, ti_et_values, "TI");
		compare_res += EtalonsReader(osc_handler->path_to_etalons).compareValuesList(table_name, inf_et_values, "INF");
	}
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if(!compare_res.isEmpty())
		throw std::logic_error(compare_res.toUtf8());
	else
		toProtocol(vals_data_msg);
	return res;
}

int MApplication::KONTR_SINXR_BKOI_impl(int VX) 
{
	int res = SUCCESS;
	
	class
	{
	public:
		OSC5ModuleDevice::par_map operator()(QString f_name, OSC5ModuleDevice* osc_handler, MBKOIModuleDevice* mbkoi_handler, int channel, unsigned int measure_delay, const ViInt32 pulse,  QString signal_type, QString osc_mode)
		{
			osc_handler->startMeasure();
			Sleep(measure_delay);
			OSC5Options op = mbkoi_handler->getOSC5OptionsByFile(f_name, signal_type, osc_mode);
			osc_handler->setCalcParams(op);
			OSC5ModuleDevice::par_map calc_values;
			if(osc_handler->statusReady(channel))
			{
				ViReal64 t0 = 0;
				boost::shared_array<ViReal64> buff(new ViReal64[pulse]);
				osc_handler->readWaveform(channel, &t0, &op.dt, pulse, buff.get());
				/*QFile file(QString("bkoi_%1.txt").arg(signal_type));
				file.open(QIODevice::WriteOnly | QIODevice::Text);
				for(int i = 0; i < pulse; ++i)
					file.write(QString("\n%1").arg(buff[i]).toLocal8Bit());
				file.close();*/
				calc_values = osc_handler->calculateValues(buff.get(), true);
			}
			return calc_values;
		}
	} readOSC5Vals;


	OSC5ModuleDevice* osc_handler = getModuleReference<STUFFModule>().getOSC("БКОИ");
	osc_handler->setFixLvl(1.5, 0.7, 2.2);
	MBKOIModuleDevice* mbkoi_handler = *getModuleReference<MBKOIModule>();
	mbkoi_handler->reset();
	QString osc_options_fname = "osc5_options.ini";
	osc_handler->reset();
	
	/////////////////////////////////Начальные параметры//////////////////////////////////////////
	OSC5Options op = mbkoi_handler->getOSC5OptionsByFile(osc_options_fname);
	ViInt32 size	= static_cast<ViInt32>(op.time/op.dt);//Количество регистрируемых отсчетов
	//////////////////////////////////////////////////////////////////////////////////////////////

	const QString table_name = "table1";
	QString regime;

	QVariantList ok_list;
	CHTENIE_OK_impl(ok_list, QVariantList() << 225 << 226 << 227 << 228 << 229);

	if((ok_list[0].toInt() + ok_list[1].toInt()) != 1)
		throw std::logic_error("Контроль отменен, МБК04 выключен. НЕ НОРМА");

	if(((ok_list[2].toInt() + ok_list[3].toInt()) != 1) || (ok_list[4].toInt() != 0))
		throw std::logic_error("Режим МБК04 не ПИ15 и не ПИ8.");

	int int_reg = (ok_list[2].toInt() == 1) ? 15 : 8;
	regime = QString("PI%1").arg(int_reg);
	toProtocol(QString("Контроль импульсов на БКОИ в режиме ПИ%1").arg(int_reg));

	
	mbkoi_handler->connectExits(UNMBKOI_SIGNAL_TI + VX, UNMBKOI_SIGNAL_SS + VX);//Подключение ТИ заданного входа импульсов синхронизации к входу первого канала ОСЦ5, СИ - к входу второго канала.

	osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON, op.input_range, op.dt, op.time, op.delay);
	osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_1, OSC5ModuleDevice::PULSE_FRONT, op.ev_lvl);
	
	////////////////////////////////////////////////НТИ////////////////////////////////////////////////

	OSC5ModuleDevice::par_map nti_calc_values = readOSC5Vals(osc_options_fname, osc_handler, mbkoi_handler, OSC5ModuleDevice::CH_1, 100, size, "TI", regime);
	
	bool nti = !nti_calc_values.isEmpty();

	int ti_n_rt = 0, ti_n_ft = 0;
	double ti_clock_width = 0.0;
	if(nti)
	{	
		QString compare_res = osc_handler->compareGeneralEtalons(nti_calc_values, table_name, regime+"/TI", VX, true, op.dt, true);
		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
		ti_n_rt = nti_calc_values.value(OSC5ModuleDevice::N_RT).toInt();
		ti_n_ft = nti_calc_values.value(OSC5ModuleDevice::N_FT).toInt();
		ti_clock_width = nti_calc_values.value(OSC5ModuleDevice::CLOCK_WIDTH).toDouble();
	}
	else
	{
		res = LOGIC_ERROR;
		toProtocol("Отсутствие ТИ");
	}
	///////////////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////////////НСИ////////////////////////////////////////////////
	osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_FRONT, op.ev_lvl);
	
	OSC5ModuleDevice::par_map nsi_calc_values = readOSC5Vals(osc_options_fname, osc_handler, mbkoi_handler, OSC5ModuleDevice::CH_2, 1000, size, "SI", regime);
	
	bool nsi = !nsi_calc_values.isEmpty();
	if(nsi)
	{
		 QString compare_res = osc_handler->compareGeneralEtalons(nsi_calc_values, table_name, regime+"/SI", VX);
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
		QString compare_res = osc_handler->calcDelay(nsi_calc_values, ti_n_rt, ti_clock_width, op.dt, /*size, op.ev_lvl,*/ VX, table_name, regime + "/SI");
		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
	}
	mbkoi_handler->connectExits(UNMBKOI_SIGNAL_TI + VX, UNMBKOI_SIGNAL_KS + VX);//Подключение КИ(кадровый импульс) заданного входа к каналу 2 ОСЦ5

	////////////////////////////////////////////////НКИ////////////////////////////////////////////////
	OSC5ModuleDevice::par_map nki_calc_values = readOSC5Vals(osc_options_fname, osc_handler, mbkoi_handler, OSC5ModuleDevice::CH_2, 5000, size, "KI", regime);
	
	bool nki = !nki_calc_values.isEmpty();
	if(nki)
	{
		QString compare_res = osc_handler->compareGeneralEtalons(nki_calc_values, table_name, regime + "/KI", VX);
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
		QString compare_res = osc_handler->calcDelay(nki_calc_values, ti_n_rt, ti_clock_width, op.dt, /*size, op.ev_lvl, */VX, table_name, regime + "/KI");
		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
	}
	mbkoi_handler->connectExits(UNMBKOI_SIGNAL_TI + VX, UNMBKOI_SIGNAL_SR + VX);//Подключение СР заданного входа импульсов синхронизации к входу второго канала ОСЦ5.

	////////////////////////////////////////////////НСР////////////////////////////////////////////////
	OSC5ModuleDevice::par_map nsr_calc_values = readOSC5Vals(osc_options_fname, osc_handler, mbkoi_handler, OSC5ModuleDevice::CH_2, 5000, size, "SR", regime);
	
	bool nsr = !nsr_calc_values.isEmpty();
	if(nsr)
	{
		QString compare_res = osc_handler->compareGeneralEtalons(nsr_calc_values, table_name, regime + "/SR", VX, false);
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
		QString compare_res = osc_handler->calcDelay(nsr_calc_values, ti_n_rt, ti_clock_width, op.dt, /*size, op.ev_lvl,*/ VX, table_name, regime + "/SR");
		if(!compare_res.isEmpty())
		{
			toProtocol(compare_res);
			res = LOGIC_ERROR;
		}
		//Запускающим событием выставляется срез импульса (остальные настройки сохраняются)
		osc_handler->setConfigTrigger(false, OSC5ModuleDevice::CHAN_2, OSC5ModuleDevice::PULSE_TAIL, op.ev_lvl);
		osc_handler->startMeasure();

		compare_res = osc_handler->calcDelay(nsr_calc_values, ti_n_ft, ti_clock_width, op.dt, /*size, op.ev_lvl,*/ VX, table_name, regime + "/SR", false);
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

	//Если где-то произошла ошибка то выдать не норма
	return res;
}

int MApplication::KONTROL_TM_CBK_impl(QVariantList IMYA1_ZNACHENIE1)	
{
	int res = SUCCESS;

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

	return res;
}

int MApplication::KONTROL_TM_14R732_impl(QVariantList IMYA1_ZNACHENIE1)
{
	int res = SUCCESS;

	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р732");
	std::bitset<32> tele = (int)(*lka)->getTele();
	for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
	{
		QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
		QString chanName = item.at(0).toString();
		bool chanState = item.at(1).toBool();
		int chan = (*lka)->get_Chan(item.at(0).toString());
		if (tele.test(chan-1) != chanState)
		{
			res = LOGIC_ERROR;
			toProtocol(QString("ТМ 14Р732 %1 НЕ НОРМА: полученное значение - %2, ожидаемое зачение - %3").arg(chanName).arg(tele.test(chan)).arg(chanState));
		}
	}

	return res;
}

int MApplication::KONTROL_TM_14R733_impl(QVariantList IMYA1_ZNACHENIE1)
{
	int res = SUCCESS;

	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р733");
	std::bitset<32> tele = (int)(*lka)->getTele();
	for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
	{
		QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
		QString chanName = item.at(0).toString();
		bool chanState = item.at(1).toBool();
		int chan = (*lka)->get_Chan(item.at(0).toString());

		if (tele.test(chan-1) != item.at(1).toBool())
		{
			res = LOGIC_ERROR;
			toProtocol(QString("ТМ 14Р733 %1 НЕ НОРМА: полученное значение - %2, ожидаемое зачение - %3").arg(chanName).arg(tele.test(chan)).arg(chanState));
		}
	}

	return res;
}

int MApplication::KONTROL_TM_ONA_impl(QVariantList IMYA1_ZNACHENIE1) 
{
	static std::map<QString, int> ONA_TMChans = boost::assign::map_list_of\
		("РБ_ТМ", 1)
		("РЗ_ТМ", 2)
		("ФБ_ТМ", 3);

	QMap<QString, int> argmap;
	QVariantListToQMapStringToInt(IMYA1_ZNACHENIE1, &argmap);
		
	LKAModule& lka = getModuleReference<LKAModule>();
	lka.switchDevice("ЛКА 14Р732");  // этот ЛКА находится на том же МДС, что и ОНА
	std::bitset<32> tele = (int)((*lka)->mds()->GetTelemetry());

	bool teleOK = true;
	for (auto it = argmap.begin(); it != argmap.end(); ++it)
	{
		auto chanInfo = ONA_TMChans.find(it.key());
		if (chanInfo == ONA_TMChans.end())
			throw std::invalid_argument("Недопустимое имя канала");
		bool teleChanFail = (tele.at(chanInfo->second) != (it.value() & 1));
		if (teleChanFail)
			toLog(QString("ТМ ОНА %s НЕ НОРМA").arg(chanInfo->first));
		teleOK |= teleChanFail;
	};

	return teleOK ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_GSCH_14R733_impl(int NK, QVariantList K1)
{
	int res = SUCCESS;
	//////////////////////////////////////Контроль включения УПИ//////////////////////////////////////
	QVariantList ok_list;

	ok_list << QVariant(QVariantList() << 465 << 0)
			<< QVariant(QVariantList() << 473 << 0)
			<< QVariant(QVariantList() << 481 << 0)
			<< QVariant(QVariantList() << 489 << 0);

	if(KONTROL_OK(ok_list) != SUCCESS)
		throw std::logic_error("УПИ 14Р733 выключено или неисправно. НЕ НОРМА");

	ok_list.clear();

	ok_list << QVariant(QVariantList() << 534 << 1) 
			<< QVariant(QVariantList() << 550 << 1)
			<< QVariant(QVariantList() << 566 << 1)
			<< QVariant(QVariantList() << 582 << 1);
	
	if(KONTROL_OK(ok_list) != SUCCESS)
		throw std::logic_error("Не установлен режим РБК в УПИ 14Р733. НЕ НОРМА");
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////Блокировка заданных каналов ГСЧ/////////////////////////////////
	int _word = 0; //слово данных СДблкгсч
	QString channels_str = "";//Список блокируемых каналов
	foreach(QVariant val, K1)
	{
		_word += 1 << (val.toInt()-1);
		channels_str += val.toString() + ",";
	}
	channels_str.chop(1);
	_word = _word << 4;

	if(VYDAT_TPO_SP("БЛКГСЧ1-06", QVariantList() << QVariant(QVariantList() << 0 << (_word + (_word << 8) ) ) ) != SUCCESS)
		LOG_AND_RETURN("Ошибка выдачи команды блокировки ГСЧ.", LOGIC_ERROR);

	toProtocol(QString("Каналы ГСЧ %1 заблокированы").arg(channels_str));
	//////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////Задание СПО УПИ режима контроля ГСЧ///////////////////////////////
	/*
	if(ZAPIS_AB_TPO(6, 21, QVariantList() << 0x0C00 << 0 << 0 << 0x0C00 << 0 << 0) != SUCCESS)
		LOG_AND_RETURN("Ошибка выдачи команды СПО УПИ.", LOGIC_ERROR);
	if(CHTENIE_AB_TPO(6, 17, 6) != SUCCESS)
		LOG_AND_RETURN("Ошибка чтения векторов состояния.", LOGIC_ERROR);
	QVariantList tmp_list = QueryMKOBuf();
	if ((tmp_list[2].toInt() != 0x8142) || (tmp_list[3].toInt() != 0x8342) || (tmp_list[4].toInt() != 0x8542) || (tmp_list[5].toInt() != 0x8742))
		LOG_AND_RETURN(QString("Ошибка состояния ВЧМ при приеме правильного задания. 0x%1 0x%2 0x%3 0x%4").arg(tmp_list[2].toInt(), 4, 16, QChar('0')).arg(tmp_list[3].toInt(), 4, 16, QChar('0')).arg(tmp_list[4].toInt(), 4, 16, QChar('0')).arg(tmp_list[5].toInt(), 4, 16, QChar('0')), LOGIC_ERROR);

	if(VYDAT_TPO_SP("КВЧМ(ПП)-06", QVariantList()) != SUCCESS)
		LOG_AND_RETURN("Ошибка выдачи команды сброса признаков состояния.", LOGIC_ERROR);

	if(CHTENIE_AB_TPO(6, 17, 6) != SUCCESS)
		LOG_AND_RETURN("Ошибка чтения векторов состояния.", LOGIC_ERROR);
	tmp_list = QueryMKOBuf();
	if ((tmp_list[2].toInt() != 0x8100) || (tmp_list[3].toInt() != 0x8300) || (tmp_list[4].toInt() != 0x8500) || (tmp_list[5].toInt() != 0x8700))
		LOG_AND_RETURN(QString("Ошибка состояния ВЧМ после сброса признаков. 0x%1 0x%2 0x%3 0x%4").arg(tmp_list[2].toInt(), 4, 16, QChar('0')).arg(tmp_list[3].toInt(), 4, 16, QChar('0')).arg(tmp_list[4].toInt(), 4, 16, QChar('0')).arg(tmp_list[5].toInt(), 4, 16, QChar('0')), LOGIC_ERROR);

	*/
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//Подключение выхода ГСЧ с канала УПИ с номером НК к модулю контроля ПУОП принятие информации и контроль принятой информации//
	GSCHModule& gsch_module = getModuleReference<GSCHModule>();
	bool gsch_res = (*gsch_module)->check_gsch(NK, TICK_COUNT*4, true, getModuleReference<KPRDModule>().get_mode());
	toProtocol(QString("Подключен выход %1 канала ГСЧ").arg(NK));
	if(!gsch_res)
		LOG_AND_RETURN("Статистический контроль ГСЧ НЕ НОРМА", LOGIC_ERROR);
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////Снятие блокировку каналов ГСЧ///////////////////////////////////
	if(VYDAT_TPO_SP("БЛКГСЧ1-06",QVariantList() << QVariant(QVariantList() << 0 << 0 ) ) != SUCCESS)
		throw std::logic_error("Ошибка отмены блокировки");

	toProtocol("Разблокировка каналов ГСЧ НОРМА");

	return res;
}
int MApplication::KONTROL_NALICHIYA_GSCH_impl(int NALICHIE, int NK, QVariantList K1)
{
	int res = SUCCESS;
//////////////////////////////////////Контроль включения УПИ//////////////////////////////////////
	QVariantList ok_list;

	ok_list << QVariant(QVariantList() << 465 << 0)
		<< QVariant(QVariantList() << 473 << 0)
		<< QVariant(QVariantList() << 481 << 0)
		<< QVariant(QVariantList() << 489 << 0);

	if(KONTROL_OK(ok_list) != SUCCESS)
		throw std::logic_error("УПИ 14Р733 выключено или неисправно. НЕ НОРМА");

	ok_list.clear();

	ok_list << QVariant(QVariantList() << 534 << 1) 
		<< QVariant(QVariantList() << 550 << 1)
		<< QVariant(QVariantList() << 566 << 1)
		<< QVariant(QVariantList() << 582 << 1);

	if(KONTROL_OK(ok_list) != SUCCESS)
		throw std::logic_error("Не установлен режим РБК в УПИ 14Р733. НЕ НОРМА");
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////Блокировка заданных каналов ГСЧ/////////////////////////////////
	int _word = 0; //слово данных СДблкгсч
	QString channels_str = "";//Список блокируемых каналов
	foreach(QVariant val, K1)
	{
		_word += 1 << (val.toInt()-1);
		channels_str += val.toString() + ",";
	}
	channels_str.chop(1);
	_word = _word << 4;

	if(VYDAT_TPO_SP("БЛКГСЧ1-06", QVariantList() << QVariant(QVariantList() << 0 << (_word + (_word << 8) ) ) ) != SUCCESS)
		LOG_AND_RETURN("Ошибка выдачи команды блокировки ГСЧ.", LOGIC_ERROR);

	toProtocol(QString("Каналы ГСЧ %1 заблокированы").arg(channels_str));
	//////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////Задание СПО УПИ режима контроля ГСЧ///////////////////////////////
	/*
	if(ZAPIS_AB_TPO(6, 21, QVariantList() << 0x0C00 << 0 << 0 << 0x0C00 << 0 << 0) != SUCCESS)
		LOG_AND_RETURN("Ошибка выдачи команды СПО УПИ.", LOGIC_ERROR);
	if(CHTENIE_AB_TPO(6, 17, 6) != SUCCESS)
		LOG_AND_RETURN("Ошибка чтения векторов состояния.", LOGIC_ERROR);
	QVariantList tmp_list = QueryMKOBuf();
	if ((tmp_list[2].toInt() != 0x8142) || (tmp_list[3].toInt() != 0x8342) || (tmp_list[4].toInt() != 0x8542) || (tmp_list[5].toInt() != 0x8742))
		LOG_AND_RETURN(QString("Ошибка состояния ВЧМ при приеме правильного задания. 0x%1 0x%2 0x%3 0x%4").arg(tmp_list[2].toInt(), 4, 16, QChar('0')).arg(tmp_list[3].toInt(), 4, 16, QChar('0')).arg(tmp_list[4].toInt(), 4, 16, QChar('0')).arg(tmp_list[5].toInt(), 4, 16, QChar('0')), LOGIC_ERROR);

	if(VYDAT_TPO_SP("КВЧМ(ПП)-06", QVariantList()) != SUCCESS)
		LOG_AND_RETURN("Ошибка выдачи команды сброса признаков состояния.", LOGIC_ERROR);

	if(CHTENIE_AB_TPO(6, 17, 6) != SUCCESS)
		LOG_AND_RETURN("Ошибка чтения векторов состояния.", LOGIC_ERROR);
	tmp_list = QueryMKOBuf();
	if ((tmp_list[2].toInt() != 0x8100) || (tmp_list[3].toInt() != 0x8300) || (tmp_list[4].toInt() != 0x8500) || (tmp_list[5].toInt() != 0x8700))
		LOG_AND_RETURN(QString("Ошибка состояния ВЧМ после сброса признаков. 0x%1 0x%2 0x%3 0x%4").arg(tmp_list[2].toInt(), 4, 16, QChar('0')).arg(tmp_list[3].toInt(), 4, 16, QChar('0')).arg(tmp_list[4].toInt(), 4, 16, QChar('0')).arg(tmp_list[5].toInt(), 4, 16, QChar('0')), LOGIC_ERROR);

	*/
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//Подключение выхода ГСЧ с канала УПИ с номером НК к модулю контроля ПУОП принятие информации и контроль принятой информации//
	GSCHModule& gsch_module = getModuleReference<GSCHModule>();
	QString tmp_str = "";
	foreach(QVariant tmp_val, K1)
		tmp_str += tmp_val.toString() + ",";
	tmp_str.chop(1);
	toProtocol(QString("Контроль наличия ГСЧ на выходе %1 при заблокированных %2").arg(NK).arg(tmp_str));
	bool high_lvl = (*gsch_module)->check_gsch(NK, 1000, false, getModuleReference<KPRDModule>().get_mode());
	toProtocol (QString("ГСЧ %1").arg(high_lvl ? "обнаружен" : "не обнаружен"));
	if((high_lvl && !NALICHIE) || (!high_lvl && NALICHIE))
		res = LOGIC_ERROR; 
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////Снятие блокировку каналов ГСЧ///////////////////////////////////
	if(VYDAT_TPO_SP("БЛКГСЧ1-06",QVariantList() << QVariant(QVariantList() << 0 << 0 ) ) != SUCCESS)
		throw std::logic_error("Ошибка отмены блокировки");

	toProtocol("Разблокировка каналов ГСЧ НОРМА");

	return res;
}

int MApplication::KONTROL_TERMODATCHIKOV_impl(int STD_NIZH, int STD_VERX, QVariantList& STD_VYX)
{
	bool res = true;
	STD_VYX.clear();
	MT8K4LModuleDevice* mt8_handler = getModuleReference<STUFFModule>().getMT8K4L("Термодатчики БСДК");
	ViReal64* tmp_data = mt8_handler->GetData();
	for (int i = 0; i<6; ++i)
	{
		double tmp_res = tmp_data[i];
		STD_VYX << tmp_res;
		if ((STD_NIZH > tmp_res)||(tmp_res > STD_VERX))
		{
			toProtocol(QString("Сопротивление термодатчика %1 не норма (%2 Ом)").arg(i+1).arg(tmp_res));
			res = false;
		}
	}
	delete[] tmp_data;
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_TD_BSDK_impl(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX)
{
	bool res = true;
	STD_VYX.clear();
	MT8K4LModuleDevice* mt8_handler = getModuleReference<STUFFModule>().getMT8K4L("Термодатчики БСДК");
	ViReal64* tmp_data = mt8_handler->GetData();
	for (int i = 0; i<3; ++i)
	{
		double tmp_res = tmp_data[i];
		STD_VYX << tmp_res;
		if ((STD_NIZH > tmp_res)||(tmp_res > STD_VERX))
		{
			toProtocol(QString("Сопротивление термодатчика %1 не норма (%2 Ом)").arg(i+1).arg(tmp_res));
			res = false;
		}
	}
	delete[] tmp_data;
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_TD_UKP_impl(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX)
{
	bool res = true;
	STD_VYX.clear();
	MT8K4LModuleDevice* mt8_handler = getModuleReference<STUFFModule>().getMT8K4L("Термодатчики УКП");
	ViReal64* tmp_data = mt8_handler->GetData();
	for (int i = 0; i<8; ++i)
	{
		double tmp_res = tmp_data[i];
		STD_VYX << tmp_res;
		if ((STD_NIZH > tmp_res)||(tmp_res > STD_VERX))
		{
			toProtocol(QString("Сопротивление термодатчика %1 не норма (%2 Ом)").arg(i+1).arg(tmp_res));
			res = false;
		}
	}

	mt8_handler = getModuleReference<STUFFModule>().getMT8K4L("Термодатчики БСДК");
	tmp_data = mt8_handler->GetData();

	double tmp_res = tmp_data[3];
	STD_VYX << tmp_res;
	if ((STD_NIZH > tmp_res)||(tmp_res > STD_VERX))
	{
		toProtocol(QString("Сопротивление термодатчика %1 не норма (%2 Ом)").arg(9).arg(tmp_res));
		res = false;
	}

	delete[] tmp_data;
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_NAGREVATELEJ_impl(int SNAG_NIZH, int SNAG_VERX, QVariantList& SNAG_VYX)
{
	bool res = true;
	SNAG_VYX.clear();
	MT8K4LModuleDevice* mt8_handler = getModuleReference<STUFFModule>().getMT8K4L("Нагреватели");
	ViReal64* tmp_data = mt8_handler->GetData();
	for (int i = 0; i<2; ++i)
	{
		double tmp_res = tmp_data[i];
		SNAG_VYX << tmp_res;
		if ((SNAG_NIZH > tmp_res)||(tmp_res > SNAG_VERX))
		{
			toProtocol(QString("Сопротивление нагревателя %1 не норма (%2 Ом)").arg(i+1).arg(tmp_res));
			res = false;
		}
	}
	delete[] tmp_data;
	return res ? SUCCESS : LOGIC_ERROR;
}


int MApplication::REZHIM_ZAPROS6_impl(int N) 
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_OK_impl(QVariantList NOM1_ZNACH1)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();
	for (int i = 0; i < NOM1_ZNACH1.length(); ++i)
	{
		QVariantList tmp = NOM1_ZNACH1.at(i).toList();
		int okID = tmp.at(0).toInt();
		int okNewVal = tmp.at(1).toInt();
		const OKDesc* descr = OKController().getDescByNom(okID);

		int word_num = 32*(descr->get<4>()-1)+descr->get<5>();

		/*
		int okOldVal = 0;
		mon->getOKRawWord(okOldVal, okID);
		*/

		OKDATA data = descr->get<3>();

		std::bitset<16> okMaskSet(0);
		std::bitset<16> okMaskUnset(0xFFFF);
		// у однобитового ОКа начало и конец совпадают по номеру бита -> добавляем 1
		for (int i=data.bits.first; i<data.bits.second + 1; ++i)
		{
			okMaskUnset.reset(i);
			if ( (okNewVal & (i-data.bits.first)) != 0)
				okMaskSet.set(i);
		}

		UN_M_impl("М4", word_num, okMaskUnset.to_ulong());
		UE_M_impl("М4", word_num, okMaskSet.to_ulong());

		/*
		std::bitset<16> okMask(0xFFFF);
		// у однобитового ОКа начало и конец совпадают по номеру бита -> добавляем 1
		for (int i=data.bits.first; i<data.bits.second + 1; ++i)
		{
			okMask.reset(i);
		}
		okOldVal &= okMask.to_ulong();
		okOldVal += (okNewVal << data.bits.first);
		ZAP_M_impl("М4", word_num, QVariantList() << okOldVal);
		*/
	}

	return SUCCESS;
}

//////////////////////////////////////////////////////////////////////////

int MApplication::KONTROL_OK_MKO_impl(QString BV, QVariantList NOM1_ZNACH1)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	QVariantList ret, okIds;

	std::transform(NOM1_ZNACH1.constBegin(), NOM1_ZNACH1.constEnd(), std::back_inserter(okIds),
		[](const QVariant& okPair)
		{
			return okPair.toList().at(0);
		}
		);

	double rawSeconds = get_bv_seconds_double(BV);

	mon->getOKs_MKO(ret, okIds, rawSeconds);

	if (ret.length() != NOM1_ZNACH1.length())
	{
		LOG_AND_RETURN(QString("Ошибка получения массива ОК от монитора! Ожидалось %1 элементов, получено %2").arg(NOM1_ZNACH1.length()).arg(ret.length()), LOGIC_ERROR);
	}

	bool ok = true;
	for (int i = 0; i < NOM1_ZNACH1.length(); ++i)
	{
		QVariantList tmp = NOM1_ZNACH1.at(i).toList();
		int okID = tmp.at(0).toInt();
		int okRefVal = tmp.at(1).toInt();

		QVariant mkoVal = ret.at(i);

		if (!mkoVal.isValid())
		{
			ok = false;
			toProtocol(QString("Ошибка получения ОК #%1: чтение не зафиксировано").arg(okID));
			continue;
		}
		
		int okRealVal = mkoVal.toInt();
		if (okRealVal != okRefVal)
		{
			ok = false;
			toProtocol(QString("Несравнение ОК #%1: эталон = 0x%2, значение = 0x%3")\
				.arg(okID).arg(okRefVal, 0, 16).arg(okRealVal, 0, 16));
		}
	}

	return ok ? SUCCESS : LOGIC_ERROR;
}

int MApplication::CHTENIE_OK_MKO_impl(QString BV, QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	double rawSeconds = get_bv_seconds_double(BV);

	mon->getOKs_MKO(IMYA_MASSIVA, NOMER1, rawSeconds);

	if (IMYA_MASSIVA.length() != NOMER1.length())
	{
		LOG_AND_RETURN(QString("Ошибка получения массива ОК от монитора! Ожидалось %1 элементов, получено %2").arg(NOMER1.length()).arg(IMYA_MASSIVA.length()), LOGIC_ERROR);
	}

	return SUCCESS;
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
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList data;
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
	bool ok = BU_Data::ArrayDescriptionsHolder::CheckArray(arrId, data, refValues, strvals);
	if (!ok)
	{
		toProtocol(strvals);
		return false;
	}

	return true;
}

int MApplication::KONTROL_MASSIVA_MKO_impl(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int arrID = M.remove(0, 1).toInt();	 // отрезаем букву М

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList arrData;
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

int MApplication::KONTROL_MASSIVA_UFK_impl(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int arrID = M.remove(0, 1).toInt();	 // отрезаем букву М

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList arrData;
	mon->getMArray_MBK04(arrData, arrID, rawSeconds);

	return KONTROL_MASSIVA(NOM1_ZNACH1, arrData, M + " УФК") ? SUCCESS : LOGIC_ERROR;
}

int MApplication::SRAVNIT_MASSIV_MKO_UFK_impl(QString BV, QString M, QVariantList NOM1_ZNACH1)
{
	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	int arrID = M.remove(0, 1).toInt();	 // отрезаем букву М

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList mkoData, ufkData;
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

//////////////////////////////////////////////////////////////////////////

QVariantList MApplication::GetValues(QString BV, QString M, bool isMBK04, bool makeFormatted)
{
	M.replace(QChar('М'), QChar('M')); // кириллицу на латиницу
	
	BU_Data::DataArrayId arrId = BU_Data::NameResolver::GetId(M);

	OMNIBUSModule& omni = getModuleReference<OMNIBUSModule>();
	commonLib::MonAppl* mon = omni.get_Monitor();

	double rawSeconds = get_bv_seconds_double(BV);

	QVariantList data;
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
