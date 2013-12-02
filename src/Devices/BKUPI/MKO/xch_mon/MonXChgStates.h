#ifndef MONXCHSTATES_H
#define MONXCHSTATES_H

namespace XChgMon
{
	enum XChgState
	{
		XS_Invalid,	// неинициализированне состояние
		XS_None, // листенер был создан, но не видел ни одного обмена
		XS_NotSeen, // листенер не зафиксировал ни одного подходящего обмена
		XS_Seen, // листенер зафиксировал наличие подходящего обмена
		XS_MAX
	};
}

#endif //MONXCHSTATES_H

