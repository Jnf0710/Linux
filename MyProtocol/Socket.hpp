#pragma once
#include<iostream>
#include"InetAddr.hpp"
#include<cstdint>
#include<memory>
#include<string>
#include <sys/socket.h>
#include <unistd.h>   // fork(), close()

const static int gbacklog = 16;


namespace SocketModule
{
//基类socket  不同套接字子类继承
    class Socket
    {
    public:
    virtual void SocketOrDie()=0;
    virtual void BindOrDie(uint16_t port)=0;
    virtual void ListenOrDie(int backlog)=0;
    virtual std::shared_ptr<Socket> Accept(InetAddr* client)=0;
    virtual void Close()=0;
    virtual int Recv(std::string *out)=0;
    virtual int Send(const std::string& message)=0;
    virtual int Connect(const std::string &server_ip, uint16_t port) = 0;

    void BuildTcpSocket(uint16_t port,int backlog=gbacklog)
    {
        SocketOrDie();
        BindOrDie(port);
        ListenOrDie(backlog);
    }
    void BuildTcpClientSocket()
    {
         SocketOrDie();
    }
    };
                

    //子类 Tcpsocket/Udpsocket
    class TcpSocket :public Socket
    {
    public:
        TcpSocket(int fd = -1)
        :_sockfd(fd)
        {

        }

        void SocketOrDie() override
        {
            _sockfd=socket(AF_INET,SOCK_STREAM,0);
            if(_sockfd<0)
            {
                std::cerr<<"socket error"<<std::endl;
                exit(SOCKET_ERROR);
            }
        }
        void BindOrDie(uint16_t port) override
        {
            InetAddr local(port);
            int n=bind(_sockfd,local.Getaddr(),local.NetAddrLen());
            if(n<0)
            {
                std::cerr<<"bind error"<<std::endl;
                exit(BIND_ERROR);
            }
        }
        void ListenOrDie(int backlog) override
        {
            int n=listen(_sockfd,backlog);
            if(n<0)
            {
                std::cerr<<"Listen error"<<std::endl;
                exit(LISTEN_ERROR);
            }
        }
        std::shared_ptr<Socket> Accept(InetAddr* client) override
        {
            sockaddr_in peer{};
            socklen_t peerLen = sizeof(peer);
            int fd=accept(_sockfd,CONV(peer),&peerLen);
            if(fd<0)
            {
                std::cerr<<"accept error"<<std::endl;
                return nullptr;
            }
            client->SetAddr(peer);
            return std::make_shared<TcpSocket>(fd); //为后面的监听做准备
        }
        void Close() override
        {
            if(_sockfd>0)
            close(_sockfd);
        }
        int Recv(std::string *out) override
        {
            // 流式读取，不关心读到的是什么
            char buffer[1024];
            ssize_t n = ::recv(_sockfd, buffer, sizeof(buffer) - 1, 0);
            if (n > 0)
            {
                buffer[n] = 0;
                *out += buffer; // 故意
            }
            return n;
        }
        int Send(const std::string& message) override
        {
            return send(_sockfd, message.c_str(), message.size(), 0);
        }
        int Connect(const std::string &server_ip, uint16_t port) override
        {
            InetAddr server(server_ip, port);
            return ::connect(_sockfd, server.Getaddr(), server.NetAddrLen());
        }
        
    private:
        int _sockfd;
    };
}