#include "application.h" 
#include <boost\lambda\lambda.hpp>

#pragma warning (push, 0)
#include <QDialog>
#pragma warning (pop)

void QVariantListToQVariantHash(const QVariantList& m_list, QHash<QString, QVariant>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toString()] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0).toString()] = s_list;
	}
}

void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map)
{
	std::for_each(m_list.begin(), m_list.end(), 
		[m_map](const QVariant& val)
			{
				auto list = val.toList();
				m_map->insert(list.at(0).toString(), list.at(1).toInt());
			}
	);
};

void QVariantListToQVariantMap(const QVariantList& m_list, QMap<int, QVariantList>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toInt()] = QVariantList();

		QVariantList& s_list = v_list.at(1).toList();
		if(s_list.isEmpty())
			 continue;
		(*m_map)[v_list.at(0).toInt()] = s_list;
	}
}
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map)
{
	for (int i = 0; i < m_list.count(); ++i)
	{
		QVariantList& v_list = m_list.at(i).toList();
		(*m_map)[v_list.at(0).toInt()] = v_list.at(1).toInt();
	}
}

MApplication::MApplication(QObject *parent) : QObject(parent), m_config("Cometa", "СПО МКПА МЦА")
{
 	this->QObject::setObjectName("Сервер МКПА для МЦА");

	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	
	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	
	try
	{
		SRMinit::Instance();

		auto mki_module = addModule<MKIModule>(false);
		connect(&(**mki_module)->getFrameReceiver(), SIGNAL(FrameReceived(FrameInf)), this, SLOT(fullKontrolInf(FrameInf)));
		
		addModule<MBASEModule>();
		auto mkprm_module = addModule<MKPRMModule>();
		addModule<MBKUPIModule>();
		connect(&(**mkprm_module)->getFrameReceiver(), SIGNAL(FrameReceived(FrameInf)), this, SLOT(fullKontrolInf(FrameInf)));
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
	}
	SErrorLog::Instance().flush();
}

bool MApplication::connect_to_monitor()
{
	try
	{
		QString con_str;
		QString param_str;
		param_str = m_config.GetString("IP_mon", "mkpa:mkpa@192.168.1.11/");
		con_str	  = param_str + "{e05be27a-d9b9-4898-9589-5008b0cbed55}";
		int ask_code = 0;
		while(!signalObj->Init(con_str))
		{
			ask_code = 2;
			emit emitAskReconnect("монитором со стороны сервера обработки кадровой информации", ask_code);
		
			if(ask_code == QDialog::Rejected)//кнопка "отмена"
				return false;

			if(ask_code == 2)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с монитором МКО");
				break;
			}
		}
		if(ask_code != 2)
		{
	
			toLog("Сервер обработки кадровой информации: Соединение с монитором МКО успешно установленно");
			mon = boost::shared_ptr<commonLib::MonAppl>(signalObj->get_Monitor());
			/*QObject::connect(this,					SIGNAL(timeStamp(QString&)),		mon, SLOT(timeStamp(QString&)));
			QObject::connect(signalObj,				SIGNAL(timeStamp(QString&)),		mon, SLOT(timeStamp(QString&)));*/
		}
		return true;

	}
	catch(std::exception& err)
	{
		toLog(QString("Критическая ошибка при соединении с монитором МКО: %1").arg(err.what()).toLocal8Bit());
		return true;
	}
}

void MApplication::keepClientAlive(int& _code)
{
	_code = 1;
	_code++;
}


void MApplication::TestModules(QVariantList modules)
{
	if(modules.isEmpty())
	{
		emit SelfTestComplete("Неверный параметр");
		return;
	}

	QHash<QString, QVariant> tmp_map;
	all_tested = true;
	QVariantListToQVariantHash(modules, &tmp_map);
	for(QHash<QString, QVariant>::iterator map_itr = tmp_map.begin(); map_itr != tmp_map.end(); map_itr++)
	{
		MODULE_LIST::const_iterator itr = lst_modules.find(map_itr.key().toStdString());
		QStringList devices = map_itr.value().toStringList();
		if(devices.isEmpty())
			continue;
		if(itr != lst_modules.end())//Если нашли модуль с таким именем
			FireTestEvent((*itr).second, map_itr.value().toStringList());
		//else
		//	emit SelfTestFailed(map_itr.key(), "Неизвестное устройство", "Модуль не найден");
	}

	if (all_tested)
		toProtocol("Тестирование успешно завершено");
	else
		toProtocol("В ходе тестирования возникли ошибки");

	for (auto it = startupErrors.begin(); it != startupErrors.end(); ++it)
	{
		toProtocol(*it);
	}
	startupErrors.clear();
}

