#ifndef CBKINF_DESCRIPTOR_H
#define CBKINF_DESCRIPTOR_H

#include "frame_inf_xmlparser.hpp"
#include "BKOI/bkoi_inf_descriptor.h"
#include <boost/circular_buffer.hpp>
#pragma warning (push, 0)
#include "qstringlist.h"
#include <qmutex.h>
#include <qthread.h>
#pragma warning (pop)
class FrameInf
{
public:
	FrameInf() : schbk(0), find_kvits(0), schbk_len(0)
	{
		is_empty = true;
	}
	typedef QMap<int, QMap<WORD, WORD> > M_ARR_DATA;//номер массива, номер слова, слово
	typedef QMap<int, M_ARR_DATA> CBK_DATA_M;//бортовое время, номер массива, номер слова, слово
	QString fetchAndCheck(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, \
						  bool imit_inf = false, QString& err_str = QString());
	const QByteArray& getSCHBKData() const
	{
		return schbk_arr;
	}
	DWORD getSCHBK() const
	{
		return schbk;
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
	int getSCHBKLen()const 
	{
		return schbk_len;
	}
	void setCBKInf(const CBK_DATA_M& cbk_inf)
	{
		frame_cbk_inf = cbk_inf;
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
		QString& ret_str, DWORD& ret_schbk, int& ret_len);
private:
	CBK_DATA_M frame_cbk_inf;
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
	bool checkDTK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str);
	bool checkKFK(const QByteArray& receive_inf, const QList<int>& par_rez, QString& ret_str);
	QString fetchDataAndFindKvit(const QByteArray& receive_inf, const QList<int>& par_rez);
	bool fetchDataSCHBK(const QByteArray& receive_inf, const QList<int>& par_rez, bool is_pi15, QString& ret_str);
};

class ProcessFrameInf : public QObject
{
	Q_OBJECT
public:
	ProcessFrameInf(QObject* parent = 0) : QObject(parent), prev_bv(0), frames_max(250)
	{
		modes << "ПИ8" << "ПИ15" << "ВТФ" << "ПИ8_БРТК";
		frames_inf = boost::circular_buffer<FrameInf>(frames_max);
	}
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
	QString fetchInf(const QByteArray& receive_inf,	bool need_sync, bool imit_inf);
	void getReceiveData(QList<FrameInf>& list);
	void sortCBKInfToArrays(const QByteArray& cbk_arr_list, FrameInf::CBK_DATA_M& cbk_data, \
							int block_count, QString& err_str);
	QString getINFCBK(const QByteArray& frame_data, QVector<QByteArray>& cbk_inf_arr, bool& not_full);
	void getSortCBKData(int tbv, FrameInf::M_ARR_DATA& ret_inf);
	int getFramesCount()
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
	void getM23ForBV(int tbv, int m_num, QMap<WORD, WORD>& ret_map);
	bool getFullMArrayBeforeBV(int tbv1, int tbv2, QList<int> num_list, 
								FrameInf::M_ARR_DATA& ret_map, QStringList& tbv, QStringList& ret_str_list);
	BKOIInfDescriptor& getBKOIDesc();
	const MCA_DESC_MAP& getMCADescMap() const
	{
		return mca_desc_map;
	}
private:
	BKOIInfDescriptor bkoi_desc;
	quint32 frames_max;
	QMutex mutex;
	QString fetchCBKInf(const QByteArray& receive_inf, FrameInf& fi);
	bool not_full;
	int prev_bv;
	QString setMode(const QString& mode);
	void mergeCBKInfMaps(QMap<int, QMap<WORD, WORD> >& main_map, const QMap<int, QMap<WORD, WORD> >& add_map) const;
	boost::circular_buffer<FrameInf> frames_inf;
	QList<int> par_rez;
	MCA_DESC_MAP mca_desc_map;
	//Массив связи номера массива М с типом индентификатора(ИД/ИДП) и номером слова;
	QMap<int, QPair<int, int> > m_id_arr;
	QMap<int, int> m_msg_count;
	QStringList modes;
	QString cur_mode;
signals:
	void toProtocol(QString str);
	void frameReceived(FrameInf* fi, bool sync_flag);
};

class VchEventData
{
public:
	typedef QMap<int, QMap<int, QVariant> > M_CI_ET;
	VchEventData(const M_CI_ET& vch_data,  int start_bv = -1, int stop_bv = 0, int ev_num = 0, QString desc = "") 
	{
		if((stop_bv > 10) && !start_bv)
			start_bv = stop_bv - 10;

		this->start_bv = start_bv;
		this->stop_bv = stop_bv;
		this->vch_data = vch_data;
		this->desc = desc;
		this->ev_num = ev_num;
	}
	const M_CI_ET& getVCHData() const
	{
		return vch_data;
	}
	int getStopBV() const
	{
		return stop_bv;
	}
	int getStartBV() const
	{
		return start_bv;
	}
	QString getDesc() const
	{
		return desc;
	}
	int getEvNum() const
	{
		return ev_num;
	}
private:
	QString desc;
	int start_bv;
	int stop_bv;
	int ev_num;
	M_CI_ET vch_data;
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

class CtrlVchClass : public QObject
{
	Q_OBJECT
public:
	CtrlVchClass(QObject* parent = 0);
	void stopCheck();
	bool readData(const QString& fname, const QVariantList& steps);
	bool setData(const QList<VchEventData>& data)
	{
		QMutexLocker lock(&mtx);
		vch_ev_list = data;
	}
	bool isRunning()
	{
		QMutexLocker lock(&mtx);
		return !vch_ev_list.isEmpty();
	}
	void setMcaDescMap(const MCA_DESC_MAP& desc_map)
	{
		this->desc_map = desc_map;
	}
	int stepsErrorCount(const QVariantList& steps);
private:
	boost::property_tree::wptree pt;
	QMap<int, int> steps_res;
	QMutex mtx;
	QString header_str;
	QString end_str;
	QString name;
	MCA_DESC_MAP desc_map;
	QList<VchEventData> vch_ev_list;
	bool checkData(const VchEventData& vch_data, ProcessFrameInf& pfi, QString& ret_str);
	bool readXML(QString fname);
	void addEtValsByType(const QString& val, WordInf::TYPES type, 
						QMap<int, QVariant>& m_arr_data, int arr_ind, int flags);
	void addEtValsByTypeOnlyWords(const QString& val, WordInf::TYPES type, 
						QMap<WORD, WORD>& m_arr_data, int arr_ind, int flags);
										
public slots:
	void ctrlData(ProcessFrameInf& pfi, int bv);
signals:
	void toProtocol(QString msg);
};


#endif