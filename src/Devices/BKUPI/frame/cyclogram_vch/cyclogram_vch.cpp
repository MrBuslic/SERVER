#include "cyclogram_vch.h"
#include <qfile.h>

CtrlVchClass::CtrlVchClass(QObject* parent) : QObject(parent)
{
	header_str =	"\n*** ------------- *** КОНТРОЛЬ ЦИКЛОГРАММЫ ВЧ *** ------------- *** ";
	end_str =		"*** ------------- *** ----------------------- *** ------------- *** ";
}

bool CtrlVchClass::checkData(const VchEventData& vch_data, ProcessFrameInf& pfi, QString& ret_str)
{
	ret_str += header_str;

	bool tmp_res = true;
	const VchEventData::M_CI_ET& etalon = vch_data.getVCHData();

	FrameInf::M_ARR_DATA values;
	QStringList tbv;
	QStringList res_list;
	QList<int> keys = etalon.keys();
	if(etalon.contains(ProcessFrameInf::M6))
	{
		tmp_res = pfi.checkUKPData(etalon[ProcessFrameInf::M6], vch_data.getStartBV(), 
												vch_data.getStopBV(), ret_str);
		keys.removeOne(ProcessFrameInf::M6);
	}

	if(!pfi.getFullMArrayBeforeBV(vch_data.getStartBV(), vch_data.getStopBV(), keys, values, tbv, res_list))
	{
		//ret_str += res_list.join("\n");
		ret_str += "\nОшибка при сборе исходных данных.";
		tmp_res = false;
	}
	else
	{
		for(auto et_itr(etalon.begin()), et_end(etalon.end());  et_itr != et_end; ++et_itr)
		{
			int ind = et_itr.key();
			if(!values.contains(ind))
			{
				ret_str += QString("\nОтсутствет массив М%1").arg(ind + 1);
				tmp_res = false;
				continue;
			}
			const QMap<WORD, WORD>& receive_vals = values.value(ind);
	
			MArray::ERR_TYPE err;
			QString compare_res = pfi.compareData(receive_vals, et_itr.value(), ind, err);
		
			if(!compare_res.isEmpty())
			{
				ret_str += "\n" + compare_res;
				tmp_res = false;
				continue;
			}
			/*else
			{
				ret_str += QString*("\n" + "Контроль массива М%1 - успех");
			}*/
		}
	}
		
	ret_str += QString("\n==== Пункт %1 (%2) - %3\n%4")
						.arg(vch_data.getEvNum())
						.arg(vch_data.getDesc())
						.arg(tmp_res ? "УСПЕХ" : "ОШИБКА")
						.arg(end_str);
	return tmp_res;
}

void CtrlVchClass::ctrlData(ProcessFrameInf& pfi, int bv)
{
	
	QMutexLocker lock(&mtx);
	if(vch_ev_list.isEmpty())
		return;


	int first_bv = vch_ev_list.begin()->getStopBV();
	if(bv < first_bv)
		return;

	bool last_skip = false;

	///Если бортовое время ушло дальше пункта циклограммы
	VchEventData itr = vch_ev_list.takeFirst();
	while(bv > first_bv)
	{
		QString ret_str = header_str;
		ret_str += QString("==== Пункт %1 (%2) - ПРОПУЩЕН\nБортовое время %3(кол. дискрет %4) "\
							"превысило ожидаемое %5(кол. дискрет %6)\n%7")
							.arg(itr.getEvNum())
							.arg(itr.getDesc())
							.arg(QTime(0,0,0,0).addSecs(bv * 4).toString("hh:mm:ss"))
							.arg(bv)
							.arg(QTime(0,0,0,0).addSecs(first_bv * 4).toString("hh:mm:ss"))
							.arg(first_bv)
							.arg(end_str);
		
		steps_res.insert(itr.getEvNum(), 1);

		toProtocol(ret_str);
		if(!vch_ev_list.isEmpty())
		{
			itr = vch_ev_list.takeFirst();
			first_bv = itr.getStopBV();
		}
		else
		{
			last_skip = true;
			break;
		}
	}

	QString ret_str = "";
	if(!last_skip)
		steps_res.insert(itr.getEvNum(), !checkData(itr, pfi, ret_str));
	
	QList<int> vals = steps_res.values();
	int count_err = std::accumulate(vals.begin(), vals.end(),  0);

	if(vch_ev_list.isEmpty())
		ret_str += QString("\n\nКонтроль циклограммы %1 - завершен. %2НОРМА")
						.arg(name).arg(count_err ? "НЕ " : "");

	toProtocol(ret_str);
}


