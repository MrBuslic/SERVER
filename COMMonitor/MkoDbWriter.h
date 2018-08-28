#ifndef MKODBWRITER_H
#define MKODBWRITER_H

#include <QThread>
#include "MonitorDBController.hpp"
// Обработчик сообщений МКО
// Работает в отдельном потоке и прогоняет каждое сообщение 
// через цепочку листенеров
class MKO_Db_Writer : public QThread
{
	Q_OBJECT
public:
	MKO_Db_Writer(){};
	void run();

private:
	std::shared_ptr<MonitorDBController> monitor_ctrl;

public slots:
	void add_message_db(std::vector<MsgFromMonitorDB> _msg);
};

#endif