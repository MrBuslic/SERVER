#include "HWModule.h"
#include "Settings.h"

#pragma warning (push, 0) 
#include <unmbase.h>
#pragma warning (pop)

void RMinit::fill_map()
{
#ifdef MKPD_SERVER
	SettingsManager m_config("Cometa", "СПО РМ АТА МКПД");
#else
	SettingsManager m_config("Cometa", "СПО МКПА для БКУПИ");
#endif
	QString ps_addr = m_config.GetString("ps_addr", "192.168.0.205");
	QString ag_addr = m_config.GetString("ag_addr", "192.168.0.105");
	QString gen_addr = m_config.GetString("IP_gen", "192.168.1.224");
	dev_map.clear();
	ViStatus stat;
	unsigned long dev_count;
	ViChar dev_name[50];
	//сеанс связи с менеджером ресурсов
	ViSession man_handler;
	//список устройств, получаемый от менеджера
	ViFindList dev_list;

	SRPCSignalClass::Instance().toLog("app_name " + QCoreApplication::applicationName());

	stat = viOpenDefaultRM(&man_handler);
	if(stat)
		throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с менеджером ресурсов", stat);
		
	//получение списка устройств
	stat = viFindRsrc(man_handler, "?*INSTR{(VI_ATTR_VXI_LA > 0)}", &dev_list, &dev_count, dev_name);
	if(stat)
		throw VISA_Err("Ошибка VISA: ошибка при получении списка устройств", stat);

	for (unsigned long i=0;i<dev_count;i++)
	{
		if (i!=0)
		{
			stat = viFindNext(dev_list, dev_name);
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при поиске очередного устройства", stat);
		}
		/*if (strstr(dev_name, ".105") || strstr(dev_name, ".205"))
			continue;*/
		int stat;
		int intf_type;
		int device_slot;
		int device_model;
		qDebug() << dev_name;
		SErrorLog::Instance().writeln(QString("%1").arg(dev_name));
		ViSession dev_handler;
		stat = viOpen(man_handler, dev_name, 0, 0, &dev_handler);
		if(stat)
		{
			SErrorLog::Instance().writeln(QString("Ошибка VISA: ошибка при установлении соединения с устройством %1").arg(dev_name));
			continue;
		}	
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
		if ((intf_type&0xFF) == VI_INTF_TCPIP)
		{
			ViChar string_buf[256];
			stat = viQueryf(dev_handler, "*IDN?\r\n", "%t", string_buf);
			if (strstr(string_buf, "INFORMTEST,UNMBASE"))
			{
				device_model = UNMBASE_MODEL_CODE;
				device_slot = NOT_VXI_SLOT;
			}
			else
			{
				viClose(dev_handler);
				continue;
			}
		}

		if ((intf_type&0xFF) == VI_INTF_USB)
		{
			const int NRPZ_MODEL_CODE = 0x0016;

#ifdef YOTA
				device_model = UNMBASE_MODEL_CODE;
				device_slot = NOT_VXI_SLOT;
#else
				device_model = NRPZ_MODEL_CODE;
				device_slot = NOT_VXI_SLOT;
#endif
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
