#include "bkoi_inf_descriptor.h"
#include <string>
#include <qtextcodec.h>
#include <qlinkedlist.h>

BKOIInfDescriptor::BKOIInfDescriptor() : q10_header_size(48)
{

}

bool BKOIInfDescriptor::setMode(QString mode)
{
	return frame_converter.setMode(mode);
}

bool BKOIInfDescriptor::checkVideoInfAndConvert(const QByteArray& ba, 
												QString& str, 
												QLinkedList<VideoCadrInfo*>& video_inf)
{
	frame_converter.setPSPRemoveFlag(false);
	bool res = frame_converter.CadrAnalysis(ba, str, KadrStruct::VIDEO_INF);
	foreach(auto val, video_inf)
		delete val;

	video_inf.clear();

	video_inf = frame_converter.getVideoInfVect();
	return res;
}

bool BKOIInfDescriptor::checkTextInf(const QByteArray& ba, QString& str, int flags)
{
	frame_converter.setPSPRemoveFlag(false);
	if(flags == 0)
		flags = TextInfo::KS_ALL_INF | TextInfo::IS_NULL_INF;

	return frame_converter.CadrAnalysis(ba, str, KadrStruct::TEXT_INF, flags);
}
bool BKOIInfDescriptor::checkAllAndConvert(const QByteArray& ba, 
											QString& str, 
											QLinkedList<VideoCadrInfo*>& video_inf)
{
	frame_converter.setPSPRemoveFlag(false);
	bool res = frame_converter.CadrAnalysis(ba, str, 
		KadrStruct::TEXT_INF | KadrStruct::VIDEO_INF, TextInfo::ALL_INF);

	foreach(auto val, video_inf)
		delete val;

	video_inf.clear();

	video_inf = frame_converter.getVideoInfVect();
	return res;
}


bool BKOIInfDescriptor::mathFrames( const QList<QVector<quint16> >& S_list, 
									const QList<QVector<quint16> >& S2_list, 
									const QByteArray& def_mask, 
									BKOICalcData& retData,
									QStringList& msgs)
{

	/*QSettings settings(QCoreApplication::applicationDirPath() + "/bkoi_math.ini");
	if(!settings.contains("mu"))
		settings.setValue("mu", 0.0);

	if(!settings.contains("dif"))
		settings.setValue("dif", 0.0);

	double mu = settings.value("mu", 0.0).toDouble();
	double dif = settings.value("dif", 0.0).toDouble();
	settings.sync();

	bkoi_math.setDiff(dif);
	bkoi_math.setMu(mu);*/
	msgs = bkoi_math.implCalc(S_list, S2_list, def_mask, retData);

	return retData.F;
}

bool BKOIInfDescriptor::extinguishCalc( const QVector<quint16>& S, 
										const QByteArray& M, 
										const QByteArray& G,
										QVector<quint16>& R, 
										quint32& count_mark, 
										QString& msg) const
{
	return bkoi_math.extinguishCalc(S, M, G, R, count_mark, msg);
}
void BKOIInfDescriptor::setFrameParams(int b_str, quint32 frame_size)
{
	bkoi_math.setFrameSize(frame_size);
	bkoi_math.setWordsInStr(b_str);
}

void BKOIInfDescriptor::setMathPrams(double mu, double delta)
{
	bkoi_math.setMu(mu);
	bkoi_math.setDelta(delta);
}