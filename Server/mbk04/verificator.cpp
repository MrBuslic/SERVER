#include "verificator.h"

QBitArray bytesToBitArray(const QByteArray& bytes)
{
	QBitArray ret(bytes.count() * 8);
	for (int byteNum = 0; byteNum < bytes.count(); ++byteNum)
	{
		for (int bitNum = 0; bitNum < 8; ++bitNum)
		{
			char val = bytes[byteNum];
			ret.setBit(byteNum * 8 + bitNum, (val & (1 << bitNum)) != 0);
		}
	}
	return ret;
}

QByteArray bitsToBytesArray(const QBitArray& bits)
{
	QByteArray ret;
	ret.resize((bits.count() + 7) / 8); // rounding up
	std::fill(ret.begin(), ret.end(), 0);
	for (int bitNum = 0; bitNum < bits.count(); ++bitNum)
	{
		ret[bitNum / 8] = ret[bitNum / 8] | ((bits[bitNum] ? 1 : 0) << (bitNum % 8));
	}
	return ret;
}


void padToChannelsCount(QBitArray& bits, qint32 nChannels, bool value)
{
	qint32 nBits = bits.count();
	bits.resize(((nBits + nChannels - 1) / nChannels) * nChannels); // rounding up
	for (int i = nBits; i < bits.count(); ++i)
		bits[i] = value;
}

QDataStream& operator<<(QDataStream& s, const OLSConfiguration_t& v)
{
	s << OLSConfiguration_t::CACHE_MAGIC;
	s << v.outputMask << v.outputValues << v.inputMask << v.referenceInputValues;
	return s;
}

QDataStream& operator>>(QDataStream& s, OLSConfiguration_t& v)
{
	int sig;
	s >> sig;
	if (sig != OLSConfiguration_t::CACHE_MAGIC)
		throw std::invalid_argument("Invalid magic value!");

	s >> v.outputMask;
	s >> v.outputValues;
	s >> v.inputMask;
	s >> v.referenceInputValues;

	return s;
}