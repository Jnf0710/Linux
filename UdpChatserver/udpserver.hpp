#pragma once
#include<iostream>
#include<sys/socket.h>
#include <cstdint>
#include <arpa/inet.h>
#include <netinet/in.h>
#include<functional>
#include<string>
#include"InetAddr.hpp"


using func_t=std::function<void(int sockfd,const std::string& message,InetAddr& client)>;
const int defaultfd=-1;
class udpserver
{
public:
    udpserver(std::uint16_t port,func_t func)
    :_sockfd(defaultfd),
    _port(port),
    _func(func),
    _isrunning(false)
    {

    }
    void Init()
    {
        _sockfd=socket(AF_INET, SOCK_DGRAM, 0);  //AF_INET表示IPv4  第二个参数表示数据报套接字   0表示默认协议
        if(_sockfd<0)
        {
            std::cerr<<"create socket failed"<<std::endl;
        }

        //创建完套接字要绑定端口和IP
        struct sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_port = htons(_port);
        local.sin_addr.s_addr = htonl(INADDR_ANY);
        int n=bind(_sockfd,(struct sockaddr*)&local,sizeof(local));
        if(n<0)
        {
            std::cerr<<"bind failed"<<std::endl;
        }
        std::cout<<"init success"<<std::endl;
    }
    void Start()
    {
        _isrunning=true;
       while(true)
       {
            char buffer[1024];
            struct sockaddr_in peer{};
            socklen_t peer_len=sizeof(peer);
            ssize_t n=recvfrom(_sockfd,buffer,sizeof(buffer)-1,0,(struct sockaddr*)&peer,&peer_len);
            if(n>0)
            {
                //int peer_port=ntohs(peer.sin_port);
                //std::string peer_ip=inet_ntoa(peer.sin_addr);
                InetAddr client(peer);
                buffer[n]=0; 
                _func(_sockfd,buffer,client);
                //std::cout<<result<<std::endl;

                //发消息
                //sendto(_sockfd,result.c_str(),result.size(),0,(struct sockaddr*)&peer,peer_len);
            }

       }
    }
    ~udpserver()=default;
private:
    int _sockfd;
    std::uint16_t _port; //端口号
    bool _isrunning;
    func_t _func;
};