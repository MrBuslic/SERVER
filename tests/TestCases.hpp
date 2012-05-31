#include <QtTest/QtTest>
#include "application.h"

bool checkVariants(const QVariant& v1, const QVariant& v2);

class OKTester : public QObject
{
	Q_OBJECT
public:
	OKTester()
	{
		std::locale::global(std::locale(""));

		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

		appobject.connect_to_monitor();
		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
private slots:
	//ОК
	void CHTENIE_OK_test()
	{
		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val = QList<class QVariant>();

		OMNIBUSModuleDevice::last_cwd_res = 0;

		OMNI_Controller::last_cwd_res = 0;

		QVariantList NOMER1;

		int res = 0;

		QVariantList vl;
		qDebug("OK #1 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		//Готовим ответ на запрос ОК
		OMNIBUSModuleDevice::test_val << 0x01 << 0x02;
		//Читаем ОК с номером 1
		NOMER1 << QVariant(1);

		res = appobject.CHTENIE_OK(vl, NOMER1);

		QVERIFY(vl.size() == 1 && res == 0);
		QVERIFY(vl.at(0) == 0x01);

		qDebug("OK #2 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		NOMER1 << QVariant(33);
		OMNIBUSModuleDevice::test_val << 0xF10F << 0x02;
		res = appobject.CHTENIE_OK(vl, NOMER1);

		QVERIFY(vl.size() == 1 && res == 0);
		QVERIFY(vl.at(0) == 0x010F);

		qDebug("OK #3 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		NOMER1 << QVariant(220);
		OMNIBUSModuleDevice::test_val << 0xEFFF << 0xFFFF << 0x1000;
		res = appobject.CHTENIE_OK(vl, NOMER1);

		QVERIFY(vl.size() == 1 && res == 0);
		QVERIFY(vl.at(0) == 0x01);
		
		qDebug("OK #4 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		NOMER1 << QVariant(220);
		OMNIBUSModuleDevice::test_val << 0xFFFF << 0xFFFF << 0x1800;
		res = appobject.CHTENIE_OK(vl, NOMER1);

		QVERIFY(vl.size() == 0 && res == LOGIC_ERROR);

		qDebug("OK #5 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		NOMER1 << QVariant(786);
		OMNIBUSModuleDevice::test_val << 0xFFFF << 0xBFFF << 0x1800;
		res = appobject.CHTENIE_OK(vl, NOMER1);

		QVERIFY(vl.size() == 1 && res == 0);
		QVERIFY(vl.at(0) == 0x0B);
	}
	void CHTENIE_OKK_test()
	{
		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val = QList<class QVariant>();

		OMNIBUSModuleDevice::last_cwd_res = 0;

		OMNI_Controller::last_cwd_res = 0;

		QVariantList NOMER1;

		int res = 0;

		QVariantList vl;
		qDebug("OK #1 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		//Готовим ответ на запрос ОК
		OMNIBUSModuleDevice::test_val << 0xFEFE << 0xCDCD;
		//Читаем ОК с номером 1
		NOMER1 << QVariant(1) << QVariant(786);

		res = appobject.CHTENIE_OKK(vl, NOMER1);
		QVERIFY(vl.size() == 2 && res == 0);
		QVERIFY(vl.at(0) == 0xFEFE && vl.at(1) == 0xCDCD);
	}
	void KONTROL_OK_test()
	{
		int r = 0;

		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x1000;

		QVariantList NOM1_ZNACH1;
		QVariant val, tmp;
		QVariantList res, tmp_list;
		
		qDebug("OK Kontrol #1");
		res << 220 << 2;
		val = res;
		NOM1_ZNACH1.append(val);

		r = appobject.KONTROL_OK(NOM1_ZNACH1);
		QVERIFY(r == 0);

		res.clear();
		tmp_list.clear();
		NOM1_ZNACH1.clear();

		qDebug("OK Kontrol #2");
		res << 220 << 1;
		
		val = res;
		NOM1_ZNACH1.append(val);

		r = appobject.KONTROL_OK(NOM1_ZNACH1);
		QVERIFY(r == LOGIC_ERROR);
	}
	void KONTROL_OKK_test()
	{
		int r = 0;

		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x02 << 0x03 << 0x01;

		QVariantList NOM1_ZNACH1;
		QVariant val, tmp;
		QVariantList res, tmp_list;
		
		qDebug("OKK Kontrol #1");
		res << 220 << 2;//значение
		val = res;

		NOM1_ZNACH1.append(val);

		res.clear();
		tmp_list.clear();

		res << 786 << 3;//значение
		val = res;

		NOM1_ZNACH1.append(val);

		QVERIFY(appobject.KONTROL_OKK(NOM1_ZNACH1) == 0);

		qDebug("OKK Kontrol #2");
		res.clear();
		tmp_list.clear();
		NOM1_ZNACH1.clear();

		res << 221 << 2;//значение
		val = res;

		NOM1_ZNACH1.append(val);

		res.clear();
		tmp_list.clear();

		res << 787 << 3;//значение
		val = res;

		NOM1_ZNACH1.append(val);

		QVERIFY(appobject.KONTROL_OKK(NOM1_ZNACH1) == LOGIC_ERROR);

		qDebug("OKK Kontrol #3");
		res.clear();
		tmp_list.clear();
		NOM1_ZNACH1.clear();
		res << 220 << 8;//значение
		val = res;

		NOM1_ZNACH1.append(val);

		res.clear();
		tmp_list.clear();

		res << 786 << 3;//значение
		val = res;

		NOM1_ZNACH1.append(val);

		QVERIFY(appobject.KONTROL_OKK(NOM1_ZNACH1) == LOGIC_ERROR);
	}
	void CHTENIE_OK_CO_test()
	{
		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val = QList<class QVariant>();

		OMNIBUSModuleDevice::last_cwd_res = 0;

		OMNI_Controller::last_cwd_res = 0;

		QVariantList NOMER1;

		int res = 0;

		QVariantList vl;
		qDebug("OK_CO #1 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		//Готовим ответ на запрос ОК
		OMNIBUSModuleDevice::test_val << 0x0400 << 0x0400;
		QVariantList pre_res;
		pre_res << 0x01 << 0x01;
		//Читаем ОК с номером 1
		NOMER1 << QVariant(1);

		res = appobject.CHTENIE_OK_CO(vl, NOMER1);

		QVERIFY(std::includes(vl.begin(), vl.end(), pre_res.begin(), pre_res.end(), &checkVariants) && res == 0);

		qDebug("OK_CO #2 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		//Готовим ответ на запрос ОК
		OMNIBUSModuleDevice::test_val << 0x0400 << 0x0400;
		pre_res.clear();
		pre_res << 0x01 << 0x01;
		//Читаем ОК с номером 1
		NOMER1 << QVariant(221);

		res = appobject.CHTENIE_OK_CO(vl, NOMER1);

		QVERIFY(res == LOGIC_ERROR);

	}
	void KONTROL_OK_CO_test()
	{
		int r = 0;

		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x800;

		QVariantList NOM1_ZNACH1;
		QVariant val, tmp;
		QVariantList res, tmp_list;
		
		qDebug("OK_CO Kontrol #1");
		res << 220 << 2;
		val = res;
		NOM1_ZNACH1.append(val);

		r = appobject.KONTROL_OK_CO(NOM1_ZNACH1);
		QVERIFY(r == 0);
	}
	void CHTENIE_OKK_CO_test()
	{
		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val = QList<class QVariant>();

		OMNIBUSModuleDevice::last_cwd_res = 0;

		OMNI_Controller::last_cwd_res = 0;

		QVariantList NOMER1;

		int res = 0;

		QVariantList vl;
		qDebug("OK_CO #1 testing");
		vl.clear();
		NOMER1.clear();
		OMNIBUSModuleDevice::test_val.clear();

		//Готовим ответ на запрос ОК
		OMNIBUSModuleDevice::test_val << 0x0400 << 0x0400;
		//Читаем ОК с номером 1
		NOMER1 << QVariant(1);

		res = appobject.CHTENIE_OKK_CO(vl, NOMER1);

		QVERIFY(std::includes(vl.begin(), vl.end(), OMNIBUSModuleDevice::test_val.begin(), OMNIBUSModuleDevice::test_val.end(), &checkVariants) && res == 0);
	}
	void KONTROL_OKK_CO_test()
	{
		int r = 0;

		OMNIBUSModule::send_command_res		= false;
		OMNIBUSModule::send_command_res_SD	= false;
		OMNIBUSModule::Apply_command_res	= false;
		OMNIBUSModule::selfTest_res			= false;

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x02;

		QVariantList NOM1_ZNACH1;
		QVariant val, tmp;
		QVariantList res, tmp_list;
		
		qDebug("OK_CO Kontrol #1");
		res << 220 << 2;
		
		val = res;
		NOM1_ZNACH1.append(val);

		r = appobject.KONTROL_OKK_CO(NOM1_ZNACH1);
		QVERIFY(r == 0);
	}
private:
	MApplication appobject;
	OMNIBUSModuleDevice::noError omnibus_no_error;
	OMNIBUSModuleDevice::throwError omnibus_throw_error;

};
