#include "CBKModule.h"
#include "STUFFModule.h"
#include <QDir>
#include <QFileInfo>
#include "Settings.h"

SINGLETON_DEF(FOIModule);


MemShareClass::MemShareClass()
{
	InitStates();
}

MemShareClass::servstate MemShareClass::cbConnecting(MemMapServer* server)
{
	if (server->RxMsg()->bStart)
	{
		SCBKSignalClass::Instance().emit_signal("Установка нового соединения.");
		server->TxMsg()->Clear();
		server->TxMsg()->bStart = true;
		/*struct DeviceLocation 
		{ 
			char m_sVXIAddr[255];
			char m_iSlot;
			DeviceLocation() : m_iSlot(0) { sprintf(m_sVXIAddr, "\0"); }; 
			DeviceLocation(const char* addr, int slot = 0) : m_iSlot(slot) 
			{ sprintf(m_sVXIAddr, "%s", addr); }; 
			void Init(int packedAddr)
			{ 
				int vxiMaster = packedAddr & 0xFF; 
				int vxiId = (packedAddr & 0xFF00) >> 8; 
				int slotId = (packedAddr & 0xFF0000) >> 16; 
				sprintf(m_sVXIAddr, "VXI%i::%i::INSTR\0", vxiMaster, vxiId); 
				m_iSlot = slotId; 
			}; 
		};*/
		//server->TxMsg()->SetMessage("\x08\x00\x02\x00\x03\x00");	   // pko - foi - mez
		//memcpy(server->TxMsg()->data, "\x00\x08\x00\x01\x00\x05", 6);	   // pko - foi - mez
		memcpy(server->TxMsg()->data, &pko_addr, 4);
		memcpy(server->TxMsg()->data+4, &foi_addr, 4);
		memcpy(server->TxMsg()->data+8, &mfsk_addr, 4);
		memcpy(server->TxMsg()->data+0xc, &mfsk_z_addr, 4);
		memcpy(server->TxMsg()->data+0xf, &mds_addr, 4);
		server->PostData();
		return eHandshake;
	}
	return eError;
}

MemShareClass::servstate MemShareClass::cbHandshake(MemMapServer* server)
{
	if (server->RxMsg()->bSuccess)
	{
		SCBKSignalClass::Instance().emit_signal("Соединение успешно.");
		return eRead;
	}
	return eError;
}

MemShareClass::servstate MemShareClass::cbRead(MemMapServer* server)
{
	//_tprintf(TEXT("Got msg.\n"));
	if (server->RxMsg()->bFinal)
	{
		SCBKSignalClass::Instance().emit_signal(QString("Вывод: %1\nУспех: %2\nЗакрытие соединения...").arg(QString(server->RxMsg()->data)).arg(server->RxMsg()->bSuccess));
		return eFin;
	}
	else
	{
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");
		//SCBKModule::Instance().testEmit(QString("%1\n").arg(codec->toUnicode(server->RxMsg()->data)));
		SCBKModule::Instance().testEmit(codec->toUnicode(server->RxMsg()->data));
	}
	return eRead;
}

void MemShareClass::InitStates()
{
	states[eConnecting] = &MemShareClass::cbConnecting;
	states[eHandshake]  = &MemShareClass::cbHandshake;
	states[eRead]		= &MemShareClass::cbRead;
}

QString GetAbsPath(const QString& shortName)
{
	QString app_dir = QCoreApplication::applicationDirPath();
	return (app_dir + "/ROM/" + shortName);
};

static bool IsFilePresent(const QString& fname)
{
	return (QFileInfo(fname).exists());
};

void CBKModuleDevice::OpenRom(const QString& romname)
{
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	CHECK(rom->ModelOpen(codec->fromUnicode(romname)), 1);
}

