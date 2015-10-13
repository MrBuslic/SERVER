#include "msg_data.h"

#include <string>
#include <algorithm>


MsgDataCompareClass::MsgDataCompareClass()
{
	createDescMap();
}

void MsgDataCompareClass::createDescMap()
{
	typedef MessagesData MD;
	desc_map[MD::NCEL] = "Номер цели";
	desc_map[MD::N_K] = "Номер кадра";
	desc_map[MD::NOM_B] = "Номер объекта в Cat_B";
	desc_map[MD::NOM_M] = "Номер объекта в M32";
	desc_map[MD::P_SOOB] = "Признак типа сообщения (0 – предварительное, 1 – окончательное, 2 – ложное)";
	desc_map[MD::P_TR] = "Признак типа объекта (0 – одиночный, 1 - НГЦ)";
	desc_map[MD::SHST] = "Оценка широты точки старта";
	desc_map[MD::DLST] = "Оценка долготы точки старта";
	desc_map[MD::EE] = "Угол наклона большой полуоси";
	desc_map[MD::AE] = "Большая полуось доверительного эллипса";
	desc_map[MD::BE] = "Малая полуось доверительного эллипса";
	desc_map[MD::T_OBN] = "Время обнаружения";
	desc_map[MD::T_SOPR] = "Время сопровождения";
	desc_map[MD::T1] = "Массив времен сопровождения первой ступени траектории";
	desc_map[MD::T2] = "Массив времен сопровождения второй ступени траектории";
	desc_map[MD::T3] = "Массив времен сопровождения третьей ступени траектории";
	desc_map[MD::T4] = "Массив времен сопровождения четвертой ступени траектории";
	desc_map[MD::AZST] = "Точечная оценка азимута";
	desc_map[MD::DAZST] = "Полуразмер интервала для азимута";
	desc_map[MD::P_CAM] = "Признак первой камеры (0 – ШПК, 1 – УПК)";
	desc_map[MD::P_CAM1] = "Признак второй камеры (0 – ШПК, 1 – УПК)";
	desc_map[MD::P_IDENT0] = "Признак идентификации";
	desc_map[MD::P_BLAG] = "Признак обнаружения первой отметки траектории вне зоны предблика";
	desc_map[MD::N_N] = "Нижняя граница оценки количества обнаруженных объектов";
	desc_map[MD::N_V] = "Верхняя граница оценки количества обнаруженных объектов";
	desc_map[MD::PD] = "Признак достоверности обнаружения в M32";
	desc_map[MD::N_ST] = "Нижняя граница оценки времени старта";
	desc_map[MD::X0] = "Координата первой точки траектории по отсчетам";
	desc_map[MD::Y0] = "Координата первой точки траектории по строкам";
	desc_map[MD::TMIN] = "Нижняя граница оценки времени старта";
	desc_map[MD::TMAX] = "Верхняя граница оценки времени старта";
	desc_map[MD::A01] = "Коэффициент нулевой степени полинома, аппроксимирующего движение"\
												"объекта по азимуту в начале траектории";
	desc_map[MD::A11] = "Коэффициент первой степени полинома, аппроксимирующего движение "\
												"объекта по азимуту в начале траектории";
	desc_map[MD::A21] = "Коэффициент второй степени полинома, аппроксимирующего движение"\
												"объекта по азимуту в начале траектории";
	desc_map[MD::B01] = "Коэффициент нулевой степени полинома, аппроксимирующего движение "\
												"объекта по углу места в начале траектории";
	desc_map[MD::B11] = "Коэффициент первой степени полинома, аппроксимирующего движение "\
											"объекта по углу места в начале траектории";
	desc_map[MD::B21] = "Коэффициент второй степени полинома, аппроксимирующего движение "\
											"объекта по углу места в начале траектории";
	desc_map[MD::A02] = "Коэффициент нулевой степени полинома, аппроксимирующего движение"\
												"объекта по азимуту в конце траектории";
	desc_map[MD::A12] = "Коэффициент первой степени полинома, аппроксимирующего движение"\
												"объекта по азимуту в конце траектории";
	desc_map[MD::A22] = "Коэффициент второй степени полинома, аппроксимирующего движение"\
												"объекта по азимуту в конце траектории";
	desc_map[MD::B02] = "Коэффициент нулевой степени полинома, аппроксимирующего движение "\
											"объекта по углу места в конце траектории";
	desc_map[MD::B12] = "Коэффициент первой степени полинома, аппроксимирующего движение "\
											"объекта по углу места в конце траектории";
	desc_map[MD::B22] = "Коэффициент второй степени полинома, аппроксимирующего движение "\
											"объекта по углу места в конце траектории";
	desc_map[MD::TIP] = "Тип объекта";
	desc_map[MD::KL] = "Класс";
	desc_map[MD::GOS] = "Госпринадлежность";
	desc_map[MD::P_VOSST] = "Признак восстановленной служебной информации (0 – нет, 1 - есть)";
	desc_map[MD::P_SB] = "Признак наличия сбоев";
	desc_map[MD::NSBKDR] = "Общее количество пропущенных кадров";
	desc_map[MD::NSBFR] = "Общее количество сбойных фреймов";
	desc_map[MD::NSBPO] = "Общее количество сбоев в ПО";
	desc_map[MD::NB_SLI] = "Общее количество сбоев отсутствия служебной информации";
	desc_map[MD::N_AM32] = "Число авангардных объектов";
	desc_map[MD::P_AZIM] = "Признак определения азимута (0 – азимут не определяется, 1 – азимут определяется)";
	desc_map[MD::PR] = "Признак объекта (0 – действительный, 2 - ложный)";
	desc_map[MD::R] = "Нет описания";
	desc_map[MD::ROR] = "Район";
}

