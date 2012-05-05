#include "ASNModule.h"

#include <boost/asio/write.hpp>
#include <boost/asio/error.hpp>
#include <boost/asio/buffer.hpp>

#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

#include <boost/format.hpp>

#include <fstream>

namespace bl = boost::lambda;

ASNModule::ASNModule(LARGE_INTEGER start_time, OMNIBUSModule& omni) : has_accept(false), data_accepted(0), wait_for_commands(true)
{
	state = 0;
	is_on = false;

	io_service_ = io_service_ptr(new boost::asio::io_service);

	//не позволяем io_service_.run завершится
    work_ = work_ptr(new boost::asio::io_service::work(*io_service_));

	//ожидаем на порту INPORT
	acceptor_ = boost::shared_ptr<boost::asio::ip::tcp::acceptor>(new boost::asio::ip::tcp::acceptor(*io_service_, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), INPORT)));
	
	//Запускаем сервис на ожидание подключений
	io_thr = THREAD_PTR(new boost::thread(boost::bind(&boost::asio::io_service::run, io_service_)));

	sck = SOCKET_PTR(new boost::asio::ip::tcp::socket(*io_service_));
}

ASNModule::~ASNModule()
{
	acceptor_->close();
	
	wait_for_commands = false;
}

void ASNModule::accept_handler(boost::system::error_code error)
{
	if(error == boost::asio::error::operation_aborted)
		return;

	has_accept = !error;
	if(has_accept)
		has_connection.notify_all();
}

void ASNModule::ReadData(const boost::system::error_code& ec, size_t bytes_transfered)
{
	if(!wait_for_commands)
		return;

	{
		boost::unique_lock<boost::mutex> input_locker(input_mut);
		if(ec)
		{
			bytes_transfered = 0;
			has_accept = false;
			try
			{
				sck->close();
			}
			catch(...)
			{
			}
		}
		else
			data_accepted = bytes_transfered;
	}
	has_input_data.notify_all();
}

bool ASNModule::Test()
{
	while(wait_for_commands)//пока ждем данные
	{
		if(!has_accept)//Если нет соединения или оно было сброшено
		{
			boost::unique_lock<boost::mutex> con_locker(con_mutex);
			acceptor_->async_accept(*sck,  boost::bind(&ASNModule::accept_handler, this, boost::asio::placeholders::error));
			
			if(!has_connection.timed_wait(con_locker, boost::posix_time::seconds(30), bl::var(has_accept)) || !wait_for_commands )//Ждем подключения, потом уходим
			{
				emit process("Истекло время ожидания соединения с КПА АСН-Е");
				return false;
			}
		}

		boost::unique_lock<boost::mutex> input_locker(input_mut);
		boost::asio::async_read(*sck,	boost::asio::buffer(data, buf_size),
										boost::asio::transfer_at_least(min_packet), 
										boost::bind(&ASNModule::ReadData, this, 
												boost::asio::placeholders::error, 
												boost::asio::placeholders::bytes_transferred));

		//Ждем данные
		QTextCodec* codec = QTextCodec::codecForName("Windows-1251");
		emit process(QString(codec->toUnicode((char*)&data[2])));

		switch(data[1])
		{
			case 2: return true;
			case 3: return false;
		}

		memset(&data[0], 0 , sizeof(data));


		has_input_data.wait(input_locker);
	}

	return true;
}