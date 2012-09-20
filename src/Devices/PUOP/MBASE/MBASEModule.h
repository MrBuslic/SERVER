#pragma once
#include "hwmodule.h"

#pragma warning (push, 0) 
#include <unmbase.h>
#pragma warning (pop) 

class MBASE_Err : public std::exception
{
public:
	MBASE_Err(const char* msg, int err_code = -1) : std::exception(msg), code(err_code){}
	int code;
};

class MBASEModuleDevice : public HWDevice
{
public:
	MBASEModuleDevice(ViRsrc _addr) : HWDevice(), addr(_addr)
	{
		mezonines.clear();
		init();
		for (ViInt16 i = 1; i<= MAX_MEZONINS; i++)
		{
			ViInt16 model_type;
			ViInt16 present;
			int stat = unmbase_m_type_q (handler, i, &present, &model_type);
			if (!stat&&present)
				mezonines[model_type&0x0FFF].push_back(i);
		}
	}
	~MBASEModuleDevice()
	{
		deinit();
	}
	void init()
	{
		int err = unmbase_init(addr, 1, 1, &handler);
		if(err&_VI_ERROR)
			throw MBASE_Err(QString("модуль Носитель Мезонинов: инициализация завершилась с ошибкой %1").arg(err, 10, 16).toLocal8Bit(), err);
	}
	void deinit()
	{
		for (int i =0; i<mez_pointers.count(); i++)
			mez_pointers.at(i)->deinit();
		unmbase_close(handler);
	}	
	ViSession get_handle() const
	{
		return handler;
	}
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
	ViRsrc addr;
	void init_mez()
	{
		init();
		for (int i =0; i<mez_pointers.count(); i++)
		{
			mez_pointers.at(i)->init();
			mez_pointers.at(i)->set_host(handler, addr);
		}
	}
	QMap<int, QList<int> > mezonines;
	QList<boost::shared_ptr<HWMezonine> > mez_pointers;
private:
	friend class MBASEModule;
	static const ViInt16 MAX_MEZONINS = 8;
};

class MBASEModule : public Dereferencer<MBASEModuleDevice>
{
private:
	MBASEModule()
	{
		RenewDevices();
	}
	friend struct Loki::CreateUsingNew<MBASEModule>;

private:
	static const int max_buf_size = 256;

public:
	bool selfTest(const QString& device);
	void RenewDevices()
	{
		SearchDevices<MBASEModuleDevice>("НМ", UNMBASE_MODEL_CODE);
		SearchDevices<MBASEModuleDevice>("НМУ", UNMBASEU_MODEL_CODE);
	}
	static QString getNamePrefix()
	{
		return "НМ";
	}
	template <class A, class B>
	void SearchMezonines(A& module)
	{
		int n_dev = 0;
		QStringList names_list = queryModules();
		for (int i =0; i<names_list.count(); i++)//по всем найденным носителям
		{
			switchDevice(names_list[i]);
			//поиск мезонинов с соотвествующим кодом модели
			for (QList<int>::Iterator itr = (**this)->mezonines[module.getModelCode()].begin(); itr!= (**this)->mezonines[module.getModelCode()].end(); itr++)
			{
				n_dev++;
				if (!(*module)->connected_to_host)
				{
					(**this)->mez_pointers.push_back(boost::shared_dynamic_cast<HWMezonine, B>(module.AddDevice<B>(QString("%1 слот %3 носитель %2").arg(module.getNamePrefix()).arg(names_list[i]).arg(*itr), (**this)->addr)));
					(*module)->set_slot(*itr);
					(*module)->set_host((**this)->get_handle(), names_list[i]);
					(*module)->connected_to_host = true;
				}
			}
		}

		//if (!n_dev)
		//	throw std::exception(QString("Не найдены устройства модуля %1").arg(module.getNamePrefix()).toLocal8Bit());

	}
};


SINGLETON_DEF(MBASEModule);