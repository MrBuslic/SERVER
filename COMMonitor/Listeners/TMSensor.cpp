#include "TMSensor.h"
#include <OKReader.h>
#include <numeric>
#include <qsettings.h>
#include <qcoreapplication.h>
#include <qdir.h>
#include <qdatetime.h>

QMap<int, SensorData*> getSensorListByNums(const QVariantList& ok_list)
{
	OKController ctrl;
	QMap<int, SensorData*> ret_map;
	foreach(QVariant ok, ok_list)
	{
		int ok_num = ok.toUInt();
		const OKDesc* ok_desc = ctrl.getDescByNom(ok_num);
		if(!ok_desc)
			continue;

		std::pair<unsigned short, unsigned short> bits = ok_desc->get<3>().bits;
		unsigned short adr = ok_desc->get<0>();
		unsigned short sub = ok_desc->get<1>();
		unsigned short word = ok_desc->get<2>();
		ret_map.insert(ok_num, new SensorData(adr, sub, word, bits.first, bits.second, 0.0, 
						ok_num, ok_desc->get<3>().full_comment));
	}
	return ret_map;
}

void SKUData::setData(const int& ok, const QVariantList& ok_list)
{
	OKController ctrl;

	const OKDesc* ok_desc = ctrl.getDescByNom(ok);
	if(!ok_desc)
		return;

	adr = ok_desc->get<0>();
	sub = ok_desc->get<1>();
	word = ok_desc->get<2>() - 1;
	mask = 0x1 << ok_desc->get<3>().bits.first;

	foreach(const QVariant ok, ok_list)
		sensors_ok_list.push_back(ok.toUInt());
}

bool SKUData::updateSkuState(const OMNI_msg& mko_msg)
{
	if((mko_msg.addr == adr) && (mko_msg.saddr == sub) && (mko_msg.words.count() > word))
	{
		quint16 val = mko_msg.words[word].toUInt();
		cur_state = (val & mask);
		return cur_state;
	}

	return false;
}


void SensorData::updateTM(const int& id, const QVariantList& vals)
{
	if(this->id != id)
		return;

	if(vals.count() < word_num)
		throw ListenerError(QString("TMSensor: Неверная длина сообщения %1, требуется %2")
							.arg(vals.count()).arg(word_num).toStdString().c_str());

	quint16 val = vals[word_num - 1].toUInt();

	int s = (16 - hi_bit);
	quint16 tm_word = ((val << s) >> (s + low_bit));

	int tmp = ((hi_bit - low_bit) + 1);
	switch(tmp)
	{
		case 10: tm = ((tm_word & 1) * 0.5) + (tm_word >> 1) - 273; break;
		case 11: tm = ((tm_word & 3) * 0.25) + (tm_word >> 2) - 273; break;
		default:
		{
			if(tm_word == 0x7FF)//проверка на исправность
			{
				work = false;
				err_count++;
				return;
			}
			else if (!work)
			{
				work = true;
				err_count = 0;
			}
			//из процесса СОТРа взял
			if(tm_word & 0x800)
				tm_word  = ((~tm_word + 1) & 0x7FF);//переводим из доп. кода

			tm = tm_word * dem;
		}
	};	
}

PanelData::PanelData(QObject* _parent, const QString& _name, const int _num, 
					const QMap<int, SensorData*>& _sensor_map) 
	: name(_name), on_sensors(_sensor_map), num(_num), parent(_parent)
{
	for(auto itr(on_sensors.begin()), end(on_sensors.end()); itr != end; ++ itr)
	{
		if(!id_list.contains(itr.value()->getId()))
			id_list.push_back(itr.value()->getId());
	}
}

PanelData::~PanelData()
{
	for(auto itr(on_sensors.begin()), end(on_sensors.end()); itr != end; ++ itr)
		delete itr.value();
		
	on_sensors.clear();

	for(auto itr(off_sensors.begin()), end(off_sensors.end()); itr != end; ++ itr)
		delete itr.value();
		
	off_sensors.clear();
}

