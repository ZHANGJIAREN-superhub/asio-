
#include <boost/asio.hpp>
#include <iostream>
#include "Session.h"
using namespace std;

int main()
{
    try {
        boost::asio::io_context ioc;
        Server s(ioc, 10086);//完成绑定
        ioc.run();//启动网络服务
    }
    catch (exception& e) {
        cerr << "Exception" << e.what() << endl;
    }
}
