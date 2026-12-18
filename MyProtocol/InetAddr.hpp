#pragma once
#include<string>
#include<cstdint>
#include <netinet/in.h>
#include<arpa/inet.h>
#include<cstring>
#include"Common.hpp"

class InetAddr
{
public:
    InetAddr()
    {
        
    }
    InetAddr(const struct sockaddr_in& addr)
    {
        SetAddr(addr);
    }
    InetAddr(const std::string& ip,std::uint16_t port)
    :_ip(ip),
    _port(port)
    {
        memset(&_addr,0,sizeof(_addr));
        _addr.sin_family = AF_INET;
        _addr.sin_port = htons(port);

        int ret = inet_pton(AF_INET, ip.c_str(), &_addr.sin_addr);
        (void)ret;
    }
    InetAddr(std::uint16_t port)
    :_port(port),
    _ip("0.0.0.0")
    {
        memset(&_addr,0,sizeof(_addr));
        _addr.sin_family = AF_INET;
        _addr.sin_port = htons(port);

        int ret = inet_pton(AF_INET, _ip.c_str(), &_addr.sin_addr);
        (void)ret;
    }
    void SetAddr(const struct sockaddr_in& addr)
    {
        _addr=addr;
         // 网络字节序 → 主机字节序
        _port = ntohs(addr.sin_port);

        // 二进制 IPv4 地址 → 字符串，例如 "127.0.0.1"
        char ip[INET_ADDRSTRLEN];
        if (inet_ntop(AF_INET, &addr.sin_addr, ip, sizeof(ip)) != nullptr)
        {
            _ip = ip;
        }
    }
    struct sockaddr* Getaddr()
    {
        return CONV(_addr);
    }
    bool operator==( const InetAddr& other)
    {
        return other._ip==_ip&&other._port==_port;
    }
    const std::string StringAddr()
    {
        return _ip+':'+std::to_string(_port);
    }
    const struct sockaddr_in& Saddr()
    {
        return _addr;
    }
    socklen_t NetAddrLen()
    {
        return sizeof(_addr);
    }
    ~InetAddr()=default;
private:
    struct sockaddr_in _addr;
    std::string _ip;
    std::uint16_t _port;

};