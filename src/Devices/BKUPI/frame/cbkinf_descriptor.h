#ifndef CBKINF_DESCRIPTOR_H
#define CBKINF_DESCRIPTOR_H

#include "frame_inf_xmlparser.hpp"
#include "BKOI/bkoi_inf_descriptor.h"
#include <QObject>
class FrameInf
{
public:
	FrameInf() : schbk(0), find_kvits(0), schbk_len(0)
	{
		is_empty = true;
	}
	QString fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15 = false, bool imit_inf = false);
	const QByteArray& getSCHBKData()
	{
		return schbk_arr;
	}
	DWORD getSCHBK()
	{
		return schbk;
	}
	const QByteArray& getSCHBIStr()
	{
		return firstStr;
	}
	const QByteArray& getSHIStr()
	{
		return secondStr;
	}
	const QByteArray& getKVITData()
	{
		return kvit;
	}
	const WORD getDTKData()
	{
		return dtk;
	}
	const QByteArray& getKFKData()
	{
		return kfk;
	}
	/*const QByteArray& getSPInf()
	{
		return sp;
	}*/
	enum KVIT_FLAGS{NET_KPI = 1, DA_KPI = 2, NET_SCHZK = 4, DA_SCHZK = 8};
	int getFindKvit();
	const QList<WORD>& getImitCBKInf()
	{
		return cbk_imit_inf;
	}
	bool isEmpty()
	{
		return is_empty;
	}
	int getSCHBKLen()
	{
		return schbk_len;
	}
private:
	int schbk_len;
	bool is_empty;
	DWORD schbk;//СЧБК
	int find_kvits;
	QByteArray firstStr;//СЧБИ
	QByteArray secondStr;//SHI
	QByteArray kvit;//par_rez[12], par_rez[13] каждой строки
	QByteArray schbk_arr;//СЧБК массив
	QByteArray sp;//СП
	WORD dtk;//DTK
	QByteArray kfk;//KFK
	QList<WORD> cbk_imit_inf;
	QString checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez);
	QString checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez);
	QString fetchDataAndFindKvit(const QByteArray& receive_inf, const QList<int>& par_rez);
	QString fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15);
};

class ProcessFrameInf
{
public:
	ProcessFrameInf(/*QObject* parent = 0*/) : /*QObject(parent),*/ prev_bv(0)
	{
		modes << "ПИ8" << "ПИ15" << "ВТФ" << "ПИ8_БРТК";
	}
	~ProcessFrameInf()
	{
		clearData();
	}
	typedef QMap<int, QMap<WORD, WORD>* > M_ARR_DATA;
	typedef QMap<int, M_ARR_DATA*> CBK_DATA_M;//бортовое время, номер массива, номер слова, слово
	enum M_Arrays {M1 = 0, M2, M3, M4, M5, M6, M7, M8, M9, M10, M11, M12, M13, M14, M15, M16, M17, M18, M19, M20, M21, M22, M23, M24, M25, M26, M27, M28, M29, M30, M31, M32, M33, M34};

	QString setModeParams(QString mode, QList<int> params);
	QString compareData(QMap<WORD, WORD>* m_map, QMap<int, QVariant>* et_map, int M_num, MArray::ERR_TYPE& err_type) const;
	QString compareData(QMap<WORD, WORD>* m_map, QMap<WORD, WORD>* et_map, int M_num, MArray::ERR_TYPE& err_type) const;
	void clearData();
	QString fetchAnotherData(const QByteArray& receive_inf,	FrameInf& fi, bool imit_inf);
	const QList<FrameInf>& getReceiveData();
	QString fetchCBKInf(const QByteArray& receive_inf);
	void sortCBKInfToArrays(const QByteArray& cbk_arr_list, QMap<int, QMap<WORD, WORD>* >* frame_data, int block_count, QString& err_str);
	QString getINFCBK(const QByteArray& frame_data, QVector<QByteArray>& cbk_inf_arr, bool& not_full);
	const CBK_DATA_M& getSortCBKData() const;
	int getFramesCount()
	{
		return frames_inf.count();
	}
	QString getMArrayDesc(int M_num) const
	{
		return mca_desc_map.contains(M_num) ? mca_desc_map[M_num].getDesc()  : "Отсутствует описание";
	}
	int getArrayNeedMsgs(int M_num)
	{
		return m_msg_count.value(M_num, 0);
	}
	void getMArrayForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map) const;
	BKOIInfDescriptor& getBKOIDesc();
private:
	BKOIInfDescriptor bkoi_desc;
	bool not_full;
	int prev_bv;
	QString setMode(const QString& mode);
	void mergeCBKInfMaps(QMap<int, QMap<WORD, WORD>* >* main_map, const QMap<int, QMap<WORD, WORD>* >* add_map, QString& err_str);
	QList<FrameInf> frames_inf;
	CBK_DATA_M sort_cbk_array_data;
	QList<int> par_rez;
	MCA_DESC_MAP mca_desc_map;
	QMap<int, QPair<int, int> > m_id_arr;//Массив связи номера массива М с типом индентификатора(ИД/ИДП) и номером слова;
	QMap<int, int> m_msg_count;
	QStringList modes;
	QString cur_mode;
};
#endif