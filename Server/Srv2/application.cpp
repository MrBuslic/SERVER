#include "application.h" 

#pragma warning (push, 0)
#include <boost/lambda/lambda.hpp>
#include <QDialog>
#pragma warning (pop)
#include "comapp2_socket_rpc.h"
namespace bl = boost::lambda;

QStringList MApplication::client_addresses = QStringList();

QString MApplication::getXML()
{
	QFile file(QCoreApplication::applicationDirPath() + "/comapp2_directives.xml");

	if (file.open(QFile::ReadOnly | QFile::Text))
		return file.readAll();
	else
		return "";
}

int MApplication::get_num_by_name(QString com_name)
{
	bool int_flag;
	//Команду могут передать как в виде условного номера, так и в виде имени
	com_name.toInt(&int_flag);
	if (int_flag)
		return com_name.toInt();
	else
	{
		KIAK_COMMANDS::iterator itr = std::find_if(kiak_commands.begin(), kiak_commands.end(), 
			[&com_name](const KIAK_COMMANDS::value_type& val){return QString(val.second.get<0>().c_str()) == com_name;});
		if (itr == kiak_commands.end())
			return 0;
		return itr->first;
	}
}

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

MApplication::MApplication(QObject *parent) : QObject(parent), m_config("Cometa", "СПО МКПА МЦА"), NPK(0), NPK_power(0), need_I_ctrl(false), need_U_ctrl(false), modules_ready(false)
{
 	this->QObject::setObjectName("Сервер МКПА для МЦА");
	KU_Mode = "МКО";
	TPOErrorEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

	signalObj = &SSignalClass::Instance();
	SErrorLog::Instance().writeln(QString::number(m_config.GetInt("val",6)));
	
	connect(signalObj, SIGNAL(toLogs(QString, int)), this, SIGNAL(toLogs(QString, int)), Qt::DirectConnection);
	//connect(signalObj, SIGNAL(toLogsList(QVariantList)), this, SIGNAL(toLogsList(QVariantList)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(toProtocols(QString)), this, SIGNAL(toProtocols(QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(changeStatus(QString, QString, QString)), this, SIGNAL(changeStatus(QString, QString, QString)), Qt::DirectConnection);
	connect(signalObj, SIGNAL(client_list_updated(QStringList)),		this, SIGNAL(client_list_updated(QStringList)), Qt::DirectConnection);
	QString ip_str = m_config.GetString("comapp2_server_ip", "");
	int slot_port = m_config.GetInt("comapp2_server_slot_port", 20003);
	int signal_port = m_config.GetInt("comapp2_server_signal_port", 20004);
	comapp2_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new comapp2_Socket_RPC_SLOT_Server_Thread;
	rpc_slot_srv->set_app(this);
	rpc_slot_srv->set_params(ip_str, slot_port);
	rpc_slot_srv->start();
	comapp2_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new comapp2_Socket_RPC_SIGNAL_Thread;
	rpc_signal_srv->set_app(this);
	rpc_signal_srv->set_params(ip_str, signal_port);
	rpc_signal_srv->start();

	std::shared_ptr<RPC_SLOT_Thread> slot_thr;
	std::shared_ptr<RPC_SIGNAL_Thread> signal_thr;

	slot_thr = std::shared_ptr<RPC_SLOT_Thread>(new RPC_kpa_mch2_SLOT_Thread());
	signal_thr = std::shared_ptr<RPC_SIGNAL_Thread>(new RPC_kpa_mch2_SIGNAL_Thread());

	kpa_mch_connection = new SrvData(slot_thr, signal_thr);

	QCoreApplication::processEvents();
	try
	{
		SRMinit::Instance();

		addModule<FRAMEModule>(false);

		addModule<KP50Module>();
		addModule<RS422Module>();
		addModule<OLSModule>();
		addModule<MBASEModule>();
		addModule<MFSKModule>();
		addModule<MN8Module>();
		addModule<MN3Module>();
		addModule<OSC5Module>();
		addModule<ADSModule>();
		addModule<VVKModule>();
		addModule<IS4Module>();
		addModule<PSModule>();
		addModule<RRC101Module>();
		addModule<RBStdModule>();
		addModule<NRPZModule>();
		addModule<N9010AModule>();
		addModule<DPO4054BModule>();
		addModule<TEST1003Module>();
		addModule<STUFFModule>(false);
		
		mn8_thread = new MN8Thread((*getModuleReference<MN8Module>()));
		connect(mn8_thread, &MN8Thread::u_utechki_fail, this, &MApplication::u_utechki_fail);
		connect(mn8_thread, &MN8Thread::u_utechki_current, this, &MApplication::u_utechki_current);

		tm_writer = std::make_unique<MCA_TM_Db_Writer>();
		tm_writer->start();
		connect(mn8_thread, &MN8Thread::u_utechki_current_db, tm_writer.get(), &MCA_TM_Db_Writer::add_message_list_db, Qt::DirectConnection);

		connect(&resist_th, &ResistUIKsoi_thread::resistChanged_db, tm_writer.get(), &MCA_TM_Db_Writer::add_message_list_db, Qt::DirectConnection);

		kp100_thread.set_kp50_handler((*getModuleReference<KP50Module>()));
		connect(&kp100_thread, SIGNAL(kp100_u(double)), this, SIGNAL(kp100_u(double)));
		startCurrents << 0 << 0 << 0;

		resist_th.setHandlers((*getModuleReference<IS4Module>()), (*getModuleReference<VVKModule>()));
		connect(&resist_th, SIGNAL(resistChanged(double, double, double, double)), this, SIGNAL(resistChanged(double, double, double, double)), Qt::DirectConnection);
		connect(&resist_th, SIGNAL(toLog(QString)), signalObj, SLOT(toLog(QString)), Qt::DirectConnection);
		connect(&resist_th, SIGNAL(toProtocol(QString)), signalObj, SLOT(toProtocol(QString)), Qt::DirectConnection);
		connect(&resist_th, SIGNAL(resistMeasureErr()), this, SIGNAL(resistMeasureErr()), Qt::DirectConnection);

		connect(&resist_th, &ResistUIKsoi_thread::measuring, mn8_thread, &MN8Thread::set_logging);

		init_pp();

		///////////////////////////////
		//QStringList ads_1_ist;
		//ads_1_ist << "АДС128 слот 6 л.а. VXI::60::INSTR крейт 2" << "АДС128 №1";

		//QStringList ads_2_ist;
		//ads_2_ist << "АДС128 слот 7 л.а. VXI::70::INSTR крейт 2" << "АДС128 №2";

		//QVariantList ads_list;
		//ads_list << "АДС128" << QVariant(QVariantList() << QVariant(ads_1_ist) << QVariant(ads_2_ist));
		//////

		//QStringList mfsk_ai_ist;
		//mfsk_ai_ist << "МФСК24 слот 1 носитель НМ слот 8 л.а. VXI::75::INSTR крейт 2" << "АИ,МВКУ,КУ и МКУ";

		//QVariantList mfsk_list;
		//mfsk_list << "МФСК24" << QVariant(QVariantList() << QVariant(mfsk_ai_ist));
		///////
		//SetDepModules(QVariantList() << QVariant(ads_list) << QVariant(mfsk_list));
		///////////////////////////////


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

void MApplication::init_pp()
{

	pp_chans.insert("ПП1_О", QList<int>() << 111 << 112);
	pp_chans.insert("ПП1_Р", QList<int>() << 113 << 114);
	pp_chans.insert("ПП2_О", QList<int>() << 115 << 116);
	pp_chans.insert("ПП2_Р", QList<int>() << 117 << 118);
	pp_chans.insert("ПП3_О", QList<int>() << 119 << 120);
	pp_chans.insert("ПП3_Р", QList<int>() << 121 << 122);
	pp_chans.insert("ПП4_О", QList<int>() << 123 << 124);
	pp_chans.insert("ПП4_Р", QList<int>() << 125 << 126);

	pp_chans.insert("ПП5_О", QList<int>() << 161 << 162);
	pp_chans.insert("ПП5_Р", QList<int>() << 163 << 164);
	pp_chans.insert("ПП6_О", QList<int>() << 165 << 166);
	pp_chans.insert("ПП6_Р", QList<int>() << 167 << 168);

	pp_chans.insert("ПП7_О", QList<int>() << 169 << 170);
	pp_chans.insert("ПП7_Р", QList<int>() << 171 << 172);
	pp_chans.insert("ПП8_О", QList<int>() << 173 << 174);
	pp_chans.insert("ПП8_Р", QList<int>() << 175 << 176);
	pp_chans.insert("ПП9_О", QList<int>() << 177 << 178);
	pp_chans.insert("ПП9_Р", QList<int>() << 179 << 180);
	pp_chans.insert("ПП10_О", QList<int>() << 181 << 182);
	pp_chans.insert("ПП10_Р", QList<int>() << 183 << 184);

	pp_chans.insert("ПП11_О", QList<int>() << 185 << 186);
	pp_chans.insert("ПП11_Р", QList<int>() << 187 << 188);
	pp_chans.insert("ПП12_О", QList<int>() << 189 << 190);
	pp_chans.insert("ПП12_Р", QList<int>() << 191 << 192);
	pp_chans.insert("ПП13_О", QList<int>() << 193 << 194);
	pp_chans.insert("ПП13_Р", QList<int>() << 195 << 196);
	pp_chans.insert("ПП14_О", QList<int>() << 197 << 198);
	pp_chans.insert("ПП14_Р", QList<int>() << 199 << 200);

	pp_ads_chans.insert("БАЛКА_БКУПИ", QList<int>() << 97 << 98 << 113 << 114);
	pp_ads_chans.insert("ЗЕРКАЛО_БКУПИ", QList<int>() << 99 << 100 << 115 << 116);
	pp_ads_chans.insert("БАЛКА_БРТК", QList<int>() << 101 << 102 << 117 << 118);
	pp_ads_chans.insert("ЗЕРКАЛО1_БРТК", QList<int>() << 103 << 104 << 119 << 120);
	pp_ads_chans.insert("ЗЕРКАЛО2_БРТК", QList<int>() << 105 << 106 << 121 << 122);
	pp_ads_chans.insert("АФАР", QList<int>() << 107 << 108 << 109 << 110 << 123 << 124 << 125 << 126);

	tm_chans.insert("РБ_БКУПИ", QList<int>() << 149);
	tm_chans.insert("РЗ_БКУПИ", QList<int>() << 150);
	tm_chans.insert("ФБ_БКУПИ", QList<int>() << 151);
	tm_chans.insert("РБ_МТ", QList<int>() << 152);
	tm_chans.insert("РЗ1_МТ", QList<int>() << 153);
	tm_chans.insert("РЗ2_МТ", QList<int>() << 154);
	tm_chans.insert("ФБ_МТ", QList<int>() << 155);
	tm_chans.insert("РАФАР1", QList<int>() << 156);
	tm_chans.insert("РАФАР2", QList<int>() << 157);
	tm_chans.insert("ФАФАР", QList<int>() << 158);
	tm_chans.insert("ПАФАР", QList<int>() << 159);
	tm_chans.insert("ОБЩ", QList<int>() << 160);

	bau_chans.insert("ВБАУ1", QList<int>() << 141);
	bau_chans.insert("ВБАУ2", QList<int>() << 142);
	bau_chans.insert("ВБАУ3", QList<int>() << 143);
	bau_chans.insert("ВПБАУ1", QList<int>() << 144);
	bau_chans.insert("ВПБАУ2", QList<int>() << 145);
	bau_chans.insert("ВПБАУ3", QList<int>() << 146);
	bau_chans.insert("ОБЩ", QList<int>() << 147);

	kontrol_ads_chans.insert(33, 33);
	kontrol_ads_chans.insert(34, 34);
	kontrol_ads_chans.insert(35, 35);
	kontrol_ads_chans.insert(36, 40);
	kontrol_ads_chans.insert(37, 49);
	kontrol_ads_chans.insert(38, 50);
	kontrol_ads_chans.insert(39, 51);
	kontrol_ads_chans.insert(40, 56);

}

QList<int> MApplication::make_rek_mid_pyro(int i_1, QList<int>& source)
{
	QList<int> tmp;
	for (int i = i_1+4; i < source.count(); i+=2)
		tmp << source[i_1] << source[i];
	i_1+=4;
	if (i_1 < (source.count()-2))
		tmp << make_rek_mid_pyro(i_1, source);

	return tmp;
}

void MApplication::initial_state_test()
{
	try
	{
		auto& ps_handler = getModuleReference<PSModule>();
		ps_handler.switchDevice("ИП Sorensen XTR 40-21");
		if ((*getModuleReference<KP50Module>())->tested && (*ps_handler)->tested)
			SSignalClass::Instance().toProtocol("ИБП включен и отключен от шин БС БКУПИ");
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
		startupErrors.push_back(QString(err.what()));
	}
}


bool MApplication::connect_to_monitor()
{
	try
	{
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
			emit emitAskReconnect("монитором со стороны второго сервера", ask_code);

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
			std::shared_ptr<RPC_SIGNAL_Object> mon_signal = signalObj->get_Signal_obj();
			toLog("Сервер 2: Соединение с монитором МКО успешно установленно");
			//QObject::connect(this, SIGNAL(timeStamp(QString&)), signalObj->get_Monitor().get(), SLOT(timeStamp(QString&)));
			//QObject::connect(signalObj, SIGNAL(timeStamp(QString&)), signalObj->get_Monitor().get(), SLOT(timeStamp(QString&)));
		}


		return true;

	}
	catch(std::exception& err)
	{
		toLog(QString("Критическая ошибка при соединении с монитором МКО: %1").arg(err.what()).toLocal8Bit());
		return true;
	}
}


bool MApplication::connect_kpa_mch()
{
	try
	{
		int ask_code = CON_SUCCESS;

		QString kpa_mch_ip_str = m_config.GetString("kpa_mch2_server_ip", "192.168.1.13");
		int kpa_mch_slot_port = m_config.GetInt("kpa_mch2_server_slot_port", 20011);
		int kpa_mch_signal_port = m_config.GetInt("kpa_mch2_server_signal_port", 20012);

		while (!kpa_mch_connection->connect_to_srv(kpa_mch_ip_str, kpa_mch_slot_port, kpa_mch_signal_port))
		{
			ask_code = CON_NEXT;
			emit emitAskReconnect("сервером КПА-МЧ2 со стороны второго сервера", ask_code);

			if (ask_code == CON_CANCEL)//кнопка "отмена"
				return false;

			if (ask_code == CON_NEXT)//кнопка "продолжить"
			{
				toLog("Ошибка при соединении с сервером КПА-МЧ2 со стороны второго сервера");
				break;
			}
		}
		if (ask_code == CON_SUCCESS)
		{

			toLog("Сервер 2: Соединение с сервером КПА-МЧ2 успешно установленно");

			connect(kpa_mch_connection->getSIGNALObj().get(), SIGNAL(newPI8datas(QVariant)),
				this, SLOT(newPI8datas(QVariant)));

		}
		return true;

	}
	catch (std::exception& err)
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


void MApplication::newPI8datas(QVariant new_data)
{
	SFRAMEModule::Instance().new_mt_data(new_data.toByteArray());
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
	initial_state_test();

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
			QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&bl::_1)->*&MODULE_LIST::value_type::second == sel_module))->first.c_str();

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
	QString mod_str = std::find_if(lst_modules.cbegin(), lst_modules.cend(), ((&bl::_1)->*&MODULE_LIST::value_type::second == module))->first.c_str();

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


