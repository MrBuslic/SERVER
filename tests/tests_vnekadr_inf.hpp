#include <QtTest/QtTest>
#include "application.h"

class VneKadrInfTester : public QObject
{
	Q_OBJECT
public:
	VneKadrInfTester()
	{
		std::locale::global(std::locale(""));

		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

		OMNIBUSModuleDevice::err = &omnibus_no_error;
	}
private slots:
	void KONTROL_NALICHIYA_GSCH_test()
	{
		int res = 0;
		qDebug("KONTROL_NALICHIYA_GSCH #1 testing");//Проверка на неправильные ОКи(УПИ 14Р733 выключено или неисправно)
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0021 << 0x0020 << 0x0021 << 0x0020;
		res = appobject.KONTROL_NALICHIYA_GSCH(0, 1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);
		
		qDebug("KONTROL_NALICHIYA_GSCH #2 testing");//Проверка на неправильные ОКи(Не установлен режим РБК)
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0410 << 0x0090 << 0x00e0 << 0x00f0;
		res = appobject.KONTROL_NALICHIYA_GSCH(0, 1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_NALICHIYA_GSCH #3 testing");//Проверка на ошибку(не все биты равны 1 и не наличие )
		OLSModuleDevice::gen_normal_vals = false;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_NALICHIYA_GSCH(0, 1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_NALICHIYA_GSCH #4 testing"); //Проверка на ошибку(все биты равны 1 и наличие)
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_NALICHIYA_GSCH(1, 1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_NALICHIYA_GSCH #5 testing");//Проверка на норму(не все биты равны 1 и наличие )
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_NALICHIYA_GSCH(1, 1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_NALICHIYA_GSCH #6 testing"); //Проверка на норму(все биты равны 1 и не наличие)
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_NALICHIYA_GSCH(0, 1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);
	}
	void KONTROL_GSCH_14R733_test()
	{
		int res = 0;
		qDebug("KONTROL_GSCH_14R733 #1 testing");//Проверка на неправильные ОКи(УПИ 14Р733 выключено или неисправно)
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0021 << 0x0020 << 0x0021 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);
		
		qDebug("KONTROL_GSCH_14R733 #2 testing");//Проверка на неправильные ОКи(Не установлен режим РБК)
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0410 << 0x0090 << 0x00e0 << 0x00f0;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_GSCH_14R733 #3 testing");//Проверка на статистический контроль не норма
		OLSModuleDevice::gen_normal_vals = false;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTROL_GSCH_14R733 #4 testing"); //Проверка на статистический контроль норма
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0020 << 0x0020 << 0x0020 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == SUCCESS);
	}
	void KONTR_SINXR_BKOI_test()
	{
		int res = 0;
		qDebug("KONTR_SINXR_BKOI #1 testing");//Проверка на правильности обработки результата оператора чтения ОКов
		OMNIBUSModuleDevice::test_val.clear();

		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTR_SINXR_BKOI #2 testing");//Проверка на неправильно включенный МБК-04
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x1003;

		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTR_SINXR_BKOI #3 testing");//Проверка на неправильный режим (режим ВТФ)
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x001E;

		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("KONTR_SINXR_BKOI #4 testing");//Проверка на неправильный режим (включены оба режима ПИ8 и ПИ15)
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000E;

		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на норму
		qDebug("KONTR_SINXR_BKOI #5 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;
	
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == SUCCESS);

		/*Проверка на неготовность данных ТИ (зависимости на ТИ не проходят)*/
		qDebug("KONTR_SINXR_BKOI #6 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xE;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка 
		готовность ТИ 
		отрицательный результат сравнения ТИ 
		норма: СИ, КИ и СР */
		qDebug("KONTR_SINXR_BKOI #7 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 758, 1.6));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;

		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка 
		норма: ТИ, КИ и СР
		не готовность СИ*/
		qDebug("KONTR_SINXR_BKOI #8 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xD;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка 
		норма ТИ, КИ и СР, СИ + ТИ(задержка фронта)
		готовность СИ 
		отрицательный результат сравнения: СИ*/
		qDebug("KONTR_SINXR_BKOI #9 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 23, 578, 1.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);


		/*Проверка:
		норма: ТИ, СИ, КИ и СР
		отрицательный результат сравнения: СИ + ТИ(задержка фронта) */
		qDebug("KONTR_SINXR_BKOI #10 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(43, 42, 578, 8.8));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), и СР
		не готовность КИ */
		qDebug("KONTR_SINXR_BKOI #11 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;

		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xB;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), СР КИ + ТИ(задержка фронта)
		готовность КИ
		отрицательный результат сравнения: КИ*/
		qDebug("KONTR_SINXR_BKOI #12 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 1.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(194, 45, 543, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ и СР
		отрицательный результат сравнения: КИ + ТИ(задержка фронта)*/
		qDebug("KONTR_SINXR_BKOI #13 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(46, 45, 603, 9.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 32, 570, 2.3));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта)
		не готовность СР */
		qDebug("KONTR_SINXR_BKOI #13 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0x7;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта), СР + ТИ(задержка фронта), СР + ТИ(задержка среза)
		готовность СР 
		отрицательный результат сравнения: СР*/

		qDebug("KONTR_SINXR_BKOI #14 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(203, 37, 700, 1.4));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(209, 44, 573, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(207, 29, 499, 2.4));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ, СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта), CР, СР + ТИ(задержка среза)
		отрицательный результат сравнения: СР + ТИ(задержка фронта)*/

		qDebug("KONTR_SINXR_BKOI #15 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(52, 51, 603, 8.0));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(307, 29, 499, 2.4));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ, СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта), CР, СР + ТИ(задержка фронта)
		отрицательный результат сравнения: СР + ТИ(задержка среза)*/

		qDebug("KONTR_SINXR_BKOI #16 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 30, 568, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(210, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(206, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 44, 573, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(215, 37, 548, 2.6));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 51, 603, 2.5));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(107, 29, 499, 2.4));//СР + ТИ(задержка среза)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);
	}
	void KONTROL_VYX_BRTK_test()
	{
		int res = 0;
		qDebug("KONTROL_VYX_BRTK #1 testing");//Проверка на неправильно включенный МБК-04
		OSC5Module::test_buffers.clear();

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000B;

		res = appobject.KONTROL_VYX_BRTK();
		QVERIFY(res == LOGIC_ERROR);
		////////////////////////////////////////////////////////////////////////
		
		qDebug("KONTROL_VYX_BRTK #2 testing");//Проверка на неправильно выставленный режим
		OSC5Module::test_buffers.clear();

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0002;

		res = appobject.KONTROL_VYX_BRTK();
		QVERIFY(res == LOGIC_ERROR);
		////////////////////////////////////////////////////////////////////////

		qDebug("KONTROL_VYX_BRTK #3 testing");//Проверка на отрицательный результат сравнения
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

		qDebug("KONTROL_VYX_BRTK #4 testing");//Проверка на положительный результат сравнения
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
	//КИАК
	void KONTROL_KIAK_NEP_test()
	{
		QString imya = "РЕЗМК2";
		MDSModuleDevice::telemetry_test = 3;
		OMNIBUSModule::Apply_command_res	= true;
		OMNIBUSModuleDevice::test_val = QList<class QVariant>();
		OMNIBUSModuleDevice::test_val << 0x010 << 0x010 << 0x0108 << 0x0108 << 0x0200 << 0x0200;
		appobject.KONTROL_KIAK_NEP(imya);
	}
private:
	MApplication appobject;
	OMNIBUSModuleDevice::noError omnibus_no_error;
	OMNIBUSModuleDevice::throwError omnibus_throw_error;

};
