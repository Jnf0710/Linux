#include"tcpserver.hpp"


void Usage(char* a)
{
    std::cout<<"Usage: "<<"<port>"<<std::endl;
}
int main(int argc,char*argv[])
{
    if(argc!=2)
    {
        Usage(argv[0]);
        exit(USAGE_ERROR);
    }
    uint16_t port=std::stoi(argv[1]);
    Tcpserver t(port);
    t.Init();
    t.Run();
    return 0;
}