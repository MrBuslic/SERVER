#ifndef MKODBWRITER_H
#define MKODBWRITER_H

#include <QThread>
#include "MonitorDBController.hpp"
#include "BVDBController.hpp"
// Обработчик сообщений МКО
// Работает в отдельном потоке и прогоняет каждое сообщение 
// через цепочку листенеров
class MKO_Db_Writer : public QThread
{
	Q_OBJECT
public:
	MKO_Db_Writer() : mko_connected(false), bv_connected(false){};
	void run();

private:
	std::shared_ptr<MonitorDBController> monitor_ctrl;
	std::shared_ptr<BVDBController> bv_ctrl;
	bool mko_connected;
	bool bv_connected;
public slots:
	void add_message_db(std::vector<MsgFromMonitorDB> _msg);
	void add_message_bv(long long time_stamp, int bv, QDateTime utc);
};

#endif
