#include"udpserver.hpp"
#include<sstream>
#include"ThreadPool.hpp"
#include"Thread.hpp"
#include<functional>
#include"Routine.hpp"
#include"Mutex.hpp"
//std::string handler(std::string buf,int port,std::string ip)
//{
    //std::stringstream ss;
    //ss<<"message: "<<buf<<" port: "<<port<<" ip: "<<ip;
    //return ss.str();
//}
using task_t=std::function<void()>;
using namespace ThreadPoolModule;
int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cout<<"usage:"<<"port"<<std::endl;
        return 1;
    }
    int port = std::stoi(argv[1]);
    Routine r;
    auto tp = ThreadPool<task_t>::GetInstance();
    udpserver s(static_cast<std::uint16_t>(port), [&tp,&r](int sockfd,const std::string message,InetAddr& peer)
                {
                    task_t task = std::bind(&Routine::MessageRoutine, &r,sockfd, message, peer);
                    tp->Enqueue(task);
                });
    s.Init();
    s.Start();

    return 0;

}