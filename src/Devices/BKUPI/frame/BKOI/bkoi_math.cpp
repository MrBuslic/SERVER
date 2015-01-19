#ifndef BKOI_MATH_HPP
#define BKOI_MATH_HPP
#include <numeric>
#include <qbytearray.h>
#include <qstring.h>
#include <qlist.h>
#include <math.h>
#include <qvector.h>
#include "bkoi_math.h"
#include <qfile.h>


bool BKOIMath::extinguishCalc(const QVector<quint16>& S, 
								 const QByteArray& M, 
								 const QByteArray& G,
								 QVector<quint16>& R, 
								 quint32& count_mark, 
								 QString& msg) const
{
	quint32 Res = 0;
	quint32 s_size = S.size();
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
	auto s_itr(S.begin());
	for(auto m_itr(M.begin()), g_itr(G.begin()); 
		m_itr != M.end();  ++m_itr, ++s_itr, ++g_itr, ++r_itr)
	{
		if((*m_itr == 0) && (*g_itr == 1) && (*s_itr > 0))
		{
			*r_itr = 1;
			++Res;
		}
	}

	msg = QString("Проверка ШПК БАО и тракта передачи информации по \"гасящему\" %1 пройдена " \
					"(кол-во ошибок: %2) при количестве маркированных элементов %3")
					.arg((Res == 0) ? "успешно" : "с ошибками")
					.arg(Res)
					.arg(count_mark);

	return (Res == 0);
}

