#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <iostream>
#include <string>
#include"Thread.hpp"
using namespace ThreadModlue;

int sockfd;
std::string server_ip;
std::uint16_t server_port;
pthread_t id;
void Recv()
{   
    char buffer[1024];
    struct sockaddr_in peer{};
    while(true)
    {
    
        socklen_t peer_len=sizeof(peer);
        int m=recvfrom(sockfd,buffer,sizeof(buffer)-1,0,(struct sockaddr*)&peer,&peer_len);
        if(m>0)
        {
            buffer[m]=0;
            std::cerr<<buffer<<std::endl;
        }
    }
}
void Send()
{
    struct sockaddr_in server{};
    server.sin_family = AF_INET;
    //std::string server_ip;
    //uint16_t server_port=std::stoi(argv[2]);
    server.sin_port=htons(server_port);
    server.sin_addr.s_addr=inet_addr(server_ip.c_str());//把ipv4地址字符串（中间有.分隔符）转化为网络字节序32位地址
    while(true)
    {
        std::string input;
        std::cout<<"please #"<<std::endl;
        std::getline(std::cin,input);
        
        int n=sendto(sockfd,input.c_str(),input.size(),0,(struct sockaddr*)&server,sizeof(server));
        (void)n;
    }

}
int main(int argc,char*argv[])
{
    if(argc!=3)
    {
        std::cout<<"usage:"<<argv[0]<<"ip port"<<std::endl;
        return 1;
    }
    sockfd=socket(AF_INET, SOCK_DGRAM, 0);
    server_ip=argv[1];
    server_port=std::stoi(argv[2]);

    Thread recver(Recv);
    Thread sender(Send);

    recver.Start();
    sender.Start();

    id = recver.Id();

    recver.Join();
    sender.Join();


    return 0;
}