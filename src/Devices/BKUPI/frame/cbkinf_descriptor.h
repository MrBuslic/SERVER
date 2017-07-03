#ifndef CBKINF_DESCRIPTOR_H
#define CBKINF_DESCRIPTOR_H

#include "frame_inf_xmlparser.hpp"
#include "BKOI/bkoi_inf_descriptor.h"
#include "msg_data.h"
#include <boost/circular_buffer.hpp>
#pragma warning (push, 0)
#include "qstringlist.h"
#include <qmutex.h>
#include <qthread.h>
#pragma warning (pop)
#include <Windows.h>

class SCHBKData
{
public:
	SCHBKData(const QByteArray& ba, QString& ret_str) : schbk_arr(ba)
	{
		schbk = convertSCHBKArrToDWORD(ba, ret_str);
	}
	const QByteArray& getArr() const
	{
		return schbk_arr;
	}
	int getLen() const
	{
		return schbk_arr.count();
	}
	quint32 getWORD() const
	{
		return schbk;
	}
	static quint32 convertSCHBKArrToDWORD(const QByteArray& ba, QString& ret_str);
private:
	quint32 schbk;
	QByteArray schbk_arr;
};

class FrameInf
{
public:
	FrameInf() : CHBN(0), find_kvits(0)
	{
		is_empty = true;
	}
	typedef QMap<int, QMap<WORD, WORD> > M_ARR_DATA;//номер массива, номер слова, слово
	typedef QMap<int, M_ARR_DATA> CBK_DATA_M;//бортовое время, номер массива, номер слова, слово
	QString fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, \
						  bool imit_inf = false, QString& err_str = QString());
	int CHBN;
	const QList<SCHBKData>& getSCHBKData() const
	{
		return schbk_arr_list;
	}
	const QByteArray getSCHBKFullByteArray() const
	{
		return schbk_arr;
	}
	const QByteArray& getSCHBIStr() const
	{
		return firstStr;
	}
	const QByteArray& getSHIStr() const
	{
		return secondStr;
	}
	const QByteArray& getKVITData() const
	{
		return kvit;
	}
	const WORD getDTKData() const
	{
		return dtk;
	}
	const QByteArray& getKFKData() const
	{
		return kfk;
	}
	/*const QByteArray& getSPInf()
	{
		return sp;
	}*/
	enum KVIT_FLAGS{NET_KPI = 1, DA_KPI = 2, NET_SCHZK = 4, DA_SCHZK = 8};
	int getFindKvit() const
	{
		return find_kvits;
	}
	const QList<WORD>& getImitCBKInf() const
	{
		return cbk_imit_inf;
	}
	bool isEmpty() const
	{
		return is_empty;
	}
	int getSHCBKCount()
	{
		return schbk_arr_list.count();
	}
	const CBK_DATA_M& getCBKInf() const
	{
		return frame_cbk_inf;
	}
	bool containsTBV(const int& tbv) const
	{
		return frame_cbk_inf.contains(tbv);
	}
	QList<int> getBVList() const
	{
		return frame_cbk_inf.keys();
	}
	static bool checkDataSCHBK(const QByteArray& schbk_arr, const QList<int>& par_rez, 
								QList<SCHBKData>& ret_list, QString& ret_str);

	CBK_DATA_M& getCBKInfForUpdate()
	{
		return frame_cbk_inf;
	}
private:
	QByteArray schbk_arr;//Для операторов Широкова
	CBK_DATA_M frame_cbk_inf;
	bool is_empty;
	int find_kvits;
	QByteArray firstStr;//СЧБИ
	QByteArray secondStr;//SHI
	QByteArray kvit;//par_rez[12], par_rez[13] каждой строки
	QList<SCHBKData> schbk_arr_list;//массив порций СЧБК
	QByteArray sp;//СП
	WORD dtk;//DTK
	QByteArray kfk;//KFK
	QList<WORD> cbk_imit_inf;
	bool checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str);
	bool checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str);
	QString fetchDataAndFindKvit(const QByteArray& receive_inf, const QList<int>& par_rez);
	bool fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, QString& ret_str);
};

