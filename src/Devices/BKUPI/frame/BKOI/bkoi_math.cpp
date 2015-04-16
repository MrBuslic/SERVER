#ifndef BKOI_MATH_HPP
#define BKOI_MATH_HPP
#include <numeric>
#include <qbytearray.h>
#include <qstring.h>
#include <qlist.h>
#include <math.h>
#include "bkoi_math.h"
#include <qfile.h>


bool BKOIMath::extinguishCalc(const QVector<quint16>* S, 
								 const QByteArray& M, 
								 const QByteArray& G,
								 QVector<quint16>& R, 
								 quint32& count_mark, 
								 QString& msg) const
{
	quint32 Res = 0;
	quint32 s_size = S->size();
	if( (s_size != M.size()) || (s_size != G.size()) )
	{
		msg = QString("Проверка ШПК БАО и тракта передачи информации по \"гасящему\" с ошибками: " \
					  "размеры массивов входных данных не совпадают");
		return false;
	}
	R.clear();
	R.resize(s_size);
	std::fill(R.begin(), R.end(), 0);
	//кол-во маркированных элементов
	count_mark = std::count(M.begin(), M.end(), 1);
	auto r_itr(R.begin());
	auto s_itr(S->begin());
	for(auto m_itr(M.begin()), g_itr(G.begin()); 
		m_itr != M.end();  ++m_itr, ++s_itr, ++g_itr, ++r_itr)
	{
		if((*m_itr == 0) && (*g_itr == 1) && (*s_itr > 0))
		{
			*r_itr = 1;
			++Res;
		}
	}
	QString tmp_str = (Res == 0) ? "НОРМА" : QString("НЕ НОРМА (кол-во ошибок: %1)").arg(Res);
	msg = QString("Проверка ШПК БАО и тракта передачи информации по \"гасящему\" %1").arg(tmp_str);
	msg += QString("\nКоличество маркированных элементов %1").arg(count_mark);
	return (Res == 0);
}

void BKOIMath::minMaskCalc(const QByteArray& w_vect, QByteArray& Mask) const
{
	auto mask_itr(Mask.begin());
	for(auto m_itr(w_vect.begin()); mask_itr != Mask.end(); ++mask_itr, ++m_itr)
	{
		if((*m_itr) == 1)
			*mask_itr = 1;
	}
}

void BKOIMath::averageMatrixCalc(const QList<QVector<quint16>* >& S_list, QVector<double>& D) const
{
	quint32 n = S_list.size();
	int count = S_list.front()->size();
	D.resize(count);
	std::fill(D.begin(), D.end(), 0.0);
			
	foreach(const QVector<quint16>* w_vect, S_list)
	{
		std::transform(D.begin(), D.end(), w_vect->begin(), D.begin(),
						[n](double& val1, const quint16& val2){return val1 + double(val2) / n;}
						);
	}
}

double BKOIMath::implParamFramesCalc(const QList<QVector<quint16>* >& S_list, const QByteArray& Mask, 
	BKOICalcData& retData, const quint32 count_work, bool modulator_on) const
{
	QVector<double> M_s_vect, sigma_s_vect;
	double M_S = 0.0, sigma_S = 0.0;
	//Пункт 5
	foreach(const QVector<quint16>* w_vect, S_list)
	{
		double tmp_M = 0.0, tmp_sigma = 0.0;
		sigmaMCalc(w_vect, Mask, count_work, tmp_M, tmp_sigma);

		M_s_vect.push_back(tmp_M);
		sigma_s_vect.push_back(tmp_sigma);

		M_S += tmp_M;
		sigma_S += tmp_sigma * tmp_sigma;
	}
	int s_size = S_list.size();
	M_S /= s_size;
	sigma_S = std::sqrt(sigma_S/s_size);

	if(modulator_on)
	{
		retData.M1_s_vect = M_s_vect;
		retData.sigma1_s_vect = sigma_s_vect;
		retData.M1_s = M_S;
		retData.sigma1_s = sigma_S;
	}
	else
	{
		retData.M2_s_vect = M_s_vect;
		retData.sigma2_s_vect = sigma_s_vect;
		retData.M2_s = M_S;
		retData.sigma2_s = sigma_S;
	}

	double P = m * sigma_S;

	double A = 0.0;
	foreach(const QVector<quint16>* w_vect, S_list)
	{
		quint32 N = 0.0;
		double Z = 0.0;
		auto mask_itr(Mask.begin());
		for(auto itr(w_vect->begin()), end(w_vect->end()); itr != end; ++itr, ++mask_itr)
		{
			double tmp = (*itr) -  M_S;
			bool tmp_delta = ((tmp > P) && !(*mask_itr));
			
			if(tmp_delta)
			{
				++N;
				Z += tmp;
			}
		}
		if(N > 0)
			A += double(Z / N);
	}

	A /= s_size;

	return A;
}

