#pragma warning (push, 0)
#include "MKIModule.h"


#pragma warning (pop)

MKIModule::MKIModule()
{
	AddDevice<MKIModuleDevice>(getNamePrefix().toStdString().c_str(), "0");
}

bool MKIModule::selfTest(const QString& device)
{
	return true;
}
HWModule& MKIModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	(**this)->init();
	return *this;
}

MKIModuleDevice::MKIModuleDevice(ViRsrc _addr): HWDevice()
{
	fpm = FrameParams().getParams();
	startMKIListen();
	//exec_th = boost::shared_ptr<boost::thread>(new boost::thread(&MKIModuleDevice::startMKIListen, this));
	QObject::connect(&ftr, SIGNAL(toProtocol(QString)), &SSignalClass::Instance(), SLOT(toProtocol(QString)));
	QObject::connect(&fts, SIGNAL(toProtocol(QString)), &SSignalClass::Instance(), SLOT(toProtocol(QString)));
	QObject::connect(&ftr, SIGNAL(KROReceived(bool)), &fts, SLOT(KROReceived(bool)));
}

void MKIModuleDevice::startMKIListen()
{
	//ftr.startListen();
	ftr.start();
}
void MKIModuleDevice::startMKIReceiveFrames(const int& N, const QString& dirName)
{
	//ftr.setFramesDir(dirName);
	ftr.setReceiveFramesFlag(true);
	ftr.setMaxReceiveFrames(N);
}
void MKIModuleDevice::stopMKIreceiveFrames()
{
	ftr.setReceiveFramesFlag(false);
}
const QList<FrameInf>& MKIModuleDevice::getMKIReceiveFrames()
{
	return ftr.getReceiveData();
}
void MKIModuleDevice::stopMKI()
{
	ftr.stopListen();
	fts.disconnectFromMKI();
}
const ProcessFrameInf& MKIModuleDevice::getCBKInfDescriptor()
{
	return ftr.getCBKInfDescriptor();
}
QStringList MKIModuleDevice::getFrameFileNames()
{
	return QDir(ftr.getFramesPath()).entryList(QDir::Files | QDir::NoDotAndDotDot);
}
FrameTcpReceiver& MKIModuleDevice::getFrameReceiver()
{
	return ftr;
}
FrameTcpSender& MKIModuleDevice::getFrameSender()
{
	return fts;
}
void MKIModuleDevice::setMode(const QString& mode)
{
	frame_mode = fpm.contains(mode) ? mode : "ПИ8";
	ftr.setModeParams(frame_mode, fpm.value(frame_mode));
}
int MKIModuleDevice::getReceiveFramesCount()
{
	return ftr.getReceiveData().count();
}

QList<int> MKIModuleDevice::Get_PAR_REZH()
{
	return fpm.value(frame_mode);
};

void MKIModuleDevice::kpiSend()
{
	ftr.kpiSend();
}

QVariantList MKIModuleDevice::getFrameData()
{
	QVariantList res;

	/*QTime time;
	time.start();

	const int wait_time = 10000;
	while(MsgWaitForMultipleObjects(1, &(ftr.KvitFrameDataEvent), FALSE, wait_time, QS_ALLEVENTS) == 1)
	{
		QCoreApplication::processEvents();
		if(time.elapsed() >= wait_time)
		{
			SSignalClass::Instance().toProtocol("Ошибка получения данных: превышен заданный временной интервал исполнения");
			break;
		}
	}
	ResetEvent(ftr.KvitFrameDataEvent);*/
	mutex.lock();
	ftr.condition.wait(&mutex, (this->frame_mode == "ВТФ") ? 25000 : 10000);
	mutex.unlock();
	//WaitForSingleObject(ftr.KvitFrameDataEvent, INFINITE);
	//ResetEvent(ftr.KvitFrameDataEvent);

	FrameInf fi = ftr.getLastFrameInfForSync();
	
	res.push_back(fi.getFindKvit() & FrameInf::DA_KPI);
	res.push_back(fi.getFindKvit() & FrameInf::DA_SCHZK);
	res.push_back(/*QVariantList() <<*/ qlonglong(fi.getSCHBK())/* << fi.getSCHBKLen()*/);
	res.push_back(fi.getSCHBKLen());
	int i = -1;
	/*QString hh = 0;
	foreach(QVariant val, res)
		hh += QString("\narg %1  = %2").arg(++i).arg(val.toInt(), 4, 16, QChar('0'));

	SSignalClass::Instance().toProtocol(QString("___________________ПЕРВЫЙ СЕРВЕР ПРИНЯЛ КВИТАНЦИИ %1__________________").arg(hh));*/
	return res;
}