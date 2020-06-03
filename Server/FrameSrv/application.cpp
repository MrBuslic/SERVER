#include "application.h" 
#include <boost\lambda\lambda.hpp>

#pragma warning (push, 0)
#include <QDialog>
#include <QDir>
#pragma warning (pop)
#include "comappFrame_socket_rpc.h"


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


QString MApplication::settings_fname = "settings.txt";
//Про дисконнекты - это тест
MApplication::MApplication(QObject *parent) 
: QObject(parent), m_config("Cometa", "СПО МКПА МЦА"), frame_source(MKI), modules_ready(false)
{
 	this->QObject::setObjectName("Сервер МКПА для МЦА");

	signalObj = &SSignalClass::Instance();

	QString ip_str = m_config.GetString("comappFrame_server_ip", "");
	int slot_port = m_config.GetInt("comappFrame_server_slot_port", 20005);
	int signal_port = m_config.GetInt("comappFrame_server_signal_port", 20006);
	comappFrame_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new comappFrame_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	comappFrame_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new comappFrame_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();

	std::shared_ptr<RPC_SLOT_Thread> slot_thr;
	std::shared_ptr<RPC_SIGNAL_Thread> signal_thr;

	//kia_fr_thread.start();

	slot_thr = std::shared_ptr<RPC_SLOT_Thread>(new RPC_comapp1_SLOT_Thread());
	signal_thr = std::shared_ptr<RPC_SIGNAL_Thread>(new RPC_comapp1_SIGNAL_Thread());

	srv1_connection = new SrvData(slot_thr, signal_thr);
	
	SErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));

	disconnect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)));

	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	disconnect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)));

	disconnect(signalObj, SIGNAL(toFrameLogs(QString)), this, SIGNAL(toFrameLog(QString)));

	disconnect(&rf_th,  SIGNAL(toProtocol(QString)), this, SIGNAL(toProtocols(QString)));

	disconnect(&rf_th,  SIGNAL(infToFile(QString)), this, SLOT(infToFile(QString)));
	
	disconnect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)));

	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), \
			Qt::DirectConnection);

	connect(signalObj, SIGNAL(toFrameLogs(QString)), this, SIGNAL(toFrameLog(QString)), \
			Qt::DirectConnection);

	connect(&rf_th,  SIGNAL(toProtocol(QString)), this, SIGNAL(toProtocols(QString)), \
			Qt::DirectConnection);

	connect(&rf_th,  SIGNAL(infToFile(QString)), this, SLOT(infToFile(QString)), \
		Qt::DirectConnection);

	/*connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, \
			SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);*/
	
	
		QString fname = QString("%1/кадр_инф_%2.txt")
						.arg(logFilePath())
						.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_HH.mm.ss"));
		frame_log_file.setFileName(fname);
		if(!frame_log_file.open(QIODevice::WriteOnly | QIODevice::Text))
			toProtocol(QString("Кадровый сервер. Ошибка открытия файла журнала %1").arg(fname));

	try
	{
		SRMinit::Instance();

		addModule<MBASEModule>();
		addModule<MBKUPIModule>();

		MKIModule* mki_module = addModule<MKIModule>(false);
		if (mki_module)
		{
			auto& mki_receiver = (**mki_module)->getFrameReceiver();

			disconnect(&mki_receiver.getCBKInfDescriptor(), SIGNAL(frameReceived(FrameInf*, bool)),
				this, SLOT(fullKontrolInf(FrameInf*, bool)));

			disconnect(&mki_receiver, SIGNAL(frameInfToFile(QString)), this,
				SLOT(infToFile(QString)));

			connect(&mki_receiver.getCBKInfDescriptor(), SIGNAL(frameReceived(FrameInf*, bool)),
				this, SLOT(fullKontrolInf(FrameInf*, bool)));

			connect(&mki_receiver, SIGNAL(frameInfToFile(QString)), this,
				SLOT(infToFile(QString)));
		}
		
		MKPRMModule* mkprm_module = addModule<MKPRMModule>();
		if (mkprm_module)
		{
			auto& mkprm_receiver = (**mkprm_module)->getFrameReceiver();

			disconnect(&mkprm_receiver.getCBKInfDescriptor(), SIGNAL(frameReceived(FrameInf*, bool)),
				this, SLOT(fullKontrolInf(FrameInf*, bool)));

			disconnect(&mkprm_receiver, SIGNAL(frameInfToFile(QString)), this,
				SLOT(infToFile(QString)));

			connect(&mkprm_receiver.getCBKInfDescriptor(), SIGNAL(frameReceived(FrameInf*, bool)),
				this, SLOT(fullKontrolInf(FrameInf*, bool)));

			connect(&mkprm_receiver, SIGNAL(frameInfToFile(QString)), this,
				SLOT(infToFile(QString)));
		}
		
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
		SRPCSignalClass::Instance().toLog(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
	}
	SErrorLog::Instance().flush();
	modules_ready = true;
}

