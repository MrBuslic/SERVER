#include "TMSensor.h"
#include <OKReader.h>
#include <numeric>
#include <qsettings.h>
#include <qcoreapplication.h>
#include <qdir.h>
#include <qdatetime.h>

QList<SensorData> getSensorListByNums(const QVariantList& ok_list)
{
	OKController ctrl;
	QList<SensorData> ret_list;
	foreach(QVariant ok, ok_list)
	{
		const OKDesc* ok_desc = ctrl.getDescByNom(ok.toUInt());
		if(!ok_desc)
			continue;

		std::pair<unsigned short, unsigned short> bits = ok_desc->get<3>().bits;
		unsigned short adr = ok_desc->get<0>();
		unsigned short sub = ok_desc->get<1>();
		unsigned short word = ok_desc->get<2>();
		ret_list.push_back(SensorData(adr, sub, word, bits.first, bits.second, 0.0));
	}
	return ret_list;
}

void SensorData::updateTM(const int& id, const QVariantList& vals)
{
	if(this->id != id)
		return;

	if(vals.count() < word_num)
		throw std::exception(QString("Неверная длина сообщения %1, требуется %2")
							.arg(vals.count()).arg(word_num).toStdString().c_str());

	quint16 val = vals[word_num - 1].toUInt();

	int s = (16 - hi_bit);
	quint16 tm_word = ((val << s) >> (s + low_bit));

	int tmp = ((hi_bit - low_bit) + 2);
	switch(tmp)
	{
		case 10 : tm = (tm_word * 0.5) - 273; break;
		case 11 : tm = (tm_word * 0.25) - 273; break;
		default:
		{
			//из процесса СОТРа взял
			if((tm_word & 0x1FF) != 0)
				tm_word  = ((~tm_word + 1) & 0x1FF);//переводим из доп. кода

			tm = tm_word * dem;
		}
	};	
}

double PanelData::getAverageTM(QFile* file) const
{
	QString str = "";//QString("%1:\t").arg(name);
	double val = 0.0;
	for(auto itr(sensor_list.begin()), end(sensor_list.end()); itr != end; ++itr)
	{
		val += itr->getTM();
		if(file)
			str += QString("%1|").arg(itr->getTM());
	}
	str.chop(2);
	if(file)
		file->write(str.toUtf8());

	return val / sensor_list.count();
}

void PanelData::updateTM(const int& id, const QVariantList& vals)
{
	if(!id_list.contains(id))
		return;

	for(auto itr(sensor_list.begin()), end(sensor_list.end()); itr != end; ++itr)
		itr->updateTM(id, vals);
}



TMS_Listener::TMS_Listener(QObject* parent) 
	: st_path(QCoreApplication::applicationDirPath() + "/sensors.ini")
{
	QDir dir(QCoreApplication::applicationDirPath() + "/TM_LOG");
	if(!dir.exists())
		dir.mkpath(dir.absolutePath());

	QString tm_log = QString("%1/%2_tm.log").arg(dir.absolutePath())
			.arg(QDateTime::currentDateTime().toString("hh.mm.ss_dd.MM.yyyy"));

	file.setFileName(tm_log);
	file.open(QIODevice::WriteOnly | QIODevice::Text);

	//формирование списка панелей(групп)
	QSettings st(st_path, QSettings::IniFormat);
	st.setIniCodec("UTF-8");
	if(!QFile::exists(st_path))
		createDefValues();
	
	const QStringList gr_list = st.childGroups();
	int num = 0;
	foreach(const QString& gr_name, gr_list)
	{
		st.beginGroup(gr_name);
		panel_list.push_back(PanelData(st.value("desc").toString(), ++num,
								getSensorListByNums(st.value("ok_list").toList()))
							);

		st.endGroup();
	}

	//запись списка панелей(групп) в файл журналирования ТМ
	QStringList p_list;
	getPanelNames(p_list);
	QString tmp_str = "";
	num = 0;
	foreach(const QString& str, p_list)
		tmp_str += QString("\t%1: %2").arg(++num).arg(str);

	file.write(tmp_str.toUtf8());
	file.flush();

	foreach(const PanelData& p, panel_list)
	{
		foreach(const int& id, p.getIdList())
		{
			if(!id_list.contains(id))
				id_list.push_back(id);
		}
	}
}

void TMS_Listener::Commit(const OMNI_msg& mko_msg) 
{
	unsigned short id = ((mko_msg.addr << 8) | mko_msg.saddr);
	if(!id_list.contains(id))
		return;

	file.write(QDateTime::currentDateTime().toString("hh:mm:ss dd.MM.yyyy ").toUtf8());

	QVariantList tm_list;
	for(auto itr(panel_list.begin()), end(panel_list.end()); itr != end; ++itr)
	{
		file.write(QString("\t%1: ").arg(itr->getNum()).toUtf8());
		itr->updateTM(id, mko_msg.words);
		tm_list.push_back(itr->getAverageTM(&file));
	}
	file.write("\n");

	file.flush();
	emit tmChanged(tm_list);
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
	foreach(const PanelData& p, panel_list)
		_panel_list.push_back(p.getName());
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

	addSensorGroup(st, "AFAR", "АФАР АТ БРТК", ind, QVariantList()	<< 25710 << 25722 << 25734 
																	<< 25746 << 25758 << 25770 
																	<< 26094 << 26106 << 26118 
																	<< 26130 << 26142 << 26154
																	<< 26130 << 26142 << 26154
																	<< 26130);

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
	addSensorGroup(st, "SGO", "СГО БАО", ind, QVariantList()	<< 17000 << 17016 << 17032 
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