bool MemShareClass::RunTests(const QString& testName)
{
	//const char testName[] = "S:\\SC\\TPOVK\\CBK\\_testDbg.bat";
	
	//QProcess proc_mount;
	//proc_mount.start("d:\\SM\\install_cbk12.bat");
	//if(!proc_mount.waitForFinished(4000))
	//	throw CBK_Err(QString("Не удалось смонтировать диск S").toLocal8Bit(), -1);
	//if (!DefineDosDevice(DDD_RAW_TARGET_PATH | DDD_NO_BROADCAST_SYSTEM, L"S:", L"D:\\SM\\"))
	//if (!SetVolumeMountPoint(L"S:\\", L"\\\\?\\D:\\SM\\")) // \\\\\\\\ !!
	QFileInfo info("S:\\Install_CBK.bat");
	if (!info.exists())
	{
		if (system("subst S: D:\\SM") != 0)
			throw CBK_Err(QString("Не удалось смонтировать диск S: (%1)").arg(GetLastError()).toLocal8Bit(), -1);
	};

	MemMapServer server;
	server.Init();
	server.TxMsg()->Clear();
	server.TxMsg()->SetMessage("Testing...\nLine2");
	servstate state = eConnecting;

	QProcess proc;
	proc.setWorkingDirectory(QCoreApplication::applicationDirPath());
	proc.start(testName);
	
	if(!proc.waitForStarted(3000))
		throw CBK_Err(QString("Не удалось запустить '%1'.").arg(testName).toLocal8Bit(), -1);

	int nTries = 0;
	const int MAX_TRIES = 5;
	while (state != eFin)
	{
		if (!server.GetData(5000))
		{
			//if (state == eConnecting) //connection timeout processing
			{
				if (++nTries == MAX_TRIES)
					throw CBK_Err("Разрыв соединения", -1);
			}
			continue;
		}

		if (server.RxMsg()->m_code == DBG_KEEPALIVE)
			continue;

		statecb func = states[state];
		state = (this->*func)(&server);
		
		if (state == eError)
			throw CBK_Err("Ошибка протокола. Выход.", -1);
	}
	
	return true;
}

TPOVKModuleDevice::TPOVKModuleDevice(const QString& _addr)
{
	wanted_list << "МДС32" << "МФСК24" << "RS-422";
}


void CBKModuleDevice::switch_devices()
{
	if (addr_map.find("МФСК24") == addr_map.end())
		throw CBK_Err("МФСК24 не назначен", 1);
	SMFSKModule::Instance().switchDevice(addr_map["МФСК24"]);
	if (addr_map.find("МДС32") == addr_map.end())
		throw CBK_Err("МДС32 не назначен", 1);
	SMDSModule::Instance().switchDevice(addr_map["МДС32"]);
}

void CBKModuleDevice::switch_to_power_mfsk()
{
	if (addr_map.find("МФСК24") == addr_map.end())
		throw CBK_Err("МФСК24 не назначен", 1);
	SMFSKModule::Instance().switchDevice(addr_map["МФСК24"]);
}

void CBKModuleDevice::switch_to_hold_mfsk()
{
	SSTUFFModule::Instance().switchDevice("Z сигнал");
	(*SSTUFFModule::Instance())->switch_devices();
}

void CBKModuleDevice::newLog(LPCSTR logStr)
{
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	SCBKModule::Instance().testEmit(codec->toUnicode(logStr));
}

void CBKModule::testEmit(const QString& msg)
{
	SCBKSignalClass::Instance().emit_signal(msg);
}

int CBKModuleDevice::CheckImageType(QString romname)
{
	int Sectors[8];
	int retval = 0;

	try
	{
		OpenRom(romname);

		ZeroMemory(&Sectors, sizeof(Sectors));
		rom->GetModelSectors(Sectors);
		CHECK(rom->ModelClose(), 2);

		if (Sectors[0] | Sectors[1])
			retval |= romBOS;

		retval |= (std::find_if(Sectors + 2, Sectors + 7, std::bind2nd(std::not_equal_to<int>(), 0)) != (Sectors + 7)) ? romSPO : 0;
		/*
		for (int i=2; i<7; i++)
			if (Sectors[i])
				retval |= romSPO;
				*/

		if (Sectors[7])
			retval |= romBCU;

	}
	catch (...)
	{
		retval = romInvalid;
	};
	return retval;
};

