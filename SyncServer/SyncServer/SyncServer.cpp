#include <iostream>
#include<boost/asio.hpp>
#include <set>
#include <memory>
using namespace boost::asio::ip;
using namespace std;
const int max_length = 1024;
typedef shared_ptr<tcp::socket> socket_ptr;
set<shared_ptr<std::thread>> thread_set;

//处理接受到的客户端的数据
void session(socket_ptr sock) {
    try {
        for (;;) { // 无限循环：一直收消息
            char data[max_length];
            memset(data, '\0', max_length);//清空数组，防止乱码
            boost::system::error_code err;
            //
            size_t length = sock->read_some(boost::asio::buffer(data, max_length), err);
            if (err == boost::asio::error::eof) { //eof = end of file 表示客户端关闭了
                std::cout << "connection closed by peer" << endl;
                break; // 退出接收信息
            }
            else if (err) {
                throw boost::system::system_error(err); //异常抛出,跳转到catch
            }
            cout << "receive from " << sock->remote_endpoint().address().to_string() << endl;
            cout << "receive message is " << data << endl;

            //回传客户端发送的信息
            boost::asio::write(*sock, boost::asio::buffer(data, length));
            //设置length,读到多少回传多少
        }

    }catch (std::exception& e) {
        std::cerr << "Exception in thread: " << e.what() << "\n" << std::endl;
    }
}

//处理客户端连接
//创建服务器acceptor用来接收数据，用socket接收新的连接，然后为这个socket创建session
void server(boost::asio::io_context& ioc, unsigned short port) {
    tcp::acceptor a(ioc, tcp::endpoint(tcp::v4(), port));
    for (;;) {
        socket_ptr socket(new tcp::socket(ioc));
        a.accept(*socket);
        auto t = make_shared<thread>(session, socket);//socket作为参数传给session
        //使用智能指针的引用计数,将智能指针拷贝如set中,同时set内数剧不重复,保证即使循环结束,shared_ptr被释放,
        //仍然有且只有一个引用计数在set内,保证通讯持续连接,防止客户端一直不传数据导致堵塞
        thread_set.insert(t);//set有序不重复存储数据
        
    }
}

int main()
{
    try {
        boost::asio::io_context ioc;
        server(ioc, 10086);
        for (auto& t : thread_set) { //for遍历
            t->join();//防止主线程先退出
        }
    }
    catch (exception& e) {
        std::cerr << "Exception in thread: " << e.what() << "\n" << std::endl;
    }
}
