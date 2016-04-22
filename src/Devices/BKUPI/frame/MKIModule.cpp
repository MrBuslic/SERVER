#pragma warning (push, 0)
#include "MKIModule.h"
#include <qdir.h>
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
	stopMKI();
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
void MKIModuleDevice::startMKIReceiveFrames(const quint32& N)
{
	ftr.setReceiveFramesFlag(true);
	ftr.setMaxReceiveFrames(N);
}

void MKIModuleDevice::stopMKIreceiveFrames()
{
	ftr.setReceiveFramesFlag(false);
}
void MKIModuleDevice::getMKIReceiveFrames(QList<FrameInf>& list)
{
	ftr.getCBKInfDescriptor().getReceiveData(list);
}

void MKIModuleDevice::stopMKI()
{
	ftr.stopListen();
	fts.disconnectFromMKI();
}
ProcessFrameInf& MKIModuleDevice::getCBKInfDescriptor()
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

bool MKIModuleDevice::setMode(const QString& mode)
{
	frame_mode = fpm.contains(mode) ? mode : "ПИ8";
	return ftr.setModeParams(frame_mode, fpm.value(frame_mode));
}

int MKIModuleDevice::getReceiveFramesCount()
{
	return ftr.receiveFramesCount();//getCBKInfDescriptor().getFramesCount();
}

QList<int> MKIModuleDevice::Get_PAR_REZH()
{
	return fpm.value(frame_mode);
};

void MKIModuleDevice::kpiSend()
{
	ftr.kpiSend();
}

