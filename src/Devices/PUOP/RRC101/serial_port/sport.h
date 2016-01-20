/*!
* @file
* This file contains description for the crossplatform serial port class.
* Main purpose of this class is performing non blocking synchronous input output operations.
*
* @version        2.0
* @author         Dmitry Barsky (dmitry_b@list.ru)
*
* <b>Reversion history:</b>
*        - 1.0: Project started
*        - 2.0: Restore port settings on close
*/

//---------------------------------------------------------------------------
#ifndef sporth
#define sporth
//---------------------------------------------------------------------------

#ifdef linux
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#endif

#ifdef linux
        #include <cstdlib>
#else
        #include <stdlib.h>
#endif

/*!
* Integer types with fixed length
*/
#ifdef __WIN32__
  typedef __int64 int64_t;
  #ifndef __MINGW32__
    typedef __int32 int32_t;
  #endif
  #ifndef __MINGW32__
    typedef __int16 int16_t;
  #endif
  #ifndef __MINGW32__
 // typedef __int8  int8_t;
  typedef size_t ssize_t;
  #endif

  typedef unsigned __int64  u_int64_t;
  typedef unsigned __int32  u_int32_t;
  typedef unsigned __int16  u_int16_t;
  typedef unsigned __int8   u_int8_t;
#endif

#ifdef __WIN32__
        #include <conio.h>
        #include <sys\stat.h>
		#include "windows.h"
#endif

#include <fcntl.h>
#include <sstream>
#include <string>
#include <vector>

/*!
* Constant that defines the maximun length of the comm port including path
*/
#define  MAX_COMM_PORT_FILE_PATH              256

/*!
* Enumerates all supported serial ports names. It is nesessary to make the code crossplatform as we have different port names in Linux and Windows.
*/
enum CommPortName
        {
        COM1,           /*!< = is equal to COM1 on Windows platform and /dev/ttys0 on Linux machine. */
        COM2,           /*!< = is equal to COM2 on Windows platform and /dev/ttys1 on Linux machine. */
        COM3,           /*!< = is equal to COM3 on Windows platform and /dev/ttys2 on Linux machine. */
        COM4,           /*!< = is equal to COM4 on Windows platform and /dev/ttys3 on Linux machine. */
        COM5,           /*!< = is equal to COM5 on Windows platform and /dev/ttys4 on Linux machine. */
        COM6,           /*!< = is equal to COM6 on Windows platform and /dev/ttys5 on Linux machine. */
        COM7,           /*!< = is equal to COM7 on Windows platform and /dev/ttys6 on Linux machine. */
        COM8            /*!< = is equal to COM8 on Windows platform and /dev/ttys7 on Linux machine. */
        };
//---------------------------------------------------------------------------


/*!
* Serial port baud rate (speed).
* @warning
* Some of the listed baudrates are not cross platform.
* You shoud check speed settings for compatability before use.
*/
enum CommPortBaudRate
        {
        BR_110,         /*!< = 110 baud. */
        BR_300,         /*!< = 300 baud. */
        BR_600,         /*!< = 600 baud. */
        BR_1200,        /*!< = 1200 baud. */
        BR_2400,        /*!< = 2400 baud. */
        BR_4800,        /*!< = 4800 baud. */
        BR_9600,        /*!< = 9600 baud. */
        BR_14400,       /*!< = 14400 baud. */
        BR_19200,       /*!< = 19200 baud. */
        BR_38400,       /*!< = 19200 baud. */
        BR_56000,       /*!< = 56000 baud. */
        BR_57600,       /*!< = 57600 baud. */
        BR_115200,      /*!< = 115200 baud. */
        BR_128000,      /*!< = 128000 baud. */
        BR_256000       /*!< = 256000 baud. */
        };
//---------------------------------------------------------------------------

/*!
* Serial Port byte size.
*/
enum CommPortByteSize
        {
        b4      =4,     /*!< = 4 bits. */
        b5      =5,     /*!< = 5 bits. */
        b6      =6,     /*!< = 6 bits. */
        b7      =7,     /*!< = 7 bits. */
        b8      =8      /*!< = 8 bits. */
        };
//---------------------------------------------------------------------------

/*!
* Serial Port parity.
*/
enum CommPortParity
        {
        NO      =0,     /*!< = no parity check. */
        ODD     =1,     /*!< = odd parity check. */
        EVEN    =2,     /*!< = even parity check. */
        MARK    =3,     /*!< = mark parity check. */
        SPACE   =4      /*!< = space parity check. */
        };
//---------------------------------------------------------------------------

/*!
* Serial Port stop bits.
*/
enum CommPortStopBits
        {
        ONE     =0,     /*!< = one stop bit. */
        ONE5    =1,     /*!< = one and half stop bits. */
        TWO     =2      /*!< = 2 stop bits. */
        };
