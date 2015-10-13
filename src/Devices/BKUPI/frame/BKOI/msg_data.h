#ifndef MSG_DATA_H
#define MSG_DATA_H 

#include "fm_o1_dll/functions_dll.h"
#include <qstringlist.h>
#include <qmap.h>

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>


class MsgDataCompareClass
{
public:
	MsgDataCompareClass();
	bool findInEtalons(const std::map<int, MsgParam>& aim_data);
	QString compareData(const QList<int>& compare_params, 
						const std::map<int, MsgParam>& et,
						const std::map<int, MsgParam>& aim_data);
	void setEtalon(const std::vector<std::map<int, MsgParam> >& etalon);
	QString msgToString(const std::map<int, MsgParam>& msg, 
							const QList<int>& compare_params);
private:
	QMap<int, QString> desc_map;
	std::vector<std::map<int, MsgParam> > et_vect;
private:
	void createDescMap();
};

class BKOI_Etalon_XmlParser
{
public:
	BKOI_Etalon_XmlParser(){};
	void readData(const QString& data_str, std::vector<std::map<int, MsgParam> >& et_vect);
private:
	boost::property_tree::wptree pt;
};

#endif