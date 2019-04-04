#include "CBKModule.h"
#include "STUFFModule.h"
#include <QDir>
#include <QFileInfo>
#include <QTextCodec>
#include "Settings.h"

#include <regex>
#include <string>
#include <vector>
#include <fstream>

#include "CBK_RomInterfaces.h"
#include "FOIModule.h"
SINGLETON_DEF(FOIModule);

/*!
 * \brief
 * Каналы МДС для снятия телеметрии
 */
enum eTelemetryChan  // 
{
	teleAll = 1,
	teleVM0 = 2,
	teleVM1 = 3,
	teleVM2 = 4,
	teleVM3 = 5,
	teleGT0 = 6,
	teleGT1 = 7,
	teleGT2 = 8,
	teleGT3 = 9
};

/*!
 * \brief
 * Каналы МФСК для подачи управляющих воздействий на ЦБК.
 * 
*/
enum eControlChan	// 
{
	controlOnCommon = 15,
	controlOnVM0 = 17,
	controlOnVM1 = 18,
	controlOnVM2 = 19,
	controlOnVM3 = 20,

	controlOffCommon = 16,
	controlOffVM0 = 21,
	controlOffVM1 = 22,
	controlOffVM2 = 23,
	controlOffVM3 = 24,

#ifdef OLD_CRATE
	controlHoldVM0 = 1,
	controlHoldVM1 = 2,
	controlHoldVM2 = 3,
	controlHoldVM3 = 4,
#else
	controlHoldVM0 = 21,
	controlHoldVM1 = 22,
	controlHoldVM2 = 23,
	controlHoldVM3 = 24,
#endif
};

static eTelemetryChan TelemetryChans[] = {teleVM0, teleVM1, teleVM2, teleVM3};
static eControlChan ControlOnChans[]   = {controlOnVM0, controlOnVM1, controlOnVM2, controlOnVM3};
static eControlChan ControlOffChans[]  = {controlOffVM0, controlOffVM1, controlOffVM2, controlOffVM3};
static eControlChan ControlHoldChans[] = {controlHoldVM0, controlHoldVM1, controlHoldVM2, controlHoldVM3};		// unused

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
#ifdef OLD_CRATE
	return power_mfsk();
#else
	SSTUFFModule::Instance().switchDevice("Z сигнал");
	return (*SSTUFFModule::Instance())->wanted_device<MFSKModuleDevice>("МФСК24");
#endif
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

CPko* CBKModuleDevice::pkoIf = nullptr;
CRom* CBKModuleDevice::rom = nullptr;
bool CBKModuleDevice::was_init = false;
QString CBKModuleDevice::pkoIfAddr = "";

