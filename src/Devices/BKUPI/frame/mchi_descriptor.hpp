#ifndef MCHI_DESCRIPTOR_HPP
#define MCHI_DESCRIPTOR_HPP

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>
#include <string>
#include <map>

struct MchiParInf
{
public:
	MchiParInf()
	{
	}
	std::string name;//имя
	std::string desc;//описание
	int msg_num;//номер сообщения
	int st_word;//номер начального слова
	int end_word;//номер конечного слова
	int st_bit;//номер начального бита
	int end_bit;//номер конечного бита
	double err;//погрешность
	double dem;//ЦМР
	bool is_int;//признак вещественного числа
	std::string abbr;//размерность
	QMap<WORD, QString> def_vals;
};


class Mchi_Descriptor
{
public:
	Mchi_Descriptor()
	{

	}
	bool readXML(std::string filename)
	{
		using namespace boost::property_tree;
		try
		{
			
			read_xml(filename, pt);
			auto doc = pt.get_child("document");

			BOOST_FOREACH(ptree::value_type &par_inf, doc)
			{
				if(!par_inf.first.compare("par"))
					continue;
			
				MchiParInf mpi;
				int num = par_inf.second.get<int>("<xmlattr>.num", -1);
				mpi.name = par_inf.second.get<std::string>("<xmlattr>.name", "");
				mpi.desc = par_inf.second.get<std::string>("<xmlattr>.desc", "");
				mpi.msg_num = par_inf.second.get<int>("<xmlattr>.desc", -1) - 1;
				mpi.st_word = par_inf.second.get<int>("<xmlattr>.st_word", -1) - 1;
				mpi.end_word = par_inf.second.get<int>("<xmlattr>.end_word", -1) - 1;
				mpi.st_bit = par_inf.second.get<int>("<xmlattr>.st_bit", -1);
				mpi.end_bit = par_inf.second.get<int>("<xmlattr>.end_bit", -1);
				mpi.dem = par_inf.second.get<double>("<xmlattr>.dem", 1.0);
				mpi.abbr = par_inf.second.get<std::string>("<xmlattr>.abbr", "");
				mpi.is_int = par_inf.second.get<bool>("<xmlattr>.is_int", false);
				mpi.err = par_inf.second.get<double>("<xmlattr>.err", 0);

				mchi_inf_map[num] = mpi;
			}
			return true;
		}
		catch(const std::exception&)
		{
			return false;
		}
	}
	std::map<int, MchiParInf> getMCHIInf()
	{
		return mchi_inf_map;
	}
	template<typename T>
	static QString compareWithLimit(const QVariant& val, const QVariant& et, const QVariant& err, const MchiParInf& mpi)
	{
		QString err_str = "";
		T real_val = val.value<T>() * T(mpi.dem);
		T et_val =  et.value<T>();
		T dim = err.value<T>();
		if(!(real_val > (et_val - dim)) && (real_val < (et_val + dim)))
		{
			QString str_val = (mpi.def_vals.contains(real_val)) ? QString("%1(%2)").arg(real_val).arg(mpi.def_vals[real_val]) 
																: QString("%1%2").arg(real_val).arg(QString::fromStdString(mpi.abbr));
			
			QString et_str_val = (dim) ? QString("допустимые пределы(от %1 до %2)").arg(et_val - dim).arg(et_val + dim)
									   : "допустимый предел " + (mpi.def_vals.contains(et_val) ? QString("%1(%2)").arg(et_val).arg(mpi.def_vals[et_val]) : QString::number(et_val));
			
			err_str += QString("Выход параметра %1(%2) действ. знач. %3 за %4").arg(QString().fromStdString(mpi.name)).arg(QString().fromStdString(mpi.desc)).arg(str_val).arg(et_str_val);
		}
		return err_str;
	}
private:
	boost::property_tree::ptree pt;
	std::map<int, MchiParInf> mchi_inf_map;
};

#endif