//---------------------------------------------------------------------------

/*!
* Serial Port flow contron.
*/
enum CommPortFlowControl
        {
        FC_NO   =0,     /*!< = no flow control. */
        FC_SOFT =1,     /*!< = software flow control. */
        FC_HARD =2      /*!< = hardware flow control. */
        };
//---------------------------------------------------------------------------


/*!
* Main purpuse of this class is performing non blocking synchronous input output operations.
* To perform input output operation on a serial port do the following:
*       - Create an instanse of CSerialPort class.
*       - Set port name with SetPortName() function.
*       - Open port name with OpenPort() function.
*       - Set port settings with SetPortSettings() functions.
*       - Perform all nesessary operations with SyncReadFromPort and SyncSendToPort functions.
*       - Close port with ClosePort() function.
*       - Destroy an instance of the CSerialPortClass().
*
* @dot
* digraph CSerialPort_usage
*       {
*       node [shape=record, fontname=Helvetica, fontsize=12];
*       Constructor   [shape=box label="port = new CSerialPort();"];
*       SetName       [shape=box label="*port.SetPortName(COM1); //remember to check for errors"];
*       OpenPort      [shape=box label="*port.OpenPort(); //remember to check for errors"];
*       SetSettings   [shape=box label="*port.SetPortSettings(BR_9600,
*                                                               b8,
*                                                               NO,
*                                                               ONE,
*                                                               FC_NO,
*                                                               0xFFFFFFFF,
*                                                               0,
*                                                               0); //remember to check for errors"];
*
*       do_Read       [shape=box label="*port.SyncReadFromPort(buf,buf_sise);//remember to check for errors"];
*       do_Write      [shape=box label="*port.SyncSendToPort(buf,buf_sise);//remember to check for errors"];
*       close_port    [shape=box label="*port.ClosePort();"];
*       delete_timer  [shape=box label="delete port;"];
*
*       Constructor -> SetName -> OpenPort -> SetSettings -> do_Read -> do_Write -> close_port -> delete_timer;
*       }
*
* @enddot*
*/
class CSerialPort
        {
        public:
                /*!
                * @brief Constructor.
                *
                * Consrtuctor does not take any parameters.
                * By default port name is set to Com1. All other settings should be
                * made by SetPortName() and SetPortSettings() functions
                *
                * @return nothing.
                * @see SetPortName() and SetPortSettings()
                */
                CSerialPort();

                /*!
                * @brief Destructor.
                *
                * Destroys a CSerialPort object and frees its memory.
                * Do not use ~CSerialPort() directly. Use delete instead.
                *
                * @return nothing.
                */
                ~CSerialPort();

                /*!
                * @brief Opens serial port that was set up by SetPortName function.
                *
                * Opens serial port that was set up by SetPortName function.
                * You should call this function after SetPortName() and before SetPortSettings()
                *
                * @return nothing.
                * @see ClosePort() SetPortName() SetPortSettings()
                */
                int16_t OpenPort();

                /*!
                * @brief Closes serial port that was previously opened by OpenPort() function.
                *
                * Closes serial port that was previously opened by OpenPort() function.
                * You should call this function after you finish working with serial port. This function
                * will restore all settings that you've changed
                *
                * @return 1 on success 0 otherwise.
                * @see OpenPort() SetPortName() SetPortSettings()
                */
                int16_t ClosePort();

                /*!
                * @brief Sets serial port name to one of the predefined CommPortName values.
                * @param[in]  name   desired port name.
                *
                * Sets serial port name to one of the predefined CommPortName values.
                * You should call this function before OpenPort() and before SetPortSettings().
                *
                * @return 1 on success 0 otherwise.
                * @see OpenPort() SetPortSettings()
                */
                int16_t SetPortName(CommPortName name);

                /*!
                * @brief Sets custom serial port name.
                * @param[in]  file_name   desired port name string.
                *
                * Sets custom serial port name.Some times it is nesessary to open some unusual devise such as dev/cua0 or COM25
                * You should call this function before OpenPort() and before SetPortSettings().
                * @warning
                * Using this code may make your programm not crossplatform. think hard before use it
                * @return 1 on success 0 otherwise.
                * @see OpenPort() SetPortSettings()
                */
                int16_t SetPortName(char *file_name);

                /*!
                * @brief Sets serial port settings.
                *
                * @param[in]  br   baud rate.
                * @param[in]  bs   byte size.
                * @param[in]  par  parity.
                * @param[in]  sb   stop bits.
                * @param[in]  fl_ctl   flow control.
                * @param[in]  ReadIntervalTimeout see description below
                * @param[in]  ReadTotalTimeoutMultiplier see description below
                * @param[in]  ReadTotalTimeoutConstant see description below
                *
                * You should call this function after OpenPort() function. Because you can only apply settings on
                * the opened port. Timing values are platform depended. I recommend to set ReadIntervalTimeout=0xFFFFFFFF,
                * ReadTotalTimeoutMultiplier=0 and ReadTotalTimeoutConstant=0. This will put serial port to the
                * asyncronios I/O mode. If you want to set them to other values please check code bellow to see platform depended issues
                *
                * @code
                * #idef __WIN32__
                * COMMTIMEOUTS timeouts;
                * timeouts.ReadIntervalTimeout=ReadIntervalTimeout;
                * timeouts.ReadTotalTimeoutMultiplier=ReadTotalTimeoutMultiplier;
                * timeouts.ReadTotalTimeoutConstant=ReadTotalTimeoutConstant;
                * if( !SetCommTimeouts(this->port_hanlde,&timeouts))
                *       {
                *       return 0;
                *       }
                * #else
                * if ( (ReadIntervalTimeout==0xFFFFFFFF)&&(ReadTotalTimeoutMultiplier==0)&&(ReadTotalTimeoutConstant==0) ) //non blocking I/O
                *       {
                *       _fd_flags = this->old_flags; //save previous flags before we set new ones
                *       _fd_flags|=O_NONBLOCK;
                *       if (fcntl(this->fd, F_SETFD, _fd_flags) == -1)
                *               {
                *               return 0;
                *               }
                *       }
                *       else
                *               {
                *               newtio.c_cc[VTIME]    = ReadTotalTimeoutConstant;
                *               newtio.c_cc[VMIN]     = 0;
                *               }
                * #endif
                * @endcode
                * @return 1 on success 0 otherwise.
                * @see OpenPort() SetPortName()
                */
                int16_t SetPortSettings(CommPortBaudRate br,CommPortByteSize bs,CommPortParity par,CommPortStopBits sb,CommPortFlowControl fl_ctl,u_int32_t ReadIntervalTimeout,u_int32_t ReadTotalTimeoutMultiplier,u_int32_t ReadTotalTimeoutConstant);

                /*!
                * @brief Performs synchronous read from the port.
                *
                * @param[in,out]  buf   pointer to the read buffer.
                * @param[in]  size number of bytes you want to read from port.
                *
                * Perform synchronous read operation. This operation is non blocking if you set serial port
                * timeouts to the values recommended in SetPortSettings() function description. Otherwise this
                * function is blocking.
                * @return number of bytes actually read from port (may be 0) or  -1 on error. Check errno for details
                * @see SyncSendToPort()
                */
                ssize_t SyncReadFromPort(u_int8_t *buf, size_t size);

                /*!
                * @brief Performs synchronous write to the port.
                *
                * @param[in]  buf   pointer to the write buffer.
                * @param[in]  size  number of bytes you want to read from port.
                *
                * Perform synchronous write operation. This operation is non blocking if you set serial port
                * timeouts to the values recommended in SetPortSettings() function description. Otherwise this
                * function is blocking.
                * @return number of bytes actually written (may be 0) or  -1 on error. Check errno for details.
                * @see SyncReadFromPort().
                */
                ssize_t SyncSendToPort(u_int8_t *buf, size_t size);

                /*!
                * @brief Checks port open state.
                *
                * Checks port open state.
                * @return 1 if serial port is open and 0 if not.
                * @see OpenPort() SetPortName().
                */
                u_int8_t  IsOpen();

                /*!
                * @brief Clears serial port buffer.
                *
                * Clears serial port buffer.
                * @return 1 on success 0 otherwise.
                */
                u_int8_t  ClearInputBuffer();

        private:
                /*!
                * @brief Holds serial port state.
                *
                * Holds serial port state.
                */
                u_int8_t        is_open;

                /*!
                * @brief Flag to indicate that custom port name is used.
                *
                * Flag to indicate that custom port name is used.
                */
                u_int8_t        use_custom_name;

                /*!
                * @brief Serial port name.
                *
                * Serial port name.
                */
                CommPortName    port_name;

                /*!
                * @brief Custom serial port name.
                *
                * Custom serial port name.
                */
                char            custom_port_path[MAX_COMM_PORT_FILE_PATH];

                #ifdef __WIN32__
                /*!
                * @brief Serial port handle.
                *
                * Serial port handle.
                */
                HANDLE          port_hanlde;
                #endif

                #ifdef linux
                /*!
                * @brief Serial port descriptor.
                *
                * Serial port descriptor.
                */
                int fd;
                /*!
                * @brief Old port settings.
                *
                * Old port settings. This settings are stored immediatelly after
                * serial port is opened and restored after port closes.
                */
                struct termios oldtio;
                /*!
                * @brief Old port settings.
                *
                * Old port settings. This settings are stored immediatelly after
                * serial port is opened and restored after port closes.
                */
                int old_flags;
                #endif



        };
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#endif
