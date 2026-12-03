#pragma noce

#include<iostream>
#include<set>
#include<string>
#include"InetAddr.hpp"
#include<stdio.h>


class Command
{
public:
    Command()
    {
        _WhiteCommandList.insert("ls");
        _WhiteCommandList.insert("ls -l");
        _WhiteCommandList.insert("ls -a");
        _WhiteCommandList.insert("whoami");

    }
    bool IsExist(std::string& command)
    {
        auto iter=_WhiteCommandList.find(command);
        return iter!=_WhiteCommandList.end();
    }
    std::string Extute(std::string command,InetAddr addr)
    {
        if(!IsExist(command))
        {
            return "This command is not exist";
        }
        FILE*pipe=popen(command.c_str(),"r");
        if(pipe==nullptr)
        {
            return "popen failed";
        }
        std::string output;
        char buffer[1024];
        while(fgets(buffer,sizeof(buffer),pipe)!=nullptr)
        {
            output+=buffer;
        }
        pclose(pipe);
        return output;

    }
    ~Command()=default;
private:
    std::set<std::string> _WhiteCommandList; 
};