#include "VVKModule.h"
#include "IS4Module.h"
#include "MBASEModule.h"
#include <QTextCodec>
#include <QApplication>
#include <QMessageBox>
#include <QtCore/QCoreApplication>

enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR,
};

int check_arr(QList<int> arr)
{
	int slovo=0;
	VVKModule& vvk_handler = SVVKModule::Instance();
	IS4Module& is4_handler = SIS4Module::Instance();
	int tmp_size = arr.count();
	for (int i = 0; i< tmp_size; i++)
	{
		(*vvk_handler)->switch_chan_on(EI, arr.at(i));
		SErrorLog::Instance().writeln(QString("%1 %2").arg(arr.at(i)).arg((*is4_handler)->get_value()));
		//if ((*is4_handler)->get_value() <= 500)
		//	slovo += 1 << (tmp_size - 1 - i);
		(*vvk_handler)->switch_chan_off(arr.at(i));
	}
	return slovo;
}
void toProtocol(QString msg)
{
	SErrorLog::Instance().writeln(msg);
}
int main(int argc, char **argv)
{
	try
	{
		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
		QApplication app(argc, argv);
		QMessageBox::warning(0,"КРАБ-ОТЛАДЧИК!","\\/(___.___)\\/\nВИД СЗАДИ"); 
		SRMinit::Instance();


		//был бы физический смысл - сделал бы enum. а так....
		static QList<int> first_arr = QList<int>() << 18 << 19 << 20 << 21 << 22 << 23 << 24;
		static QList<int> second_arr = QList<int>() << 61 << 63 << 62 << 64 << 66 << 60 << 68 << 69 << 65 << 67 << 59 << 9;
		static QMap<int, QString> msg_map;
		msg_map.insert(0, "ЕК51, РХ125");
		msg_map.insert(1, "ЕК42, РХ7");
		msg_map.insert(2, "ЕК43, РХ5");
		msg_map.insert(3, "ЕК67, РХ101");
		msg_map.insert(4, "ЕК66, РХ128");
		msg_map.insert(5, "ЕК44, РХ120");
		msg_map.insert(6, "27В комм, РХ102");
		msg_map.insert(7, "ЕК47, РХ126");
		msg_map.insert(8, "ЕК48, РХ127");
		msg_map.insert(9, "ЕК54, РХ6");
		msg_map.insert(10, "ЕК46, РХ124");
		msg_map.insert(11, "27В некомм, РХ102");
		
		VVKModule& vvk_handler = SVVKModule::Instance();
		IS4Module& is4_handler = SIS4Module::Instance();

		int ETALON1 = 0;
		int ETALON2 = 0;

		(*vvk_handler)->switch_all_chan_off();
		(*is4_handler)->prepare_for_r();
		(*vvk_handler)->config_r();
		(*vvk_handler)->switch_chan_on(SUM, 1);
		if (int tmp = check_arr(first_arr) != ETALON1)
		{
			toProtocol(QString("СЛОВО1 не равно ЭТАЛОН1: %1 %2").arg(tmp).arg(ETALON1));
			for (int i = 0; i< 16; i++)
				if ((tmp & (2 << i)) != (ETALON1 & (2 << i)))
					toProtocol(QString("Разряд %1 разъем %2").arg(i).arg(msg_map.value(i, "не используется")));
			return LOGIC_ERROR;
		}
		(*vvk_handler)->switch_chan_off(1);


		//(*vvk_handler)->switch_chan_on(SUM, 10);
		//if (int tmp = check_arr(second_arr) != ETALON2)
		//{
		//	toProtocol(QString("СЛОВО2 не равно ЭТАЛОН2: %1 %2").arg(tmp).arg(ETALON2));
		//	for (int i = 0; i< 16; i++)
		//		if ((tmp & (2 << i)) != (ETALON2 & (2 << i)))
		//			toProtocol(QString("Разряд %1 разъем %2").arg(i).arg(msg_map.value(i, "не используется")));
		//	return LOGIC_ERROR;
		//}
		//(*vvk_handler)->switch_chan_off(10);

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
