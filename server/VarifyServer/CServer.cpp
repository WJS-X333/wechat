#include "CServer.h"
#include "HttpConnection.h"
CServer::CServer(boost::asio::io_context& ioc, unsigned short& port): _ioc(ioc),
    _acceptor(ioc,tcp::endpoint(tcp::v4(), port)), _socket(ioc){}

void CServer::Start() {
    auto self = shared_from_this();
    _acceptor.async_accept(_socket, [self](beast::error_code ec){
        try{
            //出错，放弃这个链接，继续监听其它链接
            if(ec){
                self->Start();
                return;
            }
            //为什么这里要用move，拷贝的话会怎样
            //创建新链接，并创建HttpConnection类管理这个链接
            std::make_shared<HttpConnection>(std::move(self->_socket))->Start();
            //继续监听
            self->Start();
        }catch(std::exception& exp){

        }
    });
}