void MApplication::getStatus()
{
	MODULE_LIST::iterator itr = lst_modules.begin();

	for(; itr != lst_modules.end(); ++itr)
		for(QMap<QString, QString>::iterator map_itr = itr->second->status.begin(); map_itr != itr->second->status.end(); ++map_itr)
			changeStatusFunc(map_itr.key(), map_itr.value());
}
bool MApplication::ask_user(QString message)
{
	int flag = -1;
	emit QueryOption(message, flag);
	
	if (flag > 0)
		toProtocol(tr("Прервано по запросу оператора."));
	return (flag==0);
}

// TODO: remove?
#define ASK_FOR_PROCEED \
	bool proceed = ask_user(QString("Ошибка %1. Продолжить?").arg(err.what())); \
	if(proceed == false) \
	return false;

int MApplication::OTKL_BKUPI(QString SHINA)//+
{
	int res = 0;

	try
	{
		SHINA = SHINA.toUpper();
		KP50Module& kp50_handler = getModuleReference<KP50Module>();
	
		KP50_CHANNELS cur_chan = (*kp50_handler)->get_chan_nom(SHINA.toLocal8Bit());
		res = cur_chan;
		(*kp50_handler)->ThrowExceptions(false);
		(*kp50_handler)->switch_chan(cur_chan, false);
		Sleep(100);
		(*kp50_handler)->FormExceptionOnErrors();
		if(SHINA == "ВСЕ")
		{
			startCurrents.clear();
			startCurrents << 0 << 0 << 0;
			toProtocol(QString("Выключены все шины"));
		}
		else
		{
			startCurrents[cur_chan-1] = 0;
			toProtocol(QString("Выключена шина %1").arg(SHINA));
		}
		res = 0;
	}
	catch(std::exception& err)
	{
		toProtocol(err.what());
	}

	return res;
}

