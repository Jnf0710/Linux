#include<iostream>  
#include"Common.hpp"
#include <sys/socket.h>  // socket、bind、listen、accept
#include <netinet/in.h>  // sockaddr_in、INADDR_ANY、htons、htonl
#include <unistd.h>      // read、write、close
#include <cstdint>       // std::uint16_t
#include<string>
#include"InetAddr.hpp"
#include<cstdio>

void Usage(char* args)
{
    std::cout<<"Usage: "<<"<ip> "<<"<port>"<<std::endl;
}
int main(int argc,char* argv[])
{
    if(argc!=3)
    {
        Usage(argv[0]);
        exit(USAGE_ERROR);
    }
    int sockfd=socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd<0)
    {
        std::cout<<"socket error"<<std::endl;
        exit(SOCKET_ERROR);
    }
    uint16_t port=std::stoi(argv[2]);
    InetAddr server(argv[1],port);
    int n=connect(sockfd,server.Getaddr(),sizeof(server.Saddr()));
    if(n<0)
    {
        std::cerr<<"connect error"<<std::endl;
        exit(CONNECT_ERROR);
    }

    while(true)
    {
        std::string input;
        std::cout<<"please #"<<std::endl;
        //std::getline(std::cin,input);// 输入字符串结束后按回车（\n）getline会拿走输入字符串结尾的换行符
        if (!std::getline(std::cin, input))
        {
            break;
        }

        if (input.empty())
        {
            continue;
        }
        int m=write(sockfd,input.c_str(),input.size());
        (void)m;
        char buffer[1024];
        int ret=read(sockfd,buffer,sizeof(buffer)-1);
        if(ret>0)
        {
        buffer[ret]=0;
        std::cout<<buffer<<std::endl;
        }
    }
    close(sockfd);
    return 0;
}