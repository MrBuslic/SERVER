#include <application.h>

int MApplication::SOSTOYANIE_IBEP_impl_CVK(QVariant& IMYA)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	
	typedef DWORD (_stdcall*getIbepSt)(pIBEPSTATE);
	getIbepSt get_ibep_st = (getIbepSt)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPSTATE state;
	if(get_ibep_st != NULL)
	{
		ibep_thread.mutex.lock();
		res = get_ibep_st(&state);
		ibep_thread.mutex.unlock();
		toProtocol(QString("Состояние ИБЭП: \n\tпризнак установки сетевого соединения с ИБЭП %1, \
									\n\tпризнак подключение коммутируемой БС %2,\
									\n\tпризнак подключение некоммутируемой БС %3,\
									\n\tпризнак подключение контроля тока утечки %4")
									.arg(state.ConnIBEP).arg(state.CommBC).arg(state.NoCommBC).arg(state.CntrIUt));
		QVariantMap vmap;
		vmap.insert("ConnIBEP", state.ConnIBEP);
		vmap.insert("CommBC", state.CommBC);
		vmap.insert("NoCommBC", state.NoCommBC);
		vmap.insert("CntrIUt", state.CntrIUt);

		IMYA  = vmap;
	}
	else
		toProtocol("Ошибка получения информации о текущем состоянии ИБЭП: нулевой указатель на функцию подключения из библиотеки");
	return res;
}

int MApplication::INFORMACIYA_IBEP_impl_CVK(QVariant& IMYA)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	QVariantMap vmap;
	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPINFO  info;
	if(get_ibep_inf != NULL)
	{
		ibep_thread.mutex.lock();
		res = get_ibep_inf(&info);
		ibep_thread.mutex.unlock();
		if(!res)
			emit changeIbepStatus(strByParams(info.U, info.I, info.P, info.Rmin, info.Rplus));

		toProtocol(QString("Информация ИБЭП: \n\tсила тока %1, \
								\n\tнапряжение питания %2,\
								\n\tмощность %3,\
								\n\tсопротивление изоляции по минусовой шине %4,\
								\n\tсопротивление изоляции по плюсовой шине %5")
								.arg(info.I).arg(info.U).arg(info.P).arg(info.Rmin).arg(info.Rplus));

		vmap.insert("U", info.U);
		vmap.insert("I", info.I);
		vmap.insert("P", info.P);
		vmap.insert("Rmin", int(info.Rmin));
		vmap.insert("Rplus", int(info.Rplus));
		
		IMYA  = vmap;
	}
	else
		toProtocol("Ошибка получения информации о параметрах ИБЭП: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::PODKL_K_IBEP_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*conIBep)();
	conIBep con_ibep = (conIBep)GetProcAddress(MCA_LIB, "ConnectIBEP");
	if(con_ibep != NULL)
	{
		ibep_thread.mutex.lock();
		res = con_ibep();
		ibep_thread.mutex.unlock();
		if(!res)
		{
			ibep_thread.start();
		}
	}
	else
		toProtocol("Ошибка установки сетевого соединения с ИБЭП: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::OTKL_IBEP_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*discIbep)();
	discIbep disc_ibep = (discIbep)GetProcAddress(MCA_LIB, "DisconnectIBEP");
	if(disc_ibep != NULL)
	{
		ibep_thread.mutex.lock();
		res = disc_ibep();
		ibep_thread.mutex.unlock();
		
		if(!res)
		{
			ibep_thread.stopSend();
			ibep_thread.wait(3000);
		}
	}
	else
		toProtocol("Ошибка разрыва сетевого соединения с ИБЭП: нулевой указатель на функцию подключения из библиотеки");
	
	return res;
}

int MApplication::USTANOVKA_NAPR_IBEP_impl_CVK(double NAPR)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*setU)(float);
	setU set_u = (setU)GetProcAddress(MCA_LIB, "SetU");
	if(set_u != NULL)
	{
		ibep_thread.mutex.lock();
		res = set_u(NAPR);
		ibep_thread.mutex.unlock();
		
		toProtocol(QString("Установлено напряжение ИБЭП %1 В").arg(NAPR));
	}
	else
		toProtocol("Ошибка установки напряжения: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::PODKL_KOMMUT_BS_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*setCombs)();
	setCombs setComBS = (setCombs)GetProcAddress(MCA_LIB, "SetCommBS");
	if(setComBS != NULL)
	{
		ibep_thread.mutex.lock();
		res = setComBS();
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка подключения коммутируемой БС: нулевой указатель на функцию подключения из библиотеки");
	return res;
}

int MApplication::OTKL_KOMMUT_BS_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*resetCom)();
	resetCom reset_com_bs = (resetCom)GetProcAddress(MCA_LIB, "ResetCommBS");
	if(reset_com_bs != NULL)
	{
		
		ibep_thread.mutex.lock();
		res = reset_com_bs();
		ibep_thread.mutex.unlock();
	}
	else
		toProtocol("Ошибка отключения некоммутируемой БС: нулевой указатель на функцию подключения из библиотеки");
	return res;
}

