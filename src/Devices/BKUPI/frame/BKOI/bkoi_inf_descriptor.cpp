#include "bkoi_inf_descriptor.h"
#include "qvector.h"
#include <string>
#include <qtextcodec.h>

BKOIInfDescriptor::BKOIInfDescriptor()
{

}

bool BKOIInfDescriptor::setMode(QString mode)
{
	return frame_converter.setMode(mode);
}

bool BKOIInfDescriptor::checkVideoInf(const QByteArray& ba, QString& str)
{
	frame_converter.setPSPRemoveFlag(false);
	return frame_converter.CadrAnalysis(ba, str, KadrStruct::VIDEO_INF);
}

bool BKOIInfDescriptor::checkTextInf(const QByteArray& ba, QString& str)
{
	frame_converter.setPSPRemoveFlag(false);
	return frame_converter.CadrAnalysis(ba, str, KadrStruct::TEXT_INF,  
		TextInfo::KS_INF | TextInfo::IS_NULL_INF);
}
bool BKOIInfDescriptor::checkAllAndConvert(const QByteArray& ba, 
											QString& str, 
											QVector<VideoCadrInfo*>& video_inf)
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

bool BKOIInfDescriptor::mathOneFrame(VideoCadrInfo* vci, 
									bool modulator_on, 
									QStringList& msgs)
{
	QList<QVector<quint16> > s_list, s2_list;
	if(modulator_on)
		s_list.push_back(vci->array_video);
	else
		s_list.push_back(vci->array_video);

	BKOICalcData bkoi_math_data;
	msgs = bkoi_math.implCalc(s_list, s2_list, vci->mask, bkoi_math_data);

	return bkoi_math_data.F;
}

bool BKOIInfDescriptor::mathFrames( const QList<QVector<quint16> >& S_list, 
									const QList<QVector<quint16> >& S2_list, 
									const QByteArray& def_mask, 
									BKOICalcData& retData,
									QStringList& msgs)
{

	QSettings settings(QCoreApplication::applicationDirPath() + "/bkoi_math.ini");
	if(!settings.contains("mu"))
		settings.setValue("mu", 0.0);

	if(!settings.contains("dif"))
		settings.setValue("dif", 0.0);

	double mu = settings.value("mu", 0.0).toDouble();
	double dif = settings.value("dif", 0.0).toDouble();
	settings.sync();

	bkoi_math.setDiff(dif);
	bkoi_math.setMu(mu);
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