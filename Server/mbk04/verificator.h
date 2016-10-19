#pragma once

#include "reader.h"

#include <QByteArray>
#include <QBitArray>
#include <cassert>

QBitArray bytesToBitArray(const QByteArray& bytes);
QByteArray bitsToBytesArray(const QBitArray& bits);
void padToChannelsCount(QBitArray& bits, qint32 nChannels, bool value);

struct OLSConfiguration_t
{
	static_assert(SignalBatch_t::DEVICE_CHANNELS % 8 == 0, 
		"Invalid number of device channels");

	static const int CHUNK_BYTES = SignalBatch_t::DEVICE_CHANNELS / 8;

	QByteArray outputMask;
	QByteArray outputValues;

	QByteArray inputMask;
	QByteArray inputValues;
};

class Verificator_t
{
	typedef QVector<OLSConfiguration_t> ConfigList_t;
	ConfigList_t config;

public:
	const ConfigList_t& getConfig() const
	{
		return config;
	}

	Verificator_t(const OutputBatch_t& b)
	{
		qint32 nChannels = b.getChannels();
		config.resize(b.getDevices());

		for (Stimul_t stimul : b.getStimuls())
		{
			QBitArray outputChannelsMask(nChannels);
			QBitArray outputChannelsValues(nChannels);
			QBitArray verificationChannelsMask(nChannels);
			QBitArray verificationChannelsValues(nChannels);

			//for (Impulse pulse : stimul)
			for (quint32 i = 0; i < stimul.size(); ++i)
			{
				Impulse pulse = stimul[i];
				switch (pulse)
				{
				case Impulse::ZSTATE:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					//verificationChannelsMask.setBit(i, false);
					//verificationChannelsValues.setBit(i, false);
					break;
				case Impulse::LOW:
					outputChannelsMask.setBit(i, true);
					//outputChannelsValues.setBit(i, false);
					verificationChannelsMask.setBit(i, true);
					//verificationChannelsValues.setBit(i, false);
					break;
				case Impulse::HIGH:
					outputChannelsMask.setBit(i, true);
					outputChannelsValues.setBit(i, true);
					verificationChannelsMask.setBit(i, true);
					verificationChannelsValues.setBit(i, true);
					break;
				case Impulse::VAL_0:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					verificationChannelsMask.setBit(i, true);
					//verificationChannelsValues.setBit(i, false);
					break;
				case Impulse::VAL_1:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					verificationChannelsMask.setBit(i, true);
					verificationChannelsValues.setBit(i, true);
					break;
				case Impulse::VAL_INGORE:
					break;
				}
			}

			padToChannelsCount(outputChannelsMask,
				SignalBatch_t::DEVICE_CHANNELS, false);
			padToChannelsCount(outputChannelsValues,
				SignalBatch_t::DEVICE_CHANNELS, false);
			padToChannelsCount(verificationChannelsMask,
				SignalBatch_t::DEVICE_CHANNELS, false);
			padToChannelsCount(verificationChannelsValues,
				SignalBatch_t::DEVICE_CHANNELS, false);

			QByteArray outputMask   = bitsToBytesArray(outputChannelsMask);
			QByteArray outputValues = bitsToBytesArray(outputChannelsValues);
			QByteArray inputMask    = bitsToBytesArray(verificationChannelsMask);
			QByteArray inputValues  = bitsToBytesArray(verificationChannelsValues);

			assert(outputMask.size() == b.getDevices() * OLSConfiguration_t::CHUNK_BYTES);
			for (int nDevice = 0; nDevice < b.getDevices(); ++nDevice)
			{
				auto it = outputMask.begin();
				std::advance(it, nDevice * OLSConfiguration_t::CHUNK_BYTES);
				std::copy_n(it, OLSConfiguration_t::CHUNK_BYTES,
					std::back_inserter(config[nDevice].outputMask));

				it = outputValues.begin();
				std::advance(it, nDevice * OLSConfiguration_t::CHUNK_BYTES);
				std::copy_n(it, OLSConfiguration_t::CHUNK_BYTES,
					std::back_inserter(config[nDevice].outputValues));

				it = inputMask.begin();
				std::advance(it, nDevice * OLSConfiguration_t::CHUNK_BYTES);
				std::copy_n(it, OLSConfiguration_t::CHUNK_BYTES,
					std::back_inserter(config[nDevice].inputMask));

				it = inputValues.begin();
				std::advance(it, nDevice * OLSConfiguration_t::CHUNK_BYTES);
				std::copy_n(it, OLSConfiguration_t::CHUNK_BYTES,
					std::back_inserter(config[nDevice].inputValues));
			}
		}
		//for (int i = 0; i < input.size(); ++i)
		//{
		//	QChar chr = input[i];



		//	stimul.push_back(pulse);
	}
};