int CBKModuleDevice::usePKO(unsigned short runMode, unsigned short runFlags, int vmnumber, QString romname)
{
	int retval = 0;
	int vmStart = vmnumber, vmEnd = vmnumber+1;
	if (runFlags & rfAllVMs)
	{
		vmStart = 0; 
		vmEnd = RS422::s_iMaxVMs;
	}

    SetHold(0xF); // торможение машин

    for (int i=vmStart; i<vmEnd; i++)
	{
		pkoIf->SwitchVM(VMs[i]); //vmnumber
		try
		{
			CHECK(pkoIf->ChangeRate(115200), -1);

			CHECK(rom->Init(pkoIf), 0);
			OpenRom(romname);
			if (runMode & runCompare)
			{
				//CHECK(rom->ModelCompare(), 2);
				if(!rom->ModelCompare((runFlags & rfCheckFast)!=0))
					retval |= VMs[i];
			}
			else if (runMode & (runWrite | runErase))
			{
				if (runFlags & rfEraseBusy)
				{
					CHECK(rom->ModelSectorsClean(), 3);//todo Подумать, а не продолжит ли нам проверки и кинуть все ошибки по всем машином сразу, но потом
				}
				else if (runFlags & rfEraseAll)
				{
					CHECK(rom->ChipClean(), 4);
				}

				if (runMode & runWrite)
				{
					CHECK(rom->ModelWrite(), 5);
				}
			}
			CHECK(rom->ModelClose(), 6);

			CHECK(pkoIf->ChangeRate(9600), 7);
		}
		catch(int i)
		{
			if ((i>0) && (!pkoIf->ChangeRate(9600)))	// если ошибка не на стадии инициализации интерфейса, сбросить скорость
				throw CBK_Err("Невосстановимая ошибка интерфейса ПКО, возможно нарушение взаимодействия с ВМ", i);
			throw CBK_Err("Ошибка при работе интерфейса ПКО", i);
		}
	}

    SetHold(0); // отпускаем машины

	return retval;
}

int CBKModuleDevice::CompareTPP(int vmnumber)
{
	QString app_dir = QCoreApplication::applicationDirPath();
	QString fname = app_dir + defaultRomName;
	if (!(QFileInfo(fname).exists()))
		return -1;
	QStringList names_list = SRS422Module::Instance().queryModules();
	
	return usePKO(runCompare, rfCheckFast, vmnumber, fname);
}

int CBKModuleDevice::CompareTPP()
{
	QString app_dir = QCoreApplication::applicationDirPath();
	QString fname = app_dir + defaultRomName;
	if (!(QFileInfo(fname).exists()))
		return -1;
	QStringList names_list = SRS422Module::Instance().queryModules();
	
	return usePKO(runCompare, rfCheckFast|rfAllVMs, 0, fname);
}

int CBKModuleDevice::WriteTPP(int vmnumber, QString romname)
{
	QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err("Не найден указанный ROM-файл", 1);

	QStringList names_list = SRS422Module::Instance().queryModules();
	
	return usePKO(runWrite, rfEraseBusy, vmnumber, fullname);
}

void CBKModuleDevice::initPKO(const QString& _addr)
{
	SRS422Module::Instance().switchDevice(_addr);
	if(!pkoIf)
		pkoIf = GetPkoInstance((LogProc)newLog, true);
	if(!rom)
		rom = GetRomInstance((LogProc)newLog);
	if(!was_init)
		was_init = true;
	else
	{
		pkoIf->DeInit();
		FreePkoInstance(pkoIf);
		pkoIf = GetPkoInstance((LogProc)newLog);
	}
		
	pkoIf->InitPko((*SRS422Module::Instance())->get_rsrc_addr());
}

CBKModuleDevice::~CBKModuleDevice() 
{
	if(was_init)
		if(pkoIf)
			pkoIf->DeInit();
	if(rom)
	{
		FreeRomInstance(rom);
		rom = NULL;
	}
	if(pkoIf)
	{
		FreePkoInstance(pkoIf);
		pkoIf = NULL;
	}
}

int CBKModuleDevice::EraseSector(unsigned int vmId, unsigned int sector) // vmId in [0,3]
{
	if ((sector > 7) || (vmId > 3))
		return -1;

	pkoIf->SwitchVM(VMs[vmId]);
	try
	{
		CHECK(rom->Init(pkoIf), 0);
		CHECK(rom->SectorClean(sector), 1);
	}
	catch(int i)
	{
		throw CBK_Err("Ошибка ПКО при стирании сектора", i);
		return 1;
	}
	catch(std::exception e)
	{
		throw CBK_Err(e.what(), 10);
		return 1;
	}
	return 0;
}

unsigned int CBKModuleDevice::getTele()
{
	switch_devices();
	return SMDSModule::Instance().GetTelemetry(tele_mask);
}

bool CBKModuleDevice::VMState(eCBK_VM vm)
{
	switch_devices();
	return ((SMDSModule::Instance().GetTelemetry() & (1 << ChannelResolver::TelemetryChan(vm))) != 0);
};

