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

//class OmnibusPUPS733;

#include "FOIModule.h"

class BaseSender
{
public:
	virtual ~BaseSender(){};
	virtual void send(OMNI_Abonent* abonent, unsigned short command[], const QList<QVariant>* SDN) = 0;
};

class MKPA_MKOSender : public BaseSender
{
public:
	explicit MKPA_MKOSender(FOI_Interface* _foi_handler) : BaseSender(), foi_handler(_foi_handler){}
	void send(OMNI_Abonent* abonent, unsigned short command[], const QList<QVariant>* SDN) override
	{
		if(SDN)
		{
			boost::scoped_array<unsigned short> words_to_sendb(new unsigned short[SDN->size()]);
			for (int i=0; i < SDN->size();i++)
				words_to_sendb[i] = (*SDN)[i].toInt();

			if (!SDN->isEmpty())
				command[7] = CalcCrc16(words_to_sendb.get(), 2*SDN->size());

			abonent->send_data_async(OMNIBUSModule::COMMAND_PARAMS, SDN->size(), words_to_sendb.get()); //подготовка
		}

		command[6] = CalcCrc16(command, 6*sizeof(command[0]));

		abonent->send_data_async(OMNIBUSModule::COMMAND_OUT,8, command); //подготовка

		assert(foi_handler != NULL);
		foi_handler->CBK_interupt();
	}
private:
	FOI_Interface* foi_handler;
};

class BaseSaver
{
public:
	virtual void SetMKOBuf(const QVariantList& data) = 0;
	virtual void setPUPS(int pups){};
	virtual void setSCHBKFlag(){};
};

class MKPA_MKOReader : public BaseSaver
{
public:
	MKPA_MKOReader(OMNIBUSModule* appl) : m_app(appl){}
	void SetMKOBuf(const QVariantList& data) override
	{
		(**m_app)->val = data;
	}
private:
	OMNIBUSModule* m_app;
};

class KPI_MKOReader : public BaseSaver
{
public:
	KPI_MKOReader(OmnibusKPI* kpi) : m_kpi(kpi){}

	void SetMKOBuf(const QVariantList& data) override
	{
		if(!data.empty())
			m_kpi->setKPI(data);
	}

	void setPUPS(int pups) override
	{
		m_kpi->setPUPS(pups);
	}

	void setSCHBKFlag() override
	{
		m_kpi->setSCHBKFlag();
	}
private:
	OmnibusKPI* m_kpi;
};

class PUPS_MKOReader : public BaseSaver
{
public:
	PUPS_MKOReader(OmnibusPUPS733* kpi) : m_kpi(kpi){}

	void SetMKOBuf(const QVariantList& data) override
	{
		///tofo вывод в лог
	}

	void setPUPS(int pups) override
	{
		m_kpi->setPUPS(pups);
	}

private:
	OmnibusPUPS733* m_kpi;
};

#endif