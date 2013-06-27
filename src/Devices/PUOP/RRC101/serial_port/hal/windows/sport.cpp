/*!
* @file
* Windows implementation of the serial port
*
* @version        2.0
* @author         Dmitry Barsky (dmitry_b@list.ru)
*
* <b>Reversion history:</b>
*         - 1.0: Project sarted
*         - 2.0: Restore port settings on close
*/
#include <stdio.h>
#ifndef __WIN32__
	#error "You can't include linux implementation in windows project"
#endif

/*!
*  @brief Constructor.
*
*  Consrtuctor does not take any parameters.
*  By default port name is set to Com1. All other settings should be
*  made by SetPortName() and SetPortSettings() functions
*
*  @return nothing.
*  @see SetPortName() and SetPortSettings()
*/
CSerialPort::CSerialPort()
{
this->is_open=false;
this->port_name=COM1;
this->use_custom_name=false;
}
//---------------------------------------------------------------------------

/*!
*  @brief Destructor.
*
*  Destroys a CSerialPort object and frees its memory.
*  Do not use ~CSerialPort() directly. Use delete instead.
*
*  @return nothing.
*/
CSerialPort::~CSerialPort()
{
if (this->is_open)
        {
        this->ClosePort();
        }
}
//---------------------------------------------------------------------------

/*!
*  @brief Opens serial port that was set up by SetPortName function.
*
*  Opens serial port that was set up by SetPortName function.
*  You should call this function after SetPortName() and before SetPortSettings()
*
*  @return nothing.
*  @see ClosePort() SetPortName() SetPortSettings()
*/
int16_t CSerialPort::OpenPort()
{
char name[20];

if (this->is_open)
        {
        this->ClosePort();
        }

switch (this->port_name)
        {
        case COM1:
                strcpy(name,"COM1");
                break;
        case COM2:
                strcpy(name,"COM2");
                break;
        case COM3:
                strcpy(name,"COM3");
                break;
        case COM4:
                strcpy(name,"COM4");
                break;
        case COM5:
                strcpy(name,"COM5");
                break;
        case COM6:
                strcpy(name,"COM6");
                break;
        case COM7:
                strcpy(name,"COM7");
                break;
        case COM8:
                strcpy(name,"COM8");
                break;
         }

if (this->use_custom_name)
        {
        strcpy(name,this->custom_port_path);
        }
else    {
	strcpy(this->custom_port_path,name);
	}

this->port_hanlde=CreateFileA(
                name,
		GENERIC_READ | GENERIC_WRITE,
		0,            // comm devices must be opened w/exclusive-access
		NULL,         // no security attributes
		OPEN_EXISTING,// comm devices must use OPEN_EXISTING
		0,            //
		NULL          // hTemplate must be NULL for comm devices
                );
if (this->port_hanlde==INVALID_HANDLE_VALUE)
        {
        this->is_open=false;
        return 0;
        }
else
        {
        this->is_open=true;
        this->ClearInputBuffer();
        return 1;
        }
}
//---------------------------------------------------------------------------

/*!
*  @brief Closes serial port that was previously opened by OpenPort() function.
*
*  Closes serial port that was previously opened by OpenPort() function.
*  You should call this function after you finish working with serial port. This function
*  will restore all settings that you've changed
*
*  @return 1 on success 0 otherwise.
*  @see OpenPort() SetPortName() SetPortSettings()
*/
int16_t CSerialPort::ClosePort()
{
if (!this->is_open)
        {
        return 1;
        }

this->ClearInputBuffer();

if (CloseHandle(this->port_hanlde))
        {
        this->is_open=false;
        return 1;
        }
else
        {
        return 0;
        }
}
//---------------------------------------------------------------------------

/*!
*  @brief Sets serial port name to one of the predefined CommPortName values.
*  @param[in]  name   desired port name.
*
*  Sets serial port name to one of the predefined CommPortName values.
*  You should call this function before OpenPort() and before SetPortSettings().
*
*  @return 1 on success 0 otherwise.
*  @see OpenPort() SetPortSettings()
*/
int16_t CSerialPort::SetPortName(CommPortName name)
{
this->port_name=name;
this->use_custom_name=false;
return 1;
}
//---------------------------------------------------------------------------