double PanelData::getAverageTM(QFile* file)
{
	QString str = "";
	double val = 0.0;
	QList<int> ok_list;
	int working_count = 0;
	for(auto itr(on_sensors.begin()), end(on_sensors.end()); itr != end; ++itr)
	{
		if ((*itr)->isWork())
		{
			val += (*itr)->getTM();
			working_count++;
		}
		else
		{
			if ((*itr)->getErrCount() > 2)
			ok_list.push_back((*itr)->getOKNum());
			/*QMetaObject::invokeMethod(parent, "toProtocolList", Qt::QueuedConnection, 
				Q_ARG(QVariantList, QVariantList() << QString((*itr)->getDesc() + " неисправен")));*/
		}
		if(file)
			str += QString("%1|").arg((*itr)->isWork() ? QString::number((*itr)->getTM()) : "n/a");
	}
	str.chop(2);
	if(file)
		file->write(str.toUtf8());
	
	if(!ok_list.isEmpty())//отключаем из расчета нерабочие датчики
		setSensorsStates(ok_list, false);

	return val / working_count;
}

void PanelData::updateTM(const int& id, const QVariantList& vals)
{
	if(!id_list.contains(id))
		return;

	for(auto itr(on_sensors.begin()), end(on_sensors.end()); itr != end; ++itr)
		(*itr)->updateTM(id, vals);

	/*for(auto itr(off_sensors.begin()), end(off_sensors.end()); itr != end; ++itr)
	{
		if(!(*itr)->isWork())
			QMetaObject::invokeMethod(parent, "toProtocolList", Qt::QueuedConnection, 
				Q_ARG(QVariantList, QVariantList() << QString((*itr)->getDesc() + " неисправен")));
	}*/
}

void PanelData::setSensorsStates(const QList<int>& ok_list, bool state)
{
	if(state)
	{
		for(auto itr(ok_list.begin()), end(ok_list.end()); itr != end; ++itr)
		{
			if(!on_sensors.contains(*itr) && off_sensors.contains(*itr))
				on_sensors.insert(*itr, off_sensors.take(*itr));
		}
	}
	else
	{
		for(auto itr(ok_list.begin()), end(ok_list.end()); itr != end; ++itr)
		{
			if(!off_sensors.contains(*itr) && on_sensors.contains(*itr))
				off_sensors.insert(*itr, on_sensors.take(*itr));
		}
	}
}

TMS_Listener::TMS_Listener(QObject* parent) 
	: QObject(parent), 
	st_path(QCoreApplication::applicationDirPath() + "/sensors.ini")
{
	QDir dir(QCoreApplication::applicationDirPath() + "/TM_LOG");
	if(!dir.exists())
		dir.mkpath(dir.absolutePath());

	//QString tm_log = QString("%1/%2_tm.log").arg(dir.absolutePath())
	//		.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"));

	//file.setFileName(tm_log);
	//file.open(QIODevice::WriteOnly | QIODevice::Text);

	//формирование списка панелей(групп)
	QSettings st(st_path, QSettings::IniFormat);
	st.setIniCodec("UTF-8");
	if(!QFile::exists(st_path))
		createDefValues();
	
	createSKUData();

	QStringList gr_list = st.childGroups();
	gr_list.removeAll("service_data");

	int num = 0;
	foreach(const QString& gr_name, gr_list)
	{
		try
		{
			st.beginGroup(gr_name);
			panel_list.push_back(new PanelData(this, st.value("desc").toString(), ++num,
									getSensorListByNums(st.value("ok_list").toList()))
								);

			st.endGroup();
		}
		catch(const std::exception& exp)
		{
			QMetaObject::invokeMethod(parent, "toProtocolList", Qt::QueuedConnection, 
				Q_ARG(QVariantList, QVariantList() << QString(exp.what()) ) );
		}
	}

	//запись списка панелей(групп) в файл журналирования ТМ
	//QStringList p_list;
	//getPanelNames(p_list);
	//QString tmp_str = "";
	//num = 0;
	//foreach(const QString& str, p_list)
	//	tmp_str += QString("\t%1: %2").arg(++num).arg(str);

	//file.write(tmp_str.toUtf8());
	//file.flush();

	foreach(const PanelData* p, panel_list)
	{
		foreach(const int& id, p->getIdList())
		{
			if(!id_list.contains(id))
				id_list.push_back(id);
		}
	}
}

