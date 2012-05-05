#include <QtTest/QtTest>
#include "../application.h"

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
	}
private slots:
	void KONTROL_GSCH_14R733_test()
	{
		int res = 0;
		qDebug("KONTROL_GSCH_14R733 #1 testing");
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0021 << 0x0020 << 0x0021 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);
		
		qDebug("KONTROL_GSCH_14R733 #2 testing");
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0410 << 0x0090 << 0x00e0 << 0x00f0;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_GSCH_14R733 #3 testing");
		OLSModuleDevice::gen_normal_vals = false;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_GSCH_14R733 #4 testing");
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == SUCCESS);

	}
	void KONTROL_VYX_BRTK_test()
	{
		int res = 0;
		qDebug("KONTROL_VYX_BRTK #1 testing");//Проверка ОКов
		OSC5Module::test_buffers.clear();

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000B;

		res = appobject.KONTROL_VYX_BRTK();
		QVERIFY(res == LOGIC_ERROR);
		////////////////////////////////////////////////////////////////////////

		qDebug("KONTROL_VYX_BRTK #2 testing");//Проверка на отрицательный результат сравнения
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(30, 5, 8, 0.95));
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(29, 3, 6, 0.77));
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(31, 5, 7, 0.82));
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(30, 4, 7, 0.83));
		//////////////////////////////////
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0009;

		res = appobject.KONTROL_VYX_BRTK();
		QVERIFY(res == LOGIC_ERROR);
		////////////////////////////////////////////////////////////////////////

		qDebug("KONTROL_VYX_BRTK #3 testing");//Проверка на положительный результат сравнения
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(30, 5, 8, 0.65));
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(29, 5, 8, 0.67));
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(31, 5, 7, 0.62));
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(30, 5, 7, 0.63));
		
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0009;
		
		res = appobject.KONTROL_VYX_BRTK();
		QVERIFY(res == SUCCESS);
		////////////////////////////////////////////////////////////////////////
	}
	//включение устройств
	void KONTROL_VKLYUCHIT_14R732()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_14R732(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_14R732(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_14R733()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_14R733(0,0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_14R733(0,0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_ASN()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_ASN(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_ASN(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_BUP_AFS()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_BUP_AFS(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_BUP_AFS(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_BECH()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_BECH(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_BECH(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_MBK02()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_MBK02(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_MBK02(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_MBK04()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_MBK04(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_MBK04(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VKLYUCHIT_LKA05()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VKLYUCHIT_LKA05(0)==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VKLYUCHIT_LKA05(0)!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}

	//выключение устройств
	void KONTROL_VYKLYUCHIT_14R733()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VYKLYUCHIT_14R733()==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VYKLYUCHIT_14R733()!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VYKLYUCHIT_BUP_AFS()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VYKLYUCHIT_BUP_AFS()==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VYKLYUCHIT_BUP_AFS()!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VYKLYUCHIT_MBK02()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VYKLYUCHIT_MBK02()==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VYKLYUCHIT_MBK02()!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VYKLYUCHIT_MBK04()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VYKLYUCHIT_MBK04()==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VYKLYUCHIT_MBK04()!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}
	void KONTROL_VYKLYUCHIT_FM_14R732()
	{
/*		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VYKLYUCHIT_FM_14R732()==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VYKLYUCHIT_FM_14R732()!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();*/
	}
	void KONTROL_VYKLYUCHIT_FM_LKA05()
	{
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
		QVERIFY(appobject.VYKLYUCHIT_FM_LKA05()==SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::throwError();
		QVERIFY(appobject.VYKLYUCHIT_FM_LKA05()!=SUCCESS);
		OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();
	}


	//питание
	void KONTROL_VKLYUCHIT_IBP()
	{

	}


	//КИАК
	void KONTROL_KIAK_NEP_test()
	{
		QString imya = "РЕЗМК2";
		MDSModule::telemetry_test = 3;
		OMNIBUSModule::Apply_command_res	= true;
		OMNIBUSModuleDevice::test_val = QList<class QVariant>();
		OMNIBUSModuleDevice::test_val << 0x010 << 0x010 << 0x0108 << 0x0108 << 0x0200 << 0x0200;
		appobject.KONTROL_KIAK_NEP(imya);
	}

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


};