void MApplication::ReconfigModules(QVariantList modules)
{
	if(modules.isEmpty())
		return;

	QHash<QString, QVariant> tmp_map;
	QVariantListToQVariantHash(modules, &tmp_map);
	for(QHash<QString, QVariant>::iterator map_itr = tmp_map.begin(); map_itr != tmp_map.end(); map_itr++)
	{
		MODULE_LIST::const_iterator itr = lst_modules.find(map_itr.key().toStdString());
		QStringList devices = map_itr.value().toStringList();
		if(devices.isEmpty())
			continue;
		if(itr != lst_modules.end())//Если нашли модуль с таким именем
		{
			HWModule* sel_module = (*itr).second;
			QStringList sel_devices = map_itr.value().toStringList();
			QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&boost::lambda::_1)->*&MODULE_LIST::value_type::second == sel_module))->first.c_str();

			foreach(const QString& device, devices)
			{
				HWModule::DEVICE_LIST::iterator sel_dev_itr = sel_module->lst_device.find(device);
				if(sel_dev_itr!=sel_module->lst_device.end())
				{
					(*sel_dev_itr)->deinit();
					(*sel_dev_itr)->init();
				}
			}
		}
	}

}

void MApplication::SetDepModules(QVariantList modules)
{
	/*
	 * modules: список модулей
	 * формат:  
	 * 
	 * [имя модуля с несколькими устройствами][[имя устройства, привязка]]
	 например: [RS422][[VXI::8::INSTR , ЦБК] [VXI::9::INSTR , ЛКА 14Р732] [VXI::10::INSTR , ЛКА 14Р733]]
	 */
	for (QVariantList::iterator mod_itr = modules.begin(); mod_itr != modules.end(); ++mod_itr)
	{	
		QString test_str = mod_itr->toList().at(0).toString();
		MODULE_LIST::const_iterator itr = lst_modules.find(mod_itr->toList().at(0).toString().toStdString());//ищем модуль, в котором много одинаковых устройств
		if (itr == lst_modules.end())
			continue;

		QVariantList mod_dep_list = mod_itr->toList().at(1).toList();//получаем список выбранных зависимостей
		if (mod_dep_list.isEmpty())
			continue;

		for(QVariantList::iterator dep_itr = mod_dep_list.begin(); dep_itr != mod_dep_list.end(); ++dep_itr)
		{
			if (!itr->second->queryModules().contains(dep_itr->toStringList().at(0)))
				continue;
			HWModule::DEVICE_LIST::iterator dev_itr = itr->second->lst_device.find(dep_itr->toStringList().at(0));
			if (dev_itr == itr->second->lst_device.end())
				continue;
			boost::shared_ptr<HWDevice> tmp_dev = dev_itr.value(); 

			QStringList option_items = dep_itr->toStringList().at(1).split(",", QString::SkipEmptyParts);//Список в строке, т.к. одно устройство крейта может быть присоединено к нескольким устройствам БКУПИ
			
			
			for (MODULE_LIST::iterator opt_dep_itr = lst_modules.begin(); opt_dep_itr != lst_modules.end(); ++opt_dep_itr)//Ищем в модулях проставленную зависимость
			{
				std::string mod_name = opt_dep_itr->first;
				if (option_items.contains(opt_dep_itr->first.c_str()))//если зависимость идет на весь модуль, то сразу передаем ее
				{
					opt_dep_itr->second->CreateDep(QString(), itr->first.c_str(), tmp_dev);
					continue;
				}
				QStringList tmp_list = opt_dep_itr->second->queryModules();
				for (QStringList::iterator opt_dev_itr = tmp_list.begin(); opt_dev_itr!=tmp_list.end(); ++opt_dev_itr)
					if (option_items.contains(*opt_dev_itr))//если зависимость на конкретный девайс, то при создании зависимости передаем имя этого девайса
						opt_dep_itr->second->CreateDep(*opt_dev_itr, itr->first.c_str(), tmp_dev);
			}
		}
	}
}

void MApplication::TestAllModules()
{
	foreach(MODULE_LIST::value_type module, lst_modules)//Приличный оверхэд, потом переделать
		FireTestEvent(module.second);
}

void MApplication::FireTestEvent(HWModule* module)
{
	QStringList devices = module->queryModules();
	FireTestEvent(module, devices);
}

