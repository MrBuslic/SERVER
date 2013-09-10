#ifndef MKPA_MKOSender_HPP
#define MKPA_MKOSender_HPP

#pragma warning (push, 0) 
#include <QList>
#include <QVariant>
#pragma warning (pop)

#include "OMNIBUSModule.h"
#include "Omni_abonent.h"
#include "OmnibusKPI.h"
#include "OmnibusPUPS733.h"

#include "FOIModule.h"

/**
 * \class BaseSender
 * \brief Базовый интерфейс объектов передачи данных по МКО
 */
class BaseSender
{
public:
	virtual ~BaseSender(){};
	/**
	 * \brief Передача данных по МКО
	 * \param abonent - объект с помощью которого осуществляется взаимодействие по МКО
	 * \param command - командные слова
	 * \param SDN - слова данных
	 */
	virtual void send(OMNI_Abonent* abonent, unsigned short command[], const QList<QVariant>* SDN) = 0;
};
/**
 * \brief Класс объектов передачи данных, при взаимодействии с ТТПО ЦБК для БКУПИ
 */
class MKPA_MKOSender : public BaseSender
{
public:
	/**
	 * \brief Инициализация объекта передачи данных, при взаимодействии с ТТПО ЦБК для БКУПИ
	 * \param _foi_handler - формирователь прерываний для ЦБК
	 */
	explicit MKPA_MKOSender(FOI_Interface* _foi_handler) : BaseSender(), foi_handler(_foi_handler){}
	/**
	 * \brief Передача данных по МКО
	 * \param abonent - объект с помощью которого осуществляется взаимодействие по МКО
	 * \param command - командные слова
	 * \param SDN - слова данных
	 */
	void send(OMNI_Abonent* abonent, unsigned short command[], const QList<QVariant>* SDN) override
	{
		if(SDN != nullptr)
		{
			//todo проверка на превышение количества подадресов
			boost::scoped_array<unsigned short> words_to_sendb(new unsigned short[SDN->size()]);
			for (int i=0; i < SDN->size();i++)
				words_to_sendb[i] = (*SDN)[i].toInt();

			if (!SDN->isEmpty())
				command[7] = CalcCrc16(words_to_sendb.get(), 2*SDN->size());

			int size = 0;
			const int MAX_WORDS = 32;
			int numFullSAddrs = (SDN->size())/MAX_WORDS;

			if(SDN->size() >= MAX_WORDS)
			{
				abonent->send_datablock_async(OMNIBUSModule::COMMAND_PARAMS, 
					numFullSAddrs * MAX_WORDS, 
					words_to_sendb.get());

				size = SDN->size() % MAX_WORDS;
			}
			else
				size = SDN->size();

			if (size != 0)
				abonent->send_data_async(OMNIBUSModule::COMMAND_PARAMS + numFullSAddrs, 
					size, 
					words_to_sendb.get() + numFullSAddrs*MAX_WORDS); //подготовка
		}

		command[6] = CalcCrc16(command, 6*sizeof(command[0]));

		abonent->send_data_async(OMNIBUSModule::COMMAND_OUT,8, command); //подготовка

		assert(foi_handler != NULL);
		foi_handler->CBK_interupt();
	}
private:
	///формирователь прерываний для ЦБК
	FOI_Interface* foi_handler;
};

/**
 * \brief Базовый интерфейс объектов записи полученных по МКО данных
  */
class BaseSaver
{
public:
	/**
	 * \brief Запись принятого массива данных
	 * \param data - принятый массив данных
	 */
	virtual void SetMKOBuf(const QVariantList& data) = 0;
	/**
	 * \brief Запись принятого ПУПС
	 * \param принятый ПУПС
	 */
	virtual void setPUPS(int pups){};
	/**
	 * \brief Выставить признак наличия ПУПС
	 */
	virtual void setSCHBKFlag(){};
};

/**
 * \brief Класс объектов записи данных принятых от ТТПО ЦБК для БКУПИ
 */
class MKPA_MKOReader : public BaseSaver
{
public:
	/**
	 * \brief Инициализация объекта записи данных принятых от ТТПО ЦБК для БКУПИ
	 * \param appl - пункт назначения принятых данных
	 */
	MKPA_MKOReader(OMNIBUSModule* appl) : m_app(appl){}
	/**
	 * \brief Запись принятого массива данных
	 * \param data - принятый массив данных
	 */
	void SetMKOBuf(const QVariantList& data) override
	{
		(**m_app)->val = data;
	}
private:
	///пункт назначения принятых данных
	OMNIBUSModule* m_app;
};
/**
 *\brief Класс объектов записи ПУПС принятых от ТТПО ЦБК для БКУПИ от 14Р732
 */
class KPI_MKOReader : public BaseSaver
{
public:
	/**
	 * \brief Инициализация объекта записи ПУПС принятых от ТТПО ЦБК для БКУПИ от 14Р732
	 * \param appl - пункт назначения принятых данных
	 */
	KPI_MKOReader(OmnibusKPI* kpi) : m_kpi(kpi){}

	/**
	 * \brief Запись принятого массива данных
	 * \param data - принятый массив данных
	 */
	void SetMKOBuf(const QVariantList& data) override
	{
		if(!data.empty())
			m_kpi->setKPI(data);
	}
	/**
	 * \brief Запись принятого ПУПС
	 * \param принятый ПУПС
	 */
	void setPUPS(int pups) override
	{
		m_kpi->setPUPS(pups);
	}
	/**
	 * \brief Выставить признак наличия ПУПС от 14Р732
	 */
	void setSCHBKFlag() override
	{
		m_kpi->setSCHBKFlag();
	}
private:
	///пункт назначения принятых данных
	OmnibusKPI* m_kpi;
};
/**
 *\brief Класс объектов записи ПУПС принятых от ТТПО ЦБК для БКУПИ от 14Р733
 */
class PUPS_MKOReader : public BaseSaver
{
public:
	/**
	 * \brief Инициализация объекта записи ПУПС принятых от ТТПО ЦБК для БКУПИ от 14Р733
	 * \param appl - пункт назначения принятых данных
	 */
	PUPS_MKOReader(OmnibusPUPS733* kpi) : m_kpi(kpi){}
	/**
	 * \brief Запись принятого массива данных
	 * \param data - принятый массив данных
	 */
	void SetMKOBuf(const QVariantList& data) override
	{
		///todo вывод в лог
	}
	/**
	 * \brief Запись принятого ПУПС
	 * \param принятый ПУПС
	 */
	void setPUPS(int pups) override
	{
		m_kpi->setPUPS(pups);
	}

private:
	///пункт назначения принятых данных
	OmnibusPUPS733* m_kpi;
};

#endif