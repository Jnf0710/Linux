#include"tcpserver.hpp"
#include"Command.hpp"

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

    Command cmd;

    Tcpserver t(port,[&cmd](std::string command,InetAddr addr)->std::string{return cmd.Extute(command,addr);});
    t.Init();
    t.Run();
    return 0;
}