int MApplication::PODKL_NEKOMMUT_BS_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*setNoCom)();
	setNoCom setNoComNs = (setNoCom)GetProcAddress(MCA_LIB, "SetNoCommNS");
	if(setNoComNs != NULL)
	{
		ibep_thread.mutex.lock();
		res = setNoComNs();
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка подключения некоммутируемой БС: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::OTKL_NEKOMMUT_BS_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*resetNoCom)();
	resetNoCom reset_no_com_bs = (resetNoCom)GetProcAddress(MCA_LIB, "ResetNoCommBS");
	if(reset_no_com_bs != NULL)
	{
		ibep_thread.mutex.lock();
		res = reset_no_com_bs();
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка отключения некоммутируемой БС: нулевой указатель на функцию подключения из библиотеки");
	
	return res;
}

int MApplication::PERIOD_TOKA_UTECHKI_impl_CVK(int VREMYA)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*setCntrITime)(DWORD);
	setCntrITime set_cntr_i_time = (setCntrITime)GetProcAddress(MCA_LIB, "SetTimeCntrIut");
	if(set_cntr_i_time != NULL)
	{
		ibep_thread.mutex.lock();
		res = set_cntr_i_time(VREMYA);
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка установки периода контроля тока утечки: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::VKL_KONTROL_TOKA_UTECHKI_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*setCntrI)();
	setCntrI set_cntr_i = (setCntrI)GetProcAddress(MCA_LIB, "SetCntrIut");
	if(set_cntr_i != NULL)
	{
		ibep_thread.mutex.lock();
		res = set_cntr_i();
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка начала контроля тока утечки: нулевой указатель на функцию подключения из библиотеки");
	
	return res;
}

