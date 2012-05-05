#include "MN8Module.h"
#include "MN3Module.h"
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
		MN3Module& mn3_handler =  SMN3Module::Instance();
		SErrorLog::Instance().writeln("first");
		(*mn3_handler)->start_measuring();
		for(int i =0; i< 12; i++)
		{
			if( (*mn3_handler)->get_received_flag() ||  (*mn3_handler)->get_time_ended())
			{

				SErrorLog::Instance().writeln("flag");
				break;
			}
			Sleep(100);
			QApplication::processEvents();
		}
		(*mn3_handler)->stop_measuring();	
		SErrorLog::Instance().writeln("stop");

		QVariantList currents;
		(*mn3_handler)->get_currents(currents);
		SErrorLog::Instance().writeln(QString("%1 %2 %3").arg(currents.at(0).toDouble()).arg(currents.at(1).toDouble()).arg(currents.at(2).toDouble()));

		SErrorLog::Instance().writeln("second");
		(*mn3_handler)->start_measuring();
		for(int i =0; i< 12; i++)
		{
			if( (*mn3_handler)->get_received_flag() ||  (*mn3_handler)->get_time_ended())
			{

				SErrorLog::Instance().writeln("flag");
				break;
			}
			Sleep(100);
			QApplication::processEvents();
		}
		(*mn3_handler)->stop_measuring();	
		SErrorLog::Instance().writeln("stop");

		(*mn3_handler)->get_currents(currents);
		SErrorLog::Instance().writeln(QString("%1 %2 %3").arg(currents.at(0).toDouble()).arg(currents.at(1).toDouble()).arg(currents.at(2).toDouble()));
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
