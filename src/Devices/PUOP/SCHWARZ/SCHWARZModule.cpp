#include "SCHWARZModule.h"
#pragma warning (push, 0) 
#include <rssmf.h>
#include <rssmf_utility.h>
#pragma warning (pop) 
#include <QTextCodec>
#include <bitset>

bool SCHWARZModule::found = false;

bool SCHWARZModule::selfTest(const QString& device)
{
	/*
	if(!switchDevice(device))
		return false;

	char tmp_str[SCHWARZModuleDevice::max_buf_size];

	ViInt16 test_res;

	err_msg = device;

	if(rssmf_self_test((**this)->handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";

	return true;
	*/

	try
	{
		switchDevice(device);
		bool res = (**this)->selfTest();
		if (res)
		{
			err_msg = QString("%1 протестирован успешно").arg(device);

			(**this)->tested = true;
		}
		return res;
	}
	catch (std::exception& err)
	{
		err_msg = err.what();
		return false;
	}
}

bool SCHWARZModuleDevice::selfTest()
{
	rs_socket.readAll();
	rs_socket.write("*TST?\r\n");
	rs_socket.waitForBytesWritten(3000);
	Sleep(100);
	rs_socket.waitForReadyRead(3000);
	QString tmp = rs_socket.readAll();
	bool tmp_ok;
	if ((tmp.toInt(&tmp_ok) != 0)||!tmp_ok)
		throw SCHWARZ_Err(tmp.toStdString().c_str(), 1);
	return true;
}

SCHWARZModule::SCHWARZModule()
{
	RenewDevices();
	found = true;
}

void SCHWARZModule::RenewDevices()
{
	/*const int NRPZ_MODEL_CODE = 0x0016;
	SearchDevices<NRPZModuleDevice>("NRP-Z", NRPZ_MODEL_CODE);
	*/
	AddDevice<SCHWARZModuleDevice>("Rohde Schwarz", "*");
}
#define CHECKERR_CU(fCal) if (rssmf_status = (fCal), rssmf_status < VI_SUCCESS) \
    return 1;


#define RSSMF_REVISION          "Rev 2.20.0, 11/2011, CVI 2009" /* Instrument driver revision */
#define BUFFER_SIZE             2048L    /* File I/O buffer size */

#define RSSMF_DEFAULT_TIMEOUT   10000   /* Default Timeout value in ms (10 sec) */