void TMS_Listener::Commit(const OMNI_msg::SPtr& mko_msg) 
{
	unsigned short id = ((mko_msg->addr << 8) | mko_msg->saddr);
	if(!id_list.contains(id))
		return;
	if (mko_msg->words.isEmpty())
		return;
	/*if(!mko_msg->words.isEmpty())
	{
		QString tmp_words_str = "";
		int i = 0;
		foreach(QVariant val, mko_msg->words)
			tmp_words_str += QString("№%1: 0x%2 ").arg(++i).arg(val.toUInt(), 4, 16, QChar('0'));
	
		//отладочный вывод слов
		file.write(QString("\nADR: %1 SUBADR: %2 WORDS: %3\n").arg(mko_msg->addr).arg(mko_msg->saddr).arg(tmp_words_str).toUtf8());
	}*/
	//проверка состояния СКУ СГО и обновления списка доступных датчиков
	bool prev_state = sku_reserve.getState();
	if(prev_state != sku_reserve.updateSkuState(*mko_msg))
	{
		for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++itr)
			(*itr)->setSensorsStates(sku_reserve.getOKList(), sku_reserve.getState());
	}

	prev_state = sku_main.getState();
	if(prev_state != sku_main.updateSkuState(*mko_msg))
	{
		for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++itr)
			(*itr)->setSensorsStates(sku_main.getOKList(), sku_main.getState());
	}
	///////////////////////////////////////////////////////////////////////////////////////

	//file.write(QDateTime::currentDateTime().toString("hh:mm:ss dd.MM.yyyy ").toUtf8());

	QVariantList _tm_list;

	std::vector<MsgFromTMDB> _msg_list;
	for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++itr)
	{
		//file.write(QString("\t%1: ").arg((*itr)->getNum()).toUtf8());
		(*itr)->updateTM(id, mko_msg->words);
		//tm_list.push_back((*itr)->getAverageTM(&file));
		double tmp_t = (*itr)->getAverageTM(nullptr);
		_tm_list.push_back(tmp_t);
		MsgFromTMDB tmp_msg;
		tmp_msg.dt = (long long)(QDateTime::currentMSecsSinceEpoch());
		tmp_msg.tm_code = 100 + (*itr)->getNum();
		tmp_msg.value = tmp_t;
		_msg_list.push_back(tmp_msg);
	}
	//file.write("\n");

	//file.flush();
	QMutexLocker lock(&tm_mutex);
	tm_list = _tm_list;
	msg_list = _msg_list;
	//emit tmChanged(tm_list);

}

void addSensorGroup(QSettings& st, const QString& name, const QString& desc_name, int& i,
					QVariantList ok_list)
{
	st.beginGroup(QString("%1_%2").arg(++i, 2, 10, QChar('0')).arg(name));
	st.setValue("ok_list", ok_list);
	st.setValue("desc", desc_name);

	st.endGroup();
}
void TMS_Listener::getPanelNames(QStringList& _panel_list)
{
	_panel_list.clear();
	foreach(const PanelData* p, panel_list)
		_panel_list.push_back(p->getName());
}

