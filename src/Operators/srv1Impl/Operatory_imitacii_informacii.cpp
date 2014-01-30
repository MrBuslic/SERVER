#include "application.h"

class DataGenerator
{
public:
	DataGenerator(const QVariantList& data) : srcData(data), cycle(0) 
	{
		assert(data.size() == BLOCK_SIZE_WORDS);
	};

	unsigned char operator()()
	{
	// каждое слово эталона используется на 2 итерациях генерации
		size_t arrayidx = (cycle / 2 ) % BLOCK_SIZE_WORDS; // индекс разбиваемого слова в эталоне
		unsigned short dataWord = static_cast<unsigned short>(srcData[arrayidx].toUInt());
		if (cycle % 2 == 0) // первым выделяем старший байт слова
			dataWord >>= 8;
		cycle++;
		return (dataWord & 0xFF);
	};
	static const int	BLOCK_SIZE_WORDS = 32;

protected:
	const QVariantList& srcData;
	int				 cycle;
};

int MApplication::USTANOVIT_IMIT_SP_impl(QVariantList ETALON1)
{
	if (ETALON1.size() != DataGenerator::BLOCK_SIZE_WORDS)
		LOG_AND_RETURN("Неверная длина массива ЭТАЛОН (должна быть 32 слова)", 
						ARGUMENT_ERROR);
	bool imitator = getModuleReference<FRAMEModule>().is_running();
	bool PI8 = true;

	auto modeData = (*getModuleReference<MKPRMModule>())->Get_PAR_REZH();

// Длина строки информации
	size_t lineSize = modeData[5];
	
	// Массив под одну строку информации
	std::vector<ViInt8> data(lineSize);
	// Заполняем строку размноженным эталоном
	std::generate(data.begin(), data.end(), DataGenerator(ETALON1));

	if (!imitator)
	{
		QVariantList ok_list;
		ok_list << QVariant(QVariantList() << 179 << 1);
		ok_list << QVariant(QVariantList() << 180 << 0);
		ok_list << QVariant(QVariantList() << 181 << 0);
		bool PI15 = (SUCCESS == KONTROL_OK(ok_list));

		ok_list.clear();
		ok_list << QVariant(QVariantList() << 179 << 0);
		ok_list << QVariant(QVariantList() << 180 << 1);
		ok_list << QVariant(QVariantList() << 181 << 0);
		PI8 = (SUCCESS == KONTROL_OK(ok_list));

		if (!PI8 && !PI15)
			LOG_AND_RETURN("Установка имитируемой СП отменяется, режим МБК04 не ПИ15 и не ПИ8", 
				LOGIC_ERROR);
		toProtocol(QString("Текущий режим: ") + (PI8 ? "ПИ8" : "ПИ15"));
	}

// Количество строк
	size_t A = (PI8 ? modeData[3] - 1 : modeData[3] - 800); 

// Массив под всю информацию кадра - строки * ширина
	std::vector<ViInt8> DTS(A * lineSize);
// Заполнение массива строками
	//for (auto it = DTS.begin(); it != DTS.end(); it += A)
	//	std::copy(data.begin(), data.end(), it);
for (size_t i = 0; i < A; ++i)
	std::copy(data.begin(), data.end(), DTS.begin() + i * lineSize);

// debug
	QString dump = "Отправляемые данные: ";
	for (int i = 0; i < 64; ++i)
	dump += QString("%1 ").arg(data[i], 0, 16);
	toProtocol(dump);

	if(!imitator)
	{
	
		MBKOIModuleDevice* pMBKOI = *getModuleReference<MBKOIModule>();

		//pMBKOI->stop();
		pMBKOI->reset();

		pMBKOI->setDataLength(DTS.size());
		pMBKOI->loadData(DTS);
		pMBKOI->setFrameMode(PI8); // передаём флаг активности ПИ8
		// 7)	Проверить соответствие режима МБК04 установленному режиму приема кадровой информации
		if (!((!MKPRMModuleDevice::get_mode().compare("ПИ15") && PI15) ||
			(!MKPRMModuleDevice::get_mode().compare("ПИ8") && PI8) ||
			(!MKPRMModuleDevice::get_mode().compare("ПИ8_БРТК") && PI8)
			 )
			)
			toProtocol("НЕСООТВЕТСТВИЕ РЕЖИМОВ РАБОТЫ МБК04 И ПРИЁМНОГО ТРАКТА МКПА!!!");

		toProtocol(QString("Установлена СП для имитации в режиме: ") + (PI8 ? "ПИ8" : "ПИ15"));

	}
	else
	{
		BYTE_ARRAY tmp_arr = BYTE_ARRAY(new BYTE(DTS.size()));
		std::copy(DTS.begin(), DTS.end(), tmp_arr.get());
		getModuleReference<FRAMEModule>().set_sp(tmp_arr, DTS.size());
	}

	return SUCCESS; 
};

