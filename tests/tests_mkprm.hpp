#include <QtTest/QtTest>
#include "application.h"

class MKPRMTester : public QObject
{
	Q_OBJECT
public:
	MKPRMTester()
	{
		std::locale::global(std::locale(""));

		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
private slots:
	void KONTROL_SHI_test()
	{
		int res = SUCCESS;
		qDebug("KONTROL_SHI #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_SHI(4,"ВТФ");
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SHI #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 10;
		res = appobject.KONTROL_SHI(40, "test");
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SHI #3 testing");//Проверка на несоответствие эталона установленному режиму 
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 10;
		res = appobject.KONTROL_SHI(4, "08F1");
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SHI #4 testing");//Проверка на неравенство ПИ8 подыгрываются 08F2 вместо 01С2
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SHI;
		MKPRMModuleDevice::test_shi_name = "08F2";
		MKPRMModuleDevice::receive_frames_count = 10;
		res = appobject.KONTROL_SHI(4, "01C2");
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SHI #5 testing");//Проверка на неравенство ПИ15 подыгрываются 01С1 вместо 08F1
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SHI;
		MKPRMModuleDevice::test_shi_name = "01C1";
		MKPRMModuleDevice::receive_frames_count = 5;
		res = appobject.KONTROL_SHI(4, "08F1");
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SHI #6 testing");//Проверка на равенство ПИ8 01С2
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SHI;
		MKPRMModuleDevice::test_shi_name = "01C2";
		MKPRMModuleDevice::receive_frames_count = 10;
		res = appobject.KONTROL_SHI(4, "01C2");
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SHI #7 testing");//Проверка на равенство ПИ8 08F2
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SHI;
		MKPRMModuleDevice::test_shi_name = "08F2";
		MKPRMModuleDevice::receive_frames_count = 10;
		res = appobject.KONTROL_SHI(4, "08F2");
		QVERIFY(res == SUCCESS);
		
		qDebug("KONTROL_SHI #8 testing");//Проверка на равенство ПИ15 01С1
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SHI;
		MKPRMModuleDevice::test_shi_name = "01C1";
		MKPRMModuleDevice::receive_frames_count = 5;
		res = appobject.KONTROL_SHI(4, "01C1");
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SHI #9 testing");//Проверка на равенство ПИ15 08F1
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SHI;
		MKPRMModuleDevice::test_shi_name = "08F1";
		MKPRMModuleDevice::receive_frames_count = 5;
		res = appobject.KONTROL_SHI(4, "08F1");
		QVERIFY(res == SUCCESS);
	}
	void KONTROL_INF_CBK_test()
	{

		
		QVariantList norm_etalons = QVariantList() << 0x0F0F << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA \
												   << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA \
												   << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA \
												   << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA << 0xAAAA;

		QVariantList vtf_etalons = QVariantList()  << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC \
												   << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC \
												   << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC \
												   << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC << 0xBCBC;

		QVariantList fail_etalons = QVariantList() << 0x0FDD << 0x5555 << 0x5555 << 0x00AA << 0x5555 << 0x5555 << 0x5555 << 0x5555 \
												   << 0x5555 << 0x00AA << 0x5555 << 0xA00A << 0xA5FF << 0x5555 << 0x5555 << 0x5555 \
												   << 0x5555 << 0x5555 << 0xA00A << 0xA00A << 0xA5BA << 0x5555 << 0x5555 << 0x5555 \
												   << 0xFFFF << 0xFFFF << 0xFFFF << 0xFFFF << 0xFFFF << 0xFFFF << 0xFFFF << 0xFFFF;

		int res = SUCCESS;
		qDebug("KONTROL_INF_CBK #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_INF_CBK(4,64,10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_INF_CBK(100000, 64, 10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #3 testing");//Проверка на отсутствие строк без информации ЦБК ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::FULL;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(2, 35, 1000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #4 testing");//Проверка на отсутствие очередной строки с информацией ЦБК ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::EMPTY;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(2, 35, 1000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #5 testing");//Проверка на неправильное число строк с информацией ЦБК ПИ15 
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::OVERLENGTH;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(1, 35, 1000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #6 testing");//Проверка на недопустимое число сообщений анализируемой информации(менее заданного) ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(2, 10000, 1000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #7 testing");//Проверка на недопустимое число сообщений в принятой информации(менее заданного) ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(2, 10000, 2000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_INF_CBK #8 testing");//Проверка на недопустимое число сообщений в принятой информации(менее заданного) ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK_VTF;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(vtf_etalons);
		res = appobject.KONTROL_INF_CBK(4, 10000, 3000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #9 testing");//Проверка на неравенство режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(fail_etalons);
		res = appobject.KONTROL_INF_CBK(2, 350, 1000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #10 testing");//Проверка на неравенство режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(fail_etalons);
		res = appobject.KONTROL_INF_CBK(2, 35, 1000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #11 testing");//Проверка на неравенство режим ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(fail_etalons);
		res = appobject.KONTROL_INF_CBK(2, 1000, 3000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #12 testing");//Проверка на равенство режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 40;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(2, 35, 400);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SCHBK #13 testing");//Проверка на равенство режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(norm_etalons);
		res = appobject.KONTROL_INF_CBK(2, 35, 0);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SCHBK #14 testing");//Проверка на равенство режим ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::CBK_VTF;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_cbk(vtf_etalons);
		res = appobject.KONTROL_INF_CBK(2, 35, 0);
		QVERIFY(res == SUCCESS);
	}
	void REZHIM_KONTR_KADRA_test()
	{
		int res = SUCCESS;
		qDebug("REZHIM_KONTR_KADRA #1 testing");//Проверка на ошибку задания не существующего режима
		res = appobject.REZHIM_KONTR_KADRA("undef");
		QVERIFY(res == DRIVER_ERROR);

		qDebug("REZHIM_KONTR_KADRA #2 testing");//Проверка на привильность задания режима
		res = appobject.REZHIM_KONTR_KADRA("ПИ8");
		QVERIFY(res == SUCCESS);
	}
	void KONTROL_SCHBK_test()
	{
		int res = SUCCESS;
		qDebug("KONTROL_SCHBK #1 testing");//Проверка на ошибку при чтении СЧБК
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_SCHBK(0);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #2 testing");//Проверка отсутствия данных для сравнения
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_scbk(QVariantList() << 10);
		res = appobject.KONTROL_SCHBK(2);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #3 testing");//Проверка на неравенство
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_scbk(QVariantList() << 0xFFFF << 0xCCCC);
		res = appobject.KONTROL_SCHBK(2);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBK #4 testing");//Проверка на равенство режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_scbk(QVariantList() << 0xAAAA << 0xAAAA);
		res = appobject.KONTROL_SCHBK(2);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SCHBK #5 testing");//Проверка на равенство режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_scbk(QVariantList() << 0x5555 << 0x5555);
		res = appobject.KONTROL_SCHBK(2);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SCHBK #6 testing");//Проверка на равенство режим ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		MKPRMModuleDevice::receive_frames_count = 4;
		appobject.set_test_imit_inf_scbk(QVariantList() << 0xAAAA << 0xAAAA);
		res = appobject.KONTROL_SCHBK(2);
		QVERIFY(res == SUCCESS);
	}
	void CHT_SCHBK_test()
	{
		int res = SUCCESS;
		qDebug("CHT_SCHBK #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.CHT_SCHBK(QVariantList(), 100000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #3 testing");//Проверка на отсутствие символа режим ПИ8(или ВТФ)
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 10;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::LOST_SYMBOL;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #4 testing");//Проверка на ошибку символа режим ПИ8(или ВТФ)
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 10;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::SYMBOL_ERR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #5 testing");//Проверка на отсутствие строк без информации СЧБК режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_STR_WITH_SCHBK;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #6 testing");//Проверка на отсутствие строки начала СЧБК режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_START_SYMBOL;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #7 testing");//Проверка на ошибку символа режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::SYMBOL_ERR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #8 testing");//Проверка на неполную длинну СЧБК режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::SHORT_LENGTH;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #9 testing");//Проверка на превышение длинны СЧБК режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::OVERLENGTH;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHT_SCHBK #10 testing");//Проверка на успешность режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 10;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 10);
		QVERIFY(res == SUCCESS);

		qDebug("CHT_SCHBK #11 testing");//Проверка на успешность режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 4);
		QVERIFY(res == SUCCESS);

		qDebug("CHT_SCHBK #12 testing");//Проверка на успешность режим ПИ8
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 10;
		MKPRMModuleDevice::need_special_err = MKPRMModuleDevice::NO_SPECIAL_ERROR;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHBK_NO_PI15;
		res = appobject.CHT_SCHBK(QVariantList(), 10);
		QVERIFY(res == SUCCESS);

	}
	void KONTROL_KADR_KVIT_test()
	{
		int res = SUCCESS;
		qDebug("KONTROL_KADR_KVIT #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_KADR_KVIT(4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_KADR_KVIT #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_KADR_KVIT(100000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_KADR_KVIT #3 testing");//Проверка на недостаточное количество принятых квитанций использую режим ПИ8 для простоты подыгрыша
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 5;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHZK;
		res = appobject.KONTROL_KADR_KVIT(1);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_KADR_KVIT #4 testing");//Проверка на не равенство
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 5;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHZK;
		appobject.set_test_imit_kvit_word(0xAD3D);
		res = appobject.KONTROL_KADR_KVIT(4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_KADR_KVIT #5 testing");//Проверка на равенство режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 6;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHZK;
		appobject.set_test_imit_kvit_word(0x3D3D);
		res = appobject.KONTROL_KADR_KVIT(6);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_KADR_KVIT #6 testing");//Проверка на равенство режим ПИ8(c заходом на смещение эталона)
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 6;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHZK;
		appobject.set_test_imit_kvit_word(0x4F4F);
		res = appobject.KONTROL_KADR_KVIT(6);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_KADR_KVIT #7 testing");//Проверка на равенство режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 6;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHZK;
		appobject.set_test_imit_kvit_word(0x3D3D);
		res = appobject.KONTROL_KADR_KVIT(6);
		QVERIFY(res == SUCCESS);
		
		qDebug("KONTROL_KADR_KVIT #8 testing");//Проверка на равенство режим ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 6;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::SCHZK;
		appobject.set_test_imit_kvit_word(0x3D3D);
		res = appobject.KONTROL_KADR_KVIT(6);
		QVERIFY(res == SUCCESS);
	}
	void KONTROL_KFK_test()
	{
		int res = SUCCESS;
		qDebug("KONTROL_KFK #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_KFK(4, 0);
		QVERIFY(res = LOGIC_ERROR);

		qDebug("KONTROL_KFK #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 3;
		res = appobject.KONTROL_KFK(100000, 0);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_KFK #3 testing");//Проверка на провал контроля
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::KFK;
		res = appobject.KONTROL_KFK(3, 10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_KFK #4 testing");//Проверка на прохождение контроля режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::KFK;
		res = appobject.KONTROL_KFK(3, 15);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_KFK #5 testing");//Проверка на прохождение контроля режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::KFK;
		res = appobject.KONTROL_KFK(3, 7000);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_KFK #6 testing");//Проверка на прохождение контроля режим ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::KFK;
		res = appobject.KONTROL_KFK(3, 30);
		QVERIFY(res == SUCCESS);
	}
	void KONTROL_DTK_test()
	{
		int res = SUCCESS;
		qDebug("KONTROL_DTK #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_DTK(4);
		QVERIFY(res = LOGIC_ERROR);

		qDebug("KONTROL_DTK #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 3;
		res = appobject.KONTROL_DTK(100000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_DTK #3 testing");//Проверка на провал контроля
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::EMPTY;
		res = appobject.KONTROL_DTK(3);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_DTK #4 testing");//Проверка на прохождение контроля режим ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::DTK;
		res = appobject.KONTROL_DTK(3);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_DTK #5 testing");//Проверка на прохождение контроля режим ПИ15
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::DTK;
		res = appobject.KONTROL_DTK(3);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_DTK #6 testing");//Проверка на прохождение контроля режим ВТФ
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test = MKPRMModuleDevice::DTK;
		res = appobject.KONTROL_DTK(3);
		QVERIFY(res == SUCCESS);
	}
	void KONTROL_SCHBI_test()
	{
		bool test_res = true;
		QVariantList etalons = QVariantList() 
					<< 0x7bde << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0xef7b 
					<< 0x7bde << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0xef7b 
					<< 0x7bde << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0xef7b 
					<< 0x7bde << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0xef7b; 

		QVariantList error_etalons = QVariantList() 
					<< 0x7bde << 0xf7b3 << 0xdfFA << 0xd5f7 << 0xbdef << 0x7bde << 0xf7bd << 0xe443
					<< 0x3223 << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0x15 
					<< 0x5663 << 0xf7bd << 0xBBAC << 0x1325 << 0xbdef << 0x7bde << 0xf7bd << 0x32
					<< 0x6443 << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0xe433; 

		int res = SUCCESS;

		qDebug("KONTROL_SCHBI #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.KONTROL_SCHBI(4, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBI #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_SCHBI(100000, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBI #3 testing");//Проверка на отсутствие данных
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::NO_FRAMES;
		res = appobject.KONTROL_SCHBI(4, QVariantList());
		QVERIFY(res == DRIVER_ERROR);

		qDebug("KONTROL_SCHBI #4 testing");//Проверка на неправильные формат данных
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 4;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::EMPTY;
		res = appobject.KONTROL_SCHBI(4, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBI #5 testing");//Проверка на неправильные формат эталонов
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 8;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.KONTROL_SCHBI(5, QVariantList() << 0xdd << 0xff);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBI #6 testing");//Проверка на неравенство
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 8;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.KONTROL_SCHBI(5, error_etalons);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SCHBI #7 testing");//Проверка на равенство
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 8;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.KONTROL_SCHBI(7, etalons);
		QVERIFY(res == SUCCESS);
		
		qDebug("KONTROL_SCHBI #8 testing");//Проверка на равенство
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 8;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.KONTROL_SCHBI(2, etalons);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SCHBI #9 testing");//Проверка на равенство
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 8;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.KONTROL_SCHBI(4, etalons);
		QVERIFY(res == SUCCESS);

	}
	void CHTENIE_SCHBI_test()
	{
		bool test_res = true;
		QVariantList vals;
		QVariantList test_vals = QVariantList() << 0x7bde << 0xf7bd << 0xef7b << 0xdef7 << 0xbdef << 0x7bde << 0xf7bd << 0xef7b;
		int res = SUCCESS;

		qDebug("CHTENIE_SCHBI #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.CHTENIE_SCHBI(QVariantList(), 0);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHTENIE_SCHBI #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.CHTENIE_SCHBI(QVariantList(), 10000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHTENIE_SCHBI #3 testing");//Проверка на отсутствие данных
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		vals.clear();
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::NO_FRAMES;
		res = appobject.CHTENIE_SCHBI(vals, 4);
		QVERIFY(res == DRIVER_ERROR);

		qDebug("CHTENIE_SCHBI #4 testing");//Проверка на неправильные формат данных
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		vals.clear();
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::EMPTY;
		res = appobject.CHTENIE_SCHBI(vals, 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("CHTENIE_SCHBI #5 testing");//Проверка на успешность
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 4;
		vals.clear();
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.CHTENIE_SCHBI(vals, 4);
		test_res = true;
		for(int i = 0; i < 8; ++i)
			test_res = (test_vals[i] == vals[i]);
		QVERIFY((res == SUCCESS) && test_res);

		qDebug("CHTENIE_SCHBI #6 testing");//Проверка на успешность
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 4;
		vals.clear();
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.CHTENIE_SCHBI(vals, 4);
		test_res = true;
		for(int i = 0; i < 8; ++i)
			test_res = (test_vals[i] == vals[i]);
		QVERIFY((res == SUCCESS) && test_res);

		qDebug("CHTENIE_SCHBI #7 testing");//Проверка на успешность
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::receive_frames_count = 4;
		vals.clear();
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SCHBI;
		res = appobject.CHTENIE_SCHBI(vals, 4);
		test_res = true;
		for(int i = 0; i < 8; ++i)
			test_res = (test_vals[i] == vals[i]);
		QVERIFY((res == SUCCESS) && test_res);
	}
	void KONTROL_SP_test()
	{
		QVariantList etalons;
		int res = SUCCESS;
		qDebug("KONTROL_SP #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "ВТФ";
		res = appobject.KONTROL_SP(0, 0, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SP #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_SP(10000, 0, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SP #3 testing");//Проверка на неправильное количество данных эталонов
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_SP(17, 0, QVariantList() << 0xAD << 0xDF);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SP #4 testing");//Проверка на неравенство
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SPEC_INF;
		etalons.clear();
		for(int i = 0; i < 32; ++i)
			etalons.push_back(i % 6);
		res = appobject.KONTROL_SP(3, 0, etalons);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SP #5 testing");//Проверка на равенство
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SPEC_INF;
		etalons.clear();
		for(int i = 0; i < 32; ++i)
			etalons.push_back(i);
		res = appobject.KONTROL_SP(3, 0, etalons);
		QVERIFY(res == SUCCESS);

		qDebug("KONTROL_SP #6 testing");//Проверка на неравенство
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SPEC_INF;
		etalons.clear();
		for(int i = 0; i < 32; ++i)
			etalons.push_back(i % 6);
		res = appobject.KONTROL_SP(3, 0, etalons);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_SP #7 testing");//Проверка на равенство
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::receive_frames_count = 3;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SPEC_INF;
		etalons.clear();
		for(int i = 0; i < 32; ++i)
			etalons.push_back(i);
		res = appobject.KONTROL_SP(3, 0, etalons);
		QVERIFY(res == SUCCESS);
	}
	void POKAZAT_KADR_test()
	{
		int res = SUCCESS;
		qDebug("POKAZAT_KADR #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.POKAZAT_KADR(0, 0, 0);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #2 testing");//Проверка на превышение допустимого числа кадров(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 15;
		res = appobject.POKAZAT_KADR(10000, 0, 0);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #3 testing");//Проверка на недопустимые номер строки(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 15;
		res = appobject.POKAZAT_KADR(10, 0, 1);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #4 testing");//Проверка на недопустимые номер байта(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 15;
		res = appobject.POKAZAT_KADR(10, 5, 9999);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #5 testing");//Проверка на недопустимые номер байта(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 15;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SHOW;
		res = appobject.POKAZAT_KADR(10, 5, 2);
		QVERIFY(res == SUCCESS);

	}
	void PRINYAT_VCH_test()
	{
		int res = SUCCESS;
		qDebug("PRINYAT_VCH #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "";
		res = appobject.PRINYAT_VCH(0);
		QVERIFY(res == LOGIC_ERROR);
		
		qDebug("PRINYAT_VCH #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ8";
		res = appobject.PRINYAT_VCH(100000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("PRINYAT_VCH #3 testing");//Проверка на отсутствие информации в режиме ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 0;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("PRINYAT_VCH #4 testing");//Проверка на отсутствие информации в режимах отличных от ПИ8
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 0;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на отсутствие начала одного из кадров в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("PRINYAT_VCH #5 testing");
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 8;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_START_FRAME;
		res = appobject.PRINYAT_VCH(5);
		QVERIFY(res == LOGIC_ERROR);
		
		//Проверка на неожиданное начало кадра в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("PRINYAT_VCH #6 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::UNXPECTED_FRAME_START;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на потерю начала следующего кадра в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("PRINYAT_VCH #7 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_NEXT_FRAME;
		res = appobject.PRINYAT_VCH(5);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на неожиданный конец массива данных в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("PRINYAT_VCH #8 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::UNXPECTED_ARRAY_END;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);
		
		//Проверка на правильную работу
		qDebug("PRINYAT_VCH #9 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_FRAME_ERROR;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == SUCCESS);
	}
private:
	MApplication appobject;
	OMNIBUSModuleDevice::noError omnibus_no_error;
	OMNIBUSModuleDevice::throwError omnibus_throw_error;
};