QString MApplication::getXML()
{
	QFile file(QCoreApplication::applicationDirPath() + "/frame_directives.xml");

	if (file.open(QFile::ReadOnly | QFile::Text))
		return file.readAll();
	else
		return "";
}

bool MApplication::connect_to_monitor()
{
	try
	{
		while (!modules_ready)
			Sleep(100);
		QString ip_str;
		int slot_port;
		int signal_port;
		ip_str = m_config.GetString("IP_mon", "192.168.1.11");
		slot_port = m_config.GetInt("Slot_mon", 20007);
		signal_port = m_config.GetInt("Signal_mon", 20008);
		int ask_code = CON_SUCCESS;

		while (!signalObj->Init(ip_str, slot_port, 0/*не нужны сигналы*/))
		{
			ask_code = CON_NEXT;
			emit emitAskReconnect("монитором со стороны кадрового сервера", ask_code);

			if (ask_code == CON_CANCEL)//кнопка "отмена"
				return false;

			if (ask_code == CON_NEXT)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с монитором МКО");
				break;
			}
		}
		if (ask_code == CON_SUCCESS)
		{
	
			toLog("Сервер обработки кадровой информации: Соединение с монитором МКО успешно установленно");
			/*QObject::connect(this,					SIGNAL(timeStamp(QString&)),		mon, SLOT(timeStamp(QString&)));
			QObject::connect(signalObj,				SIGNAL(timeStamp(QString&)),		mon, SLOT(timeStamp(QString&)));*/
		}

		ask_code = CON_SUCCESS;

		QString srv1_ip_str = m_config.GetString("comapp1_server_ip", "192.168.1.101");
		int srv1_slot_port = m_config.GetInt("comapp1_server_slot_port", 20001);
		int srv1_signal_port = m_config.GetInt("comapp1_server_signal_port", 20002);

		while (!srv1_connection->connect_to_srv(srv1_ip_str, srv1_slot_port, srv1_signal_port))
		{
			ask_code = CON_NEXT;
			emit emitAskReconnect("первым сервером со стороны кадрового сервера", ask_code);

			if (ask_code == CON_CANCEL)//кнопка "отмена"
				return false;

			if (ask_code == CON_NEXT)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с первым сервером со стороны кадрового сервера");
				break;
			}
		}
		if (ask_code == CON_SUCCESS)
		{

			toLog("Сервер обработки кадровой информации: Соединение с первым сервером успешно установленно");

			connect(this, SIGNAL(dataFromFrame(QVariantList)), srv1_connection->getSLOTObj().get(),
				SLOT(dataFromFrameSlot(QVariantList)), Qt::DirectConnection);
			connect(srv1_connection->getSIGNALObj().get(), SIGNAL(kpiSend()), this, SLOT(kpiSended()));
			connect(srv1_connection->getSIGNALObj().get(), SIGNAL(stopSendFrameInf()), this, SLOT(stopSendFrameInf()));

			connect(srv1_connection->getSIGNALObj().get(), SIGNAL(imitInfUpdated(QVariantList, int)),
				this, SLOT(imitInfUpdate(QVariantList, int)));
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
	//SRMinit::Instance().fill_map();
	QStringList names_list;
	QVariantList v_list;
	while (!modules_ready)
		Sleep(100);
	MODULE_LIST::const_iterator itr = lst_modules.begin();
	//SMBASEModule::Instance().RenewDevices();
	for(; itr != lst_modules.end(); itr++)
	{
		if (!itr->second->getTestShow())
			continue;
		//itr->second->RenewDevices();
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

int MApplication::decode_bv_to_tick(const QString& bv)
{
	int timeRes = get_bv_seconds(bv);
	if (timeRes == BV_MAX)
		return BV_MAX;
	
	return timeRes / 4;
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
		toProtocol(QString("Неизвестная ошибка в операторе get_receive_frams_count. %1:%2")
							.arg(__FILE__)
							.arg(__LINE__)
				  );
	}
	return 0;
}
#include <syncframes.h>

void MApplication::frameDataForSync(const FrameInf& fi)
{
	auto schbk_list = fi.getSCHBKData();
	QVariantList res;


	res.insert(SyncFramesClass::KVIT_KPI, fi.getFindKvit() & FrameInf::DA_KPI);
	res.insert(SyncFramesClass::KVIT_SCHZK, fi.getFindKvit() & FrameInf::DA_SCHZK);

	qlonglong schbk_word = (schbk_list.count() > 0) ? schbk_list.at(0).getWORD() : 0;
	int schbk_len = (schbk_list.count() > 0) ? schbk_list.at(0).getLen() : 0;

	res.insert(SyncFramesClass::SCHBK, schbk_word);
	res.insert(SyncFramesClass::SCHBK_LEN, schbk_len);
	emit dataFromFrame(res);
	/*foreach(const SCHBKData& data, schbk_list)
	{
		qlonglong schbk_word = (schbk_list.count() > 0) ? data.getWORD() : 0;
		int schbk_len = (schbk_list.count() > 0) ? data.getLen() : 0;
		if(res.count() == SyncFramesClass::MAX_IND)
		{
			res.replace(SyncFramesClass::SCHBK, schbk_word);
			res.replace(SyncFramesClass::SCHBK_LEN, schbk_len);
		}
		else
		{
			res.insert(SyncFramesClass::SCHBK, schbk_word);
			res.insert(SyncFramesClass::SCHBK_LEN, schbk_len);
		}
		emit dataFromFrame(res);
	}*/
}

void MApplication::fullKontrolInf(FrameInf* fi, bool sync_frame)
{
	if(sync_frame)
		frameDataForSync(*fi);

	ProcessFrameInf& pfi = *get_current_processframeinf();

	QMutexLocker lock(&vch_mtx);
	//---------------------------------Контроль ВЧ по циклограмме---------------------------------//
	QList<int> bv_list = fi->getBVList();
	foreach(int bv, bv_list)
	{
		for(auto itr(ctrl_vch_list.begin()), end(ctrl_vch_list.end()); itr != end; ++itr)
			(*itr)->ctrlData(pfi, bv);
	}
	//-------------------------------------------------------------------------------------------//
}

void MApplication::kpiSended()
{
	if(frame_source == MKI)
		(*getModuleReference<MKIModule>())->kpiSend();
	else
		(*getModuleReference<MKPRMModule>())->kpiSend();
}

bool MApplication::compare_UFK_VCH(const QVariantList& ufkData, const QMap<WORD, WORD>& vchData, \
									const ProcessFrameInf& pfi, int arrID)
{
	bool retFlag = true;

	int ufkLen = ufkData.count(), vchLen = vchData.count();

	if ((ufkLen == 0) || (vchLen == 0))
	{
		toProtocol("Один или оба массива пустые, поэлементное сравнение не выполняется!");
		return false;
	}

	if (ufkLen != vchLen)
	{
		retFlag = false;
		toProtocol(QString("Несравнение длин массивов: УФК = %1 слов, ВЧ = %2 слов")\
					.arg(ufkLen).arg(vchLen));
	}

	QMap<int, QVariant> ufk_map;//Перегоняем данные УФК для сравнения с ВЧ
	int i = -1;
	foreach(const QVariant& val, ufkData)
		ufk_map.insert(++i, val);

	MArray::ERR_TYPE err_t;
	QString compare_res = pfi.compareData(vchData, ufk_map, arrID - 1, err_t);

	if(!compare_res.isEmpty())
		toProtocol(compare_res);

	return (retFlag &= compare_res.isEmpty());
}


QStringList MApplication::getMatchingFilenames(const QString& in_dir, const QString& name_mask)
{
	QDir vx_dir(in_dir);
	QString in_path = vx_dir.absolutePath() + "/";
	QStringList files = vx_dir.entryList(QStringList() << name_mask, QDir::NoDotAndDotDot | QDir::Files, QDir::Type | QDir::Name | QDir::IgnoreCase);
	if (files.empty())
		return files;

	for (QString& fn : files)
		fn.prepend(in_path);

	return files;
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

	int maxLen = qMax(ufkLen, mkoLen);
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

void MApplication::infToFile(QString str, bool with_time_mark)
{
	if(with_time_mark)
		SSignalClass::Instance().toFrameLog(str);
	else
		emit toFrameLog(str);
	str = "\n" + str;

	QMutexLocker log_locker(&frame_log_mutex);
	frame_log_file.write(str.toUtf8());
	frame_log_file.flush();
}

QString MApplication::logFilePath()
{
	QString default_path = QString("%1/frames_inf").arg(QCoreApplication::applicationDirPath());

	QSettings settings(QCoreApplication::applicationDirPath() + "/" + settings_fname, 
						QSettings::IniFormat);
	QString key = "log_path";
	if(!settings.contains(key))
	{
		settings.setValue(key, default_path);
		settings.sync();
	}
	QString path = settings.value(key, default_path).toString();
	QDir dir(path);
	if(!dir.exists())
	{
		if(!dir.mkpath(path))
		{
			path = default_path;
			dir.mkpath(path);
		}
	}
	return path;
}

BKOIInfDescriptor* MApplication::get_current_bkoi_desc()
{
	return &(get_current_processframeinf()->getBKOIDesc());
}

ProcessFrameInf* MApplication::get_current_processframeinf()
{
	ProcessFrameInf& pfi = (frame_source == MKI) ?
		(*getModuleReference<MKIModule>())->getCBKInfDescriptor()
		: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();
	return &pfi;
}

int MApplication::maxFrames(const QString& mode)
{
	int default_val = MAX_FRAMES_IN_MEMORY;

	QSettings settings(QCoreApplication::applicationDirPath() + "/" + settings_fname, 
						QSettings::IniFormat);

	QString key = "max_frames";
	if(!settings.contains(key))
	{
		settings.setValue(key, default_val);
		settings.sync();
	}
	int val = settings.value(key, default_val).toInt();
	if(val <= 0)
		val = default_val;
	if (mode == "ПИ15")
	{
		if (val > MAX_FRAMES_IN_MEMORY)
			val = MAX_FRAMES_IN_MEMORY;
	}
	else
	{
		if ((mode == "ВТФ") && (val > 3000))
			val = 3000;
	}
	if (val > 22000)
		val = 22000;
	

	return val;
}
void MApplication::stopSendFrameInf()
{
	if(frame_source == MKI)
		(*getModuleReference<MKIModule>())->getFrameReceiver().stopSendFrameInf();
	else
		(*getModuleReference<MKPRMModule>())->getFrameReceiver().stopSendFrameInf();
}

void MApplication::imitInfUpdate(QVariantList new_inf, int type)
{
	if(type == II_CBK)
		imit_inf_cbk = new_inf;

	if(type == II_SCHBK)
		imit_inf_schbk = new_inf;
	
	if(type == II_KVIT)
		imit_kvit_word = new_inf.first().toUInt();
}

void VciDataInQ10Header(const VideoCadrInfo* vci, const int q10_header_size, QByteArray& ba)
{
	std::fill_n(ba.begin(), q10_header_size, 0);
	BA_Inserter::numberIntoBA<quint32>(ba, vci->string_number, 1);
	BA_Inserter::numberIntoBA<quint32>(ba, vci->count_number, 5);

	int i = q10_header_size - 1;
	foreach(quint16 val, vci->array_video)
	{
		ba[++i] = char(val);
		ba[++i] = char(val >> 8);
	}
}

bool MApplication::convertFrameToQ10(const QByteArray& ba, const QString& fname,
								const QString& out_path)
{
	bool res = true;

	ProcessFrameInf& pfi = (frame_source == MKI) ? 
							(*getModuleReference<MKIModule>())->getCBKInfDescriptor() 
							: (*getModuleReference<MKPRMModule>())->getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc =  pfi.getBKOIDesc();
	QFile file(fname);
	QFileInfo fi(file);
	QLinkedList<VideoCadrInfo*> tmp_vect;
	QString tmp_str = "";
	if(!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, tmp_vect))
	{
		toProtocol(tmp_str);
		res = false;
	}
	
	foreach(VideoCadrInfo* vci, tmp_vect)
	{
		QString tmp_name = QString("%1/%2_%3.q10").arg(out_path).arg(fi.completeBaseName()).arg(vci->type);	
		QFile file(tmp_name);
		file.open(QIODevice::WriteOnly);
		const int q10_header_size = bkoi_desc.getQ10HeaderSize();
		QByteArray ret_ba;
		ret_ba.resize(q10_header_size + vci->array_video.count() * 2);
		VciDataInQ10Header(vci, q10_header_size, ret_ba);
		
		file.write(ret_ba);
		file.close();

		QString mask_name = QString("%1/%2_%3_mask.bin").arg(out_path).arg(fi.completeBaseName()).arg(vci->type);	
		QFile M_file(mask_name);
		M_file.open(QIODevice::WriteOnly);
		M_file.write(vci->mask);
		M_file.close();
	}
	bkoi_desc.clearVideoInf();
	
	return res;
}

int MApplication::PREOBRAZ_KADR_V_KU10_With_Max_Limit(QString& IMYA_VX_DIR, 
													  QString& IMYA_VYX_DIR, 
													  int max)
{
	int res = SUCCESS;
	if(!FrameConverter::checkDirPath(IMYA_VX_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_VX_DIR));
		return LOGIC_ERROR;
	}
	
	if(!FrameConverter::checkDirPath(IMYA_VYX_DIR))
		QDir(QCoreApplication::applicationDirPath()).mkpath(IMYA_VYX_DIR);

	QDir vx_dir(IMYA_VX_DIR), vyx_dir(IMYA_VYX_DIR);
	
	QString in_path = vx_dir.absolutePath();
	
	QStringList files = vx_dir.entryList(QStringList() << QString("*frame*.bin"), QDir::NoDotAndDotDot | QDir::Files);
	int end = ((max == -1) || (files.count() < max)) ? files.count() : max;
	for(int i = 0; i < end; ++i)
	{
		const QString& fname = files.at(i);
		QString tmp_fname = QString("%1/%2").arg(in_path).arg(fname);
		toProtocol(QString("Преобразование файла %1 в q10...").arg(tmp_fname));
		QFile file(tmp_fname);
		if(!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(fname));
			res = LOGIC_ERROR;
			continue;
		}
		if(!convertFrameToQ10(file.readAll(), file.fileName(), IMYA_VYX_DIR))
		{
			toProtocol(QString("Ошибка преобразования файла %1").arg(fname));
			res = LOGIC_ERROR;
		}
	}

	return res;
}