bool BKOIMath::extinguishCalc(const QString& S_fname, const QString& M_fname, const QString& G_fname,
	QVector<quint16>& R, quint32& count_mark, QString& msg) const
{
	QVector<quint16> S = readFrame(frame_size, S_fname).first();
	QVector<quint16> M = readFrame(frame_size, M_fname).first();
	QVector<quint16> G = readFrame(frame_size, G_fname).first();
	quint32 Res = 0;
	quint32 s_size = S.size();
	if( (s_size != M.size()) || (s_size != G.size()) )
	{
		msg = QString("Ошибка: размеры входных кадров не совпадают: кадр канала ШПК БАО");
		return false;
	}
	R.clear();\
	R.resize(s_size);
	std::fill(R.begin(), R.end(), 0);
	//кол-во маркированных элементов
	count_mark = std::count(M.begin(), M.end(), 1);
	auto r_itr(R.begin());
	for(auto m_itr(M.begin()), g_itr(G.begin()), s_itr(S.begin()); 
		m_itr != M.end();  ++m_itr, ++s_itr, ++g_itr, ++r_itr)
	{
		if((*m_itr == 0) && (*g_itr == 1) && (*s_itr > 0))
		{
			*r_itr = 1;
			++Res;
		}
	}

	msg = QString("Проверка ШПК БАО и тракта передачи информации по \"гасящему\" %1" \
					"при количестве маркированных элементов %2")
					.arg((Res == 0) ? "выполнена" : "не выполнена")
					.arg(count_mark);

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

void BKOIMath::averageMatrixCalc(const QList<QVector<quint16> >& S_list, QVector<double>& D) const
{
	quint32 n = S_list.count();
	int count = S_list.first().count();
	D.resize(count);
	std::fill(D.begin(), D.end(), 0.0);
			
	foreach(const QVector<quint16>& w_vect, S_list)
	{
		std::transform(D.begin(), D.end(), w_vect.begin(), D.begin(),
						[n](double& val1, const quint16& val2){return val1 + double(val2) / n;}
						);
	}
}

double BKOIMath::implParamFramesCalc(const QList<QVector<quint16> >& S_list, const QByteArray& Mask, 
	BKOICalcData& retData, const quint32 count_work, bool modulator_on) const
{
	QVector<double> M_s_vect, sigma_s_vect;
	double M_S = 0.0, sigma_S = 0.0;
	//Пункт 5
	foreach(const QVector<quint16>& w_vect, S_list)
	{
		double tmp_M = 0.0, tmp_sigma = 0.0;
		sigmaMCalc(w_vect, Mask, count_work, tmp_M, tmp_sigma);

		M_s_vect.push_back(tmp_M);
		sigma_s_vect.push_back(tmp_sigma);

		M_S += tmp_M;
		sigma_S += tmp_sigma * tmp_sigma;
	}
	int s_size = S_list.count();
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
	foreach(const QVector<quint16>& w_vect, S_list)
	{
		quint32 N = 0.0;
		double Z = 0.0;
		auto mask_itr(Mask.begin());
		for(auto itr(w_vect.begin()), end(w_vect.end()); itr != end; ++itr, ++mask_itr)
		{
			double tmp = (*itr) -  M_S;
			bool tmp_delta = ((tmp > P) && !(*mask_itr));
			
			if(tmp_delta)
			{
				++N;
				Z += tmp;
			}
		}
		A += double(Z / N);
	}

	A /= s_size;

	return A;
}

double BKOIMath::dropParamFramesCalc(const QList<QVector<quint16> >& S_list, const QByteArray& Mask, 
	const quint32 count_work) const
{
	double K = 0.0;
	foreach(const QVector<quint16>& w_vect, S_list)
	{
		int i = 0;
		double X = 0.0;
		auto mask_itr(Mask.begin());
		for(auto itr(w_vect.begin()), end(w_vect.end()); itr != end; ++itr, ++mask_itr)
		{
			auto cur_val = *itr;

			if(++i == word_in_str)
			{
				i = 0;
				continue;
			}
			X += std::abs(cur_val - *(itr + 1)) * (1 - *mask_itr );
		}
		K += X/count_work;
	}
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
	/*int h = 2038, w = word_in_str;
	for (int i = 0; i < h; i++)
		for (int j = 0; j < (w-1); j++)
			MaskK[i*w+j] = 1 - (1 - Mask[i*w+j]) * (1 - Mask[i*w+j+1]); */
}

void BKOIMath::implDeterminateVals(const QList<QVector<quint16> >& S1_list, const QByteArray& Mask, 
		BKOICalcData& retData) const
{
	QVector<double> D1;
	averageMatrixCalc(S1_list, D1);

	retData.count_work = std::count(Mask.begin(), Mask.end(), 0);
	
	double M1_d = 0.0, sigma1_d = 0.0;
	sigmaMCalc(D1, Mask, retData.count_work, M1_d, sigma1_d);
	
	D1.clear();

	retData.M1_d= M1_d;
	retData.sigma1_d= sigma1_d;
}

void BKOIMath::calcMask(const QStringList& str_list, QByteArray& Mask, qint64 size) const
{
	qint64 cur_pos = 0;
	foreach(const QString& fname, str_list)
	{
		QFile f(fname);
		f.open(QIODevice::ReadOnly);
		while(cur_pos + size <= f.size())
		{
			f.seek(cur_pos);
			QByteArray tmp = f.read(size);
			auto mask_itr(Mask.begin());
			for(auto itr(tmp.begin()), end(tmp.end()); itr != end; ++itr, ++mask_itr)
			{
				quint8 val1 = *itr;
				quint8 val2 = *(++itr);
				if(val1 || val2)
					*mask_itr = 1;
			}
			cur_pos += size;
		}
		f.close();
	}
}

void BKOIMath::calcMask(const QList<QByteArray>& mask_list, QByteArray& Mask)
{

	foreach(const QByteArray& ba, mask_list)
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
}

QStringList BKOIMath::implCalc(const QList<QVector<quint16> >& S_list, const QList<QVector<quint16> >& S2_list, 
		/*const QList<QByteArray>& mask_arr, */const QByteArray& def_mask, BKOICalcData& retData) const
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
	/*auto mask_itr(Mask.begin());
	for(auto itr(mask_arr.begin()), end(mask_arr.end()); itr != end; ++itr, ++mask_itr)
	{
		quint8 val1 = *itr;
		quint8 val2 = *(++itr);
		if(val1 || val2)
			*mask_itr = 1;
	}*/

	//формирование единой маски перепада
	QByteArray MaskK;
	dropMaskCalc(Mask, MaskK);
	retData.count_k_work = std::count(MaskK.begin(), MaskK.end(), 0);//т.к. (1- MaskK), то считаем нули

	//Вычисление СКО и МО детерминированной составляющей суммарной помехи
	implDeterminateVals(S_list.isEmpty() ? S2_list : S_list, Mask, retData);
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

	bool res_A = ( retData.A1 - (diff / 100 * retData.A1) ) > retData.A2;
	all_data_str += QString("Канал БАО и тракт передачи информации по А %1\n")
				.arg(res_A ? "в норме" : "не в норме");

	bool res_K = ( retData.K1 - (diff / 100 * retData.K1) ) > retData.K2;
	all_data_str += QString("Канал БАО и тракт передачи информации по K %1\n")
				.arg(res_K ? "в норме" : "не в норме");

	retData.F = (res_A && res_K);

	all_data_str += QString("Канал БАО и тракт передачи информации")
						.arg(retData.F ? "в норме" : "не в норме");
	
	all_data_str += "Общие данные";
	all_data_str +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(retData.count_work);
	all_data_str +=  QString("\nКол-во РО для аналога параметра сохранностиразрешающей способности: %1")
				.arg(retData.count_k_work);
	all_data_str +=  QString("\nМО и СКО детерминированные: \nМО = %1;\tСКО = %2")
			.arg(retData.M1_d, 12, 'f').arg(retData.sigma1_d, 12, 'f');


	QString s1_data_str = sArrayDataToStr(retData, true);
	QString s2_data_str = sArrayDataToStr(retData, false);

	return QStringList() << all_data_str << s1_data_str << s2_data_str;
}