double BKOIMath::dropParamFramesCalc(const QList<QVector<quint16>* >& S_list, const QByteArray& Mask, 
	const quint32 count_work) const
{
	double K = 0.0;
	foreach(const QVector<quint16>* w_vect, S_list)
	{
		int i = 0;
		double X = 0.0;
		auto mask_itr(Mask.begin());
		for(auto itr(w_vect->begin()), end(w_vect->end()); itr != end; ++itr, ++mask_itr)
		{
			auto cur_val = *itr;

			if(++i == word_in_str)
			{
				i = 0;
				continue;
			}
			X += std::abs(cur_val - *(itr + 1)) * (1 - *mask_itr );
		}
		if(count_work > 0)
			K += X/count_work;
	}
	if(S_list.size() > 0)
		K /= S_list.size();

	return K;
}

void BKOIMath::dropMaskCalc(const QByteArray& Mask, QByteArray& MaskK) const
{
	MaskK.resize(Mask.size());
	std::fill(MaskK.begin(), MaskK.end(), 1);

	int i = 0;
	auto mask_itr(Mask.begin()), mask_end(Mask.end());
	for(auto itr(MaskK.begin()), end(MaskK.end()); 
		mask_itr != mask_end; ++itr, ++mask_itr)
	{
		quint8 cur_val = *mask_itr;
		if(++i == word_in_str)
		{
			i = 0;
			continue;
		}
		*itr = 1 - (1 - cur_val) * (1 - *(mask_itr + 1));
	}
}

void BKOIMath::implDeterminateVals(const QList<QVector<quint16>* >& S1_list, const QByteArray& Mask, 
		BKOICalcData& retData) const
{
	QVector<double> D1;
	averageMatrixCalc(S1_list, D1);

	retData.count_work = std::count(Mask.begin(), Mask.end(), 0);
	
	double M1_d = 0.0, sigma1_d = 0.0;
	sigmaMCalc(&D1, Mask, retData.count_work, M1_d, sigma1_d);
	
	D1.clear();

	retData.M1_d= M1_d;
	retData.sigma1_d= sigma1_d;
}

void BKOIMath::calcMask(const QByteArray& ba, QByteArray& Mask)
{
	if(Mask.isEmpty())
		Mask = ba;
	else
	{
		if(Mask.size() < ba.size())
			Mask.resize(ba.size());
		
		auto mask_itr(Mask.begin());
		for(auto itr(ba.begin()), end(ba.end()); itr != end; ++itr, ++mask_itr)
		{
			if(*itr)
				*mask_itr = 1;
		}
	}
}

bool BKOIMath::expectedValueSKO(const QList<QVector<quint16>* >& S_list, 
								const QList<QVector<quint16>* >& S2_list, 
								const double& delta_M2, const double& delta_sigma2,
								const QByteArray& def_mask, QString& msg) const
{
	//формирование единой маски
	QByteArray Mask;
	if(!def_mask.isEmpty())
		Mask = def_mask;
	else
	{
		Mask.resize(frame_size / 2);
		std::fill(Mask.begin(), Mask.end(), 0);
	}

	//формирование единой маски перепада
	QByteArray MaskK;
	dropMaskCalc(Mask, MaskK);
	int count_work = std::count(MaskK.begin(), MaskK.end(), 0);//т.к. (1- MaskK), то считаем нули
	if(count_work <= 1)
	{
		msg = "Количество рабочих отсчетов меньше или равно 1";
		return false;
	}

	//Вычисление СКО и МО детерминированной составляющей суммарной помехи
	BKOICalcData s1_ret_data;
	implDeterminateVals(S_list, Mask, s1_ret_data);
	double M1_d =  s1_ret_data.M1_d;
	double sigma1_d =  s1_ret_data.sigma1_d;
	BKOICalcData s2_ret_data;
	implDeterminateVals(S2_list, Mask, s2_ret_data);
	double M2_d =  s2_ret_data.M1_d;
	double sigma2_d =  s2_ret_data.sigma1_d;

	bool res = ((M2_d - delta_M2) <= M1_d <= (M2_d + delta_M2));
	res &= ((sigma2_d - delta_sigma2) <= sigma1_d <= (sigma2_d + delta_sigma2));

	msg += "\nОбщие данные";
	msg +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(count_work);
	msg +=  QString("\nМО и СКО детерминированные для серии кадров: \nМО = %1;\tСКО = %2")
			.arg(M1_d, 12, 'f').arg(sigma1_d, 12, 'f');

	msg +=  QString("\nМО и СКО детерминированные для серии эталонов: \nМО = %1;\tСКО = %2")
			.arg(M2_d, 12, 'f').arg(sigma2_d, 12, 'f');

	return res;
}

