#include "application.h"
#pragma warning (push, 0)
#include <boost/assign/list_of.hpp>
#include "etalons_reader.h"
#include <numeric>
#include "unmbkoi.h"
#pragma warning (pop)


int MApplication::NACHAT_KONTROL_AI(int DLIT)
{
	ADSModule& tmp_ads = getModuleReference<ADSModule>();
	MN8Module& tmp_mn8 = getModuleReference<MN8Module>();
	if ((*tmp_mn8)->running)
		LOG_AND_RETURN("Инструмент МН8-И еще запущен", LOGIC_ERROR);
	(*tmp_mn8)->start_measuring(DLIT);
	tmp_ads.switch_to_device(1)->start_measuring();
	tmp_ads.switch_to_device(2)->start_measuring();

	return SUCCESS;
}

int MApplication::KONTROL_AI(QVariantList NOMER1) 
{
	return kontrol_ai_local(NOMER1, 3);
}


int MApplication::NACHAT_KONTROL_AI_ADS(int DLIT)
{
	ADSModule& tmp_ads = getModuleReference<ADSModule>();
	tmp_ads.switch_to_device(1)->start_measuring();
	tmp_ads.switch_to_device(2)->start_measuring();

	return SUCCESS;
}

int MApplication::KONTROL_AI_ADS(QVariantList NOMER1) 
{
	try
	{
		INT_INT_VECT ads_detail_vect;
		INT_VECT kontrol_ads_vect;
		if (NOMER1.count() == 0)
		{
			toProtocol("Список для контроля пуст");
			return ARGUMENT_ERROR;
		}
		for (int i = 0; i< NOMER1.count(); i++)
		{
			KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(NOMER1[i].toString()));
			if (itr == kiak_commands.end())
			{
				toProtocol(tr("Выполнение невозможно. Команда не найдена"));
				return LOGIC_ERROR;
			}
			INT_VECT ads_vect;
			ads_vect.insert(ads_vect.begin(), itr->second.get<4>().begin(), itr->second.get<4>().end());
			ads_vect.insert(ads_vect.begin(), itr->second.get<6>().begin(), itr->second.get<6>().end());

			ads_detail_vect.push_back(ads_vect);
		}
		KIAK_COMMANDS::iterator itr= kiak_commands.find(get_num_by_name(NOMER1[0].toString()));
		bool bs_flag = getModuleReference<STUFFModule>().MVKU_Poll();
		bool await_flag = (itr->first<401 || itr->first>416)/*если не КУУКП*/ ||bs_flag;
		bool await_ai = ( (itr->second.get<8>()&2/*наличие АИ*/) == 2);
		await_flag &= await_ai;
		int ads_num = (itr->first<1000)?2:1; // <1000 - релейные комманды, остальные - матричные
		int tmp_empty_ads = (ads_num==1)?2:1;
		ADSModule& tmp_ads = getModuleReference<ADSModule>();
		boost::shared_ptr<ADSModuleDevice> empty_ads_dev = tmp_ads.switch_to_device(tmp_empty_ads);
		boost::shared_ptr<ADSModuleDevice> ads_dev = tmp_ads.switch_to_device(ads_num);
		empty_ads_dev->get_data();
		bool empty_ads_flag = empty_ads_dev->get_data_changed();
		ads_dev->get_data();
		bool ai_flag = ads_dev->get_data_changed();

		if (!await_flag)
			if(!ai_flag)
			{
				if (!await_ai)
					toProtocol("Ожидаемое отсутствие АИ");
				else
					toProtocol("Отсутствие АИ при отсутствии БС от УКП");

				return SUCCESS;
			}
			else
			{
				if (!await_ai)
					toProtocol("Наличие АИ при ожидаемом отсутствии");
				else
					toProtocol("Наличие АИ при отсутствии БС от УКП");

				return LOGIC_ERROR;
			}
		else
		{

			if(!ai_flag)
			{
				toProtocol("Отсутствие АИ");
				return LOGIC_ERROR;
			}
			else
			{	

				//toProtocol("Дошли до проверок");
				bool success_flag = true;
				bool ads_flag = tmp_ads.check_data_detail(ads_detail_vect, ads_num);
				success_flag &= ads_flag;
				if (!ads_flag)
				{
					QStringList tmp_list = ads_dev->get_err_list();
					//toProtocol(QString("размер списка адс - %1").arg(tmp_list.count()));
					for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
						toProtocol(*itr);

					toProtocol("Неверная информация на целевом АДС");
				}

				if(empty_ads_flag)
					toProtocol("Наличие информации на пустом АДС");
				success_flag &= !empty_ads_flag;

				return success_flag ? SUCCESS: LOGIC_ERROR;

			}
		}
	}
	catch(AI_Err& err)
	{
		toProtocol(QString("%1 код ошибки: %2").arg(err.what()).arg(err.code));
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::KONTROL_AI_LINIYA(QString LINIYA, QVariantList NOMER1) 
{
	return kontrol_ai_local(NOMER1, (LINIYA == "О") ? 1 : 2);
}

int MApplication::kontrol_ai_local(QVariantList NOMER1, int line) 
{
	try
	{
		bool mn8_flag = false;
		INT_VECT ads_vect;
		INT_VECT kontrol_ads_vect;
		INT_VECT mn8_vect;
		if (NOMER1.count() == 0)
		{
			toProtocol("Список для контроля пуст");
			return ARGUMENT_ERROR;
		}
		for (int i = 0; i< NOMER1.count(); i++)
		{
			KIAK_COMMANDS::iterator itr = kiak_commands.find(get_num_by_name(NOMER1[i].toString()));
			if (itr == kiak_commands.end())
			{
				toProtocol(tr("Выполнение невозможно. Команда не найдена"));
				return LOGIC_ERROR;
			}
			if (line & 1)
				ads_vect.insert(ads_vect.begin(), itr->second.get<4>().begin(), itr->second.get<4>().end());

			if (line & 2)
				ads_vect.insert(ads_vect.begin(), itr->second.get<6>().begin(), itr->second.get<6>().end());

			if ( (itr->first>=401 || itr->first<=416) && (line != 3) )
				kontrol_ads_vect.push_back(kontrol_ads_chans[itr->second.get<4>()[0]]);

		}
		KIAK_COMMANDS::iterator itr= kiak_commands.find(get_num_by_name(NOMER1[0].toString()));
		bool bs_flag = getModuleReference<STUFFModule>().MVKU_Poll();
		bool await_flag = (itr->first<401 || itr->first>416)/*если не КУУКП*/|| ( (itr->first>=401 || itr->first<=416) && (line != 3) ) ||bs_flag;
		bool await_ai = ( (itr->second.get<8>()&2/*наличие АИ*/) == 2);
		await_flag &= await_ai;
		int ads_num = (itr->first<1000)?2:1; // <1000 - релейные комманды, остальные - матричные
		int tmp_empty_ads = (ads_num==1)?2:1;
		ADSModule& tmp_ads = getModuleReference<ADSModule>();
		MN8Module& tmp_mn8 = getModuleReference<MN8Module>();
		while( !(*tmp_mn8)->get_received_flag() && !(*tmp_mn8)->get_time_ended() )
		{
			Sleep(100);
			QApplication::processEvents();
		}
		boost::shared_ptr<ADSModuleDevice> empty_ads_dev = tmp_ads.switch_to_device(tmp_empty_ads);
		boost::shared_ptr<ADSModuleDevice> ads_dev = tmp_ads.switch_to_device(ads_num);
		empty_ads_dev->get_data();
		bool empty_ads_flag = empty_ads_dev->get_data_changed();
		ads_dev->get_data();
		bool ai_flag = ads_dev->get_data_changed();

		INT_VECT& tmp_vect = itr->second.get<5>();
		INT_VECT& tmp_vect2 = itr->second.get<7>();
		QList<int> tmp_plus_chan;
		QList<int> tmp_minus_chan;
		if (line & 1)
		{
			if (tmp_vect.size() > 0)
				tmp_minus_chan << tmp_vect[0];
			if (tmp_vect.size() > 1)
				tmp_plus_chan << tmp_vect[1];
		}

		if (line & 2)
		{
			if (tmp_vect2.size() > 0)
				tmp_minus_chan << tmp_vect2[0];
			if (tmp_vect2.size() > 1)
				tmp_plus_chan << tmp_vect2[1];
		}

		if ( (itr->first>=401 && itr->first<=404) && (line != 3) )
			tmp_minus_chan << 1;//вход самоконтроля (основная линия)

		if ( (itr->first>=405 && itr->first<=408) && (line != 3) )
			tmp_minus_chan << 2;//вход самоконтроля (резервная линия)


		mn8_flag = (*tmp_mn8)->check_data(tmp_plus_chan,tmp_minus_chan);
		if(!mn8_flag)
		{
			QStringList tmp_list = (*tmp_mn8)->get_err_list();
			//toProtocol(QString("размер списка мн8и - %1").arg(tmp_list.count()));
			for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
				toProtocol(*itr);

			toProtocol("Неверная информация на МН8И");
		}

		if (!await_flag)
			if(!ai_flag)
			{
				if (!await_ai)
					toProtocol("Ожидаемое отсутствие АИ");
				else
					toProtocol("Отсутствие АИ при отсутствии БС от УКП");

				return SUCCESS;
			}
			else
			{
				if (!await_ai)
					toProtocol("Наличие АИ при ожидаемом отсутствии");
				else
					toProtocol("Наличие АИ при отсутствии БС от УКП");

				return LOGIC_ERROR;
			}
		else
		{

			if(!ai_flag)
			{
				toProtocol("Отсутствие АИ");
				return LOGIC_ERROR;
			}
			else
			{	

				//toProtocol("Дошли до проверок");
				bool success_flag = true;
				bool ads_flag = ads_dev->check_data(ads_vect);
				success_flag &= ads_flag;
				if (!ads_flag)
				{
					QStringList tmp_list = ads_dev->get_err_list();
					//toProtocol(QString("размер списка адс - %1").arg(tmp_list.count()));
					for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
						toProtocol(*itr);

					toProtocol("Неверная информация на целевом АДС");
				}

				if ( (itr->first>=401 && itr->first<=408) && (line != 3) )
				{
					empty_ads_flag = empty_ads_dev->check_data(kontrol_ads_vect);
					if (!empty_ads_flag)
					{
						QStringList tmp_list = empty_ads_dev->get_err_list();
						//toProtocol(QString("размер списка адс - %1").arg(tmp_list.count()));
						for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
							toProtocol(*itr);

						toProtocol("Неверная информация на контрольном АДС");
					}
					success_flag &= empty_ads_flag;
				}
				else
				{
					if (empty_ads_flag)
					{
						toProtocol("Наличие информации на пустом АДС");
						empty_ads_dev->print_channels();
						QStringList tmp_list = empty_ads_dev->get_err_list();
						for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
							toProtocol(*itr);
					}
					success_flag &= !empty_ads_flag;
				}

				success_flag &= mn8_flag;

				return success_flag ? SUCCESS: LOGIC_ERROR;
				///проверка через мн8и
			}
		}
	}
	catch(AI_Err& err)
	{
		toProtocol(QString("%1 код ошибки: %2").arg(err.what()).arg(err.code));
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::check_arr(QList<int> arr)
{
	int slovo=0;
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	int tmp_size = arr.count();
	//SErrorLog::Instance().writeln("///////Стыковка////////");
	for (int i = 0; i< tmp_size; i++)
	{
		(*vvk_handler)->switch_chan_on(EI, arr.at(i));
		double tmp = (*is4_handler)->get_value();
		//SErrorLog::Instance().writeln(QString::number(tmp));
		//toLog(QString("канал %1 %2Ом").arg(arr.at(i)).arg(tmp));
		toProtocol(QString("канал %1 %2Ом").arg(arr.at(i)).arg(tmp));
		slovo = slovo << 1;
		if ((tmp > 0) && (tmp <= 500))
			slovo += 1;
		(*vvk_handler)->switch_chan_off(EI, arr.at(i));
	}
	//SErrorLog::Instance().writeln("///////////////////////");
	return slovo;
}

int MApplication::KONTROL_STYKOVKI_MCA()
{
	int res = SUCCESS;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 15);
	(*vvk_handler)->switch_chan_on(EI, 63);
	double tmp = (*is4_handler)->get_value();
	if ((tmp <0)||(tmp > 500))
		res = LOGIC_ERROR;
	(*vvk_handler)->switch_chan_off(SUM, 15);
	(*vvk_handler)->switch_chan_off(EI, 63);
	return res;
}

int MApplication::KONTROL_STYKOVKI_BKUPI(int ETALON1, int ETALON2)
{
	//был бы физический смысл - сделал бы enum. а так....
	static QList<int> first_arr = QList<int>() << 61 << 63 << 62 << 66 << 64 << 60 << 69 << 68 << 67 << 65 << 59 << 10;
	static QList<int> second_arr = QList<int>() << 59 << 65 << 67 << 68 << 69 << 60 << 64 << 66 << 62 << 63 << 61 << 9;
	static QMap<int, QString> msg_map;
	msg_map.insert(9, "ЕК51, РХ125/24");
	msg_map.insert(10, "ЕК51, РХ125/49");
	msg_map.insert(59, "27В некомм, РХ3");
	msg_map.insert(65, "ЕК54, РХ6");
	msg_map.insert(67, "ЕК46, РХ124");
	msg_map.insert(68, "ЕК47, РХ126");
	msg_map.insert(69, "ЕП48, РХ127");
	msg_map.insert(60, "27В комм, РХ102");
	msg_map.insert(64, "ЕК64, РХ128");
	msg_map.insert(66, "ЕК44, РХ120");
	msg_map.insert(62, "ЕК67, РХ101");
	msg_map.insert(63, "ЕК43, РХ5");
	msg_map.insert(61, "ЕК42, РХ7");
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 9);
	bool res = true;
	int first_res = check_arr(first_arr);
	if (first_res != ETALON1)
	{
		toProtocol(QString("СЛОВО1 не равно ЭТАЛОН1: %1 %2").arg(first_res).arg(ETALON1));
		for (int i = 0; i< 16; i++)
			if ((first_res & (1 << i)) != (ETALON1 & (1 << i)))
				toProtocol(QString("Разряд %1 разъем %2").arg(i).arg(msg_map.value(first_arr[i], "не используется")));
		res = false;
	}
	(*vvk_handler)->switch_chan_off(SUM, 9);
	(*vvk_handler)->switch_chan_on(SUM, 10);
	int second_res = check_arr(second_arr);
	if (second_res != ETALON2)
	{
		toProtocol(QString("СЛОВО2 не равно ЭТАЛОН2: %1 %2").arg(second_res).arg(ETALON2));
		for (int i = 0; i< 16; i++)
			if ((second_res & (1 << i)) != (ETALON2 & (1 << i)))
				toProtocol(QString("Разряд %1 разъем %2").arg(i).arg(msg_map.value(second_arr[i], "не используется")));
		res = false;
	}
	(*vvk_handler)->switch_chan_off(SUM, 10);
	///////////////////////////////////////////////////////////////////////
	(*is4_handler)->stop_process();
	(*is4_handler)->prepare_for_r(7);
	(*vvk_handler)->switch_chan_on(EI, 110);
	for ( QMap<int, QString>::iterator itr = msg_map.begin(); itr!=msg_map.end(); ++itr)
	{
		(*vvk_handler)->switch_chan_on(SUM, itr.key());
	}
	for (int i = 0; i< 10; ++i)
	{
		Sleep(1000);
		QApplication::processEvents();
	}
	double tmp = (*is4_handler)->get_value();
	for ( QMap<int, QString>::iterator itr = msg_map.begin(); itr!=msg_map.end(); ++itr)
	{
		(*vvk_handler)->switch_chan_off(SUM, itr.key());
	}
	if (tmp < 1e6)
	{
		toProtocol(QString("Сопротивление между цепями контроля стыковки и корпусом %1 Ом").arg(tmp));
		res = false;
		for ( QMap<int, QString>::iterator itr = msg_map.begin(); itr!=msg_map.end(); ++itr)
		{
			(*vvk_handler)->switch_chan_on(SUM, itr.key());
			tmp = (*is4_handler)->get_value();
			toProtocol(QString("   %1 %2 Ом").arg(itr.value()).arg(tmp));
			(*vvk_handler)->switch_chan_off(SUM, itr.key());
		}
	}
	else 
		toProtocol("Сопротивление между цепями контроля стыковки и корпусом НОРМА");
	(*is4_handler)->stop_process();
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_STYKOVKI_PUOP(QVariantList ETALON1)
{
	bool res = true;


	styk_map _map;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();

	_map.insert("ЕП45",	styk_str(1,	2,	"ЕП45"));
	_map.insert("ЕК53",	styk_str(3,	4,	"ЕК53"));
	_map.insert("27 некомм",	styk_str(5,	6,	"27 некоммутируемое"));
	_map.insert("27 комм",	styk_str(7,	8,	"27 коммутируемое"));
	_map.insert("ЕК51",	styk_str(9,	10,	"ЕК51"));
	_map.insert("ЕК42",	styk_str(11, 12,	"ЕК42"));
	_map.insert("ЕК67",	styk_str(13, 14,	"ЕК67"));
	_map.insert("ЕК43",	styk_str(15, 16,	"ЕК43"));
	_map.insert("ЕК64",	styk_str(17, 18,	"ЕК64"));
	_map.insert("ЕП26",	styk_str(19, 20,	"ЕП26"));
	_map.insert("ЕП27",	styk_str(21, 22,	"ЕП27"));
	_map.insert("ЕК54",	styk_str(23, 24,	"ЕК54"));
	_map.insert("ЕФ51", styk_str(25, 26,	"ЕФ51"));
	_map.insert("ЕК44",	styk_str(27, 28,	"ЕК44"));
	_map.insert("ЕК46",	styk_str(29, 30,	"ЕК46"));
	_map.insert("ЕК47",	styk_str(31, 32,	"ЕК47"));
	_map.insert("ЕП22",	styk_str(33, 34,	"ЕП22"));

	_map.insert("ЕП23",	styk_str(35,	36,	"ЕП23"));
	_map.insert("ЕП24",	styk_str(37,	38,	"ЕП24"));
	_map.insert("ЕК31",	styk_str(39,	40,	"ЕК31"));
	_map.insert("ЕП28",	styk_str(41,	42,	"ЕП28"));
	_map.insert("ЕП30",	styk_str(43,	44,	"ЕП30"));
	_map.insert("ЕП29",	styk_str(45,	46,	"ЕП29"));
	_map.insert("ЕП10",	styk_str(47,	48,	"ЕП10"));
	_map.insert("ЕП11",	styk_str(49,	50,	"ЕП11"));
	_map.insert("ЕП48",	styk_str(51,	52,	"ЕП48"));
	_map.insert("ЕФ52",	styk_str(53,	54,	"ЕФ52"));
	_map.insert("ЕФ125",	styk_str(55,	56,	"ЕФ125"));
	_map.insert("ЕФ126",	styk_str(57,	58,	"ЕФ126"));

	_map.insert("RS422_1",	styk_str(70,	71,	"RS422_1"));
	_map.insert("RS422_2",	styk_str(72,	73,	"RS422_2"));
	_map.insert("RS422_3",	styk_str(74,	75,	"RS422_3"));
	_map.insert("МТ8_4Л",	styk_str(76,	77,	"МТ8_4Л"));
	_map.insert("АДС128",	styk_str(78,	79,	"АДС128"));

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	int tmp_size = ETALON1.count();
	for (int i = 0; i< tmp_size; i++)
	{
	  styk_map::iterator itr = _map.find(ETALON1.at(i).toString());
		if (itr != _map.end())
		{
			(*vvk_handler)->switch_chan_on(SUM, itr->in1);
			(*vvk_handler)->switch_chan_on(EI, itr->in2);
			double tmp = (*is4_handler)->get_value();
			SErrorLog::Instance().writeln(QString::number(tmp));
			toLog(QString("каналы %1 %2 %3Ом").arg(itr->in1).arg(itr->in2).arg(tmp));
			if ((tmp <0)||(tmp > 500))
			{
				toProtocol(QString("Нет КС жгута %1").arg(itr->msg));
				res = false;
			}
			(*vvk_handler)->switch_chan_off(SUM, itr->in1);
			(*vvk_handler)->switch_chan_off(EI, itr->in2);
		}
		else
		{
			(*is4_handler)->stop_process();		
			throw std::exception(QString("Шины \"%1\" не существует").arg(ETALON1.at(i).toString()).toLocal8Bit());
		}
	}


	(*is4_handler)->stop_process();

	return res ? SUCCESS : LOGIC_ERROR;
}


int MApplication::KONTROL_TM_BAU(QVariantList IMYA1_ZNACHENIE1)
{
	bool res = true;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, bau_chans["ОБЩ"].at(0));

	for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
	{
		QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
		QString chanName = item.at(0).toString();
		int chanState = item.at(1).toInt();
		PYRO_MAP::iterator itr = bau_chans.find(chanName);
		if (itr == bau_chans.end())
			LOG_AND_RETURN(QString("Сигнала \"%1\" не существует").arg(chanName), ARGUMENT_ERROR);
		int chanNum = bau_chans[chanName].at(0);
		(*vvk_handler)->switch_chan_on(EI, chanNum);
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 %2 Ом").arg(chanNum).arg(tmp));
		if ( (tmp > 500) != (chanState == 0) )
		{
			res  = false;
			toProtocol(QString("ТМ БАУ %1 НЕ НОРМА: полученное значение - %2, ожидаемое зачение - %3").arg(chanName).arg( (tmp>500) ? 0 : 1 ).arg(chanState));
		}
		(*vvk_handler)->switch_chan_off(EI, chanNum);

	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, bau_chans["ОБЩ"].at(0));
	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::KONTROL_BS_RX120() 
{
	KP50Module& kp50_handler = getModuleReference<KP50Module>();
	//kp50_handler.check_Uout_on_channel(KPCHANNEL_2, 10, 50);
	bool errFlag = false;
	auto chan2_v = (*kp50_handler)->get_uout(KPCHANNEL_2);
	auto chan3_v = (*kp50_handler)->get_uout(KPCHANNEL_3);
	if ((chan2_v < 10) || (chan3_v < 10))
	{
		toProtocol(QString("Выходное напряжение коммутируемых шин отсутствует или не в норме, канал 2 = %1, канал 3 = %2").arg(chan2_v).arg(chan3_v));
		errFlag = true;
	}
	bool chan2_state = (*kp50_handler)->get_chan_state(KPCHANNEL_2);
	bool chan3_state = (*kp50_handler)->get_chan_state(KPCHANNEL_3);
	if ( (!chan2_state) || (!chan3_state))
	{
		errFlag = true;
		QString out = "Не подключены коммутируемые шины ";
		if (!chan2_state)
			out += "К1 ";
		if (!chan3_state)
			out += "К2 ";
		toProtocol(out);
	}

	if (errFlag)
		return LOGIC_ERROR;

	ADSModule& ads_handler = getModuleReference<ADSModule>();
	ads_handler.switch_to_device(1);
	if (!(*ads_handler)->check_vect_imm(boost::assign::list_of(97)(98)(113))) //3)	Проконтролировать состояние входов 97, 98, 113 инструмента АДС128
	{
		QStringList tmp_list = (*ads_handler)->get_err_list();
		//toProtocol(QString("размер списка адс - %1").arg(tmp_list.count()));
		for (QStringList::iterator itr = tmp_list.begin(); itr!=tmp_list.end(); ++itr)
			toProtocol(*itr);
		toProtocol("Контроль БС на РХ120 НЕ НОРМА");
		return LOGIC_ERROR;
	};

	return SUCCESS;
}

int MApplication::NACHAT_KONTROL_PODRYVA(double NAPR_NIZH, double NAPR_VERX)
{
	ADSModule& ads_handler = getModuleReference<ADSModule>();
	boost::shared_ptr<ADSModuleDevice> ads_dev_handler = ads_handler.switch_to_device(2);
	ads_dev_handler->conf_analog_mask(0xC0, NAPR_NIZH, NAPR_VERX);
	ads_dev_handler->start_measuring();
	//(*ads_handler)->start_measuring();
	return SUCCESS;
}
int MApplication::KONTROL_PODRYVA(QString IMYA_GRUPPY, QString REZHIM)
{
	bool res = true;
	ADSModule& ads_handler = getModuleReference<ADSModule>();
	boost::shared_ptr<ADSModuleDevice> ads_dev_handler = ads_handler.switch_to_device(2);
	ads_dev_handler->get_data();
	ads_dev_handler->read_data_pyro();
	if (REZHIM == "замыкание")
		res = ads_dev_handler->check_shortcuts();
	else
	{
		PYRO_MAP::iterator itr = pp_ads_chans.find(IMYA_GRUPPY);
		if (itr != pp_ads_chans.end())
			res = ads_dev_handler->check_data_pyro(itr->toVector().toStdVector());
		else
			LOG_AND_RETURN(QString("Группы %1 не существует").arg(IMYA_GRUPPY), ARGUMENT_ERROR);
	}

	if (!res)
	{
		QStringList tmp_list = ads_dev_handler->get_err_list();
		for (QStringList::iterator list_itr = tmp_list.begin(); list_itr!=tmp_list.end(); ++list_itr)
			toProtocol(*list_itr);
	}
	else
		if (REZHIM == "замыкание")
			toProtocol(QString("При выдаче импульса подрыва %1 замыканий на шины питания НЕТ").arg(IMYA_GRUPPY));
		else
			toProtocol(QString("При выдаче импульса подрыва %1 длительность соответствует норме. Выходной ток БКИС в диапазоне от 1,5 до 2,5А НОРМА").arg(IMYA_GRUPPY));

	return res ? SUCCESS : LOGIC_ERROR;
}


int MApplication::KONTROL_TM_AFS(QVariantList IMYA1_ZNACHENIE1) 
{
	bool res = true;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, tm_chans["ОБЩ"].at(0));

	for (int i = 0; i<IMYA1_ZNACHENIE1.count(); i++)
	{
		QVariantList item = IMYA1_ZNACHENIE1.at(i).toList();
		QString chanName = item.at(0).toString();
		int chanState = item.at(1).toInt();
		PYRO_MAP::iterator itr = tm_chans.find(chanName);
		if (itr == tm_chans.end())
			LOG_AND_RETURN(QString("Сигнала \"%1\" не существует").arg(chanName), ARGUMENT_ERROR);
		int chanNum = tm_chans[chanName].at(0);
		(*vvk_handler)->switch_chan_on(EI, chanNum);
		double tmp = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(chanNum).arg(tm_chans["ОБЩ"].at(0)).arg(tmp));
		if ( (tmp > 500) != (chanState == 0) )
		{
			res  = false;
			toProtocol(QString("ТМ АФС %1 НЕ НОРМА: полученное значение - %2, ожидаемое зачение - %3").arg(chanName).arg( (tmp>500) ? 0 : 1 ).arg(chanState));
		}
		(*vvk_handler)->switch_chan_off(EI, chanNum);

	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, tm_chans["ОБЩ"].at(0));
	return res ? SUCCESS : LOGIC_ERROR;

}

