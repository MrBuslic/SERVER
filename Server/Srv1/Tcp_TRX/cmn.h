#ifndef CMN_H
#define CMN_H

#include <QObject>
#include <QTimer>
#include <QEventLoop>
#include <QDebug>
#include <QPushButton>
#include <QMetaObject>
#include <QMetaMethod>
#include <QFile>
#include <QDateTime>
#include <QElapsedTimer>
#include <QMutex>

namespace cmn {

	/**
	 * @brief waitForSignal Ждёт указанного сигнала не замораживая при этом поток.
	 * @param msecsWaitMaximum - максимальное время ожидания в миллисекундах.
	 * @param obj - объект, сигнал от которого ожидаем.
	 * @param signalName - имя ожидаемого сигнала (со скомбками, например "readyRead()")
	 * @return возвращает true, если за время ожидания был получен сигнал, иначе - false. В любом случае завершает работу за msecsWaitMax.

	 Пример использования:

	 if(cmn::waitForSignal(30000,socket,"readyRead()"))
		qDebug()<< "Сигнал получен";
	 else
		qDebug()<< "Время ожидания истекло, сигнал не получен";
	 */

	bool waitForSignal(int msecsWaitMaximum, QObject* obj, const char *signalName);

};
#endif // CMN_H
