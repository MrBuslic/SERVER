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
	void KONTROL_SP_test()
	{
		int res = SUCCESS;
	/*	qDebug("POKAZAT_KADR #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "ВТФ";
		res = appobject.KONTROL_SP(0, 0, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #2 testing");//Проверка на превышение допустимого числа кадров(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_SP(10000, 0, QVariantList());
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #3 testing");//Проверка на неправильное количество данных эталонов
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		res = appobject.KONTROL_SP(17, 0, QVariantList() << 0xAD << 0xDF);
		QVERIFY(res == LOGIC_ERROR);*/

		qDebug("POKAZAT_KADR #4 testing");//Проверка на неправильное количество данных эталонов
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SPEC_INF;
		QVariantList etalons;
		for(int i = 0; i < 32; ++i)
			etalons.push_back(i % 6);
		res = appobject.KONTROL_SP(17, 0, etalons);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("POKAZAT_KADR #5 testing");//Проверка на правильность данных
		MKPRMModuleDevice::mode = "ПИ15";
		MKPRMModuleDevice::receive_frames_count = 17;
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SPEC_INF;
		etalons.clear();
		for(int i = 0; i < 32; ++i)
			etalons.push_back(i);
		res = appobject.KONTROL_SP(17, 0, etalons);
		QVERIFY(res == SUCCESS);
	}
	void POKAZAT_KADR_test()
	{
		int res = SUCCESS;
		qDebug("POKAZAT_KADR #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "TEST";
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
		MKPRMModuleDevice::receive_frames_test  = MKPRMModuleDevice::SHOW_KADR;
		res = appobject.POKAZAT_KADR(10, 5, 2);
		QVERIFY(res == SUCCESS);

	}
	void PRINYAT_VCH_test()
	{
		int res = SUCCESS;
		qDebug("REZHIM_KONTR_KADRA #1 testing");//Проверка на неправильный режим работы приемного тракта МКПА
		MKPRMModuleDevice::mode = "TEST";
		res = appobject.PRINYAT_VCH(0);
		QVERIFY(res == LOGIC_ERROR);
		
		qDebug("REZHIM_KONTR_KADRA #2 testing");//Проверка на превышение допустимого числа кадров
		MKPRMModuleDevice::mode = "ПИ8";
		res = appobject.PRINYAT_VCH(100000);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("REZHIM_KONTR_KADRA #3 testing");//Проверка на отсутствие информации в режиме ПИ8
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 0;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);

		qDebug("REZHIM_KONTR_KADRA #4 testing");//Проверка на отсутствие информации в режимах отличных от ПИ8
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 0;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на отсутствие начала одного из кадров в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("REZHIM_KONTR_KADRA #5 testing");
		MKPRMModuleDevice::mode = "ВТФ";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 8;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_START_FRAME;
		res = appobject.PRINYAT_VCH(5);
		QVERIFY(res == LOGIC_ERROR);
		
		//Проверка на неожиданное начало кадра в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("REZHIM_KONTR_KADRA #6 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::UNXPECTED_FRAME_START;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на потерю начала следующего кадра в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("REZHIM_KONTR_KADRA #7 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_NEXT_FRAME;
		res = appobject.PRINYAT_VCH(5);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на неожиданный конец массива данных в режиме ПИ8(другие режимы отличаются лишь подыгранными кадрами и значенями константных параметров)
		qDebug("REZHIM_KONTR_KADRA #8 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::UNXPECTED_ARRAY_END;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == LOGIC_ERROR);
		
		//Проверка на правильную работу
		qDebug("REZHIM_KONTR_KADRA #9 testing");
		MKPRMModuleDevice::mode = "ПИ8";
		MKPRMModuleDevice::cur_ready_state = 0;
		MKPRMModuleDevice::data_ready_bs = 1;
		MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_FRAME_ERROR;
		res = appobject.PRINYAT_VCH(10);
		QVERIFY(res == SUCCESS);
	}
	void KONTR_SINXR_BKOI_test()
	{
		/*int res = 0;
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

		//Проверка на неготовность данных ТИ, СИ, КИ и СР (зависимости на ТИ не проходят)
		/*qDebug("KONTR_SINXR_BKOI #5 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0x0;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);*/

		/*Проверка 
		готовность ТИ 
		отрицательный результат сравнения ТИ 
		не готовность на СИ, КИ и СР 
		(зависимости на ТИ не проходят)*/
		/*qDebug("KONTR_SINXR_BKOI #6 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;

		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0x1;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);*/

		/*Проверка 
		норма ТИ
		не готовность СИ, КИ и СР 
		(зависимости на ТИ не проходят)*/
	/*	qDebug("KONTR_SINXR_BKOI #7 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(120, 43, 578, 2.4));//ТИ

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0x1;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);*/

		/*Проверка 
		норма ТИ
		готовность СИ 
		отрицательный результат сравнения СИ и СИ + ТИ(задержка фронта) 
		не готовность КИ и СР 
		(зависимости на ТИ проходят)*/
		/*qDebug("KONTR_SINXR_BKOI #8 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(160, 43, 578, 2.4));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(160, 43, 578, 2.4));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(160, 42, 578, 2.3));//СИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0x3;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);


		/*Проверка:
		норма: ТИ и СИ 
		отрицательный результат сравнения СИ + ТИ(задержка фронта) 
		не готовность КИ и СР */
		/*qDebug("KONTR_SINXR_BKOI #9 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта) 
		не готовность КИ и СР */
		/*qDebug("KONTR_SINXR_BKOI #10 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;

		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта) 
		готовность КИ
		отрицательный результат сравнения КИ и КИ + ТИ(задержка фронта), КИ + СИ
		не готовность СР */
		/*qDebug("KONTR_SINXR_BKOI #11 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ
		отрицательный результат сравнения КИ + ТИ(задержка фронта), КИ + СИ
		не готовность СР*/
		/*qDebug("KONTR_SINXR_BKOI #12 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта)
		отрицательный результат сравнения КИ + СИ
		не готовность СР */
		/*qDebug("KONTR_SINXR_BKOI #13 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;

		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ, СИ, СИ + ТИ(задержка фронта), КИ, КИ + СИ
		отрицательный результат сравнения КИ + ТИ(задержка фронта)
		не готовность СР */

		/*qDebug("KONTR_SINXR_BKOI #14 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта), КИ + СИ
		не готовность СР */

		/*qDebug("KONTR_SINXR_BKOI #15 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ,СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта), КИ + СИ
		готовность СР 
		отрицательный результат сравнения СР, СР + ТИ(задержка фронта)*/

		/*qDebug("KONTR_SINXR_BKOI #16 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		/*Проверка:
		норма: ТИ, СИ, СИ + ТИ(задержка фронта), КИ, КИ + ТИ(задержка фронта), КИ + СИ, CР 
		отрицательный результат сравнения СР + ТИ(задержка фронта)*/

		/*qDebug("KONTR_SINXR_BKOI #17 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;

		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(180, 40, 498, 3.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;//маска
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);

		//Проверка на норму
		qDebug("KONTR_SINXR_BKOI #18 testing");
		OSC5Module::test_buffers.clear();
		OSC5Module::cur_buffer = 0;
	
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 40, 598, 2.2));//ТИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 44, 588, 2.7));//СИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(190, 42, 578, 2.3));//СИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(196, 37, 548, 2.6));//КИ
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(184, 45, 603, 2.1));//КИ + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(195, 41, 598, 2.2));//СР
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(179, 47, 608, 2.4));//СР + ТИ(задержка фронта)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(200, 43, 587, 2.5));//СР + ТИ(задержка среза)
		//Для КИ и СИ (nki && nsi)
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(189, 45, 608, 2.4));//КИ и СИ канал 1(КИ) 
		OSC5Module::test_buffers.push_back(OSC5Module::makeImp(193, 39, 587, 2.5));//КИ и СИ канал 1(СИ)

		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x000A;
		
		OSC5Module::cur_data_ready = 0;
		OSC5Module::data_ready = 0xFF;
		res = appobject.KONTR_SINXR_BKOI(1);
		QVERIFY(res == LOGIC_ERROR);*/

	}
	void KONTROL_GSCH_14R733_test()
	{
		int res = 0;
		qDebug("KONTROL_GSCH_14R733 #1 testing");//Проверка на неправильные ОКи
		OLSModuleDevice::gen_normal_vals = true;
		OMNIBUSModuleDevice::test_val.clear();
		OMNIBUSModuleDevice::test_val << 0x0021 << 0x0020 << 0x0021 << 0x0020;
		res = appobject.KONTROL_GSCH_14R733(1, QVariantList() << 2 << 3 << 4);
		QVERIFY(res == LOGIC_ERROR);
		
		qDebug("KONTROL_GSCH_14R733 #2 testing");//Проверка на неправильные ОКи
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