int MApplication::KONTROL_PIROPATRONOV_4P(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX)
{
	bool res = true;
	bool zam_res = true;
	bool med_res = true;
	bool pp_res = true;
	QList <int> tmp_list;
	for (QVariantList::iterator pp_iter = PP1.begin(); pp_iter != PP1.end(); ++pp_iter)
	{
		PYRO_MAP::iterator itr = pp_chans.find((*pp_iter).toString());
		if (itr == pp_chans.end())
			LOG_AND_RETURN(QString("Пиропатрона %1 не существует").arg((*pp_iter).toString()), ARGUMENT_ERROR);
		tmp_list << pp_chans[(*pp_iter).toString()];
	}
	//static  = QList<int>() << 111 << 112 << 113 << 114 /**/<<115<<116<<117<<118/**/<< 119 << 120 << 121 << 122/**/<<123<<124<<125<<126;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	SIZ_VYX.clear();
	SPP_VYX.clear();
	(*is4_handler)->prepare_for_r(8/*100 МОм*/);
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 110/*корпус БКУПИ*/);
	for (int i =0; i<tmp_list.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp = (*is4_handler)->get_value();
		SIZ_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал 110 %2 Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SIZ*1000))
		{
			toProtocol(QString("Сопротивление изоляции меньше нормы (канал %1 %2 Ом)").arg(tmp_list.at(i)).arg(tmp));
			zam_res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, 110/*корпус БКУПИ*/);

	if (zam_res)
		toProtocol("Замыкания нитей пиропатронов на корпус НЕТ");

	Sleep(100);

	QList<int> tmp_list_med = make_rek_mid_pyro(0, tmp_list);

	
	(*is4_handler)->prepare_for_r(3, 2);
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list_med.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list_med.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list_med.at(i+1));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp = (*is4_handler)->get_value();
		//SPP_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list_med.at(i)).arg(tmp_list_med.at(i+1)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SPPRAZ*1000))
		{
			toProtocol(QString("Сопротивление разобщеных линий меньше нормы (канал %1  канал %2 %3 Ом)").arg(tmp_list_med.at(i)).arg(tmp_list_med.at(i+1)).arg(tmp));
			med_res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list_med.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list_med.at(i+1));
	}
	(*is4_handler)->stop_process();

	if (med_res)
		toProtocol("Замыкания нитей пиропатронов между собой НЕТ");

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list.count(); i+=4)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+1));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp1 = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp1));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list.at(i)).arg(tmp_list.at(i+1)).arg(tmp1));
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+1));

		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i+2));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+3));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp2 = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp2));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list.at(i+2)).arg(tmp_list.at(i+3)).arg(tmp2));
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i+2));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+3));

		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+2));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp3 = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp3));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list.at(i)).arg(tmp_list.at(i+2)).arg(tmp3));
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+2));

		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i+1));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+3));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp4 = (*is4_handler)->get_value();
		SErrorLog::Instance().writeln(QString::number(tmp4));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list.at(i+1)).arg(tmp_list.at(i+3)).arg(tmp4));
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i+1));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+3));

		double tmp = (tmp1+tmp2-tmp3-tmp4)/2;

		SPP_VYX << tmp << tmp;
		if ((tmp < 0) || (tmp > 10000))
		{
			toProtocol(QString("%1: Нить ПП оборвана (канал %2)").arg(PP1.at(i/2).toString()).arg(tmp_list.at(i)));
			pp_res = false;
		}
		else if ((tmp > SPP_VERX) || (tmp < SPP_NIZH))
			{
				toProtocol(QString("%1: Сопротивление ПП не в пределах нормы (канал %2 %3 Ом)").arg(PP1.at(i/2).toString()).arg(tmp_list.at(i)).arg(tmp));
				pp_res = false;
			}
	}
	(*is4_handler)->stop_process();

	return (zam_res&&med_res&&pp_res) ? SUCCESS : LOGIC_ERROR;
}


