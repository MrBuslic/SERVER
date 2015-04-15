#include "bkoi_inf_descriptor.h"
#include "../frameReceiver.h"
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


bool BKOIInfDescriptor::mathFrames( const QList<QVector<quint16>* >& S_list, 
									const QList<QVector<quint16>* >& S2_list, 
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

bool BKOIInfDescriptor::extinguishCalc( const QVector<quint16>* S, 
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

bool BKOIInfDescriptor::fileQ10ToWordVect(const QString& fname, const int& q10_header_size, 
										QByteArray& header_data, QVector<quint16>& vect)
{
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

bool BKOIInfDescriptor::calcFrameVideoParams(QString str_type, BKOIDataForMath& om_data, BKOIDataForMath& zm_data, 
			const QByteArray& def_mask, QStringList& msgs)
{
	msgs.clear();
	msgs.push_back(QString("Для серии кадров ") + str_type);
	msgs.push_back("----------------------------------------------------------------");

	QByteArray mask_ba = def_mask;
	BKOIMath::calcMask(om_data.mask, mask_ba);
	om_data.mask.clear();
	BKOIMath::calcMask(zm_data.mask, mask_ba);
	zm_data.mask.clear();
	setFrameParams(om_data.count_in_str, om_data.frame_size);

	BKOICalcData bkoi_calc;
	return mathFrames(om_data.getFramesVect(), zm_data.getFramesVect(), mask_ba, bkoi_calc, msgs);
}

bool BKOIInfDescriptor::calcQ10(const QString& path, const QString& type, BKOIDataForMath& f_data, 
				QStringList& err_list, const QByteArray* g_ba, QStringList* ext_list)
{

	bool res = true;
	QDir dir(path);
	///Формирование общей маски
	QStringList mask_list = dir.entryList(QStringList() << QString("*frame*_%1_mask.bin").arg(type), QDir::NoDotAndDotDot | QDir::Files);
	int end = (mask_list.count() > 10) ? 10 : mask_list.count();
	for(int i = 0; i < end; ++i)
	{
		const QString& mask_fname = mask_list.at(i);
		QString full_mask_name = QString("%1/%2").arg(dir.absolutePath()).arg(mask_fname);
		if(full_mask_name.trimmed().isEmpty())
			return false;

		if(!full_mask_name.contains(QRegExp("^\\w\\:.*")))
			full_mask_name = QCoreApplication::applicationDirPath() + "/" + full_mask_name;

		QFile file_et(full_mask_name);
		if(!file_et.open(QIODevice::ReadOnly))
		{
			res = false;
			err_list.push_back(QString("Ошибка чтения файла %1").arg(full_mask_name));
		}
		QByteArray ba = file_et.readAll();
		file_et.close();

		BKOIMath::calcMask(ba, f_data.mask);
	}

	const int q10_head = getQ10HeaderSize();
	///Чтение видеоинформации
	QStringList frames_list = dir.entryList(QStringList() << QString("*frame*_%1.q10").arg(type), QDir::NoDotAndDotDot | QDir::Files);
	end = (frames_list.count() > 10) ? 10 : frames_list.count();
	for(int i = 0; i < end; ++i)
	{
		const QString& fname = frames_list.at(i);
		QVector<quint16>* vect = new QVector<quint16>();
		QByteArray header;
		QString full_fname = QString("%1/%2").arg(dir.absolutePath()).arg(fname);
		if(BKOIInfDescriptor::fileQ10ToWordVect(full_fname, q10_head, header, *vect))
		{
			f_data.frame_size = BA_Inserter::numberFromBA<quint32>(header, 0);
			f_data.count_in_str = BA_Inserter::numberFromBA<quint32>(header, 4);
			f_data.addVector(vect);
		}
		else
		{
			err_list.push_back(QString("Ошибка чтения файла %1").arg(full_fname));
			res = false;
		}
		quint32 r_count = 0;
		QString tmp_str = "";
		QVector<quint16> r_arr;
		if(type == "SPK")
		{
			res &= extinguishCalc(vect, f_data.mask, *g_ba, r_arr, r_count, tmp_str);
			if(ext_list)
				ext_list->push_back(QString("Кадр %1\n%2\n").arg(fname).arg(tmp_str));
		}
	}
	return res;
}

int BKOIInfDescriptor::calcDefect(const QVector<BKOI_D_val>& D, int d1, int d2, int d3, VideoCadrInfo* vci, QVector<BKOI_D_val>& Df)
{
	std::vector<quint16> tmp_vect;
	std::copy(vci->array_video.begin(), vci->array_video.end(), std::back_inserter(tmp_vect));
	int max_val = vci->array_video.count();
	for(auto itr(D.begin()), end(D.end()); itr != end; ++itr)
	{
		BKOI_D_val val;
		int imin = itr->x - d1, jmin = itr->y - d2;
		quint16 h= itr->A + d3;
		for(int i = itr->x - d1; i <=  itr->x + d1; ++i)
		{
			for(int j = itr->y - d2; j <= itr->y + d2; ++j)
			{
				int cur_ind = vci->count_number * i + j;
				int min_ind = vci->count_number * imin + jmin;
				if((cur_ind < 0) || (min_ind < 0) || (cur_ind >= max_val) || (min_ind >= max_val) )
					continue;
				quint16 cur_val = vci->array_video[cur_ind];
				quint16 min_val = vci->array_video[min_ind];
				if(cur_val < min_val)
				{
					imin = i;
					jmin = j;
					if(cur_val <= h)
						val = BKOI_D_val(imin, jmin, cur_val);
				}
			}
		}
		if(val.x >= 0)
			Df.push_back(val);
	} 
	return Df.count();
}