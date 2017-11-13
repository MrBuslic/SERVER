#include "reader.h"

QTextStream& operator<<(QTextStream& s, const Stimul_t& batch)
{
	for (Impulse pulse : batch)
	{
		s << QChar(static_cast<int>(pulse));
	}
	return s;
}

QDataStream& operator<<(QDataStream& s, const Impulse& i)
{
	return s << static_cast<quint8>(i);
}

QDataStream& operator>>(QDataStream& s, Impulse& i)
{
	quint8 in;
	s >> in;
	i = static_cast<Impulse>(in);
	return s;
}

QDataStream& operator<<(QDataStream& s, const SignalBatch_t& v)
{
	s << SignalBatch_t::CACHE_MAGIC;
	v.WriteHeader(s);
	v.WriteData(s);
	return s;
}

QDataStream& operator>>(QDataStream& s, SignalBatch_t& val)
{
	int sig;
	s >> sig;
	if (sig != SignalBatch_t::CACHE_MAGIC)
		throw std::invalid_argument("Invalid magic value!");

	val.ReadHeader(s);
	val.ReadData(s);
	return s;
}