int MApplication::KONTROL_PIROPATRONOV(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX)
{
	bool res = true;
	bool zam_res = true;
	bool med_res = true;
	bool pp_res = true;
	QList <int> tmp_list;
	for (QVariantList::iterator pp_iter = PP1.begin(); pp_iter != PP1.end(); ++pp_iter)
	{
		PYRO_MAP::iterator itr = pp_chans.find((*pp_iter).toString());
		if (itr == pp_chans.end())
			LOG_AND_RETURN(QString("Пиропатрона %1 не существует").arg((*pp_iter).toString()), ARGUMENT_ERROR);
		tmp_list << pp_chans[(*pp_iter).toString()];
	}
	//static  = QList<int>() << 111 << 112 << 113 << 114 /**/<<115<<116<<117<<118/**/<< 119 << 120 << 121 << 122/**/<<123<<124<<125<<126;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	SIZ_VYX.clear();
	SPP_VYX.clear();
	(*is4_handler)->prepare_for_r(8/*100 МОм*/);
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 110/*корпус БКУПИ*/);
	for (int i =0; i<tmp_list.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		Sleep(2000);//Ожидание зарядки паразитных емкостей
		double tmp = (*is4_handler)->get_value();
		SIZ_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал 110 %2 Ом").arg(tmp_list.at(i)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SIZ*1000))
		{
			toProtocol(QString("Сопротивление изоляции меньше нормы (канал %1 %2 Ом)").arg(tmp_list.at(i)).arg(tmp));
			zam_res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
	}
	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, 110/*корпус БКУПИ*/);

	if (zam_res)
		toProtocol("Замыкания нитей пиропатронов на корпус НЕТ");

	Sleep(100);

	QList<int> tmp_list_med = make_rek_mid_pyro(0, tmp_list);

	
	(*is4_handler)->prepare_for_r(3, 2);
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list_med.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list_med.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list_med.at(i+1));
		Sleep(1000);//Ожидание зарядки паразитных емкостей
		double tmp = (*is4_handler)->get_value();
		//SPP_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list_med.at(i)).arg(tmp_list_med.at(i+1)).arg(tmp));
		if ((tmp > 0)&&( tmp <= SPPRAZ*1000))
		{
			toProtocol(QString("Сопротивление разобщеных линий меньше нормы (канал %1  канал %2 %3 Ом)").arg(tmp_list_med.at(i)).arg(tmp_list_med.at(i+1)).arg(tmp));
			med_res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, tmp_list_med.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list_med.at(i+1));
	}
	(*is4_handler)->stop_process();

	if (med_res)
		toProtocol("Замыкания нитей пиропатронов между собой НЕТ");

	(*is4_handler)->prepare_for_r();
	(*vvk_handler)->config_r();

	for (int i =0; i<tmp_list.count(); i+=2)
	{
		(*vvk_handler)->switch_chan_on(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_on(SUM, tmp_list.at(i+1));
		Sleep(1000);//Ожидание зарядки паразитных емкостей
		double tmp = (*is4_handler)->get_value();
		SPP_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал %2 %3 Ом").arg(tmp_list.at(i)).arg(tmp_list.at(i+1)).arg(tmp));
		if ((tmp < 0) || (tmp > 10000))
		{
			toProtocol(QString("%1: Нить ПП оборвана (канал %2)").arg(PP1.at(i/2).toString()).arg(tmp_list.at(i)));
			pp_res = false;
		}
		else if ((tmp > SPP_VERX) || (tmp < SPP_NIZH))
			{
				toProtocol(QString("%1: Сопротивление ПП не в пределах нормы (канал %2 %3 Ом)").arg(PP1.at(i/2).toString()).arg(tmp_list.at(i)).arg(tmp));
				pp_res = false;
			}
		(*vvk_handler)->switch_chan_off(EI, tmp_list.at(i));
		(*vvk_handler)->switch_chan_off(SUM, tmp_list.at(i+1));
	}
	(*is4_handler)->stop_process();
	return (zam_res&&med_res&&pp_res) ? SUCCESS : LOGIC_ERROR;
}