void TMS_Listener::createDefValues()
{
	QSettings st(st_path, QSettings::IniFormat);
	st.setIniCodec("UTF-8");
	int ind = 0;
	//5, 33, 36, 1, 3, 34, 2, 4 ,35
	addSensorGroup(st, "B_II", "Приборная панель БКУПИ", ind, QVariantList()<< 25650 << 25986 << 26022 
																			<< 25602 << 25626 << 25998 
																			<< 25614 << 25638 << 26010);

	addSensorGroup(st, "B_IV", "Приборная панель БРТК", ind, QVariantList()	<< 25662 << 25674 << 25686 
																			<< 26058 << 26070 << 26082 
																			<< 25698 << 26034 << 26046);

	addSensorGroup(st, "ONA_BKUPI", "ОНА АФС БКУПИ", ind, QVariantList() << 25926 << 25938 << 25974 
																		 << 26310 << 26322 << 26334);

	addSensorGroup(st, "ONA_BRTK", "ОНА АФС МТ БРТК", ind, QVariantList()	<< 25710 << 25722 << 25734 
																			<< 25746 << 25758 << 25770 
																			<< 26094 << 26106 << 26118 
																			<< 26130 << 26142 << 26154);

	addSensorGroup(st, "AFAR", "АФАР АТ БРТК", ind, QVariantList()	<< 25782 << 25794 << 25806 
																	<< 25818 << 25830 << 25842 
																	<< 25854 << 25866 << 25878 
																	 << 25902 << 25914
																	<< 26238 << 26250 << 26262
																	<< 26274 << 26286 << 26166
																	<< 26190 << 26226 << 26214
																	<< 26202 << 25890 << 26178
																	<< 26250 << 26298);

	addSensorGroup(st, "PPII", "Приборная панель БАО(АII)", ind, 
											QVariantList()	<< 17944 << 17960 << 17976 
															<< 17989 << 17990);

	addSensorGroup(st, "PPIV", "Приборная панель БАО(АIV)", ind, 
											QVariantList()	<< 17832 << 17848 << 17864 
															<< 17880 << 17896);
	addSensorGroup(st, "OS", "Оптические сети БАО", ind, 
									QVariantList()	<< 17572 << 17573 << 17574 
													<< 17575 << 17672 << 17688
													<< 17704 << 17720 << 17736
													<< 17752 << 17768 << 17784
													<< 17798 << 17800 << 17816
													<< 17901 << 17902 << 17903 
													<< 17942 << 17991 << 17992
													<< 17993 << 17994 << 17995
													<< 17661);

	//( ТП ГКМ, ТП ГКП, СГО, экран)
	addSensorGroup(st, "SGO", "СГО БАО", ind, QVariantList()<< 17000 << 17016 << 17032 
															<< 17048 << 17064 << 17080
															<< 17096 << 17112 << 17128
															<< 17144 << 17160 << 17176
															<< 17192 << 17208 << 17224
															<< 17256 << 17288 << 17304 
															<< 17320 << 17336 << 17352
															<< 17368 << 17384 << 17400 
															<< 17416 << 17432 << 17448 
															<< 17464 << 17480 << 17496
															<< 17512 << 17528 << 17567 
															<< 17568 << 17569 << 17570
															<< 17571 << 17624 << 17640 
															<< 17656 << 17820 << 17821
															<< 17822);
	//(ГТА+ОС)
	addSensorGroup(st, "RadOS_GTA", "Радиаторы ОС и ГТА", ind, 
								   QVariantList()	<< 17576 << 17592 << 17608 
													<< 17904);
	//(ОС ШПК, ОС УПК, БТ ШПк, БТ УПК, БАО-В, ФОП, НПШ)
	
	//(БН БВ)
	addSensorGroup(st, "SZK_BAO", "СЗК БАО(бленды)", ind, 
									QVariantList()	<< 17662 << 17663 << 17664 
													<< 17665 << 17666 << 17907
													<< 17908 << 17909 << 17910
													<< 17912 << 17928);
}

void TMS_Listener::createSKUData()
{
	struct
	{
		QVariant operator() (QSettings& st, const QString& name, const QVariant& def_val)
		{
			if(!st.contains(name))
				st.setValue(name, def_val);

			return st.value(name);
		}
	}checkVal;

	QSettings st(st_path, QSettings::IniFormat);
	st.setIniCodec("UTF-8");


	st.beginGroup("service_data");

	QVariantList res_sen_ok_list = QVariantList() << 17288 << 17304 << 17320 << 17336 
												   << 17352 << 17368 << 17384 << 17400
												   << 17416 << 17432 << 17448 << 17464 
												   << 17480 << 17496 << 17512 << 17528;

	sku_reserve.setData(checkVal(st, "SKU_RESERVE_ok", 2700).toUInt(), 
		checkVal(st, "SKU_RESERVE_sensors_ok_list", res_sen_ok_list).toList());	

	QVariantList main_sen_ok_list = QVariantList() << 17000 << 17016 << 17032 << 17048 
												  << 17064 << 17080 << 17096 << 17112 
												  << 17128 << 17144 << 17160 << 17176 
												  << 17192 << 17208 << 17224 << 17256;

	sku_main.setData(checkVal(st, "SKU_MAIN_ok", 2701).toUInt(), 
			checkVal(st, "SKU_MAIN_sensors_ok_list", main_sen_ok_list).toList());
	
	st.endGroup();
}