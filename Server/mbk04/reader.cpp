#include "reader.h"

QTextStream& operator<<(QTextStream& s, const Stimul_t& batch)
{
	for (Impulse pulse : batch)
	{
		s << QChar(static_cast<int>(pulse));
	}
	return s;
}