void CBKModule::testEmit(const QString& msg)
{
	SSignalClass::Instance().toLog(msg, ClientMessage::msgCBK);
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
// FIXME: hedger: возвращает "неверный образ" при отсутствии зависимостей
int CBKModuleDevice::CheckImageType(QString romname)
{
	int Sectors[8];
	int retval = 0;
	if (rom == NULL)	//rom инициализируется в зависимостях. Если нул, значит зависимости нет.
	{
		retval = romNotInit;
		return retval;
	}
	try
	{
		DummyRomInterface dummyIf;
		rom->Init(&dummyIf);

		OpenRom(romname);

		ZeroMemory(&Sectors, sizeof(Sectors));
		rom->GetModelSectors(Sectors);
		CHECK(rom->ModelClose(), 2);

		if (Sectors[0] | Sectors[1])
			retval |= romBOS;

		retval |= (std::find_if(Sectors + 2, Sectors + 7, 
			std::bind2nd(std::not_equal_to<int>(), 0)) != (Sectors + 7)) ? romSPO : 0;

		if (Sectors[7])
			retval |= romBCU;

		rom->DeInit();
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

bool CBKModuleDevice::RomOp(RomInteractionInterface* pRomIf, 
	unsigned short runMode, unsigned short runFlags, QString romname)
{
	bool retval = true;

	if ((runFlags & rfNoHold) == 0)
	{
		SCBKModule::Instance().testEmit("Hold+ (0xF)");
		SetHold(0xF); // торможение машин
	}

	try
	{
		CHECK(rom->Init(pRomIf), 0);
		OpenRom(romname);
		if (runMode & runCompare)
		{
			retval = (rom->ModelCompare((runFlags & rfCheckFast) != 0) == TRUE);
		}
		else if (runMode & (runWrite | runErase))
		{
			if (runFlags & rfEraseBusy)
			{
				CHECK(rom->ModelSectorsClean(), 3);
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
		rom->DeInit();
	}
	catch(int i)
	{
		if ((runFlags & rfNoHold) == 0)
		{
			SCBKModule::Instance().testEmit("Hold- (0x0)");
			SetHold(0); // отпускаем машины
		}

		throw std::exception(QString("Ошибка в процессе записи (шаг %1)")\
			.arg(i).toStdString().c_str());
	}

	if ((runFlags & rfNoHold) == 0)
		{
			SCBKModule::Instance().testEmit("Hold- (0x0)");
			SetHold(0); // отпускаем машины
		}

	return retval;
}

CBKModuleDevice::RomInteractionInterfacePtr CBKModuleDevice::GetPkoRomInterface(int vmnumber, 
	bool restricted)
{
	RomInteractionInterface* pInt = (restricted) ?
		new RestrictedPkoRomInterface(pkoIf, vmnumber, true, &CBKModuleDevice::newLog) : 
		new PkoRomInterface(pkoIf, vmnumber, true, &CBKModuleDevice::newLog);

		return RomInteractionInterfacePtr(pInt);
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
 */
bool CBKModuleDevice::CompareTPP(RomInteractionInterface* pRom, QString romname)
{
	QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err(QString("Не найден указанный ROM-файл, путь поиска %1").\
		arg(fullname).toLocal8Bit(), 1);

	return RomOp(pRom, runCompare, rfCheckFast | rfNoHold, fullname);
}

bool CBKModuleDevice::CompareTPPFull(RomInteractionInterface* pRom, QString romname)
{
	QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err(QString("Не найден указанный ROM-файл, путь поиска %1").\
		arg(fullname).toLocal8Bit(), 1);

	return RomOp(pRom, runCompare, rfNoHold, fullname);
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
 */
bool CBKModuleDevice::WriteTPP(RomInteractionInterface* pRom, QString romname)
{
  QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err(QString("Не найден указанный ROM-файл, путь поиска %1").\
		arg(fullname).toLocal8Bit(), 1);

	return RomOp(pRom, runWrite, rfEraseBusy, fullname);
}

bool CBKModuleDevice::WriteTPPNoHold(RomInteractionInterface* pRom, QString romname)
{
  QString fullname = GetAbsPath(romname);
	if (!IsFilePresent(fullname))
		throw CBK_Err(QString("Не найден указанный ROM-файл, путь поиска %1").\
		arg(fullname).toLocal8Bit(), 1);

	return RomOp(pRom, runWrite, rfEraseBusy | rfNoHold, fullname);
}

unsigned int CBKModuleDevice::get_Chan(const QString& chan) const
{
	static std::map<QString, eTelemetryChan> tele_chan_map = boost::assign::map_list_of\
		(QString("ПП"), teleAll)
		(QString("ВП1"), teleVM0)
		(QString("ВП2"), teleVM1)
		(QString("ВП3"), teleVM2)
		(QString("ВП4"), teleVM3)
		(QString("ГТ1"), teleGT0)
		(QString("ГТ2"), teleGT1)
		(QString("ГТ3"), teleGT2)
		(QString("ГТ4"), teleGT3);

	auto itr = tele_chan_map.find(chan);
	if(itr == tele_chan_map.end())
		throw std::exception(QString("Обращение к неизвестному индексу %1 в "
		"массиве tele_chan_map").arg(chan).toLocal8Bit());

	return itr->second - 1;
}

static void testLogger(const QString& s)
{
	SSignalClass::Instance().toLog(s, ClientMessage::msgCBK);
};

CBKModuleDevice::CBKModuleDevice() : HWDevice(), mem_server(&testLogger)
{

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
		qDebug() << "CBKModuleDevice::initPKO(): was_init==true!";
	}
}

// TODO(hedger): подумать, не вынести ли в метод init/deinit
void CBKModuleDevice::deinitPKO()
{
	if (was_init)
	{
		pkoIf->DeInit();
		FreePkoInstance(pkoIf);
		FreeRomInstance(rom);
		rom = nullptr;
		pkoIf = nullptr;
		was_init = false;
	}
	else
	{
		qDebug() << "CBKModuleDevice::deinitPKO(): was_init==false!";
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


///Инициализация устройства
void CBKModuleDevice::init()
{

}

///Деинициализация устройства
void CBKModuleDevice::deinit()
{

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
  */
void CBKModuleDevice::EraseSector(RomInteractionInterface* pRomIf, 
	unsigned int sector) // vmId in [0,3]
{
	if ((sector > 7))
		throw std::invalid_argument("Номер сектора должен быть в диапазоне (0..7)");

	try
	{
		CHECK(rom->Init(pRomIf), 0);
		CHECK(rom->SectorClean(sector), 1);
	}
	catch(int i)
	{
		throw CBK_Err("Ошибка ПКО при стирании сектора", i);
	}
	catch(const std::exception& e)
	{
		throw CBK_Err(e.what(), 10);
	}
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
	return ((wanted_device<MDSModuleDevice>("МДС32")->GetTelemetry() \
		& (1 << ChannelResolver::TelemetryChan(vm))) != 0);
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
void CBKModuleDevice::VMMaskOn(UINT mask)
{
	VMMaskSwitch(mask, 
		reinterpret_cast<intResolustionFunc>(&ChannelResolver::ControlOnChan));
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
void CBKModuleDevice::VMMaskOff(UINT mask)
{
	VMMaskSwitch(mask, 
		reinterpret_cast<intResolustionFunc>(&ChannelResolver::ControlOffChan));
};

/*!
 * \brief
 * 
 * \param mask
 * Битовая маска с номерами машин
 * 
 * Обеспечивает формирование битовой маски для управления питанием ВМ.
 */
void CBKModuleDevice::VMMaskSwitch(UINT mask, int (*func)(int))
{
	typedef eControlChan (*pFunc)(eCBK_VM);
	pFunc pControl = reinterpret_cast<pFunc>(func);

	int controlMask = 0;
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			controlMask |= (1 << (*pControl)(VMs[i]));
	}
	if (controlMask != 0)
		controlMask |= (1 << (*pControl)(VM_Fake));

	power_mfsk()->PulseChannelsAsync(controlMask, ControlDelay);
	Sleep(2000);
}

/*!
 * \brief
 * Включение всех ВМ ЦБК.
 * 
 * \returns
 * true в случае успеха, иначе false.
 * 
 */
void CBKModuleDevice::CBKOn()
{
	VMMaskOn(VM_ALL);
};

/*!
 * \brief
 * Включение всех ВМ ЦБК.
 * 
 * \returns
 * true в случае успеха, иначе false.
 * 
 */
void CBKModuleDevice::CBKOff()
{
	VMMaskOff(VM_ALL);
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
void CBKModuleDevice::SetHold(UINT mask)
{
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			hold_mfsk()->SetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
		else
			hold_mfsk()->UnsetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
	}
};

void CBKModuleDevice::ValidateImateTypeWithString(const QString& romname,
	const QString& romType)
{
	int imgType = CheckImageType(romname);
	if (imgType & romInvalid)
		throw std::runtime_error("Неверный образ ROM");

	if ((!romType.compare("ОПО") && !(imgType & romBOS)) ||
		(!romType.compare("СПО") && !(imgType & romSPO)))
			throw std::runtime_error("Образ ROM не соответствует указанному типу!");
}

CBKModule::CBKModule()
{
	AddDevice<BTPOModuleDevice>("БТПО", "0");
	AddDevice<TPOVKModuleDevice>("ТПО ВК", "1");
}

HWModule& CBKModule::CreateDep(QString dep_name, QString dev_name, 
	boost::shared_ptr<HWDevice> _dev)
{
	try
	{

		switchDevice("ТПО ВК");
		(**this)->set_Adr(dev_name, _dev);
		if(!dev_name.compare(RS422Module::getNamePrefix()))
		{
			(**this)->pkoIfAddr = _dev->get_rsrc_addr();
			(**this)->initPKO();
		}
		SSignalClass::Instance().toLog(QString("Установлена зависимость %1 %2").arg(dep_name).arg(dev_name));
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what()); 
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
					throw CBK_Err((boost::format("В ходе теста № %d для ВМ%d возникли "
					"ошибки. Битовая карта - 0x%04X") % (i+1) % j % mko_buf.at(j*6).toInt()).str().c_str(), 3);
		}
		err_msg = "ЦБК: БТПО успешно";
		return success_flag;
	}
	catch(const std::exception& err)
	{
		err_msg = QString("ЦБК: ошибка БТПО: %1").arg(err.what());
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
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | 
						(power_mfsk()->get_slot()<<16);
		mem_server.mfsk_z_addr = (QString(hold_mfsk()->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | 
						(hold_mfsk()->get_slot()<<16);
		mem_server.mds_addr  = (QString(mds()->get_rsrc_addr())\
            .split("::", QString::SkipEmptyParts)[1].toUShort()<<8) | 
						(mds()->get_slot()<<16);

		SCBKModule::Instance().testEmit(
			QString("ФОИ: 0x%1 ПКО: 0x%2 МФСК: 0x%3 МФСК Z: 0x%4 МДС: 0x%5")\
            .arg(mem_server.foi_addr, 0, 16)\
            .arg(mem_server.pko_addr, 0, 16)\
            .arg(mem_server.mfsk_addr, 0, 16)\
            .arg(mem_server.mfsk_z_addr, 0, 16)\
            .arg(mem_server.mds_addr, 0, 16)
						);

		if (!mem_server.RunTests(SettingsManager("Cometa", "СПО МКПА для БКУПИ").\
			GetString("cbk_test", "S:\\SC\\TPOVK\\CBK\\_testDbg.bat")))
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
		if ((mds_base_name != hold_mfsk_base_name) && 
			(power_mfsk_base_name != hold_mfsk_base_name))
			(*SMBASEModule::Instance())->init_mez();
	}
	catch (const std::exception& err)
	{
		SSignalClass::Instance().toLog(QString(typeid(err).name()) + ". " + err.what(), 
			ClientMessage::msgCBK);
	}
	return res;
}
