#pragma once
#include "hwmodule.h"

#pragma warning (push, 0) 
#include <unmbase.h>
#pragma warning (pop) 

/*!
 * \brief
 * Класс исключений, генерируемых носителем мезонинов
 * 
 */
class MBASE_Err : public std::exception
{
public:
	/*!
	 * \brief
	 * Конструктор исключения
	 * 
	 * \param msg
	 * Описание возникшей ошибки
	 * 
	 * \param err_code
	 * Код ошибки, возвращённый драйвером
	 * 
	 */
	MBASE_Err(const char* msg, int err_code = -1) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/*!
 * \brief
 * Класс носителя мезонинов
 * 
 * Обеспечивает поиск мезонинов и их инициализацию
 * 
 */
class MBASEModuleDevice : public HWDevice
{
	typedef QMap<QString, boost::shared_ptr<HWMezonine> > MEZONINE_POINTERS;
public:
	/*!
	 * \brief
	 * Конструктор носителя
	 * 
	 * \param _addr - адрес инициализируемого носителя
	 * 
	 * Выполнят поиск и опрос типа дочерних мезонинов.
	 */
	MBASEModuleDevice(ViRsrc _addr) : HWDevice(_addr)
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
	///Деструктор класса MBASEModuleDevice
	~MBASEModuleDevice()
	{
		deinit();
	}
	/*!
	 * \brief
	 * Инициализация носителя
	 * 
	 * \throws MBASE_Err
	 * Создаётся при ошибке инициализации
	 * 
	 */
	void init()
	{
		int err = unmbase_init(get_rsrc_addr(), 1, 1, &handler);
		if(err&_VI_ERROR)
			throw MBASE_Err(QString("модуль Носитель Мезонинов: инициализация завершилась с ошибкой %1").arg(err, 10, 16).toLocal8Bit(), err);
	}
	/*!
	 * \brief
	 * Деинициализация мезонинов
	 * 
	 */
	void deinit()
	{
		for (MEZONINE_POINTERS::iterator itr = mez_pointers.begin(); itr != mez_pointers.end(); itr++)
			itr->get()->deinit();
		unmbase_close(handler);
	}	
	/**
	*	\brief Получение сеанса связи с носителем
	*	\return Сеанс связи с носителем
	*/
	ViSession get_handle() const
	{
		return handler;
	}
	/*!
	 * \brief
	 * Инициализация мезонинов
	 * 
	 */
	void init_mez()
	{
		init();
		for (MEZONINE_POINTERS::iterator itr = mez_pointers.begin(); itr != mez_pointers.end(); itr++)
		{
			itr->get()->init();
			itr->get()->set_host(handler, get_rsrc_addr());
		}
	}
	///Список мезонинов в носителе
	QMap<int, QList<int> > mezonines;
	///Список сеансов связи с мезонинами в носителе
	MEZONINE_POINTERS mez_pointers;
private:
	friend class MBASEModule;
	///Максимальное число мезонинов в носителе
	static const ViInt16 MAX_MEZONINS = 8;
};

/*!
 * \brief
 * Класс устройств-носителей мезонинов
 * 
 */
class MBASEModule : public Dereferencer<MBASEModuleDevice>
{
private:
	///Конструктор класса MBASEModule
	MBASEModule()
	{
		RenewDevices();
	}
	friend struct Loki::CreateUsingNew<MBASEModule>;

private:
	static const int max_buf_size = 256;

public:
	bool selfTest(const QString& device);
	/*!
	 * \brief
	 * Обновление списка носителей
	 * 
	 * Выполняет поиск и инициализацию доступных носителей мезонинов.
	 * 
	 */
	void RenewDevices()
	{
		SearchDevices<MBASEModuleDevice>("НМ", UNMBASE_MODEL_CODE);
		SearchDevices<MBASEModuleDevice>("НМУ", UNMBASEU_MODEL_CODE);
	}
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "НМ";
	}
	/*!
	 *	\brief Поиск и инициализация мезонинов.
	 *	\param module - модуль, для которого производится поиск мезонинов
	 */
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
				QString tmp_name = QString("%1 слот %3 носитель %2").arg(module.getNamePrefix()).arg(names_list[i]).arg(*itr);
				(**this)->mez_pointers[tmp_name] = boost::shared_dynamic_cast<HWMezonine, B>(module.AddDevice<B>(tmp_name, (**this)->get_rsrc_addr()));
				if (!(*module)->connected_to_host)
				{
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