#ifndef LOG_MESSAGE_HPP
#define LOG_MESSAGE_HPP

namespace ClientMessage
{
	// Сообщения в клиент идут в виде списка из QVariantList
	// 
	enum MsgTypes
	{
		msgMkoMessage = 0, // упакованное сообщение МКО
		msgDebugLogging, // любая отладочная информация
		msgTimestamp,	// метки времени СПО БУ
		msgInterrupt,	// прерывания ФОИ
		msgOther,	// все прочие сообщения
		msgCBK, //	сообщения от тестов ЦБК,
		msgWarning, // предупреждения о неожиданных событиях

		msgMAX
	};
}

#endif // LOG_MESSAGE_HPP