int MApplication::OTKL_KONTROL_TOKA_UTECHKI_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (_stdcall*resetCntrI)();
	resetCntrI reset_cntr_i = (resetCntrI)GetProcAddress(MCA_LIB, "ResetCntrIut");
	if(reset_cntr_i != NULL)
	{
		ibep_thread.mutex.lock();
		res = reset_cntr_i();
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка прекращения контроля тока утечки: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::PODKL_K_CVK_impl_CVK()
{
	if(!MCA_LIB)
	{
		//FreeLibrary(MCA_LIB);

		MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	}
	connectFunctions();

	QString addr = cvk_settings.value("addr").toString();
	int port = cvk_settings.value("port").toInt();

	int res = LOGIC_ERROR;
	typedef DWORD (__stdcall*MCAConnect)(char*, WORD);
	MCAConnect mca_connect = (MCAConnect)GetProcAddress(MCA_LIB, "Connect");
	if(mca_connect != NULL)
	{
		ibep_thread.mutex.lock();
		res = mca_connect(addr.toLocal8Bit().data(), unsigned int(port));
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка подключения к ЦВК: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::OTKL_CVK_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
		return res;

	typedef DWORD (__stdcall*MCADisconnect)();
	MCADisconnect mca_disconnect = (MCADisconnect)GetProcAddress(MCA_LIB, "Disconnect");
	if(mca_disconnect != NULL)
	{
		ibep_thread.mutex.lock();
		res = mca_disconnect();
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка разрыва сетевого соединения с ЦВК: нулевой указатель на функцию подключения из библиотеки");
	
	FreeLibrary(MCA_LIB);
	return res;
}

int MApplication::USTANOVIT_NPK_MOSHH_impl_CVK(int N, QString PR)
{
	/*max_power = N;
	npk_mosch_armed = true;*/
	ibep_thread.SetMaxPower(N);
	ibep_thread.SetNPKMoschArmed(true);
	return SUCCESS;
}

int MApplication::SNYAT_NPK_MOSHH_impl_CVK()
{
	/*if (npk_mosch_armed)
	{
		npk_mosch_armed = false;
	}*/
	if (ibep_thread.GetNPKMoschArmed())
		ibep_thread.SetNPKMoschArmed(false);
	else
		LOG_AND_RETURN("Непрерывный контроль мощности не установлен", SUCCESS);
	return SUCCESS;
}


int MApplication::USTANOVIT_NPK_IZOLYACII_impl_CVK(int R, QString PR)
{
	/*min_resistance = R * 1000;
	npk_izol_armed = true;*/
	ibep_thread.SetMinresistance(R * 1000);
	ibep_thread.SetNPKIzolhArmed(true);
	return SUCCESS;
}

int MApplication::SNYAT_NPK_IZOLYACII_impl_CVK()
{
	/*if (npk_izol_armed)
	{
		npk_izol_armed = false;
	}*/
	if (ibep_thread.GetNPKIzolhArmed())
		ibep_thread.SetNPKIzolhArmed(false);
	else
		LOG_AND_RETURN("Непрерывный контроль сопротивления изоляции не установлен", SUCCESS);
	return SUCCESS;
}


void MApplication::createCVKSettings()
{
	if(!cvk_settings.contains("addr"))
		cvk_settings.setValue("addr", "192.168.1.20");
	
	if(!cvk_settings.contains("port"))
		cvk_settings.setValue("port", 10003);

	const QString ibep_type = "ibep_type";
	if(!cvk_settings.contains(ibep_type))
		cvk_settings.setValue(ibep_type, "NEW");
	
	IBEPClass::CTRL_TYPE type = IBEPClass::NEW;
	if(cvk_settings.value(ibep_type).toString().toUpper() == "OLD")
		type = IBEPClass::OLD;

	ibep_cl.setController(type);

	cvk_settings.sync();
}

void MApplication::connectFunctions()
{
	if(!MCA_LIB)
		return;

	typedef DWORD (_stdcall*assignHandler) (OPER, PtrToFunc, void*);
	assignHandler assign_handler = (assignHandler)GetProcAddress(MCA_LIB, "AssignHandler");
	
	assign_handler(OP_KPRD_SENDKPI, (PtrToFunc)MApplication::SendKPI, this);
	assign_handler(OP_ENDSYNC, (PtrToFunc)MApplication::EndSync, this);
	assign_handler(OP_ENDSENDKPI, (PtrToFunc)MApplication::EndKpi, this);
	assign_handler(OP_GETKVITSCHZK, (PtrToFunc)MApplication::getKvitSCHZK, this);
	assign_handler(OP_GETSCHBK, (PtrToFunc)MApplication::getSCHBK, this);
	assign_handler(OP_GETKVITKPI, (PtrToFunc)MApplication::getKvitKPI, this);
	assign_handler(OP_SHOWMSG, (PtrToFunc)MApplication::sendIbepErrMSg, this);
}