int MApplication::PARAMETRY_IMIT_SP_impl(int VX, QVariantList VYX1)
{
	if ((VX > 3) || (VX < 0))
		// доп. проверка для безопасного преобразования в CHANNEL_TRANS_MODE
		LOG_AND_RETURN("Неверные входные параметры", ARGUMENT_ERROR); 

	auto pBKOI = (*getModuleReference<MBKOIModule>());
	bool failed = false;
	if (failed = pBKOI->IsInTransmitCycle())
		toProtocol("Для установки параметров имитация СП должна быть отключена");
	if (failed |= !pBKOI->ImSP_Set())
		toProtocol("Эталон имитируемой СП в контроллер БКОИ не введён");
	if (failed)
		return LOGIC_ERROR;
	pBKOI->StoreConfiguration(
		static_cast<MBKOIModuleDevice::CHANNEL_TRANS_MODE>(VX),
		!VYX1.contains(QVariant(1)),
		!VYX1.contains(QVariant(2)),
		!VYX1.contains(QVariant(3))
		);

	return SUCCESS; 
};

int MApplication::VKLYUCHIT_IMIT_SP_impl(int PRIZNAK_CIKLA)
{ 
	MBKOIModule& mbkoi_module = getModuleReference<MBKOIModule>();

	if (!(*mbkoi_module)->ImSP_Set())
		LOG_AND_RETURN("Имитируемая информация не введена в контроллер БКОИ", 
			LOGIC_ERROR);

	if (!(*mbkoi_module)->ParSP_Set())
		LOG_AND_RETURN("Параметры имитации не установлены в контроллере БКОИ", 
			LOGIC_ERROR);

	if ((*mbkoi_module)->IsInTransmitCycle())
		LOG_AND_RETURN("Имитация СП включена ранее", 
			LOGIC_ERROR);

	if (!(*mbkoi_module)->StartTransmitCycle(PRIZNAK_CIKLA != 0))
		LOG_AND_RETURN("Ошибка запуска имитации СП", 
			DRIVER_ERROR);

	return SUCCESS; 
}; 

int MApplication::OTKLYUCHIT_IMIT_SP_impl() 
{ 
	MBKOIModule& mbkoi_module = getModuleReference<MBKOIModule>();
	if (!(*mbkoi_module)->StopTransmitCycle())
		LOG_AND_RETURN("Ошибка отключения режима имитации специнформации", LOGIC_ERROR);

	return SUCCESS; 
}; 

////////////////////////////////////////////////////////////////////////////////////////////////////

int MApplication::USTANOVIT_SCHBK_impl(int SCHBK) // +
{ 
	imit_inf_schbk = QVariantList() << (SCHBK & 0xFFFF) << ((SCHBK & 0xFFFF0000) >> 16);
	getModuleReference<KPRDModule>().setSCHBK(SCHBK);
	if (getModuleReference<FRAMEModule>().is_running())
		getModuleReference<FRAMEModule>().set_schbk(SCHBK);
	else
		return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 8, imit_inf_schbk);
	return SUCCESS;
}; 

int MApplication::USTANOVIT_SCHBI_impl(QVariantList SCHBI1)
{ 
	if (getModuleReference<FRAMEModule>().is_running())
		getModuleReference<FRAMEModule>().set_schbi(SCHBI1);
	else
		return LOGIC_ERROR;
	return SUCCESS;
}; 


int MApplication::VKLYUCHIT_IMIT_SCHBK_impl() // +
{
	getModuleReference<OMNIBUSModule>().stop_command_control();
	return VYDAT_DIR(QVariantList() << 0x0013, QVariantList()); 
}; 

int MApplication::OTKLYUCHIT_IMIT_SCHBK_impl() 
{
	auto res = VYDAT_DIR(QVariantList() << 0x0016, QVariantList());
	
	getModuleReference<OMNIBUSModule>().start_command_control();
	
	return  res;
}; 
 
int MApplication::USTANOVIT_IMIT_KVIT_impl(QVariantList IMYA1) 
{ 
	auto ResolveCommand = [](QString name) -> char
	{
	static const std::map<QString, int> nameMap = boost::assign::map_list_of\
		("ДА_СЧЗК",	0x3)
		("НЕТ_СЧЗК", 0x2)
		("ДА_КПИ",	 0x1)
		("НЕТ_КПИ",	0x0);

	auto res = nameMap.find(name);
	if (res == nameMap.end())
		throw std::invalid_argument("Не найдено имя квитанции");

	return res->second;
	};

	static const int LIST_SZ = 8;
	if (IMYA1.size() == 1)
	{
		if (getModuleReference<FRAMEModule>().is_running())
			getModuleReference<FRAMEModule>().set_kvit(3-ResolveCommand(IMYA1.at(0).toString().toStdString().c_str()/*.toLocal8Bit()*/));
		
		return SUCCESS;
	}
	if (IMYA1.size() != LIST_SZ)
	LOG_AND_RETURN("Неверная длина массива", ARGUMENT_ERROR);

	int dataWord = 0;
	for (int i=0; i<LIST_SZ; ++i)
	{
	dataWord |= ResolveCommand(IMYA1.at(i).toString().toStdString().c_str()/*.toLocal8Bit()*/);
	if (i != (LIST_SZ - 1))
		dataWord = dataWord << 2;
	};
	
	imit_kvit_word = dataWord;
 	return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 9, QVariantList() << dataWord);
}; 