bool CtrlVchClass::readData(const QString& fname, const QVariantList& steps)
{
	QMutexLocker lock(&mtx);
	//для новой циклограммы очищаем список результатов и сбрасывается счетчик пунктов
	steps_res.clear();
	vch_ev_list.clear();
	
	ResourceLoader res_loader;
	QString path = fname;
	if(!fname.contains(QRegExp("^\\w\\:.*")))
			path = QCoreApplication::applicationDirPath() + "/" + fname;

	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QFile file(path);
	if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		toProtocol(QString("Ошибка открытия файла %1:\n%2").arg(file.fileName()).arg(file.errorString()));
		return false;
	}
	QString res_data_str = file.readAll();
	file.close();
			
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
			if(par_inf.first.compare(L"step"))
				continue;
			
			int step_num = par_inf.second.get<int>(L"<xmlattr>.num", -1);

			if(!steps.contains(step_num))
				continue;

			int start_bv = par_inf.second.get<int>(L"<xmlattr>.start_bv", 0);
			int stop_bv = par_inf.second.get<int>(L"<xmlattr>.stop_bv", 0);
			QString desc = QString().fromStdWString(par_inf.second.get<std::wstring>(L"<xmlattr>.desc", L""));

			VchEventData::M_CI_ET arr_data;

			BOOST_FOREACH(const wptree::value_type& mNode, par_inf.second)
			{
				if(mNode.first.compare(L"m"))
					continue;

				int m_num = mNode.second.get<int>(L"<xmlattr>.num", 0) - 1;
				QMap<int, QVariant> m_arr_data;

				BOOST_FOREACH(const wptree::value_type& valNode, mNode.second)
				{
					if(valNode.first.compare(L"etalon"))
						continue;

					int word_num = valNode.second.get<int>(L"<xmlattr>.word", 0) - 1;
					QString value = QString().fromStdWString(valNode.second.get<std::wstring>(L"<xmlattr>.value", L""));
					if(m_num != ProcessFrameInf::M6)
					{
						WordInf::TYPES et_type = WordInf::WORD_TYPE;
						int et_flags = 0;
					
						if(desc_map.contains(m_num))
						{
							et_type = desc_map.value(m_num).getWordType(word_num);

							if(et_type == WordInf::WORD_TYPE)
								et_flags =  desc_map.value(m_num).getWordFlags(word_num);
						}
						m_arr_data.insert(word_num, value);
					}
					else
					{
						
						QStringList vals = value.split(UkpDataChecker::getSeparator());
						if(vals.count() == 3)
						{
							m_arr_data.insert(word_num, QVariantList()	<< vals[0].toUInt() 
																		<< vals[1].toUInt() 
																		<< vals[2]);
						}
						else
							toProtocol(QString("Неправильный формат эталона для УКП %1(слово %2) " \
								", требуется : номер кадра|номер параметра|эталон")
											.arg(value).arg(word_num));
					}
					
				}

				arr_data.insert(m_num, m_arr_data);
			}

			unsigned short start_bv_word = start_bv / 4;
			unsigned short stop_bv_word = stop_bv/ 4;

			vch_ev_list.push_back(VchEventData(arr_data, start_bv_word, stop_bv_word, step_num,  
									QString("БВ(%1-%2) %3")
									.arg(QTime(0,0,0,0).addSecs(start_bv).toString("hh:mm:ss"))
									.arg(QTime(0,0,0,0).addSecs(stop_bv).toString("hh:mm:ss"))
									.arg(desc)));
		}
		return true;
	}
	catch(const std::exception& ex)
	{
		toProtocol(ex.what());
		return false;
	}
	return true;
}

void CtrlVchClass::stopCheck()
{	
	QMutexLocker lock(&mtx);

	if(vch_ev_list.isEmpty())
		toProtocol(QString("Контроль циклограммы %1 - УЖЕ завершен.").arg(name));
	else
	{
		vch_ev_list.clear();
		QList<int> vals = steps_res.values();
		int count_err = std::accumulate(vals.begin(), vals.end(),  0);
		toProtocol(QString("Контроль циклограммы %1 - прерван. \nТекущий результат проверки %2НОРМА")
						.arg(name).arg(count_err ? "НЕ " : ""));
	}		
}

int CtrlVchClass::stepsErrorCount(const QVariantList& steps)
{
	QMutexLocker lock(&mtx);

	if(steps_res.isEmpty())
	{
		toProtocol("Результаты проверки циклограммы отсутствуют. Возможно оператор ЦИКЛОГРАММА_ВЧ_КОНТРОЛЬ не запускался");
		return false;
	}

	int res = 0;

	foreach(const QVariant& step, steps)
	{
		int ind = step.toInt();
		if(!steps_res.contains(ind))
		{
			toProtocol(QString("Результат проверки пункта %1 отсутствует.").arg(ind));
			++res;
		}
		else
			res += steps_res.value(ind);
	}

	return res;
}
