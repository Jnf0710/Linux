#pragma once

enum ErrorCode
{
    OK=0,
    USAGE_ERROR,
    SOCKET_ERROR,
    BIND_ERROR,
    LISTEN_ERROR,
    CONNECT_ERROR,
    FORK_ERROR
};

#define CONV(addr) ((struct sockaddr*)&addr)

class nocopy
{
public:
    nocopy()=default;
    ~nocopy()=default;
    nocopy operator=(nocopy copy)=delete;
    nocopy(nocopy& copy)=delete;

};