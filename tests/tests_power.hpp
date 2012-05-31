#include <QtTest/QtTest>
#include "application.h"

class PowerTester : public QObject
{
	Q_OBJECT
public:
	PowerTester()
	{
		std::locale::global(std::locale(""));

		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

		appobject.connect_to_monitor();
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
private slots:
	//включение устройств
	void KONTROL_VKLYUCHIT_14R732()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_14R732(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_14R732(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_14R733()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_14R733(0,0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_14R733(0,0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_ASN()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_ASN(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_ASN(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_BUP_AFS()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_BUP_AFS(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_BUP_AFS(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_BECH()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_BECH(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_BECH(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_MBK02()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_MBK02(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_MBK02(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_MBK04()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_MBK04(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_MBK04(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VKLYUCHIT_LKA05()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VKLYUCHIT_LKA05(0)==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VKLYUCHIT_LKA05(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}

	//выключение устройств
	void KONTROL_VYKLYUCHIT_14R733()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VYKLYUCHIT_14R733()==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VYKLYUCHIT_14R733()!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VYKLYUCHIT_BUP_AFS()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VYKLYUCHIT_BUP_AFS()==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VYKLYUCHIT_BUP_AFS()!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VYKLYUCHIT_MBK02()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VYKLYUCHIT_MBK02()==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VYKLYUCHIT_MBK02()!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VYKLYUCHIT_MBK04()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VYKLYUCHIT_MBK04()==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VYKLYUCHIT_MBK04()!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
	void KONTROL_VYKLYUCHIT_FM_14R732()
	{
/*		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VYKLYUCHIT_FM_14R732()==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VYKLYUCHIT_FM_14R732()!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;*/
	}
	void KONTROL_VYKLYUCHIT_FM_LKA05()
	{
		OMNIBUSModuleDevice::err = &omnibus_no_error;
		QVERIFY(appobject.VYKLYUCHIT_FM_LKA05()==SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_throw_error;
		QVERIFY(appobject.VYKLYUCHIT_FM_LKA05()!=SUCCESS);
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}


	//питание
	void KONTROL_VKLYUCHIT_IBP()
	{

	}
private:
	MApplication appobject;
	OMNIBUSModuleDevice::noError omnibus_no_error;
	OMNIBUSModuleDevice::throwError omnibus_throw_error;

};