QStringList BKOIMath::implCalc(const QStringList& S1_f_list, const QStringList& S2_f_list, 
			const QStringList& Mask_f_list, BKOICalcData& retData) const
{
	//формирование единой маски
	QByteArray Mask;
	Mask.resize(frame_size / 2);
	std::fill(Mask.begin(), Mask.end(), 0);
	calcMask(Mask_f_list, Mask, frame_size);

	//формирование единой маски перепада
	QByteArray MaskK;
	dropMaskCalc(Mask, MaskK);
	retData.count_k_work = std::count(MaskK.begin(), MaskK.end(), 0);//т.к. (1- MaskK), то считаем нули

	//Чтение файлов с кадрами темнового тока с открытым модулятором
	QList<QVector<quint16> > S_list;
	foreach(const QString& fname, S1_f_list)
		S_list.append(readFrame(frame_size, fname));

	//Вычисление СКО и МО детерминированной составляющей суммарной помехи
	implDeterminateVals(S_list, Mask, retData);
	//вычисление амплитудного параметра для серии кадров с открытым модулятором
	retData.A1 = implParamFramesCalc(S_list, Mask, retData, retData.count_work, true);
	//вычисление параметра перепада для серии кадров с открытым модулятором
	retData.K1 = dropParamFramesCalc(S_list, MaskK, retData.count_k_work);

	int s1_count = S_list.count();
	S_list.clear();//чистим память

	//Чтение файлов с кадрами темнового тока с закрытым модулятором
	foreach(const QString& fname, S2_f_list)
		S_list.append(readFrame(frame_size, fname));

	//вычисление амплитудного параметра для серии кадров с открытым модулятором
	retData.A2 = implParamFramesCalc(S_list, Mask, retData, retData.count_work, false);
	//вычисление параметра перепада для серии кадров с открытым модулятором
	retData.K2 = dropParamFramesCalc(S_list, MaskK, retData.count_k_work);

	int s2_count = S_list.count();
	//чистим память
	S_list.clear();
	Mask.clear();
	MaskK.clear();

	QString all_data_str = "";

	bool res_A = ( retData.A1 - (diff / 100 * retData.A1) ) > retData.A2;
	all_data_str += QString("Канал БАО и тракт передачи информации по А %1\n")
				.arg(res_A ? "в норме" : "не в норме");

	bool res_K = ( retData.K1 - (diff / 100 * retData.K1) ) > retData.K2;
	all_data_str += QString("Канал БАО и тракт передачи информации по K %1\n")
				.arg(res_K ? "в норме" : "не в норме");

	retData.F = (res_A && res_K);

	all_data_str += QString("Канал БАО и тракт передачи информации")
						.arg(retData.F ? "в норме" : "не в норме");
	
	all_data_str += "Общие данные";
	all_data_str +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(retData.count_work);
	all_data_str +=  QString("\nКол-во РО для аналога параметра сохранностиразрешающей способности: %1")
				.arg(retData.count_k_work);
	all_data_str +=  QString("\nМО и СКО детерминированные: \nМО = %1;\tСКО = %2")
			.arg(retData.M1_d, 12, 'f').arg(retData.sigma1_d, 12, 'f');


	QString s1_data_str = sArrayDataToStr(retData, true);
	QString s2_data_str = sArrayDataToStr(retData, false);

	return QStringList() << all_data_str << s1_data_str << s2_data_str;
}

QList<QVector<quint16> > BKOIMath::readFrame(qint64 size, QString fname) const
{
	QList<QVector<quint16> > f_list;
	qint64 cur_pos = 0;

	QFile f(fname);
	f.open(QIODevice::ReadOnly);
	while(cur_pos + size <= f.size())
	{
		f.seek(cur_pos);
		QByteArray tmp = f.read(size);
		QVector<quint16> w_list;
		for(auto itr(tmp.begin()), end(tmp.end()); itr != end; ++itr)
		{
			quint8 first = *itr;
			quint8 second = *++itr;
			w_list.push_back(quint16(first | (quint16(second) << 8)));
		}

		cur_pos += size;
		f_list.push_back(w_list);
	}
	f.close();
	return f_list;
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

	QString s_data_str = QString("\nДанные по кадрам с %1 модулятором")
							.arg(modulator_on ? "открытым" : "закрытым");

	s_data_str += QString("\nКоличество кадров: %1").arg(m_vect.count());
	s_data_str += QString("\nСреднее МО и СКО по кадрам:\nМО = %1;\tСКО = %2")
					.arg(M_s, 12, 'f').arg(sigma_s, 12, 'f');
	s_data_str += "\n----------------------------------------------------";
	s_data_str += "\nМО и СКО по кадрам:";
	for(int i = 0; i < m_vect.count(); ++i)
		s_data_str += QString("\n%1й кадр. МО = %2;\tСКО = %3;")
						.arg(i + 1).arg(m_vect[i], 12, 'f').arg(sigma_vect[i], 12, 'f');
	s_data_str += "\n----------------------------------------------------";
	s_data_str += QString("\nА%1 = %2;\tK%1 = %3").arg(A_K_ind).arg(A, 12, 'f').arg(K, 12, 'f');
	s_data_str += "\n----------------------------------------------------";
	return s_data_str;

}


#endif