bool CBKModuleDevice::VMMaskOn(UINT mask)
{
	return VMMaskSwitch(mask, &ChannelResolver::ControlOnChan);
};

bool CBKModuleDevice::VMMaskOff(UINT mask)
{

	return VMMaskSwitch(mask, &ChannelResolver::ControlOffChan);
};

bool CBKModuleDevice::VMMaskSwitch(UINT mask, eControlChan (*func)(eCBK_VM))
{
	switch_devices();
	int controlMask = 0;
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			controlMask |= (1 << (*func)(VMs[i]));
	}

	return (*SMFSKModule::Instance())->PulseChannels(controlMask, ControlDelay);
}

bool CBKModuleDevice::CBKOn()
{
	switch_devices();
	return VMMaskOn(VM_ALL);
};

bool CBKModuleDevice::CBKOff()
{
	switch_devices();
	return VMMaskOff(VM_ALL);
};

bool CBKModuleDevice::SetHold(UINT mask)
{
	switch_to_hold_mfsk();
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			(*SMFSKModule::Instance())->SetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
		else
			(*SMFSKModule::Instance())->UnsetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
	}
	return true;
};

bool CBKModuleDevice::HoldOn(eCBK_VM vm)
{
	switch_to_hold_mfsk();
	return ((*SMFSKModule::Instance())->SetChannel(ChannelResolver::ControlHoldChan(vm)));

};

bool CBKModuleDevice::HoldOff(eCBK_VM vm)
{
	switch_to_hold_mfsk();
	return ((*SMFSKModule::Instance())->UnsetChannel(ChannelResolver::ControlHoldChan(vm)));

};

CBKModule::CBKModule()
{
	AddDevice<BTPOModuleDevice>("БТПО", "0");
	AddDevice<TPOVKModuleDevice>("ТПО ВК", "1");
}

HWModule& CBKModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{
	switchDevice("ТПО ВК");
	(**this)->set_Adr(dev_name, rsrc);
	if(!dev_name.compare("RS-422"))
		(**this)->initPKO(rsrc);
	return *this;
}

QString MaskToQString(USHORT mask)
{
	QString res;
	if (mask & VM0)
		res += "0 ";
	if (mask & VM1)
		res += "1 ";
	if (mask & VM2)
		res += "2 ";
	if (mask & VM3)
		res += "3 ";
	return res;
}

bool CBKModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	return (**this)->selfTest(err_msg);
	//USHORT cmpresult = (**this)->CompareTPP();
	//err_msg = device;
	//if(cmpresult)
	//{
	//	if (cmpresult == -1)
	//		err_msg += ": ошибка тестирования";
	//	else
	//		err_msg += (boost::format(": образ ТППО не соответствует эталону на машинах %s (0x%X)") \
	//			% MaskToQString(cmpresult).toStdString() 
	//			% cmpresult
	//		).str().c_str();
	//	return false;
	//}

	//err_msg += ": протестирован успешно";
	//return true;
}

CPko* CBKModuleDevice::pkoIf = NULL;
CRom* CBKModuleDevice::rom = NULL;
bool CBKModuleDevice::was_init = false;

bool BTPOModuleDevice::selfTest(QString& err_msg) 
{
	bool success_flag = true;
	try
	{
		OMNIBUSModule& omnibus = SOMNIBUSModule::Instance();

		if(!(*omnibus)->waitSPO())
			throw CBK_Err("СПО ЦБК не запущено", 1);

		for (int i=0; i<NTEST; i++)
		{
			omnibus.Apply_command("БТПО", (*omnibus)->getSourceChannel(), /*запуск теста*/0, /*номер теста*/i+1, QList<QVariant>());
			QVariantList mko_buf = (*omnibus)->Data_Received();

			if(mko_buf.count()<24)
				throw CBK_Err("В буфере МКО недостаточно данных", 2);

			for (int j=0;j<4;j++)
				if(mko_buf.at(j*6).toInt())
					throw CBK_Err((boost::format("В ходе теста № %d для ВМ%d возникли ошибки. Битовая карта - 0x%04X") % (i+1) % j % mko_buf.at(j*6).toInt()).str().c_str(), 3);
		}
		err_msg = "ЦБК: БТПО успешно";
		return success_flag;
	}
	catch(std::exception& err)
	{
		err_msg = "ЦБК: ошибка БТПО: ";
		err_msg += QString(err.what());
	}
	return false;
} 

