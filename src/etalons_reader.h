#pragma once
#include <QtCore>
#include <QSettings>
#include <QVariantList>
#include <QVariantMap>
#include <boost/tuple/tuple.hpp>

class EtalonsReader
{
	public:
		/*список всех эталонов
		 * ZERO_LEVEL - Уровень лог. "0"
		 * HIGH_LEVEL - Уровень лог. "1"
		 * PULSE_WIDTH - Длительность импульса
		 * PULSE_RT - Длительность фронта (RT - RISE TIME)
		 * PULSE_FT - Длительность среза (FT - FALL TIME)
		 * CLOCK_WIDTH - Длительность тактовых импульсов
		 * RT_CLOCK_DEL - Задержка фронта относительно фронта ТИ
		 * FT_CLOCK_DEL - Задержка спада относительно фронта ТИ
		 * PULSE_TIME  - Период повторения
		 */
		enum et_name{ZERO_LEVEL,HIGH_LEVEL,PULSE_WIDTH,PULSE_RT,PULSE_FT,CLOCK_WIDTH,RT_CLOCK_DEL,FT_CLOCK_DEL};
		typedef QMap<et_name,QVariant> etalon_map;
		EtalonsReader(QString path): etalons(path, QSettings::IniFormat)
		{
			etalons.setIniCodec("UTF-8");

			names_map.insert(ZERO_LEVEL, "zero_lvl");
			names_map.insert(HIGH_LEVEL, "high_lvl");
			names_map.insert(PULSE_WIDTH, "pulse_width");
			names_map.insert(PULSE_RT, "pulse_rt");
			names_map.insert(PULSE_FT, "pulse_ft");
			names_map.insert(CLOCK_WIDTH, "clock_width");
			names_map.insert(RT_CLOCK_DEL, "rt_clock_del");
			names_map.insert(FT_CLOCK_DEL, "ft_clock_del");

			translate_map.insert("СИ", "SI");
			translate_map.insert("КИ", "KI");
			translate_map.insert("ТИ", "TI");
			translate_map.insert("СР", "SR");
		}
		QString compareValuesList(QString table_name, etalon_map values_map, QString group_name = "", int vk = -1)
		{
			QString ret_str = "";
			QString type_name = "";
			try
			{
				if(table_name.isEmpty())
					throw std::exception("Не задано имя таблицы с эталонными значениями");

				if(!etalons.childGroups().contains(table_name))
					throw std::exception(QString("таблица %1 с эталонными значениями отсутствует").arg(table_name).toUtf8());
				QString full_name = table_name;
				if(!group_name.isEmpty())
				{
					QStringList tmp_list = group_name.split("/");
					type_name = tmp_list.last();
					if(translate_map.contains(type_name))
					{
						tmp_list.removeLast();
						tmp_list.push_back(translate_map.value(type_name));
					}
					full_name += QString("/%1").arg(tmp_list.join("/"));
					etalons.beginGroup(full_name);
					if(etalons.allKeys().isEmpty())
						throw std::exception(QString("в таблице %1 отсутствуют данные по %2").arg(table_name).arg(group_name).toUtf8());
					etalons.endGroup();
				}
				for(auto i=values_map.begin(); i!=values_map.end(); i++) 
				{
					QString par_name = QString("%1/%2").arg(full_name).arg(names_map[i.key()]);
					etalons.beginGroup(par_name);
					
					bool compare_res = true;
					bool l_state = etalons.value("l_state").toBool();
					bool r_state = etalons.value("r_state").toBool();
					QString name = etalons.value("name").toString();
					QVariant left = etalons.value("left");
					QVariant right = etalons.value("right");
					QString dim = etalons.value("dim").toString();
					QString main_str = (vk != -1) ? QString("%1 %2 %3 НЕ НОРМА").arg(name).arg(type_name).arg(vk) : QString("Ошибка: уход за допуски параметра \"%1\"").arg(name);
					if(left.canConvert(i.value().type()) && right.canConvert(i.value().type()))
					{
						if(i.value().type() == QVariant::Int)
							compare_res = compareTwoValues<int>(i.value(),left,right,l_state,r_state);
						else
						{
							if(i.value().type() == QVariant::Double)
								compare_res = compareTwoValues<double>(i.value(),left,right,l_state,r_state);
							else
								ret_str += QString("\nОшибка: тип данных не подходит для сравнения(необходим int или double); тип входных данных %1").arg(i.value().type());
						}
						if(!compare_res)
							ret_str += QString("\n%1, значение эталона от: %2  до %3, %4, действ. знач. %5;").arg(main_str)
																											 .arg(left.toString())
																											 .arg(right.toString())
																											 .arg(dim)
																											 .arg(i.value().toString());
		
					}
					else
						ret_str += QString("\nОшибка: не совпадение типов данных для параметра %1;").arg(par_name /*name*/);
					
					etalons.endGroup();
				}
			}
			catch(std::exception& err)
			{
				return QString("Ошибка исполнения функции: %1").arg(err.what());
			}
			return ret_str;
		}
		typedef boost::tuple<QString/*имя*/, QString/*размерность*/, double/*значение*/> ParamData;
		template<typename T>
		static bool compareTwoValues(const QVariant& _val, const QVariant& _left, const QVariant& _right,  const bool& l_state=false, const bool& r_state=false)
		{
			T val = _val.value<T>();
			T left = _left.value<T>();
			T right = _right.value<T>();
			return ( ((l_state) ? (left <= val) : (left < val)) && ((r_state) ? (right >= val) : (right > val)) );
		}
	private:
		QMap<int, QString> names_map;
		QMap<QString, QString> translate_map;
		QSettings etalons;
};