int MApplication::KONTROL_DOZ_BSDK(double NAPR_VERX, QVariantList& NAPR_VYX, QVariantList& SOPR_VYX)
{
	bool res = true;
	static QList<int> probes = QList<int>() << 137 << 138 << 139;
	QMutexLocker lock(&resist_th.mtx);
	VVKModule& vvk_handler = getModuleReference<VVKModule>();
	IS4Module& is4_handler = getModuleReference<IS4Module>();
	NAPR_VYX.clear();
	SOPR_VYX.clear();
	(*is4_handler)->prepare_for_u();
	(*vvk_handler)->config_u();
	(*vvk_handler)->switch_chan_on(SUM, 140/*общий ТМ*/);
	for (int i =0; i<probes.count(); i++)
	{
		(*vvk_handler)->switch_chan_on(EI, probes.at(i));
		double tmp = (*is4_handler)->get_value();
		NAPR_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал 140 %2 В").arg(probes.at(i)).arg(tmp));
		if ((tmp < -NAPR_VERX )&&( tmp > NAPR_VERX))
		{
			toProtocol(QString("Напряжение не норма (канал %1 %2 В)").arg(probes.at(i)).arg(tmp));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, probes.at(i));
	}


	(*is4_handler)->prepare_for_r(4);
	(*vvk_handler)->config_r();
	(*vvk_handler)->switch_chan_on(SUM, 140/*общий ТМ*/);


	for (int i =0; i<probes.count(); i++)
	{
		(*vvk_handler)->switch_chan_on(EI, probes.at(i));
		double tmp = (*is4_handler)->get_value();
		SOPR_VYX << tmp;
		SErrorLog::Instance().writeln(QString::number(tmp));
		toLog(QString("канал %1 канал 140 %2 Ом").arg(probes.at(i)).arg(tmp));
		if ((tmp < 400 )||( tmp > 1500))
		{
			toProtocol(QString("Сопротивление не норма (канал %1 %2 Ом)").arg(probes.at(i)).arg(tmp));
			res = false;
		}
		(*vvk_handler)->switch_chan_off(EI, probes.at(i));
	}

	(*is4_handler)->stop_process();
	(*vvk_handler)->switch_chan_off(SUM, 140/*общий ТМ*/);

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::PRIZNAK_KOM_BKUPI(int NOMER_KOMANDY)
{
	KIAK_COMMANDS::iterator itr = kiak_commands.find(NOMER_KOMANDY);
	if (itr == kiak_commands.end())
	{
		toProtocol(tr("Команда не найдена"));
		return 2;//по прил. 1
	}
	if ((itr->second.get<8>() & 4)/*признак внутренней*/ == 0)
		return SUCCESS;
	else
		return 1;//по прил. 1
}

int MApplication::KONTROL_CHASTOTY(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2) 
{
	if ((N<10) || (N>100) || 
		(!(QList<int>() << 1 << 10 << 100).contains(T)) ||
		(DOP1<2) || (DOP1>4) ||
		(DOP2<1) || (DOP2>10))
			LOG_AND_RETURN("Ошибка в значениях аргументов", ARGUMENT_ERROR);

#pragma region RBStdTest
	auto& rbstd = getModuleReference<RBStdModule>();
	if (!(*rbstd)->GetPowerState(RBStdModuleDevice::Mode_Ch1))
	{
		toProtocol("Стандарт частоты не включен. Выполнение невозможно");
		return DRIVER_ERROR;
	};

	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
	{
		if (!(*rbstd)->GetChannelState(chan))
		{
			toProtocol("Выходы стандарта частоты не подключены. Выполнение невозможно");
			return DRIVER_ERROR;
		}
	};
#pragma endregion 
#pragma region comparatorTest
	auto& rrc = getModuleReference<RRC101Module>();
	RRC001Result value;
	try
	{
		(*rrc)->Clear();
		value = (*rrc)->GetMeasure();
	}
	catch (const RRC101_Err&)
	{
		(*rrc)->SetAccumMode(RRC101ModuleDevice::RRC101_AccumOff);
		Sleep(500);
		(*rrc)->SetFreqMode(Freq_5MHz);
		Sleep(2000);

		try
		{
			value = (*rrc)->GetMeasure();
		}
		catch (const RRC101_Err& err)
		{
			LOG_AND_RETURN(QString("Компаратор Ч7-1014 неисправен, отсутствуют обмены. %1").arg(err.what()), DRIVER_ERROR);
		}
	};

	std::vector<DWORD> timestamps;
	/* Параметры проверки */
	static const int NUM_CHECKS = 10;
	static const float REF_MSEC = 1000;
	static const float MAX_VARIANCE = 0.1f;

	(*rrc)->Clear();
	for (int i=0; i<NUM_CHECKS; ++i)
	{
		value = (*rrc)->GetMeasure();
		DWORD timestamp = timeGetTime();
		//OutputDebugString((boost::wformat(L"Read: %E @ %i\n") % value.m_Freq % timestamp).str().c_str());
		timestamps.push_back(timestamp);
	}

	for (int i=0; i<NUM_CHECKS-1; ++i)
	{
		DWORD delta = (timestamps[i+1] - timestamps[i]);
		if ((delta > REF_MSEC * (1 + MAX_VARIANCE) ) || (delta < REF_MSEC * (1 - MAX_VARIANCE)))
			LOG_AND_RETURN("Неисправность Ч7-1014. Нарушение периода выдачи информации (Устройства не прогреты?)", DRIVER_ERROR);
	}

	if (value.m_iFreqMode != Freq_5MHz)
	{
		toLog("Неверный код частоты с Ч7-1014. Установка кода частоты");
		(*rrc)->SetFreqMode(Freq_5MHz);
		(*rrc)->Clear();
		Sleep(1500);
		value = (*rrc)->GetMeasure();
		if (value.m_iFreqMode != Freq_5MHz)
			LOG_AND_RETURN("Код частоты в Ч7-1014 не устанавливается", DRIVER_ERROR);
	};
#pragma endregion

#pragma region measurement
	std::vector<double> measurements;
	measurements.reserve(N*T);

	(*rrc)->Clear();
	for (int i = 0; i < N*T; ++i)
		measurements.push_back((*rrc)->GetMeasure().m_Freq);

	double freqMean = std::accumulate(measurements.begin(), measurements.end(), 0.0f) / double(measurements.size());
	// TODO: Если задано ИМЯ1, то запомнить ООЧ в переменной или элементе массива ИМЯ1
	IMYA1 = freqMean;

	toProtocol(QString().sprintf("Среднее относительное отклонение частоты = %E", freqMean));

	std::vector<double> measureBuckets;
	measureBuckets.reserve(N);
	
	// TODO: validate iterator math
	for (auto bucketStart = measurements.begin(); bucketStart != measurements.end(); bucketStart += T) 
		measureBuckets.push_back( 
			std::accumulate(bucketStart, bucketStart + T, 0.0f) / double(T)
			);

	std::vector<double> avgBuckets;
	avgBuckets.reserve(N-1);
	for (int i = 0; i < N-1; ++i)
		avgBuckets.push_back(pow(measureBuckets[i+1] - measureBuckets[i], 2));

	double quadMean = sqrt( std::accumulate(avgBuckets.begin(), avgBuckets.end(), 0.0f) / double((N-1) * 2) );
	// TODO: Если задано ИМЯ2, то запомнить СОЧ в переменной или элементе массива ИМЯ2
	IMYA2 = quadMean;
#pragma endregion

	toProtocol(QString().sprintf("Относительное среднеквадратическое двухвыборочное отклонение частоты = %E", quadMean));
	
	bool okFlag = true;
	
	QString msg = "Среднее относительное отклонение частоты "; 
	if (fabs(freqMean) >= double(DOP1 * 1E-10)) //  * 1000
	{
		okFlag = false;
		toProtocol(msg + "НЕ НОРМА");
	}
	else
		toProtocol(msg + "НОРМА");

	msg = "Относительное среднеквадратическое двухвыборочное отклонение частоты ";
	if (fabs(quadMean) >= double(DOP2 * 1E-11)) // * 100
	{
		okFlag = false;
		toProtocol(msg + "НЕ НОРМА");
	}
	else
		toProtocol(msg + "НОРМА");

	return okFlag ? SUCCESS : LOGIC_ERROR;
}


int MApplication::SAMOKONTROL_MKPA_PIRO(double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX)
{
	return KONTROL_PIROPATRONOV(QVariantList() <<
								 "ПП1_О" <<
								 "ПП1_Р" <<
								 "ПП2_О" <<
								 "ПП2_Р" <<
								 "ПП3_О" <<
								 "ПП3_Р" <<
								 "ПП4_О" <<
								 "ПП4_Р" <<
								 "ПП5_О" <<
								 "ПП5_Р" <<
								 "ПП6_О" <<
								 "ПП6_Р" <<
								 "ПП7_О" <<
								 "ПП7_Р" <<
								 "ПП8_О" <<
								 "ПП8_Р" <<
								 "ПП9_О" <<
								 "ПП9_Р" <<
								 "ПП10_О" <<
								 "ПП10_Р" <<
								 "ПП11_О" <<
								 "ПП11_Р" <<
								 "ПП12_О" <<
								 "ПП12_Р" <<
								 "ПП13_О" <<
								 "ПП13_Р" <<
								 "ПП14_О" <<
								 "ПП14_Р"
								 ,
								 SPP_NIZH, SPP_VERX, SIZ, SPPRAZ, SPP_VYX, SIZ_VYX);
}

int MApplication::USTANOVIT_NPK_AI(QVariantList UN1)
{
	ADSModule& ads = getModuleReference<ADSModule>();
	connect(&ads, SIGNAL(AIchanged()), this, SLOT(SetAIError()));
	ads.switch_to_device(1);
	(*ads)->startNPKControl();
	ads.switch_to_device(2);
	(*ads)->startNPKControl();

	return SUCCESS;
}
int MApplication::SNYAT_NPK_AI(QVariantList UN1)
{
	ADSModule& ads = getModuleReference<ADSModule>();
	ads.switch_to_device(1);
	(*ads)->stopNPKControl();
	ads.switch_to_device(2);
	(*ads)->stopNPKControl();
	return SUCCESS;
}

int MApplication::KONTROL_Rvx_RM_MBK07(double& IMYA_PEREM)
{
	auto& dev = getModuleReference<NRPZModule>();

	double _pow = (*dev)->get_power();
	IMYA_PEREM = _pow;
	toProtocol(QString("P на входе РМ МБК07 - %1 Вт").arg(_pow));

	return SUCCESS;
}

int MApplication::KONTROL_Rvyx_KPRD(double& IMYA_PEREM)
{
	auto& dev = getModuleReference<MN8Module>();
	(*dev)->start_measuring(-1);
	while( !(*dev)->get_received_flag() && !(*dev)->get_time_ended() )
	{
		Sleep(100);
		QApplication::processEvents();
	}
	double tmp_p = (*dev)->get_chan_val(6);
	IMYA_PEREM = tmp_p;
	toProtocol(QString("Pвых КПРД %1").arg(tmp_p));
	// 7 >=1.5

	return (tmp_p <= -1.5)?SUCCESS:LOGIC_ERROR;
}

int MApplication::VKLYUCHIT_STANDART()
{
	auto& dev = getModuleReference<RBStdModule>();

	(*dev)->SetPowerState(RBStdModuleDevice::Mode_Ch1, RBStdModuleDevice::Op_On);
	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
		(*dev)->SetChannelState(chan, RBStdModuleDevice::Op_On);

	// Проверка реального состояния железа
	if (!(*dev)->GetPowerState(RBStdModuleDevice::Mode_Ch1))
		LOG_AND_RETURN("Ошибка контроля включения и подключения выходов", LOGIC_ERROR);

	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
	{
		if (!(*dev)->GetChannelState(chan))
			LOG_AND_RETURN("Ошибка контроля включения и подключения выходов", LOGIC_ERROR);
	};

	LOG_AND_RETURN("Стандарт частоты включен", SUCCESS);
}

int MApplication::VYKLYUCHIT_STANDART()
{
	auto& dev = getModuleReference<RBStdModule>();

	(*dev)->SetPowerState(RBStdModuleDevice::Mode_Ch1, RBStdModuleDevice::Op_Off);
	if ((*dev)->GetPowerState(RBStdModuleDevice::Mode_Ch1))
		LOG_AND_RETURN("Ошибка отключения выхода", LOGIC_ERROR);

	for (int chan = RBStdModuleDevice::CHAN_GROUP1_MIN; chan <= RBStdModuleDevice::CHAN_GROUP1_MAX; ++chan)
	{
		(*dev)->SetChannelState(chan, RBStdModuleDevice::Op_Off);
		if ((*dev)->GetChannelState(chan))
			LOG_AND_RETURN("Ошибка отключения каналов питания", LOGIC_ERROR);
	};

	LOG_AND_RETURN("Стандарт частоты выключен", SUCCESS);
}

int MApplication::PODKLYUCHIT_NAGRUZKI_KU(QString TIP)
{
	bool res = true;

	getModuleReference<STUFFModule>().switchDevice("КУ и МКУ");
	STUFFModuleDevice* stuff_device = (*getModuleReference<STUFFModule>());
	bool work_flag = TIP == "Р";
	if (stuff_device->mfsk()->PollChannels(work_flag?stuff_device->work_mask:stuff_device->control_mask))
	{
		toProtocol("Нагрузки включены ранее");
		return SUCCESS;
	}
	stuff_device->mfsk()->SetChannels(work_flag?stuff_device->work_mask:stuff_device->control_mask);

	res = stuff_device->mfsk()->PollChannels(work_flag?stuff_device->work_mask:stuff_device->control_mask);
	if (stuff_device->mfsk()->PollChannels(stuff_device->work_mask))
		changeStatusFunc("Нагрузки 38 Ом", "ПОДКЛЮЧЕНЫ");

	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

int MApplication::OTKLYUCHIT_NAG_KU()
{
	bool res = true;

	getModuleReference<STUFFModule>().switchDevice("КУ и МКУ");
	STUFFModuleDevice* stuff_device = (*getModuleReference<STUFFModule>());
	stuff_device->mfsk()->UnsetChannels(stuff_device->control_mask|stuff_device->work_mask);
	if (!stuff_device->mfsk()->PollChannels2(stuff_device->work_mask))
		changeStatusFunc("Нагрузки 38 Ом", "ОТКЛЮЧЕНЫ");
	res = true;

	return ((res) ? SUCCESS : OTHER_ERROR);	   // TODO: check
}

int MApplication::USTANOVIT_POROG_AI(double L0P, double L1P, double L0M, double L1M)
{
	bool res = true;

	(*getModuleReference<MN8Module>())->set_voltage_level(L1P);
	//res = getModuleReference<ADSModule>().set_levels(L0P, L1P, L0M, L1M);
	res = SADSModule::Instance().set_levels(L0P, L1P, L0M, L1M);
	
	
	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}


int MApplication::PODAT_BS_UKP_LKA05(int KOD) 
{ 
	// 1)	Проверить состояние подачи питания на БКУПИ. TODO
	if ((*getModuleReference<KP50Module>())->check_allchan_state(true) != 3/*число каналов*/)
	{
		SNYAT_BS_UKP_LKA05();
		toProtocol("Питание на БКУПИ не подано");
		return LOGIC_ERROR;
	}
	getModuleReference<STUFFModule>().MVKU_UKP_On(KOD);

	return SUCCESS;
}; 

int MApplication::SNYAT_BS_UKP_LKA05()
{ 
	getModuleReference<STUFFModule>().MVKU_UKP_Off();
	toProtocol("БС от УКП с ЛКА05 снято");

	return SUCCESS;
}; 

int MApplication::IZMERIT_SOPR_UT_KSOI()
{	
	double U1, U2, Rplus, Rmin;
	resist_th.measure(U1, U2, Rplus, Rmin);

	toLog(QString("Контроль сопротивлений утечки: Напряжение U2 равно %1").arg(U2));

	QString Rutp = "Сопротивление утечки шины + ";
	if( U2 < 0.4 )
		Rutp += "более 1 МОм"; 
	else 
		Rutp += QString::number(Rplus);

	QString Rutm = "Сопротивление утечки шины - ";
	if( U1 < 0.4 )
		Rutm += "более 1 МОм"; 
	else
		Rutm += QString::number(Rmin);

	toProtocol(Rutp);
	toProtocol(Rutm);

	return SUCCESS;
}

int MApplication::N9010A_SBROS_NASTROEK()
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	n9010a->mode_preset();
	return SUCCESS;

}

int MApplication::N9010A_UST_DIAPAZON_CHASTOT(double NACH_CHASTOTA, QString ED_IZM1, double KONECH_CHASTOTA, QString ED_IZM2)
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	n9010a->set_freq(0, NACH_CHASTOTA, ED_IZM1);
	n9010a->set_freq(1, KONECH_CHASTOTA, ED_IZM2);
	return SUCCESS;
}

