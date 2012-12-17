#pragma once
#pragma warning (push, 0) 
#include <QApplication>
#pragma warning (pop)

class OMNIBUSModule;
/**
 * \brief Класс объектов ожидания окончания контроля ЗАПРОС0
 */
class OmnibusASN
{
public:
	/**
	 * \brief Инициализация объекта ожидания окончания контроля ЗАПРОС0
	 * \param omnibus_handler - объект управления взаимодействием с абонентами МКО
	 */
	OmnibusASN(OMNIBUSModule& omnibus_handler) : omni(omnibus_handler){};
	/**
	 * \brief Ожидание окончания контроля запроса 0
	 * \param timeout - Время ожидания сообщения об окончании обработки ЗАПРОС0
	 */
	void OmnibusASN::waitASN(int timeout = 2000, bool time_control = false);
private:
	//Объект управления взаимодействием с абонентами МКО
	OMNIBUSModule& omni;
};