void MApplication::FireTestEvent(HWModule* module, const QStringList& devices)
{
	QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&boost::lambda::_1)->*&MODULE_LIST::value_type::second == module))->first.c_str();

	foreach(const QString& device, devices)
	{
		if(module->lst_device.find(device)!=module->lst_device.end())
		{
			emit SelfTestStart(QString("%1Начало тестирования устройства %2 модуля %3").arg(time_stamp()).arg(device).arg(mod_str));
			if(module->selfTest(device))
				module->switch_tested(device);
			else
				all_tested = false;
			emit SelfTestComplete(time_stamp() + module->getErrorMsg());
		}
	}
}

QVariantList MApplication::QueryTestList()
{
	SRMinit::Instance().fill_map();
	QStringList names_list;
	QVariantList v_list;

	MODULE_LIST::const_iterator itr = lst_modules.begin();
	//SMBASEModule::Instance().RenewDevices();
	for(; itr != lst_modules.end(); itr++)
	{
		if (!itr->second->getTestShow())
			continue;
		itr->second->RenewDevices();
		QVariantList tmp_lst;
		tmp_lst.push_back(itr->first.c_str());
		names_list.push_back(itr->first.c_str());
		//if(itr->second->queryFullList().isEmpty())
		//	continue;
		tmp_lst.push_back(QVariant(itr->second->queryFullList()));
		tmp_lst.push_back(QVariant(itr->second->dep_list));
		v_list.push_back(tmp_lst);
	}

	return v_list;
}

// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;

void MApplication::BV_OnboardTimeSlot( int bv, QDateTime UTC )
{
	latest_UTC = UTC;
	latest_bv = bv;
}

int MApplication::get_bv_seconds( const QString& bv )
{
	if (bv == "сейчас")
		return BV_MAX;
	return QTime::fromString("00:00:00", "hh:mm:ss").secsTo(QTime::fromString(bv, "hh:mm:ss"));
}

double MApplication::get_bv_seconds_double( const QString& bv )
{
	int rawSeconds = get_bv_seconds(bv);
	return (rawSeconds == BV_MAX) ? -1.0 : static_cast<double>(rawSeconds);
}

int MApplication::decode_bv(const QString& bv)
{
	int timeRes = get_bv_seconds(bv);
	if (timeRes == BV_MAX)
		return BV_MAX;
	
	return timeRes / 4;
}


QString MApplication::get_bv()
{
	return QTime().addSecs(latest_bv*4).toString("hh:mm:ss");
}

QString MApplication::get_utc()
{
	return latest_UTC.isValid() ? latest_UTC.toString("yyyy.MM.dd hh:mm:ss") : "неверная метка UTC";
}

int MApplication::get_receive_frames_count()
{
	try
	{
		return (frame_source == MKI) ? (*getModuleReference<MKIModule>())->getReceiveFramesCount() 
																 : (*getModuleReference<MKPRMModule>())->getReceiveFramesCount();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе get_receive_frams_count. %1:%2").arg(__FILE__).arg(__LINE__));
	}
	return 0;
}


void MApplication::getFrameData()
{
	try
	{
		QVariantList res;
		if(frame_source == MKI) 
			emit dataFromFrame((*getModuleReference<MKIModule>())->getFrameData());
		else
			emit dataFromFrame((*getModuleReference<MKPRMModule>())->getFrameData());
	}

	catch(std::logic_error& err)
	{
		toProtocol(err.what());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе getFrameData. %1:%2").arg(__FILE__).arg(__LINE__));
	}
	emit dataFromFrame(QVariantList());
}

