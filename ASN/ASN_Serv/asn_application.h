#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0) 

#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QMap>

#pragma warning (pop)

#include "MASNServ.h"

/**
 * \brief Интерфей взаимодейсвия с КПА2 АСН-Е
 */
class ASNAppl : public QObject
{
    Q_OBJECT

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{78482130-8866-4EFD-A4F5-4D1B7A89617D}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{6A2F3211-4C75-4AF3-81F0-D21D145AD356}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{91FD27DA-38BB-4AE4-9123-41477695ADDF}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

public:
	/**
	 * \brief Инициализация объекта управления взаимодействием с КПА2 АСН-Е
	 */
	ASNAppl(QObject *parent = 0) : QObject(parent), serv(Loki::SingletonHolder<MASNServ>::Instance())
	{
		connect(&serv, SIGNAL(MKPAction(int, QString)), this, SIGNAL(SRVExecute(int, QString)));
		connect(&serv, SIGNAL(cbk_interupt()), this, SIGNAL(cbk_interupt()));
		connect(&serv, SIGNAL(asn_error(QString)), this, SIGNAL(asn_error(QString)));
	}

signals:
	/**
	 * \brief Сигнал необходимости выполнения матричной команды средствами ПУОП
	 * \param cmd - код выполняемой команды
	 * \param msg - Выводимое в протокол сообщение о выполняемой команде
	 */
	void SRVExecute(int cmd, QString msg);
	/**
	 * \brief Вызвать прерывание ЦБК
	 */
	void cbk_interupt();
	/**
	 * \brief Выдать сообщение об ошибке КПА АСН-Е
	 */
	void asn_error(QString);
public slots:
	/**
	 * \brief Функция запуска программы проверки АСН-Е
	 * \param fname - имя файла содержащего программу проверки АСН-Е
	 */
	int Run_(QString fname);
	void Run(QString fname)
	{
		Run_(fname);
	};
	/**
	 * \brief Прерывание программы проверки АСН-Е
	 */
	void Stop()
	{
		serv.Stop();
	}
private:
	///Объект управления КПА АСН-Е
	MASNServ& serv;

};
#endif