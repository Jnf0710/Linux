#pragma once
#include"Cond.hpp"
#include"Mutex.hpp"
#include<string>
#include<iostream>
#include<filesystem>
#include<sstream>
#include<fstream>
#include<memory>
#include<unistd.h>


namespace LogModule
{
    using namespace CondModule;
    using namespace MutexModule;
    const std::string gesp="\r\n";
    class LogStrategy
    {
    public:
        ~LogStrategy()=default;
        virtual void SyncLog(const std::string& message)
         {}
    };
    class ConsoleLogStrategy :public LogStrategy
    {
    public:
        ConsoleLogStrategy()=default;
        ~ConsoleLogStrategy()=default;
        void SyncLog(const std::string& message) override
        {
            LockGuard lockguard(_mutex);
            std::cout<<message<<gesp;
        }
    private:
        Mutex _mutex;
    };


    const std::string defaultpath="./log";
    const std::string defaultfile="my.log";
    class FileLogStrategy :public  LogStrategy
    {
    public:
        FileLogStrategy(const std::string path=defaultpath,const std::string file=defaultfile)
        :_path(path),
        _file(file)
        {
            LockGuard lockguard(_mutex);
            if(std::filesystem::exists(_path))
            {
                return;
            }
            try
            {
                std::filesystem::create_directories(_path);
            }
            catch(const std::filesystem::filesystem_error &e)
            {
                std::cerr<<e.what()<<"\n";
            }

        }
        ~FileLogStrategy()=default;
        void SyncLog(const std::string& message) override
        {
            LockGuard lockguard(_mutex);
            std::string filename=_path+(_path.back()=='/'?"":"/")+_file;
            std::ofstream out(filename,std::ios::app);
            if(!out.is_open()) return;
            out<<message<<gesp;
            out.close();
        }
    private:
        Mutex _mutex;
        std::string _path;
        std::string _file;
    };

    //日志等级
   enum class LogLevel
    {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        FATAL
    };
    std::string Level2Str(LogLevel level)
    {
        switch (level)
        {
        case LogLevel::DEBUG:
            return "DEBUG";
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARNING:
            return "WARNING";
        case LogLevel::ERROR:
            return "ERROR";
        case LogLevel::FATAL:
            return "FATAL";
        default:
            return "UNKNOWN";
        }
    }
    std::string GetTimeStamp()
    {
        time_t curr = time(nullptr);
        struct tm curr_tm;
        localtime_r(&curr, &curr_tm);
        char timebuffer[128];
        snprintf(timebuffer, sizeof(timebuffer),"%4d-%02d-%02d %02d:%02d:%02d",
            curr_tm.tm_year+1900,
            curr_tm.tm_mon+1,
            curr_tm.tm_mday,
            curr_tm.tm_hour,
            curr_tm.tm_min,
            curr_tm.tm_sec
        );
        return timebuffer;
    }

    // 1. 形成日志 && 2. 根据不同的策略，完成刷新
    class Logger
    {
    public:
        Logger()
        {
            EnableConsoleLogStrategy();
        }
        void EnableFileLogStrategy()
        {
            _fflush_strategy = std::make_unique<FileLogStrategy>();
        }
        void EnableConsoleLogStrategy()
        {
            _fflush_strategy = std::make_unique<ConsoleLogStrategy>();
        }

        // 表示的是未来的一条日志
        class LogMessage
        {
        public:
            LogMessage(LogLevel &level, std::string &src_name, int line_number, Logger &logger)
                : _curr_time(GetTimeStamp()),
                  _level(level),
                  _pid(getpid()),
                  _src_name(src_name),
                  _line_number(line_number),
                  _logger(logger)
            {
                // 日志的左边部分，合并起来
                std::stringstream ss;
                ss << "[" << _curr_time << "] "
                   << "[" << Level2Str(_level) << "] "
                   << "[" << _pid << "] "
                   << "[" << _src_name << "] "
                   << "[" << _line_number << "] "
                   << "- ";
                _loginfo = ss.str();
            }
            // LogMessage() << "hell world" << "XXXX" << 3.14 << 1234
            template <typename T>
            LogMessage &operator<<(const T &info)
            {
                // a = b = c =d;
                // 日志的右半部分,可变的
                std::stringstream ss;
                ss << info;
                _loginfo += ss.str();
                return *this;
            }

            ~LogMessage()
            {
                if (_logger._fflush_strategy)
                {
                    _logger._fflush_strategy->SyncLog(_loginfo);
                }
            }

        private:
            std::string _curr_time;
            LogLevel _level;
            pid_t _pid;
            std::string _src_name;
            int _line_number;
            std::string _loginfo; // 合并之后，一条完整的信息
            Logger &_logger;
        };

        // 这里故意写成返回临时对象
        LogMessage operator()(LogLevel level, std::string name, int line)
        {
            return LogMessage(level, name, line, *this);
        }
        ~Logger()
        {
        }

    private:
        std::unique_ptr<LogStrategy> _fflush_strategy;
    };

    // 全局日志对象
    Logger logger;

    // 使用宏，简化用户操作，获取文件名和行号
    #define LOG(level) logger(level, __FILE__, __LINE__)
    #define Enable_Console_Log_Strategy() logger.EnableConsoleLogStrategy()
    #define Enable_File_Log_Strategy() logger.EnableFileLogStrategy()

}