/*!
*  @brief Sets custom serial port name.
*  @param[in]  file_name   desired port name string.
*
*  Sets custom serial port name.Some times it is nesessary to open some unusual devise such as dev/cua0 or COM25
*  You should call this function before OpenPort() and before SetPortSettings().
*  @warning
*  Using this code may make your programm not crossplatform. think hard before use it
*  @return 1 on success 0 otherwise.
*  @see OpenPort() SetPortSettings()
*/
int16_t CSerialPort::SetPortName(char * file_name)
{
if (strlen(file_name)>(MAX_COMM_PORT_FILE_PATH-1))
        {
        return 0;
        }
strcpy(this->custom_port_path,file_name);
this->use_custom_name=true;
return 1;
}
//---------------------------------------------------------------------------

/*!
*  @brief Sets serial port settings.
*
*  @param[in]  br   baud rate.
*  @param[in]  bs   byte size.
*  @param[in]  par  parity.
*  @param[in]  sb   stop bits.
*  @param[in]  fl_ctl   flow control.
*  @param[in]  ReadIntervalTimeout see description below
*  @param[in]  ReadTotalTimeoutMultiplier see description below
*  @param[in]  ReadTotalTimeoutConstant see description below
*
*  You should call this function after OpenPort() function. Because you can only upply settings on
*  the opened port. Timing values are platform depended. I recommend to set ReadIntervalTimeout=0xFFFFFFFF,
*  ReadTotalTimeoutMultiplier=0 and ReadTotalTimeoutConstant=0. This will put serial port to the
*  asycronios I/O mode. If you want to set them to other values please check code bellow to see platform depended issues
*
*  @code
*  #idef __WIN32__
*  COMMTIMEOUTS timeouts;
*  timeouts.ReadIntervalTimeout=ReadIntervalTimeout;
*  timeouts.ReadTotalTimeoutMultiplier=ReadTotalTimeoutMultiplier;
*  timeouts.ReadTotalTimeoutConstant=ReadTotalTimeoutConstant;
*  if( !SetCommTimeouts(this->port_hanlde,&timeouts))
*        {
*        return 0;
*        }
*  #else
*  if ( (ReadIntervalTimeout==0xFFFFFFFF)&&(ReadTotalTimeoutMultiplier==0)&&(ReadTotalTimeoutConstant==0) ) //non blocking I/O
*        {
*        _fd_flags = this->old_flags; //save previous flags before we set new ones
*        _fd_flags|=O_NONBLOCK;
*        if (fcntl(this->fd, F_SETFD, _fd_flags) == -1)
*                {
*                return 0;
*                }
*        }
*        else
*                {
*                newtio.c_cc[VTIME]    = ReadTotalTimeoutConstant;
*                newtio.c_cc[VMIN]     = 0;
*                }
*  #endif
*  @endcode
*  @return 1 on success 0 otherwise.
*  @see OpenPort() SetPortName()
*/
int16_t CSerialPort::SetPortSettings(CommPortBaudRate br,CommPortByteSize bs,CommPortParity par,CommPortStopBits sb,CommPortFlowControl fl_ctl,u_int32_t ReadIntervalTimeout,u_int32_t ReadTotalTimeoutMultiplier,u_int32_t ReadTotalTimeoutConstant)

