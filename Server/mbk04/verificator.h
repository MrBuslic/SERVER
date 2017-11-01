#pragma once

#include "reader.h"

#include <QByteArray>
#include <QBitArray>
#include <QFileInfo>
#include <QDataStream>
#include <QPair>
#include <cassert>

QBitArray bytesToBitArray(const QByteArray& bytes);
QByteArray bitsToBytesArray(const QBitArray& bits);
void padToChannelsCount(QBitArray& bits, qint32 nChannels, bool value);

struct OLSConfiguration_t
{
	static const int CACHE_MAGIC = 0xCAFE2806;

	typedef QVector<qint32> Mismatches_t;

	static_assert(SignalBatch_t::DEVICE_CHANNELS % 8 == 0, 
		"Invalid number of device channels");

	static const int CHUNK_BYTES = SignalBatch_t::DEVICE_CHANNELS / 8;

	QByteArray outputMask;
	QByteArray outputValues;

	QByteArray inputMask;
	QByteArray referenceInputValues;

	Mismatches_t compareResults(QByteArray& olsData)
	{
		Mismatches_t errors;

		if (olsData.count() != inputMask.count())
			throw std::exception("Размер полученного массива не совпадает с эталонным");

		QByteArray maskedInputValues(inputMask.count(), 0);

		for (int idx = 0; idx < olsData.count(); ++idx)
		{
			maskedInputValues[idx] = olsData[idx] & inputMask[idx];
		}


		QBitArray referenceInputBitValues = bytesToBitArray(referenceInputValues);
		QBitArray inputBitValues = bytesToBitArray(maskedInputValues);

		assert(referenceInputBitValues.count() == inputBitValues.count());

		QBitArray mismatchedBits = referenceInputBitValues ^ inputBitValues;
		
		for (qint32 bitIdx = 0; bitIdx < mismatchedBits.count(); ++bitIdx)
		{
			if (mismatchedBits.testBit(bitIdx))
				errors.append(bitIdx);
		}

		return errors;
	};
};
QDataStream& operator<<(QDataStream& s, const OLSConfiguration_t& v);
QDataStream& operator>>(QDataStream& s, OLSConfiguration_t& v);

class Verificator_t
{
	typedef QVector<OLSConfiguration_t> ConfigList_t;
	ConfigList_t config;
	const OutputBatch_t* pOutBatch;

public:
	const ConfigList_t& getConfig() const
	{
		return config;
	}

	BatchResult_t check(QList<QByteArray>& olsBatches)
	{
		typedef QPair<qint32, qint32> PulsePosition_t; // signal batch + line idx

		if (olsBatches.length() != config.length())
			throw std::exception("Количество блоков данных не совпадает с количеством ОЛС");

		QList<PulsePosition_t> mismatches;

		for (int deviceIdx = 0; deviceIdx < olsBatches.length(); ++deviceIdx)
		{
			auto errors = config[deviceIdx].compareResults(olsBatches[deviceIdx]);
			for (qint32 failedBitNumber : errors)
			{
				qint32 nBatch = failedBitNumber / SignalBatch_t::DEVICE_CHANNELS;
				qint32 nSample = deviceIdx * SignalBatch_t::DEVICE_CHANNELS + 
					failedBitNumber % SignalBatch_t::DEVICE_CHANNELS;

				mismatches.append(PulsePosition_t(nBatch, nSample));
			}
		}

		BatchResult_t result(*pOutBatch);
		result.setResult(mismatches.empty());

		for (PulsePosition_t mismatch : mismatches)
		{
			result.setStimulBit(mismatch.first, mismatch.second,
				pOutBatch->getStimulBit(mismatch.first, mismatch.second));
		}

		return result;
	}

	Verificator_t(const OutputBatch_t* b, const QString& cachesrc) : pOutBatch(b)
	{
#ifndef MBK04_NOCACHE
		QFileInfo srcInfo(cachesrc);
		qint64 cacheStamp, modStamp = srcInfo.lastModified().toMSecsSinceEpoch();
		//qint64 cacheStamp = 0, modStamp = 0;

		QFile cache(cachesrc + ".olscache");
		if (cache.exists())
		{
			if (cache.open(QIODevice::ReadOnly))
			{
				QDataStream in(&cache);
				in >> cacheStamp;
				if (cacheStamp == modStamp)
				{
					in >> this->config;
					cache.close();
					return;
				}
				cache.close();
			}
		}
#endif
		prepareConfig();
#ifndef MBK04_NOCACHE
		if (cache.open(QIODevice::WriteOnly | QIODevice::Truncate))
		{
			QDataStream out(&cache);
			out << modStamp;
			out << this->config;
			cache.close();
		}
#endif
	}