QStringList BKOIMath::implCalc(	const QList<QVector<quint16>* >& S_list, 
								const QList<QVector<quint16>* >& S2_list, 
								const QByteArray& def_mask, 
								BKOICalcData& retData) const
{
	//формирование единой маски
	QByteArray Mask;
	if(!def_mask.isEmpty())
		Mask = def_mask;
	else
	{
		Mask.resize(frame_size / 2);
		std::fill(Mask.begin(), Mask.end(), 0);
	}

	//формирование единой маски перепада
	QByteArray MaskK;
	dropMaskCalc(Mask, MaskK);
	retData.count_k_work = std::count(MaskK.begin(), MaskK.end(), 0);//т.к. (1- MaskK), то считаем нули
	//Вычисление СКО и МО детерминированной составляющей суммарной помехи
	implDeterminateVals(S_list.empty() ? S2_list : S_list, Mask, retData);
	//вычисление амплитудного параметра для серии кадров с открытым модулятором
	retData.A1 = implParamFramesCalc(S_list, Mask, retData, retData.count_work, true);
	//вычисление параметра перепада для серии кадров с открытым модулятором
	retData.K1 = dropParamFramesCalc(S_list, MaskK, retData.count_k_work);


	//вычисление амплитудного параметра для серии кадров с открытым модулятором
	retData.A2 = implParamFramesCalc(S2_list, Mask, retData, retData.count_work, false);
	//вычисление параметра перепада для серии кадров с открытым модулятором
	retData.K2 = dropParamFramesCalc(S2_list, MaskK, retData.count_k_work);

	Mask.clear();
	MaskK.clear();

	QString all_data_str = "";

	bool res_A = ( retData.A1 - (delta / 100 * retData.A1) ) > retData.A2;
	all_data_str += QString("Канал БАО и тракт передачи информации по А %1\n")
				.arg(res_A ? "НОРМА" : "НЕ НОРМА");

	bool res_K = ( retData.K1 - (delta / 100 * retData.K1) ) > retData.K2;
	all_data_str += QString("Канал БАО и тракт передачи информации по K %1\n")
				.arg(res_K ? "НОРМА" : "НЕ НОРМА");

	retData.F = (res_A && res_K);

	all_data_str += QString("Канал БАО и тракт передачи информации %1")
						.arg(retData.F ? "НОРМА" : "НЕ НОРМА");
	
	all_data_str += "\nОбщие данные";
	all_data_str +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(retData.count_work);
	all_data_str +=  QString("\nКол-во РО для аналога параметра сохранности разрешающей способности: %1")
				.arg(retData.count_k_work);
	all_data_str +=  QString("\nМО и СКО детерминированные: \nМО = %1;\tСКО = %2")
			.arg(retData.M1_d, 12, 'f').arg(retData.sigma1_d, 12, 'f');


	QString s1_data_str = sArrayDataToStr(retData, true);
	QString s2_data_str = sArrayDataToStr(retData, false);

	return QStringList() << all_data_str << s1_data_str << s2_data_str;
}

QString BKOIMath::sArrayDataToStr(BKOICalcData bkoi_data, bool modulator_on) const
{
	QVector<double> m_vect = modulator_on ? bkoi_data.M1_s_vect 
											: bkoi_data.M2_s_vect;

	QVector<double> sigma_vect = modulator_on ? bkoi_data.sigma1_s_vect 
												: bkoi_data.sigma2_s_vect;

	double M_s = modulator_on ? bkoi_data.M1_s : bkoi_data.M2_s;
	double sigma_s = modulator_on ? bkoi_data.sigma1_s : bkoi_data.sigma2_s;
	double A = modulator_on ? bkoi_data.A1 : bkoi_data.A2;
	double K = modulator_on ? bkoi_data.K1 : bkoi_data.K2;
	int A_K_ind = modulator_on ? 1 : 2;

	QString s_data_str = QString("Данные по кадрам с %1 модулятором")
							.arg(modulator_on ? "открытым" : "закрытым");

	s_data_str += QString("\nКоличество кадров: %1").arg(m_vect.size());
	s_data_str += QString("\nСреднее МО и СКО по кадрам:\nМО = %1;\tСКО = %2")
					.arg(M_s, 12, 'f').arg(sigma_s, 12, 'f');
	s_data_str += "\n----------------------------------------------------";
	s_data_str += "\nМО и СКО по кадрам:";
	for(int i = 0; i < m_vect.size(); ++i)
		s_data_str += QString("\n%1й кадр. МО = %2;\tСКО = %3;")
						.arg(i + 1).arg(m_vect[i], 12, 'f').arg(sigma_vect[i], 12, 'f');
	s_data_str += "\n----------------------------------------------------";
	s_data_str += QString("\nА%1 = %2;\tK%1 = %3").arg(A_K_ind).arg(A, 12, 'f').arg(K, 12, 'f');
	s_data_str += "\n----------------------------------------------------";
	return s_data_str;

}


#endif

