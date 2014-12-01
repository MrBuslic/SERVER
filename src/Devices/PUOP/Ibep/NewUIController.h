#ifndef NEWUICONTROLLER_H
#define NEWUICONTROLLER_H

#include "UIController.hpp"

class NewUIController  : public UIController
{
	Q_OBJECT
public:
	NewUIController(QObject* parent = 0);
	void getCurrentData(float& U, float& I, float& P);
protected:
	void controlI(const QByteArray& ba);
	void controlU(const QByteArray& ba);
	QByteArray request(quint8 adr, bool& ok);//adr: 0- напряжение, 1 - ток
private:
	quint16 getCRC(const QByteArray& ba);
	void createCrcData();
	virtual bool addCRC(QByteArray& ba);
	QMutex mtx;
private: //Данные
	float cur_I;//текущее значение тока
	float cur_U;//текущее значение напряжения
signals:
	void avar(const QString& err);
	void toJournal(const QString& str);
};


#endif//NEWUICONTROLLER_H