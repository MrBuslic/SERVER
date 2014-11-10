#include "application.h"
#include "Counters.hpp"

void MApplication::ApplyCounterFunction(const QVariantList& counters_names, 
	void (Counter::*func)(), bool check_names)
{
	QList<std::shared_ptr<Counter> > tmp_map = FormCountersList<Counter>(counters_names, check_names);
	//Для каждого счетчика выполняем функцию
	std::for_each(tmp_map.begin(), tmp_map.end(), std::bind(func, std::placeholders::_1));
}

void MApplication::ApplyCounterFunction(const QVariantList& counters_names, 
	void (Counter::*func)(const std::string& msg), const std::string& msg, bool check_names)
{
	QList<std::shared_ptr<Counter> > tmp_map = FormCountersList<Counter>(counters_names, check_names);
	//Для каждого счетчика выполняем функцию
	std::for_each(tmp_map.begin(), tmp_map.end(), std::bind(func, std::placeholders::_1, msg));
}

template<class T>
QList<std::shared_ptr<T> > MApplication::FormCountersList(const QVariantList& counters_names, bool check_names)
{
	QList<std::shared_ptr<T> > tmp_map;
	
	if(!counters_names.empty())
	{
		//Копирование указателей на указанные счетчики во временный список
		for(auto itr = counters_names.begin(); itr != counters_names.end(); ++itr)
		{
			if(check_names && (narabs.find(itr->toString()) == narabs.end()))
				throw std::exception(QString("Не найден счетчик %1").arg(itr->toString()).toLocal8Bit());

			auto cntr_itr = m_counters.find(itr->toString());
			if(cntr_itr == m_counters.end())
				cntr_itr = m_counters.insert(itr->toString(), std::shared_ptr<Counter>(new T()));
		
			std::shared_ptr<Counter> ptr = cntr_itr.value();
			tmp_map.append(std::dynamic_pointer_cast<typename T, Counter>(ptr));
		}
	}
	else
	{
		for(auto itr = narabs.begin(); itr != narabs.end(); ++itr)
		{
			auto cntr_itr = m_counters.find(itr->first);
			if(cntr_itr == m_counters.end())
				cntr_itr = m_counters.insert(itr->first, std::shared_ptr<Counter>(new T()));
		
			std::shared_ptr<Counter> ptr = cntr_itr.value();
			tmp_map.append(std::dynamic_pointer_cast<typename T, Counter>(ptr));
		}
	}
	return tmp_map;
}
/**
 * \brief Оператор пуска минутного счетчика наработки

 *
\param ИМЯ1 - имя счетчика 

 */
int MApplication::PUSK_NARABOTKI_impl(QVariantList IMYA1)
{
	ApplyCounterFunction(IMYA1, &Counter::start, "мин", true);
	return SUCCESS;
}
/**
 * \brief Оператор пуска счетчика

 *
\param ИМЯ - имя счетчика 
\param ЕИ - наименовании единицы счета времени 

 */
int MApplication::PUSK_impl(QString IMYA, QString EI)
{
	//Найти  счетчик
	
	QList<std::shared_ptr<Counter> > tmp_map = FormCountersList<Counter>(QVariantList() << IMYA);
	//Запустить счетчик
	tmp_map.at(0)->start(EI.toLocal8Bit().data());

	return SUCCESS;
}
/**
 * \brief Оператор пуска таймера

 *
\param ИМЯ - имя таймера 
\param T - время установки таймера 
\param ЕИ - наименовании единицы счета времени 

 */
int MApplication::PUSK_TAJMER_impl(QString IMYA, int T, QString EI)
{
	QList<std::shared_ptr<BackCounter> > tmp_map = \
		FormCountersList<BackCounter>(QVariantList() << IMYA);
	//Запустить счетчик
	tmp_map.at(0)->start(T, EI.toLocal8Bit().data());

	return SUCCESS;
}
/**
 * \brief Оператор остановки счетчика таймера

 *
\param ИМЯ1 - имя счетчика( таймера),  по умолчанию –  все глобально определенные счетчики,  имя которых начинается на СЧ_ 

 */
int MApplication::OSTANOV_impl(QVariantList IMYA1)
{
	ApplyCounterFunction(IMYA1, &Counter::stop);
	
	return SUCCESS;
}
/**
 * \brief Оператор остановки счетчика наработки

 *
\param ИМЯ1 - имя счетчика( таймера),  по умолчанию –  все глобально определенные счетчики,  имя которых начинается на СЧ_ 

 */
int MApplication::OSTANOV_NARABOTKI_impl(QVariantList IMYA1)
{
	return OSTANOV_impl(IMYA1);
}
/**
 * \brief Оператор ожидания заданного времени

 *
\param Т - время ожидания( плавающее,  точность до 0,  1) 
\param ЕД - единица измерения Т 

 */
int MApplication::OZHIDANIE_impl(double T, QString ED)
{
	Counter count;
	count.start(ED.toStdString());

	while(true)
	{
		if(count.elapsed() >= T)
			break;

		QApplication::processEvents();
		Sleep(20);
	}

	return SUCCESS;
}
/**
 * \brief Оператор обнуления счетчиков

 *
\param ИМЯ1 - имя счетчика,  по -  умолчанию -  всех счетчиков,  имя которых начинается на СЧ_ 

 */
int MApplication::OBNULENIE_SCHETCHIKA_impl(QVariantList IMYA1)
{
	ApplyCounterFunction(IMYA1, &Counter::clear);
	return SUCCESS;
}
/**
 * \brief Оператор чтения содержимого счетчика таймера

 *
\param ИМЯ_СЧ - имя счетчика таймера 
\param ИМЯ_ПЕР - имя переменной для записи содержимого счетчиков 

 */
int MApplication::CHTENIE_SCHETCHIKA_impl(QString IMYA_SCH, int& IMYA_PER)
{
	auto cntr_itr = m_counters.find(IMYA_SCH);
	if(cntr_itr == m_counters.end())
		throw std::exception(QString("Не найден счетчик %1").arg(IMYA_SCH).toLocal8Bit());

	IMYA_PER = static_cast<int>((*cntr_itr)->elapsed());
	
	return SUCCESS;
}