ViStatus SCHWARZModuleDevice::rssmf_init2(ViRsrc  resourceName,
    ViBoolean   idQuery,
    ViBoolean   resetDevice,
    ViSession*  instrSession)
{

	   ViStatus            rssmf_status = VI_SUCCESS;
    ViSession           rmSession = 0;
    ViChar              buffer[BUFFER_SIZE] = "";
    rssmf_instrRange    instrPtr = NULL;

    /* --- Set standard "C" locale --- */
    {
       char *locale;

       locale = setlocale(LC_ALL, "C");
    }
    
    /*- Open instrument session ---------------------------------------------*/
    CHECKERR( viOpenDefaultRM (&rmSession));

    if ((rssmf_status = viOpen (rmSession, resourceName, VI_LOAD_CONFIG,
                                 VI_NULL, instrSession)) < 0)
    {
        (void)viClose (rmSession);
        return rssmf_status;
    }

    /* Determine if the structure has been initialized for the current VISA  */
    /* Session and malloc if it has not.                                     */

    if (instrPtr == NULL)
        instrPtr = static_cast<rssmf_instrRange>(calloc (1, sizeof (struct rssmf_statusDataRanges)));
        

    CHECKERR( viSetAttribute (*instrSession, VI_ATTR_USER_DATA, (ViAttrState)instrPtr));

    /*- Configure VISA Formatted I/O ----------------------------------------*/
    CHECKERR( viSetAttribute (*instrSession, VI_ATTR_TMO_VALUE,
                                 RSSMF_DEFAULT_TIMEOUT));
    CHECKERR( viSetBuf (*instrSession, (ViUInt16) (VI_READ_BUF|VI_WRITE_BUF), 4000));
    CHECKERR( viSetAttribute (*instrSession, VI_ATTR_WR_BUF_OPER_MODE,
                                 VI_FLUSH_ON_ACCESS));
    CHECKERR( viSetAttribute (*instrSession, VI_ATTR_RD_BUF_OPER_MODE,
                                 VI_FLUSH_ON_ACCESS));

    /* -------------------------------------------------------------------- */
    /* Drawback of Agilent VISA is patched by adding extra termination      */
    /* character "\n" to each I/O operation                                 */
    /*                                                                      */
    /* VI_ATTR_SEND_END_EN will stay with this attribute set to VI_TRUE     */
    /* -------------------------------------------------------------------- */

    CHECKERR( viSetAttribute (*instrSession, VI_ATTR_SEND_END_EN, VI_FALSE));

    // read/reset ESR which may still indicate device dependent error from 
    // previous handling!
    //(void) rssmf_checkStatus(*instrSession);
    
    /*- Identification Query ------------------------------------------------*/

    //With remote control via Ethernet, remote control is not automatically
    //set by means of a command. The instrument must be explicitly set to
    //the REMOTE state, e.g. by sending the intf command &GTR
    CHECKERR (viPrintf (*instrSession, "&GTR\r\n"));


     if (idQuery != VI_FALSE)
     {
         CHECKERR( viQueryf (*instrSession, "*IDN?\r\n","%*[^,],%[^,]",
                                buffer));

         /* Check if instrument is supported or not */
         if (strstr(buffer, "SMF") == NULL)
             return 2;//rssmf_initCleanUp (rmSession, instrSession, VI_ERROR_FAIL_ID_QUERY);
     }

        /* Check if instrument is supported or not */
     
    /*- Reset instrument ----------------------------------------------------*/
    if (resetDevice != VI_FALSE)
	{
        CHECKERR( rssmf_reset (*instrSession));
	}
    else  /*- Send Default Instrument Setup ---------------------------------*/
	{
        //CHECKERR( rssmf_defaultInstrSetup (*instrSession));
	}

    return rssmf_status;


}

void SCHWARZModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	rssmf_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw SCHWARZ_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void SCHWARZModuleDevice::deinit()
{
	//rssmf_close(handler);
	rs_socket.close();
}

void SCHWARZModuleDevice::init()
{
	/*
	//int err = rssmf_init("TCPIP0::10.44.4.22::inst0::INSTR", 0, 0, &handler);
	int err = rssmf_init2("TCPIP0::10.44.4.22::inst0::INSTR", 0, 0, &handler);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка инициализации 0x%X (%s)", err);
	///todo INIT
	*/
	
	rs_socket.connectToHost("10.44.4.22",5025); //FIXME: Oleg: hardcoded addr?
	if (!rs_socket.waitForConnected(5000))
		throw SCHWARZ_Err(QString("ШВАРЦ: ошибка соединения %1").arg(rs_socket.error()).toUtf8(), rs_socket.error());
		
}

SCHWARZModuleDevice::~SCHWARZModuleDevice()
{
	deinit();
}

SCHWARZModuleDevice::SCHWARZModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

