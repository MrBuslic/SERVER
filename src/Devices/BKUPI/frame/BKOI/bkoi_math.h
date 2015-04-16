#ifndef BKOI_MATH_H
#define BKOI_MATH_H
#include <numeric>
#include <qbytearray.h>
#include <qstring.h>
#include <qlist.h>
#include <qvector.h>
#include <math.h>
#include <qstringlist.h>

struct BKOI_D_val
{
	BKOI_D_val(int _x = -1, int _y = -1, quint16 _A = 0) 
		: x(_x), y(_y), A(_A)
	{}
	int x;
	int y;
	quint16 A;
};


struct BKOICalcData
{
	///Состояние канала ШПК/УПК БАО и тракта передачи инф.
	bool F;
	///Мат. ожидание детерминированной составляющей суммарной помехи для серии S1
	double M1_d; 
	///СКО детерминированной составляющей суммарной помехи для серии S1
	double sigma1_d;
	///Количество рабочих отсчетов
	quint32 count_work;
	///Мат. ожидание для каждого кадра в серии S1
	QVector<double> M1_s_vect;
	///СКО для каждого кадра в серии S1
	QVector<double> sigma1_s_vect;
	///Мат. ожидание, усредненное для серии кадров S1
	double M1_s;
	///СКО, усредненное для серии кадров S1
	double sigma1_s;
	///Мат. ожидание для каждого кадра в серии S2
	QVector<double> M2_s_vect;
	///Мат. ожидание для каждого кадра в серии S2
	QVector<double> sigma2_s_vect;
	///Мат. ожидание, усредненное для серии кадров S2
	double M2_s;
	///СКО, усредненное для серии кадров S2
	double sigma2_s;
	///Количество рабочих отсчетов для аналога параметра сохранности разрешающей способности
	quint32 count_k_work;
	///Аналог параметра сохранности чувствительности для серии кадров с открытым модулятором
	double A1;
	///Аналог параметра сохранности чувствительности для серии кадров с закрытым модулятором
	double A2;
	///Аналог параметра сохранности разрешающей способности для серии кадров с открытым модулятором
	double K1;
	///Аналог параметра сохранности разрешающей способности для серии кадров с закрытым модулятором
	double K2;
};


class BKOIMath
{
public:
	BKOIMath(){}
	/**
	*	\brief Функция установки количества байт в строке
	*	\param b_str - количество байт в строке
	*/
	void setWordsInStr(int b_str)
	{
		word_in_str = b_str;
	}
	/**
	*	\brief Функция установки порогового коэффицента
	*	\param _m - пороговый коэффицент(количевство СКО суммарной помехи)
	*/
	void setMu(double _m)
	{
		m = _m;
	}
	/**
	*	\brief Функция установки необходимой минимальной разности аналогов параметров сохранности
	*	\param _dif - необходимая минимальная разность аналогов параметров сохранности для канала 
		с открытым и закрытым модулятором
	*/
	void setDelta(double _delta)
	{
		delta = _delta;
	}
	void setFrameSize(quint32 size)
	{
		frame_size = size;
	}
	/**
	*	\brief Функция определения состояния БАО и тракта передачи информации по "гасящему" 
		импульсу в кадре
	*	\param S - кадр канала ШПК БАО
	*	\param M - кадр маркируемых отсчетов формируемый на основе расшифровки службной 
		информации БСИ БКОИ
	*	\param G - кадр "гасящего импульса"
	*	\param R - результирующая матрица
	*	\param count_mark - количество маркируемых элементов
	*	\param Res - Состояние БАО и тракта передачи информации
	*	\param msg - сообщение
	*	\return Флаг успеха выполнения функции
	*/
	bool extinguishCalc( const QVector<quint16>* S, 
							const QByteArray& M, 
							const QByteArray& G,
							QVector<quint16>& R, 
							quint32& count_mark, 
							QString& msg) const;


	QStringList implCalc(const QList<QVector<quint16>* >& S_list, 
						const QList<QVector<quint16>* >& S2_list, 
						const QByteArray& def_mask, 
						BKOICalcData& retData) const;

	static void calcMask(const QByteArray& ba, QByteArray& Mask);

	bool BKOIMath::expectedValueSKO(const QList<QVector<quint16>* >& S_list, 
								const QList<QVector<quint16>* >& S2_list, 
								const double& delta_M2, const double& delta_sigma2,
								const QByteArray& def_mask, QString& msg) const;
	//Для новой методики
	bool BKOIMath::expectedValueSKO2(const QStringList& S_list, 
								const QStringList& S2_list, 
								const double& delta_M2, const double& delta_sigma2,
								const QByteArray& def_mask, QString& msg) const;

