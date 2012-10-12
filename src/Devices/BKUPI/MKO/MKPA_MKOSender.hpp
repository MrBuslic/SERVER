#ifndef MKPA_MKOSender_HPP
#define MKPA_MKOSender_HPP

#include <QList>
#include <QVariant>

#include "OMNIBUSModule.h"
#include "Omni_abonent.h"
#include "OmnibusKPI.h"

class BaseSender
{
public:
	virtual ~BaseSender(){};
	virtual void send(OMNI_Abonent* abonent, unsigned short command[], const QList<QVariant>* SDN) = 0;
};

class MKPA_MKOSender : public BaseSender
{
public:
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

		SFOIModule::Instance().CBK_interupt();
	}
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

#endif