double MApplication::getAI_U_minus()
{
	return (*getModuleReference<MN8Module>())->get_u_minus();
}
double MApplication::getAI_U_plus()
{
	return (*getModuleReference<MN8Module>())->get_u_plus();
}
double MApplication::getAI_t()
{
	return (*getModuleReference<MN8Module>())->get_t();
}

void ResistUIKsoi_thread::measure(double& U1, double& U2, double& Rplus, double& Rmin)
{
	QMutexLocker lock(&mtx);
	measuring_flag = true;
	emit measuring(measuring_flag);
	try
	{
		if(!vvk || !is4)
		{
			running = false;
			toProtocol("Оба устройства ИС4 и ВВК не заданы! контроль сопротивления невозможен");
			return;
		}
		vvk->switch_chan_off(EI,"1-200");
		vvk->switch_chan_off(SUM,"1-200");

		vvk->config_u(); //ВВК Ix/-Ux ->SUM  & +Ux ->EI
		is4->prepare_for_u(2); // ИС4 с границами -100 +100

		vvk->switch_chan_on(EI,101);
		vvk->switch_chan_on(SUM,102);
		Sleep(3000);
		double Ubs = is4->get_value();
	
		//восславить Олега за то, что почти все уже сделал!!!
		if( Ubs < 20)
			throw std::exception(QString("модуль ИС4: Ошибка измерения напряжения. Напряжение равно %1В").arg(Ubs, 0, 'g', 6).toLocal8Bit());
		else
			toLog(QString("Контроль сопротивлений утечки: Напряжение БС равно %1В").arg(Ubs, 0, 'g', 6));
	
		vvk->switch_chan_off(SUM,102);
		vvk->switch_chan_on(SUM,110);
		vvk->switch_chan_on(SUM, meas_r_a);
		vvk->switch_chan_on(EI, meas_r_b);
		// ждать 30 секунд. возможно этим -  IS4ModuleDevice::wait_ready(int _periods). спросить у Олега
		// уже не ждём ;)
		// все-таки ждем ))
		Sleep(static_cast<unsigned long>(izm_delay));
		double U1 = is4->get_value();
	
		if ( U1 < 9.9)
		{
			is4->prepare_for_u();
			U1 = is4->get_value();
			is4->prepare_for_u(2);
		}

		toLog(QString("Контроль сопротивлений утечки: Напряжение U1 равно %1В").arg(U1, 0, 'g', 6));

		vvk->switch_chan_off(EI,101);
		vvk->switch_chan_off(SUM,110);
		vvk->switch_chan_on(SUM,102);
		vvk->switch_chan_on(EI,110);
		Sleep(static_cast<unsigned long>(izm_delay));
		double U2 = is4->get_value();
	
		if( U2 < 9.9 )
		{
			is4->prepare_for_u();
			U2 = is4->get_value();
			is4->prepare_for_u(2);
		}

		toLog(QString("Контроль сопротивлений утечки: Напряжение U2 равно %1В").arg(U2, 0, 'g', 6));
		if (U1 < 0.001) U1 = 0.001;
		if (U2 < 0.001) U2 = 0.001;
		Rplus = izm_resist*((Ubs - U1) / U2 - 1);
		Rmin = izm_resist*((Ubs - U2) / U1 - 1);
		toLog(QString("Контроль сопротивлений утечки: Сопротивление R+ равно %1кОм %2").arg(Rplus / 1000, 0, 'g', 6).arg((Rplus > et_plus) ? "НОРМА" : "НЕ НОРМА"));
		toLog(QString("Контроль сопротивлений утечки: Сопротивление R- равно %1кОм %2").arg(Rmin / 1000, 0, 'g', 6).arg((Rmin > et_minus) ? "НОРМА" : "НЕ НОРМА"));

		std::vector<MsgFromTMDB> tmp_msgs;
		MsgFromTMDB tmp_single_msg;
		tmp_single_msg.dt = (long long)(QDateTime::currentMSecsSinceEpoch());
		tmp_single_msg.tm_code = 2;
		tmp_single_msg.value = Rplus;
		tmp_msgs.push_back(tmp_single_msg);
		tmp_single_msg.value = Rmin;
		//tmp_single_msg.dt = (long long)(QDateTime::currentMSecsSinceEpoch());
		tmp_single_msg.tm_code = 3;

		tmp_msgs.push_back(tmp_single_msg);
		emit resistChanged_db(tmp_msgs);
		emit resistChanged(Rplus, Rmin, et_plus, et_minus);
	}
	catch(std::exception& err)
	{
		toProtocol(QString("Срыв измерения. %1").arg(err.what()));
		emit resistMeasureErr();
	}

	vvk->switch_chan_off(EI,"1-200");
	vvk->switch_chan_off(SUM,"1-200");
	measuring_flag = false;
	emit measuring(measuring_flag);
}

void ResistUIKsoi_thread::setEtalonResist(const double& etalon_resist)
{
	QMutexLocker lock(&mtx);
	this->etalon_resist = etalon_resist;
}

void ResistUIKsoi_thread::run()
{
	SettingsManager m_config("Cometa", "СПО МКПА МЦА");
	puop_minus = m_config.GetFloat("puop_minus", 10e9);
	puop_plus = m_config.GetFloat("puop_plus", 10e9);
	meas_r_a = m_config.GetFloat("meas_r_a", 13);
	meas_r_b = m_config.GetFloat("meas_r_b", 14);
	running = true;
	while(running)
	{
		et_minus = (etalon_resist*puop_minus) / (etalon_resist + puop_minus);
		et_plus = (etalon_resist*puop_plus) / (etalon_resist + puop_plus);

		double U1 = 0, U2 = 0, Rplus = 0, Rmin = 0;

		measure(U1, U2, Rplus, Rmin);
		Sleep(20000);
	}
	emit resistChanged(0, 0, 0, 0);
}