void MApplication::fullKontrolInf(FrameInf fi)
{
	const FrameInf::CBK_DATA_M& cbk_data =  fi.getCBKInf();
	const ProcessFrameInf& pfi = (frame_source == MKI) ? 
		(*getModuleReference<MKIModule>())->getCBKInfDescriptor() : \
		(*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	for(auto itr(cbk_data.begin()), end(cbk_data.end()); itr != end; ++itr)
	{
		const FrameInf::M_ARR_DATA& tbv_arrays = itr.value();
		for(auto in_itr(tbv_arrays.begin()), in_end(tbv_arrays.end()); in_itr != in_end; ++in_itr)
		{
			int arrID = in_itr.key() + 1;
			double rawSeconds = static_cast<double>(itr.key());

			QVariantList mkoData, ufkData, mkoData_full;
			mon->getMArray_MBK04(ufkData, arrID, rawSeconds);
			mon->getMArray_MBK04_Full(mkoData_full, arrID, rawSeconds);
			mon->getMArray_MKO(mkoData, arrID, rawSeconds);

			bool retFlag = true;
			/*QVariantList et_list;
			retFlag &= KONTROL_MASSIVA(et_list, mkoData, "МКО");
			retFlag &= KONTROL_MASSIVA(et_list, ufkData, "УФК");*/
	
			QStringList compare_list;
			toProtocol("Сравнение массива МКО c массивом УФК");
			retFlag &= compare_MKO_UFK(mkoData, ufkData);
			foreach(QString msg, compare_list)
				toProtocol(msg);

			toProtocol("Сравнение массива ВЧ c массивом УФК");
			retFlag &= compare_UFK_VCH(mkoData_full,in_itr.value(), pfi, arrID);

			toProtocol(QString("Результат контроля информации массивов ЦБК %1НОРМА")
						.arg(retFlag ? "" : "НЕ "));
		}
	}
}

void MApplication::kpiSended()
{
	if(frame_source == MKI)
		(*getModuleReference<MKIModule>())->kpiSend();
	else
		(*getModuleReference<MKPRMModule>())->kpiSend();
}

bool MApplication::compare_UFK_VCH(const QVariantList& mkoData_full, const QMap<WORD, WORD>& vchData, \
									const ProcessFrameInf& pfi, int arrID)
{
	bool retFlag = true;

	int mkoLen = mkoData_full.count(), vchLen = vchData.count();

	if ((mkoLen == 0) || (vchLen == 0))
	{
		toProtocol("Один или оба массива пустые, поэлементное сравнение не выполняется!");
		return false;
	}

	if (mkoLen != vchLen)
	{
		retFlag = false;
		toProtocol(QString("Несравнение длин массивов: УФК = %1 слов, МКО = %2 слов")\
					.arg(ufkLen).arg(mkoLen));
	}

	QMap<int, QVariant> ufk_map;//Перегоняем данные УФК для сравнения с ВЧ
	int i = -1;
	foreach(const QVariant& val, mkoData_full)
		ufk_map.insert(++i, val);

	MArray::ERR_TYPE err_t;
	QString compare_res = pfi.compareData(vchData, ufk_map, arrID - 1, err_t);

	if(!compare_res.isEmpty())
		toProtocol(compare_res);

	return (retFlag &= compare_res.isEmpty());
}

bool MApplication::compare_MKO_UFK(const QVariantList& mkoData, const QVariantList& ufkData)
{
	bool retFlag = true;
	int ufkLen = ufkData.length(), mkoLen = mkoData.length();
	
	if ((ufkLen == 0) || (mkoLen == 0))
	{
		toProtocol("Один или оба массива пустые, поэлементное сравнение не выполняется!");
		return false;
	}

	if (ufkLen != mkoLen)
	{
		retFlag = false;
		toProtocol(QString("Несравнение длин массивов: УФК = %1 слов, МКО = %2 слов")\
					.arg(ufkLen).arg(mkoLen));
	}

	int maxLen = max(ufkLen, mkoLen);
	for (int i = 0; i < maxLen; ++i)
	{
		if (i > ufkLen - 1)
		{
			toProtocol(QString("Элемент %1 выходит за пределы массива УФК").arg(i+1));
			continue;
		}

		if (i > mkoLen - 1)
		{
			toProtocol(QString("Элемент %1 выходит за пределы массива МКО").arg(i+1));
			continue;
		}

		QVariant ufkVal = ufkData.at(i);
		QVariant mkoVal = mkoData.at(i);
		if (!ufkVal.isValid())
		{
			toProtocol(QString("Элемент %1 не зафиксирован при регистрации массива УФК").arg(i+1));
			continue;
		}

		if (!mkoVal.isValid()) // это, по идее, не должно срабатывать. Т.к. если мы получили массив, то он полный
		{
			toProtocol(QString("Элемент %1 не зафиксирован при регистрации массива МКО").arg(i+1));
			continue;
		}

		int ufkIntVal = ufkVal.toInt(), mkoIntVal = mkoVal.toInt();
		if (ufkIntVal != mkoIntVal) 
		{
			// у юзера нумерация элементов с 1
			toProtocol(QString("Элемент %1 различается в массивах: УФК = 0x%2, МКО = 0x%3")\
				.arg(i+1).arg(ufkIntVal, 4, 16, QChar('0')).arg(mkoIntVal, 4, 16, QChar('0')));

			retFlag = false;
		}
	}
	return retFlag;
}