void SCHWARZModuleDevice::set_power(double _power)
{
	power = _power;
	/*
	
	int err = rssmf_SetRFAttenuation(handler, _power);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка установки мощности 0x%X (%s)", err);
		*/
	
	rs_socket.write(QString("SOUR:POW:ATT %1\r\n").arg(_power).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных при"
		" задании мощности %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
	

}

void SCHWARZModuleDevice::set_chan_on()
{
	/*
	int err = rssmf_SetOutputState(handler, true);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка подключения выхода 0x%X (%s)", err);
		*/
	
	rs_socket.write("OUTP ON\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных при"
		" включении выхода %1 %2").arg(rs_socket.error())\
		.arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
	
}

void SCHWARZModuleDevice::set_chan_off()
{
	/*
	int err = rssmf_SetOutputState(handler, false);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка подключения выхода 0x%X (%s)", err);
		*/
	
	rs_socket.write("OUTP OFF\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи "
		"данных при выключении выхода %1 %2")\
		.arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
	
}

void SCHWARZModuleDevice::set_freq(double _freq)
{
	/*
	int err = rssmf_SetRFFrequency(handler, _freq);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка установки частоты 0x%X (%s)", err);
	*/
	rs_socket.write("SOUR:FREQ:MODE FIX\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи "
		"данных при активации постоянной частоты %1 %2")\
		.arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
	rs_socket.write(QString("SOUR:FREQ:FIX %1\r\n").arg(_freq).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи "
		"данных при конфигурации мощности %1 %2")\
		.arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
	
}

void SCHWARZModuleDevice::config_list(QList<double> _freqs)
{
	/*
	int err = rssmf_SetRFFrequency(handler, _freq);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка установки частоты 0x%X (%s)", err);
	*/
	/*
	rs_socket.write("SOUR:LIST:SEL 'var//Lists/Listmode/list_kpi'\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных "
		"при выборе списка %1 %2").arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);
	*/
	rs_socket.write("SOUR:FREQ:MODE LIST\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных "
		"при активации списка %1 %2").arg(rs_socket.error())\
		.arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);


	rs_socket.write("SOUR:LIST:TRIG:SOUR SING\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных "
		"при конфигурации однократного запуска списка %1 %2")\
		.arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);

	rs_socket.write(QString("SOUR:LIST:DWEL %1\r\n").arg(/*1e-3*/0.2).toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных "
		"при конфигурации частоты выдачи %1 %2")\
		.arg(rs_socket.error()).arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
	
	QString freq_str = "SOUR:LIST:FREQ ";
	QString pow_str = "SOUR:LIST:POW ";

	for (int i =0; i<_freqs.count(); ++i)
	{
		freq_str += QString("%1Hz, ").arg(_freqs[i],0,'f',3);
		pow_str += QString("%1dBm, ").arg(-power,0,'f',3);
	}

	freq_str.chop(2);
	freq_str+="\r\n";
	pow_str.chop(2);
	pow_str+="\r\n";

	rs_socket.write(freq_str.toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных при "
		"конфигурации списка частот %1 %2").arg(rs_socket.error())\
		.arg(rs_socket.errorString()).toLocal8Bit(), 1);
	Sleep(50);
	rs_socket.write(pow_str.toLatin1());
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных при "
		"конфигурации списка мощности %1 %2").arg(rs_socket.error())\
		.arg(rs_socket.errorString()).toLocal8Bit(), 1);
	Sleep(50);


}

void SCHWARZModuleDevice::start_list()
{
	/*
	int err = rssmf_SetRFFrequency(handler, _freq);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка установки частоты 0x%X (%s)", err);
	*/
	rs_socket.write("SOUR:LIST:TRIG:EXEC\r\n");
	if (!rs_socket.waitForBytesWritten(3000))
		throw SCHWARZ_Err(QString("ШВАРЦ: Ошибка передачи данных при "
		"запуске списка %1 %2").arg(rs_socket.error()).\
		arg(rs_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(100);
}
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


void SCHWARZModule::set_freq(int _code_0, int _code_1, int _code_p)
{
	freqs.clear();
	freqs.insert(SCHWARZ_P, _code_p * 50.0 + 2e+9);
	freqs.insert(SCHWARZ_0, _code_0 * 50.0 + 2e+9);
	freqs.insert(SCHWARZ_1, _code_1 * 50.0 + 2e+9);
}

void SCHWARZModule::set_power(double _power)
{
	(**this)->set_power(_power);
}

void SCHWARZModule::send_kpi(unsigned char* msg)
{
	QList <double> kpi_freqs;
	kpi_freqs << freqs[SCHWARZ_P];

	for (int i=0; i<16; i++)
	{
		std::bitset<8> val = (msg[i]);
		for (int j=0; j<8; j++)
		{
			if ((msg[i] & (1 << j) ) == 0)
				kpi_freqs << freqs[SCHWARZ_0];
			else
				kpi_freqs << freqs[SCHWARZ_1];
			kpi_freqs << freqs[SCHWARZ_P];
		}
	}
	(**this)->config_list(kpi_freqs);
	(**this)->start_list();
}

void SCHWARZModule::set_signal(SCHWARZ_SIG _signal)
{
	(**this)->set_freq(freqs[_signal]);
}