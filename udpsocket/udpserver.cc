#include"udpserver.hpp"
#include<sstream>

std::string handler(std::string buf,int port,std::string ip)
{
    std::stringstream ss;
    ss<<"message: "<<buf<<" port: "<<port<<" ip: "<<ip;
    return ss.str();
}
int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cout<<"usage:"<<"port"<<std::endl;
        return 1;
    }
    int port = std::stoi(argv[1]);
    udpserver s(static_cast<std::uint16_t>(port), handler);
    s.Init();
    s.Start();

    return 0;

}