{
int baud;
char BCBString[256];
strcpy(BCBString,"");

if (!this->is_open)
        {
        return 0;
        }

COMMCONFIG cPort;
COMMTIMEOUTS timeouts;
DWORD s=sizeof(COMMCONFIG);

if( !GetCommConfig(this->port_hanlde,&cPort,&s) )
        {
        return 0;
        }

if( !GetCommTimeouts(this->port_hanlde,&timeouts))
        {
        return 0;
        }

switch (br)
        {
        case BR_110:
                baud=110;
                break;
        case BR_300:
                baud=300;
                break;
        case BR_600:
                baud=600;
                break;
        case BR_1200:
                baud=1200;
                break;
        case BR_2400:
                baud=2400;
                break;
        case BR_4800:
                baud=4800;
                break;
        case BR_9600:
                baud=9600;
                break;
        case BR_14400:
                baud=14400;
                break;
        case BR_19200:
                baud=19200;
                break;
        case BR_38400:
                baud=38400;
                break;
        case BR_56000:
                baud=56000;
                break;
        case BR_57600:
                baud=57600;
                break;
        case BR_115200:
                baud=115200;
                break;
        case BR_128000:
                baud=128000;
                break;
        case BR_256000:
                baud=256000;
                break;
        }

sprintf(BCBString,"baud=%d parity=N data=8 stop=1",baud); //use fake values for building DCB

if (!BuildCommDCBA(BCBString,&cPort.dcb))
        {
        return 0;
        }

cPort.dcb.ByteSize=bs;
cPort.dcb.Parity=par;
cPort.dcb.StopBits=sb;

switch (fl_ctl)
	{
	case FC_HARD:
        cPort.dcb.fInX=FALSE;
        cPort.dcb.fOutX=FALSE;

        cPort.dcb.fOutxDsrFlow=TRUE;
        cPort.dcb.fOutxCtsFlow=TRUE;

        cPort.dcb.fDtrControl=DTR_CONTROL_HANDSHAKE;
        cPort.dcb.fRtsControl=RTS_CONTROL_HANDSHAKE;
    	break;

	case FC_SOFT:
        cPort.dcb.fInX=TRUE;
        cPort.dcb.fOutX=TRUE;

        cPort.dcb.fOutxDsrFlow=FALSE;
        cPort.dcb.fOutxCtsFlow=FALSE;

        cPort.dcb.fDtrControl=DTR_CONTROL_ENABLE;
        cPort.dcb.fRtsControl=RTS_CONTROL_ENABLE;
        break;

	case FC_NO:
        cPort.dcb.fInX=FALSE;
        cPort.dcb.fOutX=FALSE;

        cPort.dcb.fOutxDsrFlow=FALSE;
        cPort.dcb.fOutxCtsFlow=FALSE;

        cPort.dcb.fDtrControl=DTR_CONTROL_ENABLE;
        cPort.dcb.fRtsControl=RTS_CONTROL_ENABLE;
		break;
	}

timeouts.ReadIntervalTimeout=ReadIntervalTimeout;
timeouts.ReadTotalTimeoutMultiplier=ReadTotalTimeoutMultiplier;
timeouts.ReadTotalTimeoutConstant=ReadTotalTimeoutConstant;

if(!SetCommConfig(this->port_hanlde,&cPort,s) )
        {
        return 0;
        }
if(!SetCommTimeouts(this->port_hanlde,&timeouts))
        {
        return 0;
        }
return 1;
}
//---------------------------------------------------------------------------

/*!
*  @brief Performs synchronous read from the port.
*
*  @param[in,out]  buf   pointer to the read buffer.
*  @param[in]  size number of bytes you want to read from port.
*
*  Perform synchronous read operation. This operation is non blocking if you set serial port
*  timeouts to the values recommended in SetPortSettings() function description. Otherwise this
*  function is blocking.
*  @return number of bytes actually read from port (may be 0) or  -1 on error. Check errno for details
*  @see SyncSendToPort()
*/
ssize_t CSerialPort::SyncReadFromPort(u_int8_t *buf, size_t size)
{
if (!this->is_open)
        {
        return 0;
        }

DWORD rez;
ReadFile(this->port_hanlde,buf,size,&rez,NULL);
return rez;
}
//---------------------------------------------------------------------------

/*!
*  @brief Performs synchronous write to the port.
*
*  @param[in]  buf   pointer to the write buffer.
*  @param[in]  size number of bytes you want to read from port.
*
*  Perform synchronous write operation. This operation is non blocking if you set serial port
*  timeouts to the values recommended in SetPortSettings() function description. Otherwise this
*  function is blocking.
*  @return number of bytes actually written (may be 0) or  -1 on error. Check errno for details.
*  @see SyncReadFromPort().
*/
ssize_t CSerialPort::SyncSendToPort(u_int8_t *buf, size_t size)
{
if (!this->is_open)
        {
        return 0;
        }

DWORD rez;
WriteFile(this->port_hanlde,buf,size,&rez,NULL);
return u_int32_t(rez);
}
//---------------------------------------------------------------------------

/*!
*  @brief Checks port open state.
*
*  Checks port open state.
*  @return 1 if serial port is open and 0 if not.
*  @see OpenPort() SetPortName().
*/
u_int8_t CSerialPort::IsOpen()
{
return this->is_open;
}
//---------------------------------------------------------------------------

/*!
*  @brief Clears serial port buffer.
*
*  Clears serial port buffer.
*  @return 1 on success 0 otherwise.
*/
u_int8_t CSerialPort::ClearInputBuffer()
{
if (!this->is_open)
        {
        return 0;
        }

if (PurgeComm(this->port_hanlde,PURGE_RXABORT|PURGE_TXABORT |PURGE_RXCLEAR| PURGE_TXCLEAR)==0)
        {
        return 0;
        }
FlushFileBuffers(this->port_hanlde);
return 1;
}
//---------------------------------------------------------------------------

