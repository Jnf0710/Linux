#pragma once
#include<vector>
#include"InetAddr.hpp"
#include"Mutex.hpp"

using namespace MutexModule;
class Routine
{
private:
    bool IsExit(InetAddr& peer)
    {
        for(auto& user:_online_user)
        {
            if(user==peer)
            return true;
        }
        return false;
    }
    void AddUser(InetAddr& peer)
    {
        _online_user.push_back(peer);
        std::cout<<"add a user"<<std::endl;
    }
    void DeleteUser(InetAddr peer)
    {
        for(auto iter=_online_user.begin();iter!=_online_user.end();iter++)
        {
            if(*iter==peer)
           {
             _online_user.erase(iter);
            std::cout<<"delete a user"<<std::endl;
            return;
           }
        }
    }
public:
    Routine()=default;
    ~Routine()=default;

    void MessageRoutine(int sockfd,const std::string& message,InetAddr& peer)
    {
        LockGuard guard(_mutex);
        if(!IsExit(peer))
        {
            AddUser(peer);
        }
        std::string send_message=peer.StringAddr()+'#'+message;
        for(auto& user: _online_user)
        {
            sendto(sockfd,send_message.c_str(),send_message.size(),0,
            (const struct sockaddr*)&user.Saddr(),sizeof(user.Saddr()));
        }
        if(message=="QUIT")
        {
            DeleteUser(peer);
        }


    }

private:
    std::vector<InetAddr> _online_user;
    Mutex _mutex;
};