QString MsgDataCompareClass::compareData(const QList<int>& compare_params, 
											const std::map<int, MsgParam>& et,
											const std::map<int, MsgParam>& aim_data)
{
	QString str = "";
	for(auto itr(compare_params.begin()), end(compare_params.end()); 
			itr != end; ++itr)
	{
		int ind = *itr;
		MsgParam par = aim_data.at(ind);
		MsgParam et_par = et.at(ind);
		bool cmp_res = false;
		if(par.type == MsgParam::MDT_INT)
		{
			if(	(par.i_val <= et_par.i_val + et_par.err) && 
				(par.i_val >= et_par.i_val - et_par.err)
			  )
				cmp_res = true;
		}
		else
		{
			if(	(par.d_val <= et_par.d_val + et_par.err) && 
				(par.d_val >= et_par.d_val - et_par.err)
			  )
				cmp_res = true;
		}
		if(!cmp_res)
		{
			QString tmp = "";
			if(par.type == MsgParam::MDT_INT)
			{
				
				QString("действ. зн. %1 эталон c %2 до %3").arg(par.i_val)
											.arg(et_par.i_val - et_par.err)
											.arg(et_par.i_val + et_par.err);
			}
			else
			{
				QString("действ. зн. %1 эталон c %2 до %3").arg(par.d_val)
											.arg(et_par.d_val - et_par.err)
											.arg(et_par.d_val + et_par.err);
			}

			str += QString("\n%1 действ. зн. %2").arg(desc_map.value(ind));
		}
	}

	return str;
}

void MsgDataCompareClass::setEtalon(const std::vector<std::map<int, MsgParam> >& etalon)
{
	et_vect = etalon;
}

QString MsgDataCompareClass::msgToString(const std::map<int, MsgParam>& msg, 
											const QList<int>& compare_params)
{
	QString str = "";
	for(auto itr(compare_params.begin()), end(compare_params.end()); 
			itr != end; ++itr)
	{
		int ind = *itr;
		
		MsgParam par = msg.at(ind);
		if(par.type == MsgParam::MDT_INT)
			str += QString("\n %1: %2").arg(desc_map.value(ind)).arg(par.i_val);
		else
			str += QString("\n %1: %2").arg(desc_map.value(ind)).arg(par.d_val);
	}
	return str;
}

