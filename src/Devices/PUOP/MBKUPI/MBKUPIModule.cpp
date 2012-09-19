#include "MBASEModule.h"
#include "MBKUPIModule.h"

#pragma warning (push, 0)
#include <QTextCodec>
#include <unmbkupi.h>
#include <qcoreapplication.h>
#include <qiodevice.h>
#include <qsettings.h>
#include <qdir.h>
#pragma warning (pop)

static void SetCodecs()
{
    QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
}


MBKUPIModuleDevice::MBKUPIModuleDevice(ViRsrc _addr) : 
	HWMezonine(), addr(_addr)
{	
	SetCodecs();
	SErrorLog::Instance().writeln(QDir::currentPath());

	init();
}


MBKUPIModule::MBKUPIModule()
{
	RenewDevices();
}

void MBKUPIModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MBKUPIModule, MBKUPIModuleDevice>(*this);
}

int MBKUPIModule::getModelCode()
{
	return UNMBKUPI_MODEL_CODE;
}

void MBKUPIModuleDevice::init()
{
	int stat = unmbkupi_init(addr, 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации мезонина БКУПИ %i (%s)", stat);
}

void MBKUPIModuleDevice::deinit()
{
	if(int stat = unmbkupi_close(handler))
		format_message("Ошибка деинициализации мезонина БКУПИ %i (%s)", stat);
}

bool MBKUPIModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;
	try
	{
		char tmp_str[MBKUPIModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmbkupi_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования мезонина БКУПИ %i (%s)", self_status);
		
		err_msg = device+": протестирован успешно";
		(**this)->tested = true;
		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}

void MBKUPIModuleDevice::configSync(int src1, int src2, int src3)
{
	int stat = unmbkupi_config_sync(this->handler, src1, src2, src3);
	if(stat)
		format_message("Мезонин : Ошибка установки тактовой частоты %i (%s)", stat);
}

void MBKUPIModuleDevice::start()
{
	int stat = unmbkupi_start(this->handler);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка запуск приема %i (%s)", stat);
}

void MBKUPIModuleDevice::stop()
{
	int stat = unmbkupi_stop(this->handler);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка остановки запущенного процесса приема %i (%s)", stat);
}

void MBKUPIModuleDevice::setWorkMode(int mode, int size)
{
	int stat = mode ? unmbkupi_mode_cycle(this->handler, size) : unmbkupi_mode_block(this->handler, size);
	if(stat)
		format_message(QString("Мезонин БКУПИ: Ошибка установки %1 режима %i (%s)").arg(mode ? "непрерывного" : "блочного").toStdString().c_str(), stat);
}

void MBKUPIModuleDevice::reset()
{
	int stat = unmbkupi_reset(this->handler);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка установки сброса в состояние по умолчанию  %1 (%s)", stat);
}

bool MBKUPIModuleDevice::readyData(int need_data)
{
	ViInt32 ready_data_count = 0;
	int stat = unmbkupi_num_ready_data(this->handler, &ready_data_count);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка остановки запущенного процесса приема %i (%s)", stat);

	return (need_data <= ready_data_count);
}

void MBKUPIModuleDevice::readBlock(const int& size, int start_byte, int byte_count,  ViInt8* data1, ViInt8* data2, ViInt8* data3)
{
	int stat = unmbkupi_read_block(this->handler, start_byte, byte_count, data1, data2, data3);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка чтения блока байт %i (%s)", stat);
}

void MBKUPIModuleDevice::readPacket(ViInt32 size, long& byte_count, ViInt8* data1, ViInt8* data2, ViInt8* data3)
{
	int stat = unmbkupi_read_packet(this->handler, size, data1, data2, data3, &byte_count);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка чтения пакета данных %i (%s)", stat);
}

void MBKUPIModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmbkupi_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка соединения с носителем %i (%s)", stat);
	reset();
}

void MBKUPIModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmbkupi_error_message (handler, err_code, tmp);
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MBKUPI_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MBKUPIModuleDevice::allocMemory(long bytes)
{
	int stat = unmbkupi_alloc(handler, bytes);
	if(stat)
		format_message("Мезонин БКУПИ: Ошибка выделения памяти носителю %i (%s)", stat);
}