	void prepareConfig()
	{
		qint32 nChannels = pOutBatch->getChannels();
		config.resize(pOutBatch->getDevices());

		QBitArray outputChannelsMask(nChannels);
		QBitArray outputChannelsValues(nChannels);
		QBitArray verificationChannelsMask(nChannels);
		QBitArray verificationChannelsValues(nChannels);
		//padToChannelsCount(outputChannelsMask,
		//	SignalBatch_t::DEVICE_CHANNELS, false);
		//padToChannelsCount(outputChannelsValues,
		//	SignalBatch_t::DEVICE_CHANNELS, false);
		//padToChannelsCount(verificationChannelsMask,
		//	SignalBatch_t::DEVICE_CHANNELS, false);
		//padToChannelsCount(verificationChannelsValues,
		//	SignalBatch_t::DEVICE_CHANNELS, false);
		qint32 nBits = ((nChannels + SignalBatch_t::DEVICE_CHANNELS - 1) / SignalBatch_t::DEVICE_CHANNELS) * SignalBatch_t::DEVICE_CHANNELS; // rounding up
		for (const Stimul_t& stimul : pOutBatch->getStimuls())
		{
			outputChannelsMask.fill(false, nBits);
			outputChannelsValues.fill(false, nBits);
			verificationChannelsMask.fill(false, nBits);
			verificationChannelsValues.fill(false, nBits);

			for (qint32 i = 0; i < stimul.size(); ++i)
			{
				const Impulse& pulse = stimul.at(i);
				switch (pulse)
				{
				case Impulse::ZSTATE:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					//verificationChannelsMask.setBit(i, false);
					//verificationChannelsValues.setBit(i, false);
					break;
				case Impulse::LOW:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					verificationChannelsMask.setBit(i, true);
					//verificationChannelsValues.setBit(i, false);
					break;
				case Impulse::HIGH:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					verificationChannelsMask.setBit(i, true);
					verificationChannelsValues.setBit(i, true);
					break;
				case Impulse::VAL_0:
					outputChannelsMask.setBit(i, true);
					//outputChannelsValues.setBit(i, false);
					verificationChannelsMask.setBit(i, true);
					//verificationChannelsValues.setBit(i, false);
					break;
				case Impulse::VAL_1:
					outputChannelsMask.setBit(i, true);
					outputChannelsValues.setBit(i, true);
					verificationChannelsMask.setBit(i, true);
					verificationChannelsValues.setBit(i, true);
					break;
				case Impulse::VAL_INGORE:
					//outputChannelsMask.setBit(i, false);
					//outputChannelsValues.setBit(i, false);
					//verificationChannelsMask.setBit(i, false);
					//verificationChannelsValues.setBit(i, false);
					break;
				}
			}

			QByteArray outputMask(outputChannelsMask.data_ptr()->data() + 1, outputChannelsMask.data_ptr()->size - 1);
			QByteArray outputValues(outputChannelsValues.data_ptr()->data() + 1, outputChannelsValues.data_ptr()->size - 1);
			QByteArray inputMask(verificationChannelsMask.data_ptr()->data() + 1, verificationChannelsMask.data_ptr()->size - 1);
			QByteArray referenceInputValues(verificationChannelsValues.data_ptr()->data() + 1, verificationChannelsValues.data_ptr()->size - 1);

			//QByteArray outputMask2 = bitsToBytesArray(outputChannelsMask);
			//QByteArray outputValues2 = bitsToBytesArray(outputChannelsValues);
			//QByteArray inputMask2 = bitsToBytesArray(verificationChannelsMask);
			//QByteArray referenceInputValues2 = bitsToBytesArray(verificationChannelsValues);

			assert(outputMask.size() == pOutBatch->getDevices() * OLSConfiguration_t::CHUNK_BYTES);

			for (int nDevice = 0; nDevice < pOutBatch->getDevices(); ++nDevice)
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

				it = referenceInputValues.begin();
				std::advance(it, nDevice * OLSConfiguration_t::CHUNK_BYTES);
				std::copy_n(it, OLSConfiguration_t::CHUNK_BYTES,
					std::back_inserter(config[nDevice].referenceInputValues));
			}
		}
	}
};