///Для удаления временных папок в операторе КОНТРОЛЬ_СИ_БАО
bool removeDir(const QString & dirName)
{
    bool result = true;
    QDir dir(dirName);

    if (dir.exists(dirName)) 
	{
        Q_FOREACH(QFileInfo info, dir.entryInfoList(QDir::NoDotAndDotDot | QDir::System 
					| QDir::Hidden  | QDir::AllDirs | QDir::Files, QDir::DirsFirst)) 
		{
            if (info.isDir())
                result = removeDir(info.absoluteFilePath());
            else 
                result = QFile::remove(info.absoluteFilePath());

            if (!result)
                return result;
        }
        result = dir.rmdir(dirName);
    }
    return result;
}

QString MApplication::getPathForQ10Files(const QString& path)
{
	QDir dir(path);
	QStringList files = dir.entryList(QStringList() << QString("*.q10"), QDir::NoDotAndDotDot | QDir::Files);
	if(files.count())
		return path;

	QString q10_path = QCoreApplication::applicationDirPath() + "/tmp_dir_for_convert_Q10";
	removeDir(q10_path);
	QString tmp_path = path;
	PREOBRAZ_KADR_V_KU10_With_Max_Limit(tmp_path, q10_path);

	return q10_path;
}

void MApplication::clearVchList()
{
	QMutexLocker lock(&vch_mtx);
	for(auto itr(ctrl_vch_list.begin()), end(ctrl_vch_list.end()); itr != end; ++itr)
	{
		disconnect((*itr), SIGNAL(toProtocol(QString)), this, SLOT(infToFile(QString)));
		delete (*itr);
	}
	ctrl_vch_list.clear();
}

