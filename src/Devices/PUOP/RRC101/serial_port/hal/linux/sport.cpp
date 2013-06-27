/*!
* @file
* Linux implementation of the serial port
*
* @version        2.0
* @author         Dmitry Barsky (dmitry_b@list.ru)
*
* <b>Reversion history:</b>
*         - 1.0: Project sarted
*         - 2.0: Restore port settings on close
*/

#ifndef linux
        #error "You can't include windows implementation in linux project"
#else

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
this->use_custom_name=false;
this->port_name=COM1;
this->fd=0;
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
char name[MAX_COMM_PORT_FILE_PATH];

if (this->is_open)
        {
        this->ClosePort();
        }

switch (this->port_name)
        {
        case COM1:
                strcpy(name,"/dev/ttyS0");
                break;
        case COM2:
                strcpy(name,"/dev/ttyS1");
                break;
        case COM3:
                strcpy(name,"/dev/ttyS2");
                break;
        case COM4:
                strcpy(name,"/dev/ttyS3");
                break;
        case COM5:
                strcpy(name,"/dev/ttyS4");
                break;
        case COM6:
                strcpy(name,"/dev/ttyS5");
                break;
        case COM7:
                strcpy(name,"/dev/ttyS6");
                break;
        case COM8:
                strcpy(name,"/dev/ttyS7");
                break;
         }

if (this->use_custom_name)
        {
        strcpy(name,this->custom_port_path);
        }

this->fd = open(name, O_RDWR | O_NOCTTY | O_NONBLOCK);

this->old_flags = fcntl(this->fd, F_GETFD);

this->ClearInputBuffer();

if (this->fd <0)
        {
        this->is_open=false;
        return 0;
        }
else
        {
        this->is_open=true;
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
tcsetattr(this->fd,TCSANOW,&this->oldtio);
fcntl(this->fd, F_SETFD, this->old_flags);

if (close(this->fd))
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
*  @brief Sets custom serial port name.
*  @param[in]  file_name desired port name string.
*
*  Sets custom serial port name.Some times it is nesessary to open some unusual devise such as dev/cua0 or COM25
*  You should call this function before OpenPort() and before SetPortSettings().
*  @warning
*  Using this code may make your programm not crossplatform. think hard before use it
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
u_int32_t _speed=0;
int _fd_flags=0;

if (!this->is_open)
        {
        return 0;
        }
struct termios newtio;

bzero(&newtio, sizeof(newtio));
bzero(&this->oldtio,sizeof(this->oldtio));

if (tcgetattr(this->fd,&this->oldtio)==-1) // save current serial port settings
        {
        return 0;
        }

switch (br)
        {
        case BR_110:
                _speed=B110;
                break;
        case BR_300:
                _speed=B300;
                break;
        case BR_600:
                _speed=B600;
                break;
        case BR_1200:
                _speed=B1200;
                break;
        case BR_2400:
                _speed=B2400;
                break;
        case BR_4800:
                _speed=B4800;
                break;
        case BR_9600:
                _speed=B9600;
                break;
        case BR_14400:
                _speed=B9600;
                break;
        case BR_19200:
                _speed=B19200;
                break;
        case BR_38400:
                _speed=B38400;
                break;
        case BR_56000:
                _speed=B57600;
                break;
        case BR_57600:
                _speed=B57600;
                break;
        case BR_115200:
                _speed=B115200;
                break;
        case BR_128000:
                _speed=B115200;
                break;
        case BR_256000:
                _speed=B115200;
                break;
        }

cfsetospeed(&newtio, _speed);
cfsetispeed(&newtio, _speed);

switch (par)
        {
        case NO:
                newtio.c_iflag  = (IGNPAR);
                newtio.c_oflag  = 0;
                newtio.c_lflag  = 0;
                newtio.c_cflag  = (CLOCAL | CREAD | _speed);
                break;
        case EVEN:
                newtio.c_iflag  = (IGNBRK | INPCK);
                newtio.c_oflag  = 0;
                newtio.c_lflag  = 0;
                newtio.c_cflag  = (CLOCAL | CREAD| PARENB | _speed);
                break;
        case ODD:
                newtio.c_iflag  = (IGNBRK | INPCK);
                newtio.c_oflag  = 0;
                newtio.c_lflag  = 0;
                newtio.c_cflag  = (CLOCAL | CREAD| PARENB | PARODD | _speed);
                break;
        default:
        	break;
        }

switch (bs)
        {
        case b5:
                newtio.c_cflag |= CS5;
                break;
        case b6:
                newtio.c_cflag |= CS6;
                break;
        case b7:
                newtio.c_cflag |= CS7;
                break;
        case b8:
                newtio.c_cflag |= CS8;
                break;
        default:
				newtio.c_cflag |= CS8;
				break;
        }

switch (fl_ctl)
        {
        case FC_SOFT:
                newtio.c_iflag |= (IXON | IXOFF | IXANY);
                newtio.c_cc[VSTART]=0x21;
                newtio.c_cc[VSTOP]=0x23;
                break;
        case FC_HARD:
                newtio.c_cflag |= CRTSCTS;
                break;
        default:
        	break;
        }

switch (sb)
        {
        case TWO:
                newtio.c_cflag |= CSTOPB;
                break;
        default:
        	break;
        }

if ( (ReadIntervalTimeout==0xFFFFFFFF)&&(ReadTotalTimeoutMultiplier==0)&&(ReadTotalTimeoutConstant==0) ) //non blocking I/O
        {
        _fd_flags = this->old_flags;
        _fd_flags|=O_NONBLOCK;
        if (fcntl(this->fd, F_SETFD, _fd_flags) == -1)
                {
                return 0;
                }
	newtio.c_cc[VMIN]     = 0;
	newtio.c_cc[VTIME]    = 0;
        }
else
        {
        newtio.c_cc[VTIME]    = ReadTotalTimeoutConstant;
        newtio.c_cc[VMIN]     = 0;
        }

if (tcsetattr(this->fd,TCSANOW,&newtio)==-1)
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
        return -1;
        }
return read(this->fd,buf,size);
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
return write(this->fd,buf,size);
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
if (tcflush(this->fd, TCIOFLUSH)==-1)
        {
        return 0;
        }
return 1;
}
//---------------------------------------------------------------------------
#endif