bool MsgDataCompareClass::findInEtalons(const std::map<int, MsgParam>& aim_data)
{

	/*for(auto itr(et_vect.begin()), end(et_vect.end()); itr != end; ++itr)
	{

	}*/
	return false;
}


void BKOI_Etalon_XmlParser::readData(const QString& data_str, std::vector<std::map<int, MsgParam> >& et_vect)
{
	typedef MessagesData  MD;

	et_vect.clear();

	using namespace boost::property_tree;
	
	int size = data_str.size();
	std::wstringstream dataStream;
	dataStream.write(data_str.toStdWString().c_str(), size);
	read_xml(dataStream, pt);
	auto doc = pt.get_child(L"document");
	BOOST_FOREACH(const wptree::value_type& etalon, doc)
	{
		if(etalon.first.compare(L"etalon"))
			continue;

		std::map<int, MsgParam> msg_pars;

		msg_pars[MD::NCEL] = MsgParam(etalon.second.get<int>(L"<xmlattr>.n_cel", 0));
		msg_pars[MD::N_K] = MsgParam(etalon.second.get<int>(L"<xmlattr>.n_k", 0));
		
		msg_pars[MD::NOM_B] =  MsgParam(etalon.second.get<int>(L"<xmlattr>.nom_b", 0));
		msg_pars[MD::NOM_M] = MsgParam(etalon.second.get<int>(L"<xmlattr>.nom_M", 0));
		msg_pars[MD::P_SOOB] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_soob", 0));
		msg_pars[MD::P_TR] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_tr", 0));

		msg_pars[MD::SHST] = MsgParam(etalon.second.get<double>(L"<xmlattr>.shst", 0));
		msg_pars[MD::DLST] = MsgParam(etalon.second.get<double>(L"<xmlattr>.dlst", 0));
		msg_pars[MD::EE] = MsgParam(etalon.second.get<double>(L"<xmlattr>.ee", 0));
		msg_pars[MD::AE] = MsgParam(etalon.second.get<double>(L"<xmlattr>.ae", 0));
		msg_pars[MD::BE] = MsgParam(etalon.second.get<double>(L"<xmlattr>.be", 0));

		msg_pars[MD::T_OBN] = MsgParam(etalon.second.get<double>(L"<xmlattr>.t_obn", 0));
		msg_pars[MD::T_SOPR] = MsgParam(etalon.second.get<double>(L"<xmlattr>.t_sopr", 0));
		msg_pars[MD::T1] = MsgParam(etalon.second.get<double>(L"<xmlattr>.t1", 0));
		msg_pars[MD::T2] = MsgParam(etalon.second.get<double>(L"<xmlattr>.t2", 0));
		msg_pars[MD::T3] = MsgParam(etalon.second.get<double>(L"<xmlattr>.t3", 0));
		msg_pars[MD::T4] = MsgParam(etalon.second.get<double>(L"<xmlattr>.t4", 0));
		msg_pars[MD::AZST] = MsgParam(etalon.second.get<double>(L"<xmlattr>.azst", 0));
		msg_pars[MD::DAZST] = MsgParam(etalon.second.get<double>(L"<xmlattr>.dazst", 0));

		msg_pars[MD::P_CAM] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_cam", 0));
		msg_pars[MD::P_CAM1] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_cam1", 0));
		msg_pars[MD::P_IDENT0] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_ident0", 0));
		msg_pars[MD::P_BLAG] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_blag", 0));
		msg_pars[MD::N_N] = MsgParam(etalon.second.get<int>(L"<xmlattr>.n_n", 0));
		msg_pars[MD::N_V] = MsgParam(etalon.second.get<int>(L"<xmlattr>.n_v", 0));
		msg_pars[MD::PD] = MsgParam(etalon.second.get<int>(L"<xmlattr>.Pd", 0));
		msg_pars[MD::N_ST] = MsgParam(etalon.second.get<int>(L"<xmlattr>.n_st", 0));

		msg_pars[MD::X0] = MsgParam(etalon.second.get<int>(L"<xmlattr>.x0", 0));
		msg_pars[MD::Y0] = MsgParam(etalon.second.get<int>(L"<xmlattr>.y0", 0));

		msg_pars[MD::TMIN] = MsgParam(etalon.second.get<double>(L"<xmlattr>.tmin", 0));
		msg_pars[MD::TMAX] = MsgParam(etalon.second.get<double>(L"<xmlattr>.tmax", 0));

		msg_pars[MD::A01] = MsgParam(etalon.second.get<double>(L"<xmlattr>.a01", 0));
		msg_pars[MD::A11] = MsgParam(etalon.second.get<double>(L"<xmlattr>.a11", 0));
		msg_pars[MD::A21] = MsgParam(etalon.second.get<double>(L"<xmlattr>.a21", 0));
		msg_pars[MD::B01] = MsgParam(etalon.second.get<double>(L"<xmlattr>.b01", 0));
		msg_pars[MD::B11] = MsgParam(etalon.second.get<double>(L"<xmlattr>.b11", 0));
		msg_pars[MD::B21] = MsgParam(etalon.second.get<double>(L"<xmlattr>.b21", 0));

		msg_pars[MD::A02] = MsgParam(etalon.second.get<double>(L"<xmlattr>.a02", 0));
		msg_pars[MD::A12] = MsgParam(etalon.second.get<double>(L"<xmlattr>.a12", 0));
		msg_pars[MD::A22] = MsgParam(etalon.second.get<double>(L"<xmlattr>.a22", 0));
		msg_pars[MD::B02] = MsgParam(etalon.second.get<double>(L"<xmlattr>.b02", 0));
		msg_pars[MD::B12] = MsgParam(etalon.second.get<double>(L"<xmlattr>.b12", 0));
		msg_pars[MD::B22] = MsgParam(etalon.second.get<double>(L"<xmlattr>.b22", 0));

		msg_pars[MD::TIP] = MsgParam(etalon.second.get<int>(L"<xmlattr>.tip", 0));
		msg_pars[MD::KL] = MsgParam(etalon.second.get<int>(L"<xmlattr>.kl", 0));
		msg_pars[MD::GOS] = MsgParam(etalon.second.get<int>(L"<xmlattr>.gos", 0));

		msg_pars[MD::P_VOSST] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_vosst", 0));
		msg_pars[MD::P_SB] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_sb", 0));
		msg_pars[MD::NSBKDR] = MsgParam(etalon.second.get<int>(L"<xmlattr>.Nsbkdr", 0));
		msg_pars[MD::NSBFR] = MsgParam(etalon.second.get<int>(L"<xmlattr>.Nsbfr", 0));
		msg_pars[MD::NSBPO] = MsgParam(etalon.second.get<int>(L"<xmlattr>.NsbPO", 0));
		msg_pars[MD::NB_SLI] = MsgParam(etalon.second.get<int>(L"<xmlattr>.NB_SLI", 0));

		msg_pars[MD::N_AM32] = MsgParam(etalon.second.get<int>(L"<xmlattr>.n_aM32", 0));

		msg_pars[MD::P_AZIM] = MsgParam(etalon.second.get<int>(L"<xmlattr>.p_azim", 0));
		msg_pars[MD::PR] = MsgParam(etalon.second.get<int>(L"<xmlattr>.Pr", 0));
		msg_pars[MD::R] = MsgParam(etalon.second.get<int>(L"<xmlattr>.R", 0));
		msg_pars[MD::ROR] = MsgParam(etalon.second.get<int>(L"<xmlattr>.ROR", 0));

		et_vect.push_back(msg_pars);
	}
}




