#include "MSModule.h"
#include "MBASEModule.h"
#include <QTextCodec>
#include <QApplication>
#include <QMessageBox>
#include <QtCore/QCoreApplication>

int main(int argc, char **argv)
{
	try
	{
		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
		QApplication app(argc, argv);
		SRMinit::Instance();
		QMessageBox::warning(0,"sfdasd", "sadasd");
		MSModule& ms_handler =  SMSModule::Instance();
		(*ms_handler)->queryTime();
		Sleep(100);
		(*ms_handler)->queryTime();
		Sleep(1000);
		(*ms_handler)->queryTime();
	}
	catch(std::exception& err)
	{
		SErrorLog::Instance().writeln(err.what());
	}
}


void RMinit::fill_map()
{
	dev_map.clear();
	ViStatus stat;
	unsigned long dev_count;
	ViChar first_dev[50];
	//сеанс связи с менеджером ресурсов
	ViSession man_handler;
	//список устройств, получаемый от менеджера
	ViFindList dev_list;

	stat = viOpenDefaultRM(&man_handler);
	if(stat)
		throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с менеджером ресурсов", stat);
		
	//получение списка устройств
	stat = viFindRsrc(man_handler, "?*INSTR", &dev_list, &dev_count, first_dev);
	if(stat)
		throw VISA_Err("Ошибка VISA: ошибка при получении списка устройств", stat);

	for (unsigned long i=1;i<dev_count;i++)
	{
		ViChar dev_name[50];
		stat = viFindNext(dev_list, dev_name);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при поиске очередного устройства", stat);

		int stat;
		int intf_type;
		int device_slot;
		int device_model;

		ViSession dev_handler;
		stat = viOpen(man_handler, dev_name, 0, 0, &dev_handler);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с устройством", stat);
			
		stat = viGetAttribute (dev_handler, VI_ATTR_INTF_TYPE, &intf_type);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при получении типа интерфейса", stat);
		if ((intf_type&0xFF) == VI_INTF_VXI)
		{
			stat = viGetAttribute(dev_handler, VI_ATTR_MODEL_CODE, &device_model); //0x3FFF00DF
			if(stat)//Утечка dev_handler???
				throw VISA_Err("Ошибка VISA: ошибка при получении номера модели", stat);
			stat = viGetAttribute(dev_handler, VI_ATTR_SLOT, &device_slot);//0x3FFF00E8
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при получении номера слота", stat);
		}
		else
		{
			device_model = UNMBASE_MODEL_CODE;
			device_slot = NOT_VXI_SLOT;
		}

		stat = viClose(dev_handler);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при получении номера модели", stat);
		//добавление адреса устройства в вектор с соответствующим ключом - кодом модели устройства
		dev_map[device_model&0x0FFF].push_back(std::make_pair(dev_name, (device_slot&0xFFF)));
	}
	viClose(dev_list);
	viClose(man_handler);
}