class ProcessFrameInf : public QObject
{
	Q_OBJECT
public:
	ProcessFrameInf(QObject* parent = 0);
	~ProcessFrameInf()
	{
		//delete mutex;
		clearData();
	}
	enum M_Arrays {	M1 = 0, M2, M3, M4, M5, M6, M7, M8, M9, M10, M11, M12, M13, M14, M15, M16, M17, \
					M18, M19, M20, M21, M22, M23, M24, M25, M26, M27, M28, M29, M30, M31, M32, M33, M34, M_FINISH};
	void setMaxFrames(quint32 max)
	{
		frames_max = max;
	}
	quint32 getMaxFrames() const
	{
		return frames_max;
	}
	QString setModeParams(QString mode, QList<int> params);
	QString compareData(const QMap<WORD, WORD>& m_map, const QMap<int, QVariant>& et_map, int M_num, \
						MArray::ERR_TYPE& err_type) const;
	QString compareData(const QMap<WORD, WORD>& m_map, const QMap<WORD, WORD>& et_map, int M_num, \
						MArray::ERR_TYPE& err_type) const;
	void clearData();
	QString fetchInf(const QByteArray& receive_inf,	bool need_sync, bool imit_inf, 
													const QString& fname_with_psp);
	void getReceiveData(QList<FrameInf>& list);
	void sortCBKInfToArrays(const QByteArray& cbk_arr_list, FrameInf::CBK_DATA_M& cbk_data, \
							int block_count, QString& err_str);
	QString getINFCBK(const QByteArray& frame_data, QVector<QByteArray>& cbk_inf_arr, bool& not_full);
	void getSortCBKData(int tbv, FrameInf::M_ARR_DATA& ret_inf);
	int receiveFramesCount()
	{
		QMutexLocker lock(&mutex);
		return frames_inf.size();
	}
	QString getMArrayDesc(int M_num) const
	{
		return mca_desc_map.contains(M_num) ? mca_desc_map[M_num].getDesc()  : "Отсутствует описание";
	}
	QList<int> getBVList();
	int getArrayNeedMsgs(int M_num)
	{
		return m_msg_count.value(M_num, 0);
	}
	void getMArrayForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map);
	void getM23ForBV(int m23_sec, QMap<WORD, WORD>& ret_map, int stop_bv = -1);
	bool getUKPMarrayBeforeBV(int tbv1, int tbv2, QMap<WORD, WORD>& ret_map);
	bool getFullMArrayBeforeBV(int tbv1, int tbv2, QList<int> num_list, 
			FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list);
	bool getAllFullDataFromIntervalBV(int tbv1, int tbv2, int m_num, 
							QList<QMap<WORD, WORD> >& full_arr_list);
	BKOIInfDescriptor& getBKOIDesc();
	bool checkUKPData(const QMap<int, QVariant>& et_map, int start_bv, 
										int end_bv, QString& ret_str);
	QString compareUkpData(const QMap<int, QVariant>& et_map, 
				const QList<QMap<WORD, WORD> >& receive_vals);
	const MCA_DESC_MAP& getMCADescMap() const
	{
		return mca_desc_map;
	}
	UkpDataChecker& getUkpChecker()
	{
		return ukp_checker;
	}
	void clear_chbn()
	{
		CHBN_cnt = 0;
	}
	int get_chbn()
	{
		return CHBN_cnt;
	}
private:
	bool getRealBV(int& tbv1, int& tbv2, int& start_ind, int& end_ind, 
										QStringList& ret_str_list);
	UkpDataChecker ukp_checker;
	BKOIInfDescriptor bkoi_desc;
	quint32 frames_max;
	QMutex mutex;
	QString fetchCBKInf(const QByteArray& receive_inf, FrameInf& fi);
	bool not_full;
	int prev_bv;
	QString setMode(const QString& mode);
	void mergeCBKInfMaps(QMap<int, QMap<WORD, WORD> >& main_map, 
					const QMap<int, QMap<WORD, WORD> >& add_map) const;
	boost::circular_buffer<FrameInf> frames_inf;
	QList<int> par_rez;
	MCA_DESC_MAP mca_desc_map;
	//Массив связи номера массива М с типом индентификатора(ИД/ИДП) и номером слова;
	QMap<int, QPair<int, int> > m_id_arr;
	QMap<int, int> m_msg_count;
	QStringList modes;
	QString cur_mode;
	MsgDataCompareClass mdcc;
	static const int UKP_RESERVE_WORD_COUNT = 11;
	///Число бит несравнения с накоплением
	int CHBN_cnt;
signals:
	void toProtocol(QString str);
	void frameReceived(FrameInf* fi, bool sync_flag);
};


class ReadFramesThread : public QThread
{
	Q_OBJECT
public:
	ReadFramesThread(QObject* parent = 0) 
		: QThread(parent), wait_time(0), working(true), pfi(0)
	{}
	void startRead(QStringList files)
	{
		QMutexLocker lock(&mtx);
		working = true;
		this->files = files;
		start();
	}
	void setPfi(ProcessFrameInf* pfi)
	{
		this->pfi = pfi;
	}
	void setDirPath(QString path)
	{
		QMutexLocker lock(&mtx);
		dir_path = path;
	}
	void setWaitTime(int time)
	{
		wait_time = time;
	}
	void setMode(QString mode)
	{
		QMutexLocker lock(&mtx);
		this->mode = mode;
		if(mode == "ВТФ")
			wait_time = 11000;
		else
			wait_time = 4000;
	}
	void stopThread()
	{
		working = false;
		wait(30000);
	}
	void run();
private:
	QString mode;
	QString dir_path;
	bool working;
	int wait_time;
	QMutex mtx;
	QStringList files;
	ProcessFrameInf* pfi;
signals:
	void toProtocol(QString str);
	void infToFile(QString str);
};

#endif