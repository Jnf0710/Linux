#pragma once
#include"Mutex.hpp"

namespace CondModule
{
    using namespace MutexModule;
    class Cond
    {
    public:
        Cond()
        {
            int n=pthread_cond_init(&_cond,nullptr);
            (void)n;
        }
        ~Cond()
        {
            int n=pthread_cond_destroy(&_cond);
            (void)n;
        }
        void Wait(Mutex& mutex)
        {
            int n=pthread_cond_wait(&_cond,mutex.GetMutex());
            (void)n;
        }
        //唤醒一个在条件变量下等待的线程
        void Signal()
        {
            int n=pthread_cond_signal(&_cond);
            (void)n;
        }
        //唤醒所有在条件变量下等待的线程
        void Broadcast()
        {
            int n=pthread_cond_broadcast(&_cond);
            (void)n;
        }
    private:
        pthread_cond_t _cond;
    };
}