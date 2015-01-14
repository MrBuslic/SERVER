#ifndef BKOI_INF_DESCRIPTOR_H
#define BKOI_INF_DESCRIPTOR_H
#include "frameSettings.hpp"
#include <qbytearray.h>
#include "bkoi_math.h"
#include <tuple>
#include "FrameConverter.h"

class BKOIInfDescriptor
{
public :
	BKOIInfDescriptor();
	bool setMode(QString mode);
	void setFrameParams(int b_str, quint32 frame_size);
	bool extinguishCalc(const QVector<quint16>& S, 
						const QByteArray& M, 
						const QByteArray& G,
						QVector<quint16>& R, 
						quint32& count_mark, 
						QString& msg) const;
	bool checkTextInf(const QByteArray& ba, QString& str, int flags = 0);
	bool checkVideoInf(const QByteArray& ba, QString& str);
	bool checkAllAndConvert(const QByteArray& ba, QString& str, QVector<VideoCadrInfo*>& video_inf);
	bool mathFrames(const QVector<QVector<quint16> >& S_list, 
					const QVector<QVector<quint16> >& S2_list, 
					const QByteArray& def_mask, 
					BKOICalcData& retData,
					QStringList& msgs);
	void clearVideoInf()
	{
		frame_converter.clearFrameVideoData();
	}
	void setMathPrams(double mu, double delta);
private:
	//BKOIXMLParser xml_parser;
	BKOIMath bkoi_math;
	FrameConverter frame_converter;
};

#endif