int MApplication::N9010A_UST_POLOSY_CHASTOT(double ZNACHENIE, QString ED_IZM)
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	n9010a->res_bw(ZNACHENIE, ED_IZM);
	return SUCCESS;

}

int MApplication::N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA()
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	n9010a->set_trace_max(1);
	return SUCCESS;
}

int MApplication::N9010A_SNIMOK_EKRANA(QString IMYA_FAJLA)
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	n9010a->copy_save(IMYA_FAJLA);
	return SUCCESS;
}

int MApplication::N9010A_UST_ED_IZMER_VERT_SHKALY(QString ED_IZM)
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	n9010a->set_ed_izm(ED_IZM);
	return SUCCESS;
}

int MApplication::N9010A_IZMERIT_UROVEN_SIGNALA(double& UR_SIG)
{
	N9010AModuleDevice* n9010a = (*getModuleReference<N9010AModule>());
	UR_SIG = n9010a->pick_search();
	toProtocol(QString("результат измерения равен %1").arg(UR_SIG));

	return SUCCESS;
}

int MApplication::VYDAT_KU_S_MCA_SH(int PSHM, int MSHM, QString VYX)
{
	auto& stuffMod = getModuleReference<STUFFModule>();
    stuffMod.switchDevice("МШМ");
	auto MSHMdev = (*stuffMod)->mfsk();
    stuffMod.switchDevice("ПШМ");
	auto PSHMdev = (*stuffMod)->mfsk();
	  
	if (PSHM < 12)
	{
		int P_Mask = 0;
		if (VYX.contains("О"))
		{
			P_Mask |= 1 << (PSHM+1);
		}
		if (VYX.contains("Р"))
		{
			P_Mask |= 1 << (PSHM+13);
		}
		PSHMdev->PulseChannelsAsync(P_Mask, 240);
	}

	if (MSHM < 12)
	{
		int M_Mask = 0;
		if (VYX.contains("О"))
		{
			M_Mask |= 1 << (MSHM+1);
		}
		if (VYX.contains("Р"))
		{
			M_Mask |= 1 << (MSHM+13);
		}
		MSHMdev->PulseChannelsAsync(M_Mask, 240);
	}
	
	return SUCCESS;
}

