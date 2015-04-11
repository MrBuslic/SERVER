#ifndef BKOI_INF_DESCRIPTOR_H
#define BKOI_INF_DESCRIPTOR_H
#include "frameSettings.hpp"
#include <qbytearray.h>
#include "bkoi_math.h"
#include <tuple>
#include "FrameConverter.h"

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

struct BKOI_D_val
{
	BKOI_D_val(int _x = -1, int _y = -1, quint16 _A = 0) 
		: x(_x), y(_y), A(_A)
	{}
	int x;
	int y;
	quint16 A;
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
	static bool fileQ10ToWordVect(const QString& fname, const int& q10_header_size, 
									QByteArray& header_data, QVector<quint16>& vect);
	int getQ10HeaderSize() const 
	{
		return q10_header_size;
	}

	bool calcFrameVideoParams(QString str_type, BKOIDataForMath& om_data, BKOIDataForMath& zm_data, 
				const QByteArray& def_mask, QStringList& msgs);

	bool calcQ10(const QString& path, const QString& type, BKOIDataForMath& f_data, 
			QStringList& err_list, const QByteArray* g_ba = 0, QStringList* ext_list = 0);

	static int calcDefect(const QVector<BKOI_D_val>& D, int d1, int d2, int d3, VideoCadrInfo* vci, 
							QVector<BKOI_D_val>& Df);
private:
	int q10_header_size;
	//BKOIXMLParser xml_parser;
	BKOIMath bkoi_math;
	FrameConverter frame_converter;
};

#endif