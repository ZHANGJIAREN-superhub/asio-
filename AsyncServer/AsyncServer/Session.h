#pragma once
//专门处理异步读写操作的类
//内置socket的创建
#include <iostream>
#include <boost/asio.hpp>
using boost::asio::ip::tcp;
class Session
{
public:
	Session(boost::asio::io_context& ioc) : _socket(ioc) {

	}
	//引用返回.由于socket类型本身不可复制和拷贝,用引用返回
	//创建Socket的public接口调用_socket,保护类私有性,可以通过函数来调用asio的api
	tcp::socket& Socket() {
		return _socket;
	}

	void Start();

private:
	void handle_read(const boost::system::error_code& err, size_t bytes_transferred);
	//用asyc_send可以一次性发完,不用bytes_transferred记录发了多少
	void handle_write(const boost::system::error_code& err);
	tcp::socket _socket;
	enum{ max_length = 1024};//enum专门用来定义常量,类似const....
	char _data[max_length]{};
};

class Server {
public:
	Server(boost::asio::io_context& ioc, short port);
private:
	//开始连接
	void start_accept();
	void handle_accept(Session* new_session, const boost::system::error_code& err);
	boost::asio::io_context& _ioc; //=ioc也同样不可拷贝和复制,使用引用类型不会产生上述构造
	tcp::acceptor _acceptor;
};
