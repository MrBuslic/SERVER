#ifndef BKOI_MATH_HPP
#define BKOI_MATH_HPP
#include <numeric>
#include <qbytearray.h>
#include <qstring.h>
#include <qlist.h>
#include <math.h>
#include "bkoi_math.h"
#include <qfile.h>
#include <qcoreapplication.h>
#include <qdir.h>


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
//------------------------------------------Общие функции-------------------------------------------//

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

bool BKOIMath::fileQ10ToWordVect(const QString& fname, QByteArray& header_data, QVector<quint16>& vect)
{
	int q10_header_size = getQ10HeaderSize();
	QString f_name = fname;
	if(f_name.trimmed().isEmpty())
		return false;

	if(!f_name.contains(QRegExp("^\\w\\:.*")))
		f_name = QCoreApplication::applicationDirPath() + "/" + f_name;

	QFile file(f_name);
	if(!file.open(QIODevice::ReadOnly))
		return false;
	
	QByteArray ba = file.readAll();
	file.close();
	header_data.resize(q10_header_size);
	std::copy_n(ba.begin(), q10_header_size, header_data.begin());

	for(int i = q10_header_size; i < ba.size(); i += 2)
		vect.push_back((quint8(ba[i]) | (quint16(quint8(ba[i + 1])) << 8 )));
			
	return true;
}

//------------------------------------------Для новой методики-------------------------------------------//
//-------------------------------------------------------------------------------------------------------//
//-------------------------------------------------------------------------------------------------------//
//-------------------------------------------------------------------------------------------------------//

void BKOIMath::implDeterminateValsFiles(const QStringList& S_list, const QByteArray& Mask, 
		double& M_d, double& sigma_d, int& count_work) const
{
	QVector<double> D;
	D.resize(frame_size);
	std::fill(D.begin(), D.end(), 0.0);
			
	foreach(const QString& fname, S_list)
	{
		int n = S_list.count();
		QByteArray h_ba;
		QVector<quint16> w_vect;
		fileQ10ToWordVect(fname, h_ba, w_vect);
			std::transform(D.begin(), D.end(), w_vect.begin(), D.begin(),
							[n](double& val1, const quint16& val2){return val1 + double(val2) / n;}
							);
	}
	
	double M1_d = 0.0, sigma1_d = 0.0;
	sigmaMCalc(&D, Mask, count_work, M_d, sigma_d);
}

//Мат. ожадине среднее + СКО среднее
bool BKOIMath::expectedValueSKONew(const QStringList& S_list, 
								const QStringList& S2_list, 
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
	int count_work = std::count(Mask.begin(), Mask.end(), 0);//т.к. (1- MaskK), то считаем нули
	if(count_work <= 1)
	{
		msg = "Количество рабочих отсчетов меньше или равно 1";
		return false;
	}

	//Вычисление СКО и МО детерминированной составляющей суммарной помехи
	double M1_d = 0.0, sigma1_d = 0.0, M2_d = 0.0, sigma2_d = 0.0;
	implDeterminateValsFiles(S_list, Mask, M1_d, sigma1_d, count_work);
	implDeterminateValsFiles(S2_list, Mask, M2_d, sigma2_d, count_work);

	bool res = ((M2_d - delta_M2) <= M1_d) && (M1_d <= (M2_d + delta_M2));
	res &= ((sigma2_d - delta_sigma2) <= sigma1_d) && (sigma1_d <= (sigma2_d + delta_sigma2));

	msg += "\nОбщие данные";
	msg +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(count_work);
	msg +=  QString("\nМО и СКО детерминированные для серии кадров: \nМО = %1;\tСКО = %2")
			.arg(M1_d, 12, 'f').arg(sigma1_d, 12, 'f');

	msg +=  QString("\nМО и СКО детерминированные для серии эталонов: \nМО = %1;\tСКО = %2")
			.arg(M2_d, 12, 'f').arg(sigma2_d, 12, 'f');

	msg +=  "Состояние канала ШПК/УПК БАО и тракта передачи информации для этого канала";

	return res;
}

