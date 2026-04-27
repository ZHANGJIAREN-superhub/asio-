#include "Session.h"
#include <iostream>
#include <boost/asio.hpp>
using namespace std;
using namespace boost::asio::ip;

void Session::Start() {
	//asio封装的async_read_some接收到客户端的数据后会自动将数据拷贝到_data中
	_socket.async_read_some(boost::asio::buffer(_data, max_length),
		bind(&Session::handle_read, this, placeholders::_1, placeholders::_2)
	);
}

void Session::handle_read(const boost::system::error_code& err, size_t bytes_transferred) {
	if (!err) {
		cout << "server receive data is " << _data << endl;
		//echo_server回声服务器的处理
		boost::asio::async_write(_socket, boost::asio::buffer(_data, bytes_transferred),
			bind(&Session::handle_write, this, placeholders::_1));
	}
	else {
		delete this;
	}
}

void Session::handle_write(const boost::system::error_code& err) {
	if (!err) {
		//继续下一次的读操作,开始新一轮echo(Start), max_length 是最大读的字符长度
		_socket.async_read_some(boost::asio::buffer(_data, max_length),
			bind(&Session::handle_read, this, placeholders::_1, placeholders::_2)
		);
	}
	else {
		delete this;
	}
}

Server::Server(boost::asio::io_context& ioc, short port) :_ioc(ioc),
_acceptor(ioc, tcp::endpoint(tcp::v4(), port)) {
	cout << "Server start success, on port: " << port << endl;
	start_accept();
}

void Server::start_accept() {
	//创建可引用对象
	Session* new_session = new Session(_ioc);
	_acceptor.async_accept(new_session->Socket(), 
		bind(&Server::handle_accept, this, new_session, placeholders::_1));
}

void Server::handle_accept(Session* new_session, const boost::system::error_code& err) {
	if (!err) {
		//引用类型的参数无法使用->调用方法
		new_session->Start();
	}
	else {
		delete new_session;
		//野指针风险,没有置空
	}

	start_accept();
}

//在handle_read和handle_write中直接 delete this 可能造成双重析构导致崩溃
//首先在系统断开连接后会err会返回值导致 delete this
//两种双析构情况:
//当前正在读,当队列中还有储存的读写操作时,此时断开连接,当前的读delete,后面队列中的读写操作也因为断开delete
// (意味这种模式无法应用于等待队列中)
//在一个操作中同时存在读和写,两者在执行时客户端突然断开会造成双重析构