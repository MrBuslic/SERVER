#ifndef BKOI_INF_DESCRIPTOR_H
#define BKOI_INF_DESCRIPTOR_H
#include "frameSettings.hpp"
#include <qbytearray.h>
#include "bkoi_math.h"
#include <tuple>
#include "FrameConverter.h"

struct ik15ToQ10Params
{
	ik15ToQ10Params( )
		: upk_count_in_str(0), upk_size(0), 
			spk_count_in_str(0), spk_size(0)
	{}
	int upk_count_in_str;
	int upk_size;
	int spk_count_in_str;
	int spk_size;
};

class BKOIDataForMath
{
public:
	BKOIDataForMath(){};
	~BKOIDataForMath()
	{
		clear();
	}
	void addVector(QVector<quint16>* vect)
	{
		frames_vect.push_back(vect);
	}
	bool isEmpty() const
	{
		return frames_vect.isEmpty();
	}
	void clear()
	{
		mask.clear();
		foreach(QVector<quint16>* val, frames_vect)
			delete val;

		frames_vect.clear();
	}
	const QList<QVector<quint16>* >& getFramesVect() const
	{
		return frames_vect;
	}
	quint32 frame_size;
	int count_in_str;
	QByteArray mask;
private:
	QList<QVector<quint16>* > frames_vect;
};

class BKOIInfDescriptor
{
public :
	BKOIInfDescriptor();
	bool setMode(QString mode);
	void setFrameParams(int b_str, quint32 frame_size);
	bool extinguishCalc(const QVector<quint16>* S, 
						const QByteArray& M, 
						const QByteArray& G,
						QVector<quint16>& R, 
						quint32& count_mark, 
						QString& msg) const;
	bool checkTextInf(const QByteArray& ba, QString& str, int flags = 0);
	bool checkVideoInfAndConvert(const QByteArray& ba, 
									QString& str, 
									QLinkedList<VideoCadrInfo*>& video_inf);
	bool checkAllAndConvert(const QByteArray& ba, QString& str, QLinkedList<VideoCadrInfo*>& video_inf);
	bool mathFrames(const QList<QVector<quint16>* >& S_list, 
					const QList<QVector<quint16>* >& S2_list, 
					const QByteArray& def_mask, 
					BKOICalcData& retData,
					QStringList& msgs);
	void clearVideoInf()
	{
		frame_converter.clearFrameVideoData();
	}
	void setMathPrams(double mu, double delta);
	int getQ10HeaderSize() const 
	{
		return bkoi_math.getQ10HeaderSize();
	}
	bool calcFrameVideoParams(QString str_type, BKOIDataForMath& om_data, BKOIDataForMath& zm_data, 
				const QByteArray& def_mask, QStringList& msgs);
	///Для старой методики
	bool calcQ10(const QString& path, const QString& type, BKOIDataForMath& f_data, 
			QStringList& err_list, const QByteArray* g_ba = 0, QStringList* ext_list = 0);
	///Для новой методики
	bool calcMath(const QString& path, const QString& et_path, const QString& type, 
					double m_delta, double sigma_delta,	const QByteArray& g_ba, 
					QStringList& err_list);

	static int calcDefect(const QVector<BKOI_D_val>& D, int d1, int d2, int d3, VideoCadrInfo* vci, 
							QVector<BKOI_D_val>& Df);
	void setDefectParams(int delta_n, int delta_m, int delta_A)
	{
		 bkoi_math.setDefectParams(delta_n, delta_m, delta_A);
	}
private:
	//BKOIXMLParser xml_parser;
	BKOIMath bkoi_math;
	FrameConverter frame_converter;
};

#endif