#ifndef CONTROL_BAO_HPP
#define CONTROL_BAO_HPP

#include "BaseListener.h"
#include <QStringList>
#include <QFileDialog>
#include <QFile>
#include <QTimer>



// Листенер, отвечающий за БАО
class BAO_Listener : public QObject, public MonitorListenerInterface , public MonitorServicesConsumer
{
	Q_OBJECT
	static const int BAO_ADDR = 16;
	static const int BAO_SADDR = 2;
	static const int SZK_1 = 0x0110;
	static const int SZK_2 = 0x0111;
	static const int turret_SHPK_1= 0x0510;
	static const int turret_SHPK_2= 0x0511;
	static const int turret_UPK_1 = 0x0610;
	static const int turret_UPK_2 = 0x0611;
	static const int OF_SHPK_1= 0x0310;
	static const int OF_SHPK_2 = 0x0311;
	static const int OF_UPK_1 = 0x0410;
	static const int OF_UPK_2 = 0x0411;
	static const int USD_SHPK_1 = 0x0A10;
	static const int USD_SHPK_2 = 0x0A11;
	static const int USD_SHPK_3 = 0x0A12;
	static const int time_SHPK_1 = 0x0001;
	static const int time_UPK_1 = 0x0001;
public:
	BAO_Listener(MonitorServicesInterface* _pService);
	~BAO_Listener();
	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }

	void read_work_bao();
//	void setBAOFlags_control(bool flag, bool warm);

private:
	int SZK;
	int turret_SHPK;
	int turret_UPK;
	int OF_SHPK;
	int OF_UPK;
	int USD_SHPK;
	int t_SHPK;
	int control_t_SHPK;
	int t_UPK;
	int control_t_UPK;
	QTimer * time_SHPK;
	QTimer * time_UPK;
	QString work_bao;
	QFile file;
	QStringList panel_list;
	bool open_SZK;
	bool flag_turret_SHPK;
	bool flag_turret_UPK;
	bool flag_control_BAO;
	bool warm_BAO;
	bool type_BAO;
public slots:
	void setBAOFlags_control(bool flag, bool warm);
	void set_type_BAO(bool bao_type);

private slots:
	void time_work_SHPK();
	void time_work_UPK();

signals:
	void time_start_SHPK(int msec);
	void time_start_UPK(int msec);
	void time_stop_SHPK();
	void time_stop_UPK();
};



#endif //CONTROL_BAO_HPP
