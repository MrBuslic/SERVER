#ifndef ASNMODULE_H
#define ASNMODULE_H

#pragma warning (push, 1) 
#include <winsock2.h>
#include <ctime>
#include <queue>
#include <set>

#include <boost/asio.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/thread/condition.hpp>
#include <boost/thread/thread.hpp>

#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#pragma warning (pop) 

#include "../OMNIBUSModule.h"
#include "ASNCommands.h"

class ASN_Err : public std::exception
{
public:

	ASN_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class ASNModule : public QObject, public boost::noncopyable
{
	Q_OBJECT

	typedef boost::shared_ptr<boost::asio::io_service> io_service_ptr;
	typedef boost::shared_ptr<boost::asio::io_service::work> work_ptr;
	typedef boost::shared_ptr<boost::asio::ip::tcp::socket> SOCKET_PTR;
	typedef boost::shared_ptr<boost::thread> THREAD_PTR;
	typedef void (ASNModule::*CMD_EXEC)(const ASNCommand&);
	typedef std::map<int, std::pair<bool, CMD_EXEC> > FCOMMANDS;
public:
	ASNModule(LARGE_INTEGER start_time, OMNIBUSModule& omni);
	~ASNModule();

public:
	bool Test();
	THREAD_PTR io_thr;
signals:
	void process(const QString& msg);
private:

	enum
	{
		NO_SWITCHES = 0,
		ON_1st = 1,
		ON_2nd = 2,
		POWER_ON = 3,
		POWER_OFF= 4
	};
	//Временные
	//////////////////////
	unsigned char state;
	bool is_on;

	static const unsigned short buf_size = 1024; 
	static const unsigned short min_packet = 1;
	unsigned char data[buf_size];
	unsigned int data_accepted;
	static const int INPORT = 777;

	SOCKET_PTR sck;
	boost::shared_ptr<boost::asio::ip::tcp::acceptor> acceptor_;
	io_service_ptr io_service_;
	
	//На данные
	boost::mutex input_mut;
	//На соединение
	boost::mutex con_mutex;

	boost::condition_variable has_connection;
	boost::condition_variable has_input_data;

	work_ptr work_;

	bool has_accept;
	bool wait_for_commands;
private:
	void ReadData(const boost::system::error_code& ec, size_t bytes_transfered);
	void accept_handler(boost::system::error_code error);

};

#endif