int MApplication::VKLYUCHIT_IMIT_KVIT_impl() 
{
	getModuleReference<OMNIBUSModule>().stop_command_control();

	return VYDAT_DIR(QVariantList() << 0x0014, QVariantList()); 
}; 

int MApplication::OTKLYUCHIT_IMIT_KVIT_impl()
{
	auto res = VYDAT_DIR(QVariantList() << 0x0015, QVariantList());
	
	getModuleReference<OMNIBUSModule>().start_command_control();

	return  res;
}; 

// TODO: fix in TZ
int MApplication::USTANOVIT_IMIT_INF_CBK_impl(QVariantList IMYA) 
{
	imit_inf_cbk = IMYA;
	
	if (getModuleReference<FRAMEModule>().is_running())
	{
		auto modeData = (*getModuleReference<MKPRMModule>())->Get_PAR_REZH();

		// Длина строки информации
		size_t lineSize = modeData[5];
	
		// Массив под одну строку информации
		std::vector<ViInt8> data(lineSize);
		// Заполняем строку размноженным эталоном
		std::generate(data.begin(), data.end(), DataGenerator(IMYA));

		// Количество строк
		size_t A = modeData[3] - 1;//для ПИ15 modeData[3] - 800); 

		// Массив под всю информацию кадра - строки * ширина
		std::vector<ViInt8> DTS(A * lineSize);
		// Заполнение массива строками
		//for (auto it = DTS.begin(); it != DTS.end(); it += A)
		//	std::copy(data.begin(), data.end(), it);
		for (size_t i = 0; i < A; ++i)
			std::copy(data.begin(), data.end(), DTS.begin() + i * lineSize);

		BYTE_ARRAY tmp_arr = BYTE_ARRAY(new BYTE(DTS.size()));
	
		tmp_arr.get()[0] = DTS[0];
		std::copy(DTS.begin(), DTS.end(), tmp_arr.get());
	
		getModuleReference<FRAMEModule>().set_inf(tmp_arr, DTS.size());
	}
	else
		return ZADAT_DANNYE_impl(OMNIBUSModuleDevice::MKPA_ADDRESS, 10, imit_inf_cbk);
}; 

int MApplication::VKLYUCHIT_IMIT_INF_CBK_impl()
{
	getModuleReference<OMNIBUSModule>().stop_command_control();
	return VYDAT_DIR(QVariantList() << 0x00E, QVariantList()); 
}; 

int MApplication::OTKLYUCHIT_IMIT_INF_CBK_impl()
{ 
	auto res = VYDAT_DIR(QVariantList() << 0x0011, QVariantList());
	getModuleReference<OMNIBUSModule>().start_command_control();
	return res;
}; 

int MApplication::VKLYUCHIT_IMIT_KADR_impl(double CHASTOTA, int PERIODY, int DLINA, int FRONT)
{
	(*getModuleReference<GSCHModule>())->generate_frame(0.5e-6, 250, 1, true);
	REZHIM_KONTR_KADRA_impl("ПИ8");
	auto& frame_handler = getModuleReference<FRAMEModule>();
	auto modeData = (*getModuleReference<MKPRMModule>())->Get_PAR_REZH();
	frame_handler.setMode("ПИ8");
	frame_handler.setModeParams(modeData);
	(*getModuleReference<GSCHModule>())->generate_frame(CHASTOTA, PERIODY, DLINA, (FRONT == 1)/*0.5e-6f, 250, 1, true*/);
	OCHISTIT_IMIT_KADR_impl();
	getModuleReference<FRAMEModule>().start_imit();
	return SUCCESS;
}
int MApplication::OTKLYUCHIT_IMIT_KADR_impl()
{
	getModuleReference<FRAMEModule>().stop_imit();
	(*getModuleReference<FRAMEModule>())->ols()->stop_ols(GENERATOR);
	return SUCCESS;
}
int MApplication::OCHISTIT_IMIT_KADR_impl()
{
	auto& frame_handler = getModuleReference<FRAMEModule>();

	QFile psp_file(QCoreApplication::applicationDirPath() + "/pi8.psp");
	if (!psp_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return 1;
	
	QTextStream in_psp(&psp_file);
	QStringList tmp_list  = in_psp.readAll().split("\n");
	BYTE_ARRAY tmp_psp = BYTE_ARRAY(new BYTE[tmp_list.count()]);
	int i =0;
	for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++, i++)
	{
		tmp_psp[i] = itr->toInt();
	}
	psp_file.close();
	frame_handler.set_psp(tmp_psp);

	QFile frame_file(QCoreApplication::applicationDirPath() + "/pi8.dat");
	if (!frame_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return 1;
	
	QTextStream in_frame(&frame_file);
	tmp_list  = in_frame.readAll().split("\n");
	BYTE_ARRAY tmp_frame = BYTE_ARRAY(new BYTE[tmp_list.count()]);
	i =0;
	for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++, i++)
	{
		tmp_frame[i] = itr->toInt();
	}
	frame_file.close();
	frame_handler.init_frame(tmp_frame);

	return SUCCESS;
}
