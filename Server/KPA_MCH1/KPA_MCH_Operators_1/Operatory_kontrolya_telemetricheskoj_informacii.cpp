#include "application.h"
#pragma warning (push, 0)
#include "OKReader.h"
#include <boost/assign/list_of.hpp>
#include <numeric>
#pragma warning (pop)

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
			groups[desc->get<0>()][desc->get<1>()].first = (std::max)(groups[desc->get<0>()][desc->get<1>()].first, desc->get<2>());
			oks.push_back(desc);
		}
	}
	void GetOKData(MApplication* mapp)
	{
		//Получаем данные для всех групп ОК
		ADR_DESC::const_iterator adrs = groups.constBegin();
		for(; adrs != groups.constEnd(); ++adrs)
		{
			SUBADR_DESC::const_iterator sadrs = (*adrs).constBegin();
			for(; sadrs != (*adrs).constEnd(); ++sadrs)
			{
				//Сформировать команду для чтения заданного ОК
				if(mapp->CHTENIE_AB(adrs.key(), sadrs.key(), sadrs.value().first))
					throw std::exception("Ошибка чтения ОК");

				//Дождаться прихода ответа
				groups[adrs.key()][sadrs.key()].second = mapp->QueryMKOBuf();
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
			// Отключено для корректной проверки ОКов АОСа
			/*if(val == 0xFFFF)
				throw std::exception(QString("Устройство с адресом %1 выключено").arg(oks[i]->get<0>()).toLocal8Bit());*/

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
				msg += QString("Ошибка сравнения ОКК. Адрес %1 подадрес %2. Ожидалось %3, получено %4\r\n").	arg(oks[i]->get<0>()).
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


	throw std::exception(QString("Несравнение ОК. Ожидался массив [%1], принят [%2]").arg(etalon).arg(keys).toLocal8Bit());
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

//QVariantList MApplication::getOKKData(const QVariantList& NOMER1)
//{
//	OMNIBUSModule& omnibus_handler = getModuleReference<OMNIBUSModule>();
//
//	OKFormer frm;
//	//Проверка на допустимость номеров ОК
//	OKController::checkOKNumsValid(NOMER1);
//	//Передача ТПО номеров ОК
//	omnibus_handler.send_directive("READ_OK", QList<QVariant>() << NOMER1);
//			
//	return (*omnibus_handler)->Data_Received();
//}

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

int MApplication::KONTROL_OK(QVariantList NOM1_ZNACH1)//+
{
	int res = SUCCESS;

	res = KONTROL(NOM1_ZNACH1, &MApplication::FormKeyVal, &MApplication::CHTENIE_OK, &CheckLists);

	return res;
}

int MApplication::CHTENIE_OK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)//+
{
	/* IMYA_MASSIVA - имя массива для записи значений ОК
	 * NOMER1 - условные номера ОК для чтения
	 */
	int res = 0;

	OKFormer frm;

	frm.FormGroupQuery(NOMER1);
	frm.GetOKData(this);
	frm.FormResultVector(&IMYA_MASSIVA);

	return res;
}

int MApplication::KONTROL_OKK(QVariantList NOM1_ZNACH1)//+
{
	int res = 0;

	QVariantList keys;
	QVariantList vals;

	FormKeyVal(NOM1_ZNACH1, &keys, &vals);

	OKFormer frm;
	frm.FormGroupQuery(keys);
	frm.GetOKData(this);

	if(!frm.checkOKK(vals))
		res = LOGIC_ERROR;

	return res;
}

int MApplication::CHTENIE_OKK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1)
{
	int res = 0;

	OKFormer frm;

	frm.FormGroupQuery(NOMER1);
	frm.GetOKData(this);
	
	frm.FormOKK(IMYA_MASSIVA);

	return res;
}

int MApplication::KONTROL_TEMP(QVariantList DATCHIK1_MIN1_MAKS1)
{
	bool argument_error = false;
	for(int i=0; i<DATCHIK1_MIN1_MAKS1.size(); i++)
	{
		if(!ibkupi_.get_temp_sens_sd_list().contains(DATCHIK1_MIN1_MAKS1[i].toList()[0].toString()))
		{
			toProtocol(QString("Недопустимое значение аргумента ДАТЧИК"));
			argument_error = true;
		}
	}
	if(argument_error)
		return ARGUMENT_ERROR;
	
	// Составляем список датчиков
	QStringList sensors;
	for(int i=0; i<DATCHIK1_MIN1_MAKS1.size(); i++)
		sensors.append(DATCHIK1_MIN1_MAKS1[i].toList()[0].toString());
	
	if(CHTENIE_AB_TPO(12, 17, 13))
		return DRIVER_ERROR;
	
	bool value_error = false;
	for(int i=0; i<sensors.size(); i++)
	{
		quint16 temp_data = QueryMKOBuf()[ibkupi_.get_temp_sens_sd_list().value(sensors[i]) -1].toUInt();
		temp_data = (ibkupi_.get_temp_sens_byte_list().value(sensors[i]) == 1) ? ((temp_data & 0xFF00) >> 8) : (temp_data & 0x00FF);
		
		double temperature = processTemperatureData(temp_data);
		
		if(temperature >= 1000 && temperature <= 1002)
		{
			toProtocol(QString("%1: %2 - НЕ НОРМА").arg(sensors[i]).arg(temperature == 1000 ? QString("Обрыв цепи питания") : 
																										(temperature == 1001 ? QString("Обрыв цепи измерения") :
																										QString("Показания датчика выходят за границу допустимого диапазона"))));
			value_error = true;
		}
		else
		{
			bool check_error = (temperature <= DATCHIK1_MIN1_MAKS1[i].toList()[1].toList()[0].toDouble() ||
								 temperature >= DATCHIK1_MIN1_MAKS1[i].toList()[1].toList()[1].toDouble());
			
			toProtocol(QString("Температура %1: %2 C%3 - %4").arg(sensors[i]).arg(temperature, 0, 'f', 2).arg((char) 176).arg(check_error ? QString("НЕ НОРМА") : QString("НОРМА")));		
			value_error |= check_error;
		}
	}
	if(value_error)
		return DRIVER_ERROR;
	else
		return SUCCESS;
}

int MApplication::CHTENIE_TEMP(QVariantList& IMYA_MASSIVA, QVariantList DATCHIK1)
{
	IMYA_MASSIVA.clear();

	bool argument_error = false;
	for(int i=0; i<DATCHIK1.size(); i++)
	{
		if(!ibkupi_.get_temp_sens_sd_list().contains(DATCHIK1[i].toString()))
		{
			toProtocol("Недопустимое значение аргумента ДАТЧИК");
			argument_error = true;
		}
	}
	if(argument_error)
		return ARGUMENT_ERROR;
	
	// Составляем список датчиков
	QStringList sensors;
	for(int i=0; i<DATCHIK1.size(); i++)
		sensors.append(DATCHIK1[i].toString());
	
	if(CHTENIE_AB_TPO(12, 17, 13))
		return DRIVER_ERROR;
	
	for(int i=0; i<sensors.size(); i++)
	{
		quint16 temp_data = QueryMKOBuf()[ibkupi_.get_temp_sens_sd_list().value(sensors[i]) -1].toUInt();
		temp_data = ibkupi_.get_temp_sens_byte_list().value(sensors[i]) == 1 ? ((temp_data & 0xFF00) >> 8) : (temp_data & 0x00FF);
		
		double temperature = processTemperatureData(temp_data);
	
		QString temp_string = QString::number(temperature, 'f', 2);

		IMYA_MASSIVA.append(temp_string);
	}
	
	return SUCCESS;
}

double MApplication::processTemperatureData(quint16 data)
{
	if(data == 0) // Обрыв цепи питания
		return 1000;
	else if(data >= 128 && data <= 255) // Обрыв цепи измерения
		return 1001;

	double resistance = 78 + data * 0.5;

	// Данные градуировочной характеристики датчика
	int temp_ar[23] = {-260, -256, -252, -248, -244, -240, -230, -220, -210, -200, -175, -150, -125, -100, -50, 0, 20, 50, 100, 150, 200, 250, 300};
	double res_ar[23] = {0.30, 0.43, 0.69, 1.11, 1.73, 2.54, 5.32, 8.89, 12.91, 17.16, 27.99, 38.70, 49.22, 
						59.60, 80.08, 100.10, 108.02, 119.82, 139.24, 158.37, 177.21, 195.76, 214.00};

	for(int i=0; i<22; i++)
	{
		if(resistance >= res_ar[i] && resistance <= res_ar[i+1])
		{
			double coefficient = (temp_ar[i+1] - temp_ar[i]) / (res_ar[i+1] - res_ar[i]);
			return temp_ar[i] + coefficient * (resistance - res_ar[i]);
		}
	}
	return 1002; // Ошибка
}