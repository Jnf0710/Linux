#pragma once
#include<iostream>
#include <sys/socket.h>  // socket、bind、listen、accept
#include <netinet/in.h>  // sockaddr_in、INADDR_ANY、htons、htonl
#include <unistd.h>      // read、write、close
#include <cstdint>       // std::uint16_t
#include"Common.hpp"
#include"InetAddr.hpp"
#include<functional>

using func_t=std::function<std::string(std::string,InetAddr)>;
class Tcpserver : public nocopy
{
public:
    Tcpserver(uint16_t port,func_t func)
    :_port(port),
    _listensockfd(-1),
    _isrunning(false),
    _func(func)
    {}
    void Init()
    {
        //1.创建套接字
        _listensockfd=socket(AF_INET, SOCK_STREAM, 0);
        if(_listensockfd<0)
        {
            std::cerr<<"socket error"<<std::endl;
            exit(SOCKET_ERROR);
        }
        else
        {
            std::cout<<"create socket success : "<<_listensockfd<<std::endl;
        }

        //2.绑定套接字 
        InetAddr local(_port);
        int n=bind(_listensockfd,local.Getaddr(),sizeof(local.Saddr()));
        if(n<0)
        {
            std::cerr<<"bind error"<<std::endl;
            exit(BIND_ERROR);
        }
        //3.监听
        int m=listen(_listensockfd,10);
        if(m<0)
        {
            std::cerr<<"listen error"<<std::endl;
            exit(LISTEN_ERROR);
        } 
        std::cout<<"listen success"<<std::endl;
    } 
    void Service(int sockfd, InetAddr &peer)
    {
        char buffer[1024];
        while (true)
        {
            // 1. 先读取数据
            // a. n>0: 读取成功
            // b. n<0: 读取失败
            // c. n==0: 对端把链接关闭了，读到了文件的结尾 --- pipe
            ssize_t n = read(sockfd, buffer, sizeof(buffer) - 1);
            if (n > 0)
            {
                // buffer是一个英文单词 or 是一个命令字符串
                buffer[n] = 0; // 设置为C风格字符串， n<= sizeof(buffer)-1
                std::cout<< peer.StringAddr() << " # " << buffer<<std::endl;;

                //std::string echo_string = _func(buffer, peer);

                // // 2. 写回数据
                //std::string echo_string = "echo# ";
                //echo_string += buffer;
                std::string result=_func(buffer,peer);
                std::string res;
                res="Server say# "+result;

                write(sockfd, res.c_str(), res.size());
            
            }
            else if (n == 0)
            {
                // 客户端退出会关闭套接字 这边read就会返回0
                std::cout<< peer.StringAddr() << " 退出了..."<<std::endl;
                close(sockfd);
                break;
            }
            else
            {
                std::cout<< peer.StringAddr() << " 异常..."<<std::endl;
                close(sockfd);
                break;
            }
        }
    }
    class ThreadData
    {
    public:
        ThreadData(int sockfd,InetAddr peer,Tcpserver* tsvr)
        :_sockfd(sockfd),
        _peer(peer),
        _tsvr(tsvr)
        {

        }
   
        int _sockfd;
        InetAddr _peer;
        Tcpserver* _tsvr;
    };

    static void *Routine(void *args)
    {
        pthread_detach(pthread_self());
        ThreadData *td = static_cast<ThreadData *>(args);
        td->_tsvr->Service(td->_sockfd, td->_peer);
        delete td;
        return nullptr;
    }
    void Run()
    {
        _isrunning =true;
        while(true)
        {
            //4.从监听队列中获取连接
            sockaddr_in peer{};
            socklen_t len = sizeof(peer);
            int sockfd = accept(_listensockfd, CONV(peer), &len);
            if(sockfd<0)
            {
                std::cout<<"accept error"<<std::endl;
                continue;
            }

            //5.服务
            //多线程
            ThreadData* data=new ThreadData(sockfd,peer,this);
            pthread_t tid;
            int ret=pthread_create(&tid,nullptr,Routine,data);
            if(ret<0)
            {
                delete data;
                close(sockfd);
            }

        }
        _isrunning=false;
        
    }
    
    ~Tcpserver()=default;
private:
    int _listensockfd;
    uint16_t _port;
    bool _isrunning;
    func_t _func;
};