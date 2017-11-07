#ifndef MONXCHSTATES_H
#define MONXCHSTATES_H

#include <exception>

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
	/**
	*	\class разрешения обменов
	*
	*/
	class XChgStateNameResolver
	{
	public:
		/**
		*	\brief получить дескриптор
		*
		*/
		static const char* getStateDescr(const XChgState state)
		{
			switch(state)
			{
			case XS_Invalid:
				return "Неверный идентификатор операции";
			case XS_NotSeen:
				return "Подходящие обмены не зафиксированы";
			case XS_None:
				return "Не зафиксированы обмены по МКО";
			case XS_Seen:
				return "Обнаружены подходящие обмены";
			default:
				throw std::invalid_argument("Некорректное состояние обмена");
			}
		}
	};
}

#endif //MONXCHSTATES_H

