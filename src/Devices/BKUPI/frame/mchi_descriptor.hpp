#ifndef MCHI_DESCRIPTOR_HPP
#define MCHI_DESCRIPTOR_HPP

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>
#include <string>
#include <map>
#pragma warning (push, 0)
#include <qmap.h>
#include <ResManager.h>
#include <qtextcodec.h>
#pragma warning (pop)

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
		///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
		QTextCodec* codec = QTextCodec::codecForName("UTF-8");
		
		QString res_data_str = codec->fromUnicode(static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_MCHI", L"MCHI")));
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
		T et_val =  et.value<T>() * T(mpi.dem);
		T tmp_err = err.value<T>();
		if((real_val < (et_val - tmp_err)) || (real_val > (et_val + tmp_err)))
		{
			QString str_val = "", et_str_val = "";
			if(!mpi.def_vals.isEmpty())
			{
				et_str_val = QString("%1(%2)").arg(et_val).arg(mpi.def_vals.contains(WORD(et_val)) ? mpi.def_vals[WORD(et_val)] : "Неизвестное значение");
				if(!mpi.def_vals.contains(WORD(real_val)))
				{
					str_val = QString("%1(%2)").arg(real_val).arg("Неизвестное значение");
					et_str_val = "\nДопустимые значения:";
					for(auto itr(mpi.def_vals.begin()), end(mpi.def_vals.end()); itr != end; ++itr)
						et_str_val += QString("\n%1(%2)").arg(itr.key()).arg(itr.value());
				}
				else
					str_val = QString("%1(%2)").arg(real_val).arg(mpi.def_vals[WORD(real_val)]);

				err_str = QString("\nНесовпадение параметра %1(%2) действ. знач. %3 с эталоном %4").arg(QString().fromStdString(mpi.name)).arg(QString().fromStdString(mpi.desc)).arg(str_val).arg(et_str_val);
			}
			else
			{
				str_val = QString("%1%2").arg(real_val).arg(QString::fromStdString(mpi.abbr));
				if(tmp_err)
				{
					err_str = QString("\nВыход параметра %1(%2) действ. знач. %3 за пределы при текущем эталоне(от %4 до %5)")
						.arg(QString().fromStdString(mpi.name))
						.arg(QString().fromStdString(mpi.desc))
						.arg(str_val)
						.arg(et_val - tmp_err)
						.arg(et_val + tmp_err);
				}
				else
				{

					err_str = QString("\nНесовпадение параметра %1(%2) действ. знач. %3 эталон %4")
						.arg(QString().fromStdString(mpi.name))
						.arg(QString().fromStdString(mpi.desc))
						.arg(str_val)
						.arg(et_val);
					
				}
			}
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