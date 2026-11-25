#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <iostream>
#include <string>

int main(int argc,char*argv[])
{
    if(argc!=3)
    {
        std::cout<<"usage:"<<argv[0]<<"ip port"<<std::endl;
        return 1;
    }
    int sockfd=socket(AF_INET, SOCK_DGRAM, 0);
    if(sockfd<0)
    {
        std::cerr<<"create socket failed"<<std::endl;
        return 2;
    }
    struct sockaddr_in server{};
    server.sin_family = AF_INET;
    std::string server_ip=argv[1];
    uint16_t server_port=std::stoi(argv[2]);
    server.sin_port=htons(server_port);
    server.sin_addr.s_addr=inet_addr(server_ip.c_str());//把ipv4地址字符串（中间有.分隔符）转化为网络字节序32位地址
    while(true)
    {
        std::string input;
        std::cout<<"please #"<<std::endl;
        std::getline(std::cin,input);
        
        int n=sendto(sockfd,input.c_str(),input.size(),0,(struct sockaddr*)&server,sizeof(server));
        (void)n;

        char buffer[1024];
        struct sockaddr_in peer{};
        socklen_t peer_len=sizeof(peer);
        int m=recvfrom(sockfd,buffer,sizeof(buffer)-1,0,(struct sockaddr*)&peer,&peer_len);
        if(m>0)
        {
            buffer[m]=0;
            std::cout<<buffer<<std::endl;
        }

    }

    return 0;
}