int MApplication::VYDAT_RKU_S_MCA_SH(int RSH, QString VYX)
{
	auto& stuffMod = getModuleReference<STUFFModule>();
    stuffMod.switchDevice("РК");
	auto RKdev = (*stuffMod)->mfsk();
	  
	if (RSH < 12)
	{
		int RK_Mask = 0;
		if (VYX.contains("О"))
		{
			RK_Mask |= 1 << (RSH+1);
		}
		if (VYX.contains("Р"))
		{
			RK_Mask |= 1 << (RSH+9);
		}
		RKdev->PulseChannelsAsync(RK_Mask, 240);
	}
	
	return SUCCESS;
}

int MApplication::VKL_KONTROL_SOPR_UTECHKI()
{
	if(!resist_th.isRunning())
		resist_th.start();
	return SUCCESS;
}

int MApplication::OTKL_KONTROL_SOPR_UTECHKI()
{
	if(resist_th.isRunning())
		resist_th.stop_thread();
	return SUCCESS;
}

int MApplication::RAZRESH_KONTROL_SOPR_UTECHKI(bool RAZRESH)
{
	need_I_ctrl = RAZRESH;
	return SUCCESS;
}

int MApplication::VKL_KONTROL_NAPR_UTECHKI()
{
	if (!mn8_thread->isRunning())
		mn8_thread->start();
	return SUCCESS;
}