void MApplication::setDefaultPath(const QString& path)
{
	bool res = false;
	try
	{
		res = (frame_source == MKI)
			? (*getModuleReference<MKIModule>())->getFrameReceiver().setDefaultPath(path)
			: (*getModuleReference<MKPRMModule>())->getFrameReceiver().setDefaultPath(path);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + "(Кадровый сервер). " + err.what());
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в Кадровом сервере в setDefaultPath %1:%2").arg(__FILE__).arg(__LINE__));
	}

	if(res)
		toProtocol(QString("Текущий путь приема кадров по умолчанию %1").arg(path)); 
	else
		toProtocol(QString("Ошибка смены директории приема кадров по умолчанию: невозможно создать путь %1")
					.arg(path)); 
}


void ReadFramesThread::run()
{
	int frame_num = 0;
	while (working)
	{
		try
		{
			Sleep(wait_time);
			QMutexLocker lock(&mtx);
			QString fname = files.takeFirst();
			static QRegExp rx("(\\d+).bin");
			QString fname_with_psp = "";
			if (rx.indexIn(fname) != -1)
			{
				QDir psp_dir(QString("%1/PSP").arg(dir_path));
				if (psp_dir.exists())
				{
					QString tmpl_psp = FrameTcpReceiver::pspFramesCommonName();
					fname_with_psp = QString("%1/%2%3.bin").arg(psp_dir.absolutePath())
						.arg(tmpl_psp)
						.arg(rx.cap(1));
					if (!QFile::exists(fname_with_psp))
						fname_with_psp.clear();
				}

			}
			working = !files.isEmpty();
			QFile file(QString("%1/%2").arg(dir_path).arg(fname));
			if (!file.open(QIODevice::ReadOnly))
			{
				emit toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
				continue;
			}
			if (file.size() > 0xA00000)
				toProtocol("Размер файла превышает допустимые 10 МБайт");

			if (((file.size() == 0x2500) && (mode != "ВТФ"))
				|| ((file.size() == 0x72A700) && (mode != "ПИ15"))
				|| ((file.size() == 0x0EE8) && (mode != "ПИ8")))
			{
				emit toProtocol(QString("Размер файла %1 не соответствует режиму").arg(file.fileName()));
			}
			QByteArray ba = file.readAll();
			file.close();

			if (ba.isEmpty())
				emit toProtocol(QString("Ошибка: открытия файла %1").arg(file.fileName()));

			if (pfi)
			{
				emit infToFile(pfi->fetchInf(ba, false, false, fname_with_psp));
				emit infToFile(QString("Прочитан файл %1").arg(file.fileName()));
			}
			else
				toProtocol(QString("Ошибка: не задан обработчик кадровой информации!\n" \
				"Обработка кадра %1 невозможна.").arg(file.fileName()));

			frame_num++;
			FrameInf* last_inf = pfi->getFrameInf();
			MsgFromFrameDB tmp_msg;
			tmp_msg.folder = "";
			tmp_msg.frame_num = frame_num;
			tmp_msg.kfk = last_inf->CHBN;
			tmp_msg.kks = true;
			tmp_msg.dtk = (last_inf->getDTKData() == 0x0FF0);
			tmp_msg.ks = last_inf->bkoi_res;
			tmp_msg.mode = mode;
			tmp_msg.path = fname;

			const FrameInf::CBK_DATA_M cbk_arrays(last_inf->getCBKInf());
			tmp_msg.arrays = "";
			QStringList tmp_arr_list;
			QStringList tmp_arr_string_list;
			for (FrameInf::CBK_DATA_M::const_iterator itr = cbk_arrays.begin(), end = cbk_arrays.end(); itr != end; itr++)
			{
				QString tmp_str = QDateTime::fromTime_t(itr.key() * 4).toUTC().toString("hh:mm:ss ");
				tmp_arr_list.clear();
				for (FrameInf::M_ARR_DATA::const_iterator arr_itr = itr->begin(), arr_end = itr->end(); arr_itr != arr_end; arr_itr++)
				{
					tmp_arr_list << QString("М%1").arg(arr_itr.key() + 1);
				}
				tmp_str += tmp_arr_list.join(" ");
				tmp_arr_string_list << tmp_str;
			}
			tmp_msg.arrays = tmp_arr_string_list.join("\n");

			tmp_msg.kvit = last_inf->getFindKvit();
			emit frameToDb(QVariant::fromValue(tmp_msg));
		}
		catch (const std::exception& e)
		{
			emit toProtocol("Отладочная информация: исключение в ReadFramesThread::run" + QString(e.what()));
		}
		catch (...)
		{
			emit toProtocol("Отладочная информация: неизвестное исключение в ReadFramesThread::run");
		}
	}
}

void MApplication::setFileContents(const QString& fname, const QByteArray& data)
{
	QFile out_file(fname);

	if (!out_file.open(QIODevice::WriteOnly))
		throw std::exception("Ошибка открытия файла!");

	out_file.write(data);
	out_file.close();
}

void MApplication::prependDirToFileNames(QStringList& in_files, const QString& dirname)
{
	std::for_each(in_files.begin(), in_files.end(), [&](QString& fn){
		fn.prepend(QString("%1/").arg(dirname));
	});
}