	//Для новой методики
	int calcDefectNew(const QVector<BKOI_D_val>& D, const QString& path, 
		const QString& type, const QByteArray& def_mask, QString& msg, QVector<BKOI_D_val>& Df);

	static int getQ10HeaderSize() 
	{
		return 48;
	}
	//Для новой методики
	void setDefectParams(int delta_n, int delta_m, int delta_A)
	{
		 this->delta_n = delta_n;
		 this->delta_m = delta_m;
		 this->delta_A = delta_A;
	}

	static bool calcGeneralMask(const QString& path, const QString& type, 
				QByteArray& mask, QStringList& err_list, int max_count = -1);

	void implDeterminateValsFiles(const QStringList& S_list, const QByteArray& Mask, 
		double& M_d, double& sigma_d, int& count_work) const;
	
	static bool fileQ10ToWordVect(const QString& fname, QByteArray& header_data, QVector<quint16>& vect);
private:
	void implDeterminateVals(const QList<QVector<quint16>* >& S1_list, const QByteArray& Mask, 
			BKOICalcData& retData) const;
	/**
	*	\brief Функция расчета параметра перепада сигнала для серии кадров
	*	\param S_list - серия кадров темнового тока,формируемых на выходе канала 
		ШПК/УПК БАО в теплом состояни
	*	\param Mask - маска серии кадров с закрытым и открытым модулятором
	*	\param count_work - количество рабочих отсчетов
	*	\return Параметр перепада сигнала для серии кадров
	*/
	double dropParamFramesCalc(const QList<QVector<quint16>* >& S_list, const QByteArray& Mask, 
		const quint32 count_work) const;
	/**
	*	\brief Функция расчета амплитудного параметра сигнала для серии кадров
	*	\param S_list - серия кадров темнового тока, формируемых на выходе канала 
		ШПК/УПК БАО в теплом состояни
	*	\param Mask - маска серии кадров с закрытым и открытым модулятором
	*	\param count_work - количество рабочих отсчетов
	*	\return Параметр амплитудный параметр сигнала для серии кадров
	*/
	double implParamFramesCalc(const QList<QVector<quint16>* >& S_list, const QByteArray& Mask, 
		BKOICalcData& retData, const quint32 count_work, bool modulator_on) const;
	/**
	*	\brief Функция вычисления минимального размера маски
	*	\param ba - маска одного кадра
	*	\param Mask - маска серии кадров с закрытым и открытым модулятором
	*	\return Параметр перепада сигнала для серии кадров
	*/
	void minMaskCalc(const QByteArray& ba, QByteArray& Mask) const;
	/**
	*	\brief Функция вычисления средней амплитуды в каждом отсчете для серии 
			кадров темнового тока
	*	\param S_list -  серия кадров темнового тока, формируемых на выходе канала 
		ШПК/УПК БАО в теплом состояни
	*	\param D - средняя амплитуда в каждом отсчете для серии кадров темнового тока
	*/
	void averageMatrixCalc(const QList<QVector<quint16>* >& S_list, QVector<double>& D) const;
	/**
	*	\brief Функция вычисления минимального размера маски для параметра перепада сигнала
	*	\param Mask - маска серии кадров с закрытым и открытым модулятором
	*	\param MaskK - маска серии кадров для параметра перепада сигнала
	*/
	void dropMaskCalc(const QByteArray& Mask, QByteArray& MaskK) const;
	/**
	*	\brief Функция вычичсления мат. ожидания и СКО суммарной помехи
	*	\param arr - кадр
	*	\param Mask - маска серии кадров с закрытым и открытым модулятором
	*	\param count_work - количество рабочих отсчетов
	*	\param M - мат. ожидание
	*	\param sigma - СКО
	*/
	template <typename T>
	void sigmaMCalc(const T* arr, const QByteArray& Mask, 
			const quint32& count_work, double& M, double& sigma) const
	{
		double sum_mask = 0.0, sum_mask_squared = 0.0;
		auto mask_itr(Mask.begin());
		for(auto itr(arr->begin()), end(arr->end()); itr != end; 
			++itr, ++mask_itr)
		{
			double tmp = (*itr) * (1 - (*mask_itr));
			sum_mask += tmp;
			sum_mask_squared += tmp * tmp;
		}

		M = sum_mask / count_work;
		sigma = std::sqrt( (sum_mask_squared - ((sum_mask * sum_mask) / count_work)) 
							/ (count_work - 1)
						);
	}
	QString sArrayDataToStr(BKOICalcData bkoi_data, bool modulator_on) const;
private:
	template <typename T> int sgn(T val) 
	{
		return (T(0) < val) - (val < T(0));
	}
	int delta_n;
	int delta_m;
	int delta_A;
	quint32 frame_size;
	int word_in_str;
	double m;
	double delta;
};

#endif