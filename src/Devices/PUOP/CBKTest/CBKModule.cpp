#include "CBKModule.h"
#include "STUFFModule.h"
#include <QDir>
#include <QFileInfo>
#include "Settings.h"

#include <regex>
#include <string>
#include <vector>
#include <fstream>

SINGLETON_DEF(FOIModule);

class CBKModuleDevice::ChannelResolver
	{
	public:
		static eTelemetryChan TelemetryChan(eCBK_VM vm)
		{
			return TelemetryChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlOnChan(eCBK_VM vm)
		{
			if (vm == VM_Fake)
				return controlOnCommon;
			return ControlOnChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlOffChan(eCBK_VM vm)
		{
			if (vm == VM_Fake)
				return controlOffCommon;
			return ControlOffChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlHoldChan(eCBK_VM vm)
		{
			return ControlHoldChans[VmToArrayIdx(vm)];
		};
	};

class ConfigUpdater
{
public:
	void ProcessTemplate(const std::string& tmplName, const std::string& outName);
	void SetVariable(const std::string& key, const std::string& value);

private:
	std::regex BuildREForVariable(const std::string& varname);

	typedef std::pair<std::regex, std::string> ReplacementData;
	typedef std::vector<ReplacementData> Configuration;

	Configuration m_vars;
};

//////////////////////////////////////////////////////////////////////////

std::regex ConfigUpdater::BuildREForVariable(const std::string& varname)
{
	return std::regex(std::string("^(") + varname + "\\s*=\\s*)([^;]+)(;.*)$");
}

void ConfigUpdater::SetVariable(const std::string& key, const std::string& value)
{
	m_vars.push_back(ReplacementData(BuildREForVariable(key), std::string("$1 ") + value + std::string("$3")));  // $13$3
}

void ConfigUpdater::ProcessTemplate(const std::string& tmplName, const std::string& outName)
{
	std::fstream ifs, ofs;
	std::string buf;
	
	ifs.open(tmplName, std::ios::in);
	ofs.open(outName, std::ios::out);
	
	while (std::getline(ifs, buf))
	{
		bool matched = false;
		std::for_each(m_vars.begin(), m_vars.end(), [&](const ReplacementData& repData)
		{
			if (!matched && (matched = std::regex_match(buf, std::get<0>(repData))))
				ofs << std::regex_replace(buf, std::get<0>(repData), std::get<1>(repData)) << std::endl;
		});
		if (!matched)
			ofs << buf << std::endl;
	}

	ifs.close();
	ofs.close();
}

//////////////////////////////////////////////////////////////////////////

MemShareClass::MemShareClass()
{
	InitStates();
}

/*!
 * \brief
 * Обработчик установки соединения
 * 
 * \param server
 * Указатель на объект соединения с отладчиком.
 * 
 * \returns
 * Код нового состояния сервера.
 * 
 * Выполняется отправка текущей конфигурации крейта, относящейся к ЦБК, отладчику.
 * 
 */
MemShareClass::servstate MemShareClass::cbConnecting(MemMapServer* server)
{
	if (server->RxMsg()->bStart)
	{
		SSignalClass::Instance().toLog("Установка нового соединения.");
		server->TxMsg()->Clear();
		server->TxMsg()->bStart = true;
		memcpy(server->TxMsg()->data, &pko_addr, 4);
		memcpy(server->TxMsg()->data+4, &foi_addr, 4);
		memcpy(server->TxMsg()->data+8, &mfsk_addr, 4);
		memcpy(server->TxMsg()->data+0xc, &mfsk_z_addr, 4);
		memcpy(server->TxMsg()->data+0x10, &mds_addr, 4);
		server->PostData();
		return eHandshake;
	}
	return eError;
}

/*!
 * \brief
 * Обработчик этапа авторизации
 * 
 * \param server
 * Указатель на объект соединения с отладчиком.
 * 
 * \returns
 * Код нового состояния сервера.
 */
MemShareClass::servstate MemShareClass::cbHandshake(MemMapServer* server)
{
	if (server->RxMsg()->bSuccess)
	{
		SSignalClass::Instance().toLog("Соединение успешно.");
		return eRead;
	}
	return eError;
}

/*!
 * \brief
 * Обработчик операции чтения
 * 
 * \param server
 * Указатель на объект соединения с отладчиком.
 * 
 * \returns
 * Код нового состояния сервера.
 */
MemShareClass::servstate MemShareClass::cbRead(MemMapServer* server)
{
	if (server->RxMsg()->bFinal)
	{
		testSucceeded = server->RxMsg()->bSuccess;
		SSignalClass::Instance().toLog(QString("Вывод: %1\nУспех: %2\nЗакрытие соединения...").arg(QString(server->RxMsg()->data)).arg(server->RxMsg()->bSuccess));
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

/*!
 * \brief
 * Инициализация внутренних состояний
 * 
 */
void MemShareClass::InitStates()
{
	states[eConnecting] = &MemShareClass::cbConnecting;
	states[eHandshake]  = &MemShareClass::cbHandshake;
	states[eRead]		= &MemShareClass::cbRead;
}

/*!
 * \brief
 * Преобразование имени образа в абсолютный путь до него.
 * 
 * \param shortName
 * Имя файла образа.
 * 
 * \returns
 * Абсолютный путь до образа в файловой системе.
 * 
 */
QString GetAbsPath(const QString& shortName)
{
	QString app_dir = QCoreApplication::applicationDirPath();
	return (app_dir + "/ROM/" + shortName);
};

/*!
 * \brief
 * Проверка существования файла.
 * 
 * \param fname
 * Абсолютный путь до файла.
 * 
 * \returns
 * Результат проверки.
 */
static bool IsFilePresent(const QString& fname)
{
	return (QFileInfo(fname).exists());
};

/*!
 * \brief
 * Открытие файла образа.
 * 
 * \param romname
 * Абсолютный путь до файла образа.
 * 
 */
void CBKModuleDevice::OpenRom(const QString& romname)
{
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	CHECK(rom->ModelOpen(codec->fromUnicode(romname)), 1);
}

/*!
 * \brief
 * Запуск тестирования ЦБК
 * 
 * \param testName
 * Путь до скрипта тестирования.
 * 
 * \returns
 * Результат тестирования.
 * 
 */
bool MemShareClass::RunTests(const QString& testName)
{
	QFileInfo info("S:\\Install_CBK.bat");
	if (!info.exists())
	{
		if (system("subst S: D:\\SM") != 0)
			throw CBK_Err(QString("Не удалось смонтировать диск S: (%1)").arg(GetLastError()).toLocal8Bit(), -1);
	};

	testSucceeded = false;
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
	
	return testSucceeded;
}

TPOVKModuleDevice::TPOVKModuleDevice(const QString& _addr)
{
	wanted_list.insert("МФСК24", boost::shared_ptr<HWDevice>());
	wanted_list.insert("МДС32", boost::shared_ptr<HWDevice>());
	wanted_list.insert("RS-422", boost::shared_ptr<HWDevice>());
}

boost::shared_ptr<MFSKModuleDevice> CBKModuleDevice::power_mfsk()
{
	return wanted_device<MFSKModuleDevice>("МФСК24");
}

boost::shared_ptr<MFSKModuleDevice> CBKModuleDevice::hold_mfsk()
{
	SSTUFFModule::Instance().switchDevice("Z сигнал");
	return (*SSTUFFModule::Instance())->wanted_device<MFSKModuleDevice>("МФСК24");
}

boost::shared_ptr<MDSModuleDevice> CBKModuleDevice::mds()
{
	return wanted_device<MDSModuleDevice>("МДС32");
}

/*!
 * \brief
 * Транслятор сообщений 
 * 
 * \param logStr
 * Description of parameter logStr.
 *
 * Транслятор сообщений библиотеки взаимодействия с ЦБК в клиентское приложение 
 */
void CBKModuleDevice::newLog(LPCSTR logStr)
{
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	SCBKModule::Instance().testEmit(codec->toUnicode(logStr));
}

CPko* CBKModuleDevice::pkoIf = NULL;
CRom* CBKModuleDevice::rom = NULL;
bool CBKModuleDevice::was_init = false;
QString CBKModuleDevice::pkoIfAddr = "";

void CBKModule::testEmit(const QString& msg)
{
	SSignalClass::Instance().toLog(msg);
}

/*!
 * \brief
 * Анализ типа образа.
 * 
 * \param romname
 * Абсолютный путь до файла образа.
 * 
 * \returns
 * Набор флагов, описывающих файл.
 * 
 */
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

/*!
 * \brief
 * Реализация операций по ПКО с ЦБК.
 * 
 * \param runMode
 * Тип выполняемой операции.
 * 
 * \param runFlags
 * Набор параметрами операции в виде битовых флагов.
 * 
 * \param vmnumber
 * Номер машины, над которой проводятся операции.
 * 
 * \param romname
 * Абсолютный путь до файла образа.
 * 
 * \returns
 * Битовая маска со списком машин, на которых операция выполненилась неуспешно.
 * 
 */
int CBKModuleDevice::usePKO(unsigned short runMode, unsigned short runFlags, int vmnumber, QString romname)
{
	int retval = 0;
	int vmStart = vmnumber, vmEnd = vmnumber+1;
	if (runFlags & rfAllVMs)
	{
		vmStart = 0; 
		vmEnd = RS422::s_iMaxVMs;
	}

    if (!(runFlags & rfNoHold))
        SetHold(0xF); // торможение машин

    for (int i=vmStart; i<vmEnd; i++)
	{
		pkoIf->SwitchVM(VMs[i]); //vmnumber
		try
		{
			CHECK(pkoIf->ChangeRate(115200), -1);

			PkoRomInterface pPkoRom = PkoRomInterface(pkoIf, &CBKModuleDevice::newLog);
			CHECK(rom->Init(&pPkoRom), 0);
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

    if (!(runFlags & rfNoHold))
        SetHold(0); // отпускаем машины

	return retval;
}

/*!
 * \brief
 * Сравнение образа с записанным в ЦБК
 * 
 * \param vmnumber
 * Номер машины, над которой проводятся операция.
 * 
 * \param romname
 * Абсолютный путь до файла образа.
 * 
 * \returns
 * Битовая маска со списком машин, на которых операция выполненилась неуспешно.
 * 
 */
int CBKModuleDevice::CompareTPP(int vmnumber, QString romname)
{
	QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err(QString("Не найден указанный ROM-файл, путь поиска %1").arg(fullname).toLocal8Bit(), 1);
    return usePKO(runCompare, rfCheckFast | rfNoHold, vmnumber, fullname);
}

/*!
 * \brief
 * Запись файла образа в ЦБК
 * 
 * \param vmnumber
 * Номер машины, над которой проводятся операция.
 * 
 * \param romname
 * Абсолютный путь до файла образа.
 * 
 * \returns
 * Битовая маска со списком машин, на которых операция выполненилась неуспешно.
 * 
 */
int CBKModuleDevice::WriteTPP(int vmnumber, QString romname)
{
  QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err(QString("Не найден указанный ROM-файл, путь поиска %1").arg(fullname).toLocal8Bit(), 1);

	return usePKO(runWrite, rfEraseBusy, vmnumber, fullname);
}

/*!
 * \brief
 * Инициализация соединения ПКО
 * 
 * \param _rs422
 * Указатель на экземпляр RS422ModuleDevice
 * 
 */
void CBKModuleDevice::initPKO()
{
	if(!was_init)
	{
		pkoIf = GetPkoInstance((LogProc)newLog, true);
		rom = GetRomInstance((LogProc)newLog);

		pkoIf->InitPko(pkoIfAddr.toStdString().c_str());
		was_init = true;
	}
	else
	{
		OutputDebugString(L"CBKModuleDevice::initPKO(): was_init==true!");
	}
}

void CBKModuleDevice::deinitPKO()
{
	if (was_init)
	{
		pkoIf->DeInit();
		FreePkoInstance(pkoIf);
		FreeRomInstance(rom);
		rom = NULL;
		pkoIf = NULL;
		was_init = false;
	}
	else
	{
		OutputDebugString(L"CBKModuleDevice::deinitPKO(): was_init==false!");
	}
}

/*!
 * \brief
 * Деинициализация соединения ПКО
 * 
 */
CBKModuleDevice::~CBKModuleDevice() 
{
	deinitPKO();
}

/*!
 * \brief
 * Стирание сектора ROM ЦБК.
 * 
 * \param vmId
 * Номер машины, над которой проводятся операция.
 * 
 * \param sector
 * Номер стираемого сектора, в диапазоне 0-7.
 * 
 * \returns
 * Write description of return value here.
 * 
  */
int CBKModuleDevice::EraseSector(unsigned int vmId, unsigned int sector) // vmId in [0,3]
{
	if ((sector > 7) || (vmId > 3))
		return -1;

	pkoIf->SwitchVM(VMs[vmId]);
	try
	{
		PkoRomInterface pPkoRom = PkoRomInterface(pkoIf, &CBKModuleDevice::newLog);
		CHECK(rom->Init(&pPkoRom), 0);
		CHECK(rom->SectorClean(sector), 1);
	}
	catch(int i)
	{
		throw CBK_Err("Ошибка ПКО при стирании сектора", i);
		return 1;
	}
	catch(const std::exception& e)
	{
		throw CBK_Err(e.what(), 10);
		return 1;
	}
	return 0;
}

/*!
 * \brief
 * Опрос телеметрии ЦБК
 * 
 * \returns
 * Возвращает битовую маску с телеметрическими данными.
 * 
 */
unsigned int CBKModuleDevice::getTele()
{
	return wanted_device<MDSModuleDevice>("МДС32")->GetTelemetry(tele_mask);
}

/*!
 * \brief
 * Опрос состояние питания указанной машины
 * 
 * \param vm
 * Номер опрашиваемой машины
 * 
 * \returns
 * true - если машина включена, иначе false.
 */
bool CBKModuleDevice::VMState(eCBK_VM vm)
{
	return ((wanted_device<MDSModuleDevice>("МДС32")->GetTelemetry() & (1 << ChannelResolver::TelemetryChan(vm))) != 0);
};

/*!
 * \brief
 * Включение ВМ
 * 
 * \param mask
 * Битовая маска с номерами включаемых машин
 * 
 * \returns
 * true в случае успеха, иначе false.
 */
bool CBKModuleDevice::VMMaskOn(UINT mask)
{
	return VMMaskSwitch(mask, &ChannelResolver::ControlOnChan);
};

/*!
 * \brief
 * Выключение ВМ
 * 
 * \param mask
 * Битовая маска с номерами выключаемых машин
 * 
 * \returns
 * true в случае успеха, иначе false.
 */
bool CBKModuleDevice::VMMaskOff(UINT mask)
{

	return VMMaskSwitch(mask, &ChannelResolver::ControlOffChan);
};

/*!
 * \brief
 * 
 * 
 * \param mask
 * Битовая маска с номерами машин
 * 
 * \returns
 * true в случае успеха, иначе false.
 * 
 * Обеспечивает формирование битовой маски для управления питанием ВМ.
 */
bool CBKModuleDevice::VMMaskSwitch(UINT mask, eControlChan (*func)(eCBK_VM))
{
	int controlMask = 0;
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			controlMask |= (1 << (*func)(VMs[i]));
	}
	if (controlMask != 0)
		controlMask |= (1 << (*func)(VM_Fake));

	return power_mfsk()->PulseChannels(controlMask, ControlDelay);
}

/*!
 * \brief
 * Включение всех ВМ ЦБК.
 * 
 * \returns
 * true в случае успеха, иначе false.
 * 
 */
bool CBKModuleDevice::CBKOn()
{
	return VMMaskOn(VM_ALL);
};

/*!
 * \brief
 * Включение всех ВМ ЦБК.
 * 
 * \returns
 * true в случае успеха, иначе false.
 * 
 */
bool CBKModuleDevice::CBKOff()
{
	return VMMaskOff(VM_ALL);
};

/*!
 * \brief
 * Переключение сигнала "Hold"
 * 
 * \param mask
 * Битовая маска с номерами машин.
 * 
 * \returns
 * true в случае успеха, иначе false.
 * 
 */
bool CBKModuleDevice::SetHold(UINT mask)
{
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			hold_mfsk()->SetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
		else
			hold_mfsk()->UnsetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
	}
	return true;
};

CBKModule::CBKModule()
{
	AddDevice<BTPOModuleDevice>("БТПО", "0");
	AddDevice<TPOVKModuleDevice>("ТПО ВК", "1");
}

HWModule& CBKModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice("ТПО ВК");
	(**this)->set_Adr(dev_name, _dev);
	if(!dev_name.compare("RS-422"))
	{
		(**this)->pkoIfAddr = _dev->get_rsrc_addr();
		(**this)->initPKO();
	}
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
}

/*!
 * \brief
 * Опрос результатов самотестирования СПО ЦБК.
 * 
 * \param err_msg
 * Строка с результатом тестирования.
 * 
 * \returns
 * true в случае прохождения тестов, иначе false.
 * 
 */
bool BTPOModuleDevice::selfTest(QString& err_msg) 
{
	bool success_flag = true;
	try
	{
		OMNIBUSModule& omnibus = SOMNIBUSModule::Instance();

		omnibus.waitSPO();

		for (int i=0; i<NTEST; i++)
		{
			omnibus.BTPOTest(/*запуск теста*/0, /*номер теста*/i+1);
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
	catch(const std::exception& err)
	{
		err_msg = "ЦБК: ошибка БТПО: ";
		err_msg += QString(err.what());
	}
	return false;
} 

/*!
 * \brief
 * Запуск тестов ТПО ВК.
 * 
 * \param err_msg
 * Строка с результатом тестирования.
 * 
 * \returns
 * true в случае прохождения тестов, иначе false.
 */
bool TPOVKModuleDevice::selfTest(QString& err_msg)
{
	bool res = false;
	try
	{
		boost::shared_ptr<RS422ModuleDevice> rs422 = wanted_device<RS422ModuleDevice>("RS-422");
		QString mds_base_name = mds()->get_base_name();
		SMBASEModule::Instance().switchDevice(mds_base_name);
		(*SMBASEModule::Instance())->deinit();

		QString power_mfsk_base_name = power_mfsk()->get_base_name();
		SMBASEModule::Instance().switchDevice(power_mfsk_base_name);
		if (mds_base_name != power_mfsk_base_name)
			(*SMBASEModule::Instance())->deinit();

		QString hold_mfsk_base_name = hold_mfsk()->get_base_name();
		SMBASEModule::Instance().switchDevice(hold_mfsk_base_name);
		if ((mds_base_name != hold_mfsk_base_name)&& (power_mfsk_base_name != hold_mfsk_base_name))
			(*SMBASEModule::Instance())->deinit();

		deinitPKO();
		rs422->deinit();

		SCBKModule::Instance().testEmit(QString("PKO addr %1").arg(rs422->get_rsrc_addr()));
		SCBKModule::Instance().testEmit(QString("ФОИ: %1 ПКО: %2 МФСК: %3 МФСК Z: %4 МДС: %5")\
            .arg((*SFOIModule::Instance())->get_rsrc_addr())\
			.arg(rs422->get_rsrc_addr())\
			.arg(power_mfsk()->get_rsrc_addr())\
			.arg(hold_mfsk()->get_rsrc_addr())\
			.arg(mds()->get_rsrc_addr()));

		mem_server.foi_addr  = QString((*SFOIModule::Instance())->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8;
		mem_server.pko_addr  = QString(rs422->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8;
		mem_server.mfsk_addr = (QString(power_mfsk()->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | (power_mfsk()->get_slot()<<16);
		mem_server.mfsk_z_addr = (QString(hold_mfsk()->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | (hold_mfsk()->get_slot()<<16);
		mem_server.mds_addr  = (QString(mds()->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | (mds()->get_slot()<<16);

		SCBKModule::Instance().testEmit(QString("ФОИ: 0x%1 ПКО: 0x%2 МФСК: 0x%3 МФСК Z: 0x%4 МДС: 0x%5")\
            .arg(mem_server.foi_addr, 0, 16)\
            .arg(mem_server.pko_addr, 0, 16)\
            .arg(mem_server.mfsk_addr, 0, 16)\
            .arg(mem_server.mfsk_z_addr, 0, 16)\
            .arg(mem_server.mds_addr, 0, 16));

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

		rs422->init();
		initPKO();

		SMBASEModule::Instance().switchDevice(mds_base_name);
		(*SMBASEModule::Instance())->init_mez();
		SMBASEModule::Instance().switchDevice(power_mfsk_base_name);
		if (mds_base_name != power_mfsk_base_name)
			(*SMBASEModule::Instance())->init_mez();

		SMBASEModule::Instance().switchDevice(hold_mfsk_base_name);
		if ((mds_base_name != hold_mfsk_base_name) && (power_mfsk_base_name != hold_mfsk_base_name))
			(*SMBASEModule::Instance())->init_mez();
	}
	catch (const std::exception& err)
	{
		SSignalClass::Instance().toLog(QString(typeid(err).name()) + ". " + err.what());
	}
	return res;
}

///Инициализация устройства
void CBKModuleDevice::init()
{

}

///Деинициализация устройства
void CBKModuleDevice::deinit()
{

}

/////// Реализация RomInteractionInterface для взаимодействия по МКО
#include "application.h"
#include "BaseListeners.hpp"

class MkoRomInterface : public RomInteractionInterface
{
	class DataListener : public BaseWaiter
	{
	public:
		DataListener() : BaseWaiter(Timeout_DataRd) {};
		bool Commit(bool timed_out, SAVER* sav) override
		{
			return true;
		}
	};

	static const int MKO_BLOCK_SIZE_BYTES = 64;
	static const int MKO_BLOCK_SIZE_DWORDS = MKO_BLOCK_SIZE_BYTES / 4;
	static const int KPA_MKO_ADDR = 1;

	enum Command_Timeout
	{
		Timeout_DataRd = 4000,
		Timeout_Command = 4000,
		Timeout_RomOp = 30000,
	};

	enum Client_Subaddr
	{
		SAddr_BufferIndex = 0x2,
		SAddr_Data = 0x5
	};

	enum TPO_CommandWord
	{
		CMD_EraseSector = 0x1,
		CMD_IsClear = 0x2,
		CMD_ResetBufferIndex = 0x3,
		CMD_GetBufferIndex = 0x4,
		CMD_AppendDataBuffer = 0x5,
		CMD_SetFlashOpAddr = 0x6,
		CMD_GetFlashOpAddr = 0x7,
		CMD_WriteFlashData = 0x8,
		CMD_ReadFlashData = 0x9
	};

	OMNIBUSModule* pOmniModule;

	typedef QVector<byte> DATABUF;

	DATABUF ReceiveBlock(ULONG romAddress, ULONG sizeBytes)
	{
		OutputDebugStringA(QString("In ReceiveBlock(%1, %2)")
			.arg(romAddress).arg(sizeBytes).toLocal8Bit());

		if ((sizeBytes > 64) || (sizeBytes < 1) || ((sizeBytes % 4) != 0))
			throw std::invalid_argument("Byte count must be in range(1..64) and multiple by 4!");

		DATABUF res;
		res.reserve(sizeBytes);

		pOmniModule->SendDir(
			QVariantList() 
			<< CMD_SetFlashOpAddr 
			<< static_cast<unsigned short>(romAddress & 0xFFFF)
			<< static_cast<unsigned short>((romAddress & 0xFFFF0000) >> 16),
			QVariantList(), 
			Timeout_Command);

		pOmniModule->SendDir(
			QVariantList() 
			<< CMD_ReadFlashData 
			<< static_cast<unsigned short>(sizeBytes),
			QVariantList(), 
			Timeout_Command);

		OMNI_Abonent* abonent = pOmniModule->getDefaultAbonent((**pOmniModule)->getSourceChannel());
		if(!abonent)
			throw std::exception("Не настроен режим ОУ МКПА");

		auto dataReceiver = boost::shared_ptr<DataListener>(new DataListener());
		abonent->setBlockingListener(
			SAddr_Data, 
			boost::shared_polymorphic_cast<Listener, DataListener>(dataReceiver),
			Timeout_DataRd);

		abonent->read_data(SAddr_Data);
		QVariantList rx = dataReceiver->get_data();
		if (rx.length() != sizeBytes / 2)
			throw CBK_Err(QString("Получен неверный блок данных (ожидалось %1 байт, пришло %2 слов)").
			arg(sizeBytes).arg(rx.length()).toLocal8Bit(), 0);

		std::for_each(rx.begin(), rx.end(), 
			[&res](const QVariant& var)
				{
					res.push_back(var.toInt() & 0xFF);
					res.push_back((var.toInt() & 0xFF00) >> 8);
				}
		);

		OutputDebugStringA(QString("Got %1 bytes")
			.arg(res.size()).toLocal8Bit());

		return res;
	}

public:
	MkoRomInterface(OMNIBUSModule* pOmni) : pOmniModule(pOmni)
	{ };
	MkoRomInterface(MApplication* parent)
	{
		pOmniModule = &(parent->getModuleReference<OMNIBUSModule>());
	};
 
	void MessageOut(char* pMessage)
	{
		CBKModuleDevice::newLog(pMessage);
	};

	bool ClearOsBuf()
	{
		// a stub
		return true;
	};

	bool CleanChip()
	{
		throw CBK_Err("Not implemented", -1);
	};

	bool CleanSector(ULONG index)
	{
		/*
		 стираем сектор:
		 ВЫДАТЬ_ДИР([0x01, SectorIndex], []);
		 (>= 20 сек) 
		*/
		if ((index < 0) || (index > 7))
			return false;

		pOmniModule->SendDir(
			QVariantList() << CMD_EraseSector << static_cast<unsigned short>(index), 
			QVariantList(), 
			Timeout_RomOp);

		return true;
	};

	bool BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW)
	{
   /*
     установить адрес чтения/записи во флеш
        ВЫДАТЬ_ДИР([0x06, LowAddrPart, HighAddrPart], []);
        адрес должен лежать в диапазоне флеша под СПО (сектора 2..7, адреса с 0x1FC80000 по 0x1FDFFFFF)

     чтение блока данных их флеша (адрес - текущий указанный адрес во флеше)
        (размер блока от 4 до 64 байт, кратно 4)
        ВЫДАТЬ_ДИР([0x09, BlockSize], []);
        на 5 подадрес выдает блок данных

		*/
		ULONG endAddr=startAddr + sizeW * 4;
		if ((startAddr < 0x1FC80000) || (startAddr > 0x1FDFFFFF))
			throw std::invalid_argument("ROM address must be in range (0x1FC80000..0x1FDFFFFF)!");

		if ((sizeW < 0) || (sizeW > CRomChip::getSectorSize()))
			throw std::invalid_argument("Block size must be less than sector size");

		DATABUF data;
		data.reserve(sizeW * 4);

		// вычитывание блоков по 64 байта, потом дочитывание "хвоста"
		//for (int blocksRead=0; blocksRead < sizeW / MKO_BLOCK_SIZE_DWORDS; blocksRead += MKO_BLOCK_SIZE_DWORDS)
		for (int currentAddr=startAddr; currentAddr < endAddr; currentAddr += MKO_BLOCK_SIZE_BYTES)
		{
			//ULONG currentAddr = startAddr + blocksRead * MKO_BLOCK_SIZE_DWORDS;
			ULONG blockSize = endAddr - currentAddr;
			assert(blockSize > 0);
			if (blockSize > 64)
				blockSize = 64;
			
			DATABUF newBlock = ReceiveBlock(currentAddr, blockSize);
			std::copy(newBlock.begin(), newBlock.end(), std::back_inserter(data));
		};

		assert(data.size() == sizeW * 4);;

		std::copy(data.begin(), data.end(), reinterpret_cast<char*>(block));
		return true;
	};

	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW)	
	{
	/*
     установить адрес чтения/записи во флеш
        ВЫДАТЬ_ДИР([0x06, LowAddrPart, HighAddrPart], []);
        адрес должен лежать в диапазоне флеша под СПО (сектора 2..7, адреса с 0x1FC80000 по 0x1FDFFFFF)

     обнулить индекс приемного буфера СПО
        ВЫДАТЬ_ДИР([0x03], []);
     	 (
       сформировать блок в 32 слова (МКО)
        
        добавить блок данных в буфер данных СПО
          ВЫДАТЬ_ДИР([0x05, BlockSize], []);
          (данные считываются с 2 подадреса КПА (от 4 до 64 байт, кратно 4))
				)
     запись блока данных во флеш
        ВЫДАТЬ_ДИР([0x08], []);
        (>= 20 сек) 
	*/

		ULONG endAddr=startAddr + sizeW * 4;
		if ((startAddr < 0x1FC80000) || (startAddr > 0x1FDFFFFF))
			throw std::invalid_argument("ROM address must be in range (0x1FC80000..0x1FDFFFFF)!");

		if ((sizeW < 0) || (sizeW > CRomChip::getSectorSize()))
			throw std::invalid_argument("Block size must be less than sector size");

		// Подготовка данных для передачи по МКО

		QVector<unsigned short> allData;
		allData.reserve(sizeW * 2);

		std::for_each(block, block + sizeW, 
			[&allData](ULONG dataLong)
		{
			allData.push_back(dataLong & 0xFFFF);
			allData.push_back((dataLong >> 16) & 0xFFFF);	 // TODO: проверить очерёдность
		});

		assert(allData.size() == sizeW * 2);

		// Выдача команд

		pOmniModule->SendDir(
			QVariantList() 
			<< CMD_SetFlashOpAddr 
			<< static_cast<unsigned short>(startAddr & 0xFFFF)
			<< static_cast<unsigned short>((startAddr >> 16) & 0xFFFF),
			QVariantList(), 
			Timeout_Command);

		pOmniModule->SendDir(
			QVariantList() << CMD_ResetBufferIndex,
			QVariantList(), 
			Timeout_Command);

		// Получение абонента
		OMNI_Abonent* abonent = (**pOmniModule)->getAbonent(
			(**pOmniModule)->getSelectedChannel(), 
			KPA_MKO_ADDR
			);

		if (abonent == NULL)
			throw std::exception("Выполнение невозможно. Абонент КПА не существует");

		// Отправка данных 
		for (int currentOffset=0; currentOffset < sizeW * 4; currentOffset += MKO_BLOCK_SIZE_BYTES)
		{
			ULONG blockSizeWords = allData.size() - currentOffset;
			assert(blockSizeWords > 0);
			if (blockSizeWords > 32)
				blockSizeWords = 32;

			abonent->send_data(SAddr_Data, blockSizeWords, 
					const_cast<unsigned short*>(&(allData.at(currentOffset / 2)))
				);

			pOmniModule->SendDir(
				QVariantList() 
				<< CMD_AppendDataBuffer 
				<< static_cast<unsigned short>(blockSizeWords),
				QVariantList(), 
				Timeout_Command);
		};

		// Команда на запись
		pOmniModule->SendDir(
			QVariantList() << CMD_WriteFlashData,
			QVariantList(), 
			Timeout_RomOp);

		return true;
	};
};