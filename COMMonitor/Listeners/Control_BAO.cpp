#include "Control_BAO.h"
//#include "BU_DataTypes.hpp"
#include <qdir.h>
#include <qcoreapplication.h>
#include <qsettings.h>


BAO_Listener::BAO_Listener(MonitorServicesInterface* _pService)
	: MonitorServicesConsumer(_pService),
	/*work_bao(QCoreApplication::applicationDirPath() + "/work_BAO.ini"),*/ flag_control_BAO(false), warm_BAO(false), type_BAO(false)

{
	time_SHPK = new QTimer(this);
	time_UPK = new QTimer(this);
	connect(time_SHPK, SIGNAL(timeout()), this, SLOT(time_work_SHPK()));
	connect(time_UPK, SIGNAL(timeout()), this, SLOT(time_work_UPK()));
	connect(this, SIGNAL(time_start_SHPK(int)), time_SHPK, SLOT(start(int)));
	connect(this, SIGNAL(time_start_UPK(int)), time_UPK, SLOT(start(int)));
	connect(this, SIGNAL(time_stop_SHPK()), time_SHPK, SLOT(stop()));
	connect(this, SIGNAL(time_stop_UPK()), time_UPK, SLOT(stop()));
}


void BAO_Listener::Commit(const OMNI_msg::SPtr& mko_msg)
{
	if (!flag_control_BAO)
		return;

	if ((mko_msg->addr == BAO_ADDR) &&
		(mko_msg->saddr == BAO_SADDR) &&
		(!mko_msg->receive) && (mko_msg->swd == 0x8000))
	{
		if (mko_msg->words[0] == SZK_1)
			open_SZK = true;
		if ((open_SZK == true) && (mko_msg->words[0] == SZK_2))
		{
			SZK++;
			open_SZK = false;
			pService->SetBAOData("SZK", SZK);
		}
		if (mko_msg->words[0] == turret_SHPK_2)
			flag_turret_SHPK = true;
		if ((mko_msg->words[0] == turret_SHPK_1) && (flag_turret_SHPK == true))
		{
			flag_turret_SHPK = false;
			turret_SHPK++;
			pService->SetBAOData("turret_SHPK", turret_SHPK);
		}
		if (mko_msg->words[0] == turret_UPK_2)
			flag_turret_UPK = true;
		if ((mko_msg->words[0] == turret_UPK_1) && (flag_turret_UPK == true))
		{
			flag_turret_UPK = false;
			turret_UPK++;
			pService->SetBAOData("turret_UPK", turret_UPK);
		}
		if ((mko_msg->words[0] == OF_SHPK_1) || (mko_msg->words[0] == OF_SHPK_2))
		{
			OF_SHPK++;
			pService->SetBAOData("OF_SHPK", OF_SHPK);
		}
		if ((mko_msg->words[0] == OF_UPK_1) || (mko_msg->words[0] == OF_UPK_2)) 
		{
			OF_UPK++;
			pService->SetBAOData("OF_UPK", OF_UPK);
		}
		if ((mko_msg->words[0] == USD_SHPK_1) || (mko_msg->words[0] == USD_SHPK_2) || (mko_msg->words[0] == USD_SHPK_3))
		{
			USD_SHPK++;
			pService->SetBAOData("USD_SHPK", USD_SHPK);
		}
	}
	if ((mko_msg->addr == 14) && (mko_msg->swd == 0x7000) && (mko_msg->saddr == 2) && (!mko_msg->receive) && (mko_msg->words[0] == time_SHPK_1))
	{
		emit time_start_SHPK(60000);
	}
	if (((mko_msg->addr == 14) && (mko_msg->swd == 0x7000) && (mko_msg->saddr == 2) && (!mko_msg->receive) && (mko_msg->words[0] == 0x0002)) ||
		((mko_msg->addr == 4) && (mko_msg->swd == 0x2000) && (mko_msg->saddr == 28) && (!mko_msg->receive) && ((mko_msg->words[0] == 0x3001) || (mko_msg->words[0] == 0x3020))))
	{
		emit time_stop_SHPK();
	}
	if ((mko_msg->addr == 15) && (mko_msg->swd == 0x7800) && (mko_msg->saddr == 2) && (!mko_msg->receive) && (mko_msg->words[0] == time_UPK_1))
	{
		emit time_start_UPK(60000);
	}
	if (((mko_msg->addr == 15) && (mko_msg->swd == 0x7800) && (mko_msg->saddr == 2) && (!mko_msg->receive) && (mko_msg->words[0] == 0x0002)) ||
		((mko_msg->addr == 4) && (mko_msg->swd == 0x2000) && (mko_msg->saddr == 28) && (!mko_msg->receive) && ((mko_msg->words[0] == 0x3002) || (mko_msg->words[0] == 0x3020))))
	{
		emit time_stop_UPK();
	}
}

void BAO_Listener::time_work_SHPK()
{
	t_SHPK++;
	pService->SetBAOData("t_SHPK", t_SHPK);
}

void BAO_Listener::time_work_UPK()
{
	t_UPK++;
	pService->SetBAOData("t_UPK", t_UPK);
}

BAO_Listener::~BAO_Listener()
{

}
void BAO_Listener::read_work_bao()
{
//	work_bao = QCoreApplication::applicationDirPath() + "/work_BAO.ini";
//	list_work_bao = new QSettings(work_bao, QSettings::IniFormat, this);
	if (type_BAO)
	{
		work_bao = QCoreApplication::applicationDirPath() + "/work_BAO_Pr.ini";
	}
	else
	{
		work_bao = QCoreApplication::applicationDirPath() + "/work_BAO_4OO.ini";
	}
	QSettings list_work_bao(work_bao, QSettings::IniFormat);
	list_work_bao.beginGroup("BAO");
	SZK = list_work_bao.value("SZK").toInt();
	pService->SetBAOData("SZK", SZK);
	open_SZK = list_work_bao.value("open_SZK").toBool();
	turret_SHPK = list_work_bao.value("turret_SHPK").toInt();
	pService->SetBAOData("turret_SHPK", turret_SHPK);
	turret_UPK = list_work_bao.value("turret_UPK").toInt();
	pService->SetBAOData("turret_UPK", turret_UPK);
	OF_SHPK = list_work_bao.value("OF_SHPK").toInt();
	pService->SetBAOData("OF_SHPK", OF_SHPK);
	OF_UPK = list_work_bao.value("OF_UPK").toInt();
	pService->SetBAOData("OF_UPK", OF_UPK);
	USD_SHPK = list_work_bao.value("USD_SHPK").toInt();
	pService->SetBAOData("USD_SHPK", USD_SHPK);
	list_work_bao.endGroup();
//	QSettings list_work_bao(work_bao, QSettings::IniFormat);
	if (warm_BAO)
		list_work_bao.beginGroup("warm");
	else
		list_work_bao.beginGroup("cold");
	t_SHPK = list_work_bao.value("t_SHPK").toInt();
	pService->SetBAOData("t_SHPK", t_SHPK);
	t_UPK = list_work_bao.value("t_UPK").toInt();
	pService->SetBAOData("t_UPK", t_UPK);
	list_work_bao.endGroup();
}

void BAO_Listener::setBAOFlags_control(bool flag, bool warm)
{
	flag_control_BAO = flag;
	warm_BAO = warm;
	read_work_bao();
}

void BAO_Listener::set_type_BAO(bool bao_type)
{
	type_BAO = bao_type;
	read_work_bao();
}