int MApplication::UST_KONTROL_NAPR_UTECHKI(double NAPR)
{
	m_config.SetFloat("leak_voltage", NAPR);
	mn8_thread->set_leak_voltage(NAPR);
	return SUCCESS;
}


int MApplication::OTKL_KONTROL_NAPR_UTECHKI()
{
	if (mn8_thread->isRunning())
		mn8_thread->stop();
	return SUCCESS;
}
int MApplication::RAZRESH_KONTROL_NAPR_UTECHKI(bool RAZRESH)
{
	need_U_ctrl = RAZRESH;
	return SUCCESS;

}

int MApplication::SOXR_SOPR_UTECHKI_PUOP(int SOPR_MINUS, int SOPR_PLYUS)
{
	m_config.SetFloat("puop_minus", SOPR_MINUS * 1000);
	m_config.SetFloat("puop_plus", SOPR_PLYUS * 1000);
	return SUCCESS;
}

int MApplication::PARAMETRY_SOPR_UTECHKI(int ETALON, int VREMYA, double SOPR_IZM)
{
	resist_th.set_params(ETALON, VREMYA, SOPR_IZM);
	return SUCCESS;
}


int MApplication::OSCIL_AVTOUSTANOVKA()
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->autoset();
	return SUCCESS;
}

int MApplication::OSCIL_MASHTAB_GORIZONTALNO(int ZNACHENIE, QString ED_IZM)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->scale_hor(ZNACHENIE, ED_IZM);
	return SUCCESS;
}