//Дефекты
int BKOIMath::calcDefectNew(const QVector<BKOI_D_val>& D, const QString& path, 
		const QString& type, const QByteArray& def_mask, QString& msg, QVector<BKOI_D_val>& Df)
{
	int NO = 0;
	
	QStringList err_list;
	QByteArray mask = def_mask;
	bool res = calcGeneralMask(path, type, mask, err_list);

	int count_work = std::count(mask.begin(), mask.end(), 0);//т.к. (1- MaskK), то считаем нули
	if(count_work <= 1)
	{
		msg = "НЕ НОРМА: ШПУ/УПК БАО и тракт информации функционирует неисправно";
		return D.count();
	}
	QDir dir(path);
	QStringList frames_list = dir.entryList(QStringList() << QString("*frame*_%1.q10").arg(type), 
															QDir::NoDotAndDotDot | QDir::Files);
	double m = 0.0, sigma = 0.0;//sigma не нуджа но новую функцию из-за ее наличия в расчетах писать не буду!
	implDeterminateValsFiles(frames_list, mask, m, sigma, count_work);
	
	const int h = frame_size / word_in_str;
	int n = frames_list.count();
	foreach(const QString& fname, frames_list)
	{
		double AA_alfa = m, nn_alfa = 1, mm_alfa = 1;//сбрасываем значения

		//-------------------Convert-------------------------------//
		QByteArray h_ba;
		QVector<quint16> w_vect;
		fileQ10ToWordVect(fname, h_ba, w_vect);
		//---------------------------------------------------------//

		for(auto itr(D.begin()), end(D.end()); itr != end; ++itr)
		{
			bool stop = false;
			int end_i_ind = std::floor(double(delta_n / 2));
			int end_j_ind = std::floor(double(delta_m / 2));
			for(int i = end_i_ind * -1; (i <= end_i_ind) && !stop; ++i)
			{
				for(int j = end_j_ind * -1; (j <= end_j_ind) && !stop; ++j)
				{
					int tmp_n = itr->y + i;
					int tmp_m = itr->x + j;
					if((tmp_n >= 1) && (tmp_n < h) && (tmp_m >= 1) && (tmp_m < word_in_str))
					{
						quint32 ind = tmp_n * word_in_str + tmp_m;
						quint16 val = w_vect.at(ind);
						if(std::abs(m - val) >= std::abs(m - AA_alfa))
						{
							AA_alfa = val;
							nn_alfa = tmp_n;
							mm_alfa = tmp_m;
							//stop = true;
						}
					}
				}
			}
			if( ( sgn(m - itr->A) == sgn(m - AA_alfa) ) && ( std::abs(m - AA_alfa) > (delta_A * std::abs(m - itr->A)) ) )
					BKOI_D_val(nn_alfa, mm_alfa, AA_alfa);
			else
				++NO;
		}
	}
	return NO;
}

QByteArray readFile(const QString& dir_path, const QString& fname, 
								QString& msg, bool& ok)
{
	ok = true;
	QString full_name = QString("%1/%2").arg(dir_path).arg(fname);
	if(full_name.trimmed().isEmpty())
		return false;

	if(!full_name.contains(QRegExp("^\\w\\:.*")))
		full_name = QCoreApplication::applicationDirPath() + "/" + full_name;

	QFile file(full_name);
	if(!file.open(QIODevice::ReadOnly))
	{
		ok = false;
		msg += QString("\nОшибка чтения файла %1").arg(full_name);
	}
	QByteArray ba = file.readAll();
	file.close();
	return ba;
}

bool BKOIMath::calcGeneralMask(const QString& path, const QString& type, 
						QByteArray& mask, QStringList& err_list, int max_count)
{
	bool res = true;
	QDir dir(path);
	///Формирование общей маски
	QStringList mask_list = dir.entryList(QStringList() << QString("*frame*_%1_mask.bin").arg(type),
																QDir::NoDotAndDotDot | QDir::Files);
	int end = (mask_list.count() <= 10) || (max_count = -1) ? mask_list.count() : 10;
	for(int i = 0; i < end; ++i)
	{
		bool ok = true;
		QString msg = "";
		QByteArray ba = readFile(dir.absolutePath(), mask_list.at(i), msg, ok);
		
		if(!msg.isEmpty())
			err_list.push_back(msg);

		res &= ok;

		BKOIMath::calcMask(ba, mask);
	}
	return res;
}

