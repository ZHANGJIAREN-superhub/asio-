

#include <iostream>
#include <boost/asio.hpp>
using namespace boost::asio::ip;
using namespace std;
const int MAX_LENGTH = 1024;
//客户端设计基本思路是根据服务器对端的ip和端口创建一个endpoint
//然后创建socket连接这个endpoint，之后就可以用同步读写的方式发送和接收数据了
int main()
{
    try {
        boost::asio::io_context ios;
        tcp::endpoint remote_ep(make_address("127.0.0.1"), 10086);
        tcp::socket sock(ios);
        //给错误码定义初始值,用来判断连接是否成功
        boost::system::error_code err = boost::asio::error::host_not_found;
        sock.connect(remote_ep, err);
        //如果操作失败err会有值,反之无值
        if (err) {
            cout << "connect failed, code is " << err.value() << " error msg is " << err.message();
            return 0;
        }

        for (;;) { //让客户端可以一直读写不退出
            //同步一次性读写
            cout << "Enter message: ";
            char request[MAX_LENGTH];
            cin.getline(request, MAX_LENGTH);//cin.getline对比cin可以读取空格,MAX是限制的读取最大长度
            int request_len = strlen(request);//strlen读取字符串到\0,不是直接读取数组长度
            boost::asio::write(sock, boost::asio::buffer(request, request_len));
            //write一次性全部发送,要基于连接的socket

            char reply[MAX_LENGTH];
            //读取的字节数返回值
            size_t reply_length = boost::asio::read(sock, boost::asio::buffer(reply, request_len));
            cout << "Reply is: ";
            cout.write(reply, reply_length);
            cout << "\n";
        }
    }
    catch (exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

    return 0;
}