int MApplication::OSCIL_MASHTAB_VERTIKALNO(int ZNACHENIE, int KANAL, QString ED_IZM)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->scale_vert(KANAL, ZNACHENIE, ED_IZM);
	return SUCCESS;
}

int MApplication::OSCIL_UROVEN(int ZNACHENIE, int KANAL, QString ED_IZM)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->TriggerLevel(KANAL, ZNACHENIE, ED_IZM);
	return SUCCESS;
}

int MApplication::OSCIL_ODINOCHNYJ_ZAPUSK()
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->singleSeq();
	return SUCCESS;
}


int MApplication::OSCIL_SOXRANIT_SIGNAL(QString IMYA, int ISTOCHNIK)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());

	DPO->save_oscill(IMYA, ISTOCHNIK);
	return SUCCESS;
}

int MApplication::OSCIL_ZAXVAT_SXS(int TRIGER)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	QString mode = "RISE";
	if (TRIGER == 1)
		mode = "FALL";
	DPO->set_trigger(mode);
	return SUCCESS;
}

int MApplication::OSCIL_SNIMOK_EKRANA(QString IMYA_FAJLA)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->save_image(IMYA_FAJLA);
	return SUCCESS;
}

int MApplication::OSCIL_VYBOR_KANALA(QString SOSTOYANIE, int KANAL)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->select_channel(SOSTOYANIE, KANAL);
	return SUCCESS;
}

int MApplication::OSCIL_STOP_PUSK(QString SOSTOYANIE)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->stop_pusk(SOSTOYANIE);
	return SUCCESS;
}

int MApplication::OSCIL_NASTR_PO_UMOLCH()
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->default_setup();
	return SUCCESS;
}

int MApplication::OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(int ZNACHENIE)
{
	DPO4054BModuleDevice* DPO = (*getModuleReference<DPO4054BModule>());
	DPO->singleSeqPause(ZNACHENIE);
	return SUCCESS;
}

int MApplication::SCHITAT_MIN_ZNACH_SOPR_UTECHKI(QVariantList& SOPR_PLUS, QVariantList& SOPR_MINUS, QString DATA_NACHALA, QString DATA_OKONCHANIYA)
{
	SOPR_PLUS.clear();
	SOPR_MINUS.clear();
	int res = SUCCESS;

	MCA_TM_Db_Reader reader;
	int tm_code = 2;

	QVariantMap res_map_R_PLUS = reader.GetMapByTMCode(tm_code, DATA_NACHALA, DATA_OKONCHANIYA, "value", "value", 1);
	if (reader.isErr())
		LOG_AND_RETURN(reader.getErrText(), LOGIC_ERROR);
	double res_val_R_PLUS = res_map_R_PLUS["value"].toDouble();

	qint64 tmp_long = res_map_R_PLUS["dt"].toLongLong();
	if (tmp_long == 0)
	{
		toProtocol("На данном временном интервале значения напряжения Rplus отсутствуют.");
		res = LOGIC_ERROR;
	}
	else
	{
		QString time_R_PLUS = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");

		tm_code = 3;
		QVariant res_val_R_MINUS = reader.GetValueByTMCode(tm_code, time_R_PLUS, time_R_PLUS, "value", "value", 0);
		if (reader.isErr())
			LOG_AND_RETURN(reader.getErrText(), LOGIC_ERROR);

		SOPR_PLUS << time_R_PLUS << res_val_R_PLUS << res_val_R_MINUS.toDouble();
		toProtocol(QString("Минимальное значение Rplus = %1 в %2. Rminus = %3").arg(res_val_R_PLUS).arg(time_R_PLUS).arg(res_val_R_MINUS.toDouble()));
	}
	tm_code = 3;
	QVariantMap res_map_R_MINUS = reader.GetMapByTMCode(tm_code, DATA_NACHALA, DATA_OKONCHANIYA, "value", "value", 1);
	if (reader.isErr())
		LOG_AND_RETURN(reader.getErrText(), LOGIC_ERROR);
	double res_val_R_MINUS = res_map_R_MINUS["value"].toDouble();

	tmp_long = res_map_R_MINUS["dt"].toLongLong();
	if (tmp_long == 0)
	{
		toProtocol("На данном временном интервале значения напряжения Rminus отсутствуют.");
		res = LOGIC_ERROR;
	}
	else
	{
		QString time_R_MINUS = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");

		tm_code = 2;
		QVariant res_val_R_PLUS2 = reader.GetValueByTMCode(tm_code, time_R_MINUS, time_R_MINUS, "value", "value", 0);
		if (reader.isErr())
			LOG_AND_RETURN(reader.getErrText(), LOGIC_ERROR);

		SOPR_MINUS << time_R_MINUS << res_val_R_PLUS2.toDouble() << res_val_R_MINUS;
		toProtocol(QString("Минимальное значение Rminus = %1 в %2. Rplus = %3").arg(res_val_R_MINUS).arg(time_R_MINUS).arg(res_val_R_PLUS2.toDouble()));
	}
	return res;
}

int MApplication::SCHITAT_MAKS_ZNACH_NAPR_UTECHKI(QVariantList& NAPR_UTECHKI, QString DATA_NACHALA, QString DATA_OKONCHANIYA)
{
	NAPR_UTECHKI.clear();
	MCA_TM_Db_Reader reader;
	int tm_code = 1;

	QVariantMap res = reader.GetMapByTMCode(tm_code, DATA_NACHALA, DATA_OKONCHANIYA, "value", "value", -1);
	if (reader.isErr())
		LOG_AND_RETURN(reader.getErrText(), LOGIC_ERROR);
	double resVAlue = res["value"].toDouble();
	
	qint64 tmp_long = res["dt"].toLongLong();
	if (tmp_long == 0)
		LOG_AND_RETURN("На данном временном интервале значения напряжения отсутствуют.", LOGIC_ERROR);
	QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");

	NAPR_UTECHKI << tmp_time_str << resVAlue;
	LOG_AND_RETURN(QString("Значение симметрии напряжения %1 зарегестированно в %2").arg(QString::number(resVAlue)).arg(tmp_time_str), SUCCESS);
}