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
	bool readXML()
	{
		ResourceLoader res_loader;
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
		QString res_data_str = static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_MCHI", L"MCHI"));
		if (res_data_str.isEmpty())
			return false;

		int size = res_data_str.size();
		std::wstringstream dataStream;
		dataStream.write(res_data_str.toStdWString().c_str(), size);

		using namespace boost::property_tree;
		try
		{
			read_xml(dataStream, pt);
			auto doc = pt.get_child(L"document");

			BOOST_FOREACH(const wptree::value_type& par_inf, doc)
			{
				if(!par_inf.first.compare(L"par"))
					continue;
			
				MchiParInf mpi;
				int num = par_inf.second.get<int>(L"<xmlattr>.num", -1);
				mpi.name = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.name", L"")).toStdString();
				mpi.desc = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.desc", L"")).toStdString();
				mpi.msg_num = par_inf.second.get<int>(L"<xmlattr>.msg_num", -1) - 1;
				mpi.st_word = par_inf.second.get<int>(L"<xmlattr>.st_word", -1) - 1;
				mpi.end_word = par_inf.second.get<int>(L"<xmlattr>.end_word", -1) - 1;
				mpi.st_bit = par_inf.second.get<int>(L"<xmlattr>.st_bit", -1);
				mpi.end_bit = par_inf.second.get<int>(L"<xmlattr>.end_bit", -1);
				mpi.dem = par_inf.second.get<double>(L"<xmlattr>.dem", 1.0);
				mpi.abbr = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.abbr", L"")).toStdString();
				mpi.is_int = par_inf.second.get<bool>(L"<xmlattr>.is_int", false);
				mpi.err = par_inf.second.get<double>(L"<xmlattr>.err", 0);

				BOOST_FOREACH(const wptree::value_type& valNode, par_inf.second)
				{
					if(valNode.first.compare(L"VALUE"))
						continue;

					int def_val = valNode.second.get<int>(L"<xmlattr>.val", -1);
					std::wstring def_val_desc = valNode.second.data();
					mpi.def_vals.insert(def_val, QString().fromStdWString(def_val_desc));
				}

				mchi_inf_map[num] = mpi;
			}
			return true;
		}
		catch(const std::exception& ex)
		{
			errStr = ex.what();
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
	QString getErrStr() const
	{
		return errStr;
	}
private:
	boost::property_tree::wptree pt;
	std::map<int, MchiParInf> mchi_inf_map;
	QString errStr;
};

#endif