//рассчет матрицы гасящей
QByteArray BKOIMath::calcG(const QVector<quint16>& S) const
{
	const int h = frame_size / word_in_str, tmp_w = std::floor(float(word_in_str / 2));
	QByteArray G;
	G.resize(frame_size);
	std::fill(G.begin(), G.end(), 0);
	bool stop = false;
	for(int i = 0; i < h; ++i)
	{
		for(int j = 0; j < tmp_w; ++j)
		{
			int ind = word_in_str * i + j;
			quint16 val = S[ind];
			if(!val)
			{
				if((j-1) > 0)
					G[ind] = (quint16(G[ind - 1]) == 1) ? 1 : 0;
				else
					G[ind] = (S[ind] == 0) ? 1 : 0;
			}
			else
				G[ind] = 0;
		}
		for(int j = tmp_w-1; j >= tmp_w; --j)
		{
			int ind = word_in_str * i + j;
			quint16 val = S[ind];
			if(!val)
			{
				if((j+1) < tmp_w)
					G[ind] = (quint16(G[ind + 1]) == 1) ? 1 : 0;
				else
					G[ind] = (S[ind] == 0) ? 1 : 0;
			}
			else
				G[ind] = 0;
		}
	}
	return G;
}

//рассчет "по гасящему"
bool BKOIMath::extinguishCalcNew(const QString& in_path, const QString& out_path, 
				const QStringList& еt_files, QByteArray& mask, QString& msg) const
{
	

	bool res = true;
	QDir dir(in_path);
	QStringList frames_list = dir.entryList(QStringList() << QString("*frame*_SPK.q10"),
													QDir::NoDotAndDotDot | QDir::Files);

	QStringList mask_list = dir.entryList(QStringList() << QString("*frame*_SPK_mask.bin"),
														QDir::NoDotAndDotDot | QDir::Files);
	if(еt_files.isEmpty())
	{
		msg = "Ошибка: отсутствуют эталонные кадры";
		return false;
	}
	int n = frames_list.count();
	if(n != mask_list.count())
	{
		msg = QString("Ошибка: количество кадров темнового тока не совпадает " \
				"с количеством маскирующих кадров").arg(n).arg(mask_list.count());
		return false;
	}

	QVector<quint16> et_vect;
	fileQ10ToWordVect(еt_files[0], QByteArray(), et_vect);

	QByteArray g_ba = calcG(et_vect);
	
	QByteArray R;
	R.resize(g_ba.count());
	std::fill(R.begin(), R.end(), 0);

	for(int i = 0; i < n; ++i)
	{
		const QString& mask_fname = mask_list.at(i);
		
		bool ok = true;
		QByteArray mask_ba = readFile(dir.absolutePath(), mask_fname, msg, ok);
		res &= ok;

		QVector<quint16> s_vect;
		fileQ10ToWordVect(frames_list[i], QByteArray(), s_vect);

		int work_count = std::count(mask_ba.begin(), mask_ba.end(), 0);
		
		int r_count = 0;
		auto r_itr(R.begin());
		auto s_itr(s_vect.begin());
		for(auto m_itr(mask.begin()), g_itr(g_ba.begin()); 
			m_itr != mask.end();  ++m_itr, ++s_itr, ++g_itr, ++r_itr)
		{
			if((*m_itr == 0) && (*g_itr == 1) && (*s_itr > 0))
			{
				*r_itr = 1;
				++r_count;
			}
		}
		QFile r_file(QString("%1/r_frame%2").arg(out_path).arg(i+1, 5, 10, QChar('0')));
		if(!r_file.open(QIODevice::WriteOnly))
		{
			msg += QString("Невозможно записать файл %1").arg(r_file.fileName());
			res = false;
		}
	}
}

/*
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

	bool res = ((M2_d - delta_M2) <= M1_d) && (M1_d <= (M2_d + delta_M2));
	res &= ((sigma2_d - delta_sigma2) <= sigma1_d) && (sigma1_d <= (sigma2_d + delta_sigma2));

	msg += "\nОбщие данные";
	msg +=  QString("\nКол-во рабочих отсчетов(РО): %1").arg(count_work);
	msg +=  QString("\nМО и СКО детерминированные для серии кадров: \nМО = %1;\tСКО = %2")
			.arg(M1_d, 12, 'f').arg(sigma1_d, 12, 'f');

	msg +=  QString("\nМО и СКО детерминированные для серии эталонов: \nМО = %1;\tСКО = %2")
			.arg(M2_d, 12, 'f').arg(sigma2_d, 12, 'f');

	msg +=  "Состояние канала ШПК/УПК БАО и тракта передачи информации для этого канала";

	return res;
}*/

#endif