bool TPOVKModuleDevice::selfTest(QString& err_msg)
{
	bool res = false;
	try
	{
		SMDSModule::Instance().switchDevice(addr_map["МДС32"]);
		SMFSKModule::Instance().switchDevice(addr_map["МФСК24"]);
		
		QString mds_base_name = (*SMDSModule::Instance())->get_base_name();
		SMBASEModule::Instance().switchDevice(mds_base_name);
		(*SMBASEModule::Instance())->deinit();

		QString power_mfsk_base_name = (*SMFSKModule::Instance())->get_base_name();
		SMBASEModule::Instance().switchDevice(power_mfsk_base_name);
		if (mds_base_name != power_mfsk_base_name)
			(*SMBASEModule::Instance())->deinit();

		switch_to_hold_mfsk();


		QString hold_mfsk_base_name = (*SMFSKModule::Instance())->get_base_name();
		SMBASEModule::Instance().switchDevice(hold_mfsk_base_name);
		if ((mds_base_name != hold_mfsk_base_name)&& (power_mfsk_base_name != hold_mfsk_base_name))
			(*SMBASEModule::Instance())->deinit();


		SRS422Module::Instance().switchDevice(addr_map["RS-422"]);
		SCBKModule::Instance().testEmit(QString("PKO addr %1").arg(addr_map["RS-422"]));
		//  VXI(master)::(id)::INSTR; slot ===> 	0x00(slot)(id)(master)
		SCBKModule::Instance().testEmit(QString("ФОИ: %1 ПКО: %2 МФСК: %3 МДС: %4").arg((*SFOIModule::Instance())->get_rsrc_addr())\
			.arg((*SRS422Module::Instance())->get_rsrc_addr())\
			.arg((*SMFSKModule::Instance())->get_rsrc_addr())\
			.arg((*SMDSModule::Instance())->get_rsrc_addr()));

		mem_server.foi_addr  = QString((*SFOIModule::Instance())	 ->get_rsrc_addr()).split("::", QString::SkipEmptyParts)[1].toUShort()<<8;
		mem_server.pko_addr  = QString((*SRS422Module::Instance())->get_rsrc_addr()).split("::", QString::SkipEmptyParts)[1].toUShort()<<8;
		mem_server.mfsk_addr = (QString((*SMFSKModule::Instance())->get_rsrc_addr()).split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | ((*SMFSKModule::Instance())->get_slot()<<16);
		switch_to_hold_mfsk();
		mem_server.mfsk_z_addr = (QString((*SMFSKModule::Instance())->get_rsrc_addr()).split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | ((*SMFSKModule::Instance())->get_slot()<<16);
		mem_server.mds_addr  = (QString((*SMDSModule::Instance()) ->get_rsrc_addr()).split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | ((*SMDSModule::Instance())->get_slot()<<16);

		SCBKModule::Instance().testEmit(QString("ФОИ: 0x%1 ПКО: 0x%2 МФСК: 0x%3 МФСК Z: 0x%4 МДС: 0x%5").arg(mem_server.foi_addr, 0, 16).arg(mem_server.pko_addr, 0, 16).arg(mem_server.mfsk_addr, 0, 16).arg(mem_server.mfsk_z_addr, 0, 16).arg(mem_server.mds_addr, 0, 16));

		if (!mem_server.RunTests(SettingsManager("Cometa", "СПО МКПА для БКУПИ").GetString("cbk_test", "S:\\SC\\TPOVK\\CBK\\_testDbg.bat")))
		{
			err_msg = "ТПО ВК ЦБК: ошибка тестирования";
			res = false;
		}
		else
		{
			err_msg = "ТПО ВК ЦБК: протестирован успешно";
			res = true;
		};

		SMBASEModule::Instance().switchDevice(mds_base_name);
		(*SMBASEModule::Instance())->init();
		SMBASEModule::Instance().switchDevice(power_mfsk_base_name);
		if (mds_base_name != power_mfsk_base_name)
			(*SMBASEModule::Instance())->init();

		SMBASEModule::Instance().switchDevice(hold_mfsk_base_name);
		if ((mds_base_name != hold_mfsk_base_name) && (power_mfsk_base_name != hold_mfsk_base_name))
			(*SMBASEModule::Instance())->init();
	}
	catch (std::exception& err)
	{
		SCBKSignalClass::Instance().emit_signal(QString(typeid(err).name()) + ". " + err.what());
	}
	return res;
}