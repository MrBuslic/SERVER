#include "application.h"
#include <frameSettings.hpp>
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
	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	if (flag == 0)
	{
		emit emitRemoteCall("ЗАДАТЬ_ИМИТ_СП", QVariantList() << QVariant(ETALON1), flag);
		return flag;
	}

	bool PI8 = true;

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

	QList<int> modeData;
	if(VTF)
		modeData = FrameParams().getParams().value("ВТФ");
	if(PI8)
		modeData = FrameParams().getParams().value("ПИ8");
	if(PI15)
		modeData = FrameParams().getParams().value("ПИ15");

	// Длина строки информации
	size_t lineSize = modeData.value(5, 0);
	if(!lineSize)
		LOG_AND_RETURN("Ошибка: получены неверные данные ", 
			LOGIC_ERROR);
	// Массив под одну строку информации
	std::vector<ViInt8> data(lineSize);
	// Заполняем строку размноженным эталоном
	std::generate(data.begin(), data.end(), DataGenerator(ETALON1));

	toProtocol(QString("Текущий режим: ") + (PI8 ? "ПИ8" : "ПИ15"));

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
	dump += QString("%1 ").arg(BYTE(data[i]), 2, 16);
	toProtocol(dump);

	MBKOIModuleDevice* pMBKOI = *getModuleReference<MBKOIModule>();

	//pMBKOI->stop();
	pMBKOI->reset();

	pMBKOI->setDataLength(DTS.size());
	pMBKOI->loadData(DTS);
	pMBKOI->setFrameMode(PI8); // передаём флаг активности ПИ8
	QVariantList vals;
	emit emitRemoteCall("ТЕК_РЕЖИМ_ПРИЕМА_ИНФ", vals << QString(""), flag);
	// 7)	Проверить соответствие режима МБК04 установленному режиму приема кадровой информации
	QString cur_mode = vals.first().toString();
	if (!((!cur_mode.compare("ПИ15") && PI15) ||
		(!cur_mode.compare("ПИ8") && PI8) ||
		(!cur_mode.compare("ПИ8_БРТК") && PI8)
			)
		)
		toProtocol("НЕСООТВЕТСТВИЕ РЕЖИМОВ РАБОТЫ МБК04 И ПРИЁМНОГО ТРАКТА МКПА!!!");

	toProtocol(QString("Установлена СП для имитации в режиме: ") + (PI8 ? "ПИ8" : "ПИ15"));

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
	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	if (flag == 0)
	{
		emit emitRemoteCall("ЗАДАТЬ_ИМИТ_СЧБК", QVariantList() << SCHBK, flag);
		return flag;
	}

	emit imitInfUpdated(imit_inf_schbk, II_SCHBK);

	return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 8, imit_inf_schbk);
}; 

int MApplication::USTANOVIT_SCHBI_impl(QVariantList SCHBI1)
{ 
	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	if (flag == 0)
	{
		emit emitRemoteCall("ЗАДАТЬ_ИМИТ_СЧБИ", QVariantList() << SCHBI1, flag);
		return flag;
	}

	return LOGIC_ERROR;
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

int ResolveCommand(QString name);

int MApplication::USTANOVIT_IMIT_KVIT_impl(QVariantList IMYA1) 
{ 
	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	if (flag == 0)
	{
		emit emitRemoteCall("ЗАДАТЬ_ИМИТ_КВИТ", 
			QVariantList() << IMYA1.first().toString(), flag);
		return flag;
	}


	static const int LIST_SZ = 8;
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

	emit imitInfUpdated(QVariantList() << dataWord, II_KVIT);

 	return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 9, 
		QVariantList() << dataWord);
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

// TODO: fix in TZ (???)
int MApplication::USTANOVIT_IMIT_INF_CBK_impl(QVariantList IMYA) 
{
	imit_inf_cbk = IMYA;
	int flag = 0;
	emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);
	if (flag == 0)
	{
		emit emitRemoteCall("ЗАДАТЬ_ИМИТ_ИНФ_ЦБК", QVariantList() << QVariant(IMYA), flag);
		return flag;
	}

	emit imitInfUpdated(imit_inf_cbk, II_CBK);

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

int MApplication::VKLYUCHIT_IMIT_KADR_TAKTY_impl(double CHASTOTA, int PERIODY, int DLINA, int FRONT)
{
	(*getModuleReference<GSCHModule>())->generate_frame(
		CHASTOTA, PERIODY, DLINA, (FRONT == 1)/*0.5e-6f, 250, 1, true*/
		);
	return SUCCESS;
}

int MApplication::PEREDAT_MASSIVY_BKOI_impl(QString IMYA_FAJLA)
{
	BKOI_LIST tmp_list = pmiosCBK(IMYA_FAJLA);
	for (BKOI_LIST::iterator itr = tmp_list.begin(); itr != tmp_list.end(); ++itr)
		if (bkoi_numbers.contains(itr->first))
		{
			int tmp_command = bkoi_imitator.command_map[itr->first] + 0x0266;
			if ( (itr->first == 6) && (bkoi_imitator.ind_map[itr->first] == 7) )
			{
				itr->second.pop_back();
				itr->second.pop_back();
				itr->second.pop_back();
				itr->second.pop_back();
				
			}
			if (VYDAT_DIR_impl(QVariantList() << tmp_command << bkoi_imitator.ind_map[itr->first], itr->second, 3000) != 0)
				LOG_AND_RETURN("Ошибки при записи массива", LOGIC_ERROR);
			bkoi_imitator.ind_map[itr->first]++;
			if (bkoi_imitator.ind_map[itr->first] == bkoi_imitator.msgs_map[itr->first])
				bkoi_imitator.ind_map[itr->first] = 0;
		}

	return SUCCESS;
}

int MApplication::VKLYUCHIT_IMIT_BKOI_impl()
{
	for (int i = 0; i < bkoi_numbers.count(); ++i)
		if (VYDAT_DIR_impl(QVariantList() << (bkoi_imitator.command_map[bkoi_numbers[i]] + 0x0366) << bkoi_imitator.ind_map[bkoi_numbers[i]], QVariantList(), 3000) != 0)
			LOG_AND_RETURN("Ошибки при запуске имитации", LOGIC_ERROR);
	return SUCCESS;
}

int MApplication::OCHISTIT_MASSIVY_BKOI_impl()
{
	for (int i = 0; i < bkoi_numbers.count(); ++i)
		if (VYDAT_DIR_impl(QVariantList() << (bkoi_imitator.command_map[bkoi_numbers[i]] + 0x0166), QVariantList(), 3000) != 0)
			LOG_AND_RETURN("Ошибки при очистке массива", LOGIC_ERROR);
	return SUCCESS;
}

int MApplication::SOSTOYANIE_IMIT_BKOI_impl(QVariant& SOST)
{
	QVariantList tmp_list;
	for (int i = 0; i < bkoi_numbers.count(); ++i)
	{
		if (VYDAT_DIR_impl(QVariantList() << (bkoi_imitator.command_map[bkoi_numbers[i]] + 0x0566), QVariantList(), 3000) != 0)
			LOG_AND_RETURN("Ошибки при записи массива", LOGIC_ERROR);
		tmp_list << QVariant(QueryMKOBuf());
	}
	SOST = QVariant(tmp_list);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_IMIT_BKOI_impl()
{
	for (int i = 0; i < bkoi_numbers.count(); ++i)
		if (VYDAT_DIR_impl(QVariantList() << (bkoi_imitator.command_map[bkoi_numbers[i]] + 0x0466), QVariantList(), 3000) != 0)
			LOG_AND_RETURN("Ошибки при остановке имитации", LOGIC_ERROR);
	return SUCCESS;
}