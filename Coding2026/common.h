#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <queue>
#include <set>

// Simple logging utility
class Logger
{
public:
    enum class Level
    {
        Debug,
        Info,
        Warning,
        Error
    };

    static void Log(const std::string& message, Level level = Level::Info)
    {
        std::string prefix;
        switch (level)
        {
            case Level::Debug:
                prefix = "[DEBUG] ";
                break;
            case Level::Info:
                prefix = "[INFO] ";
                break;
            case Level::Warning:
                prefix = "[WARNING] ";
                break;
            case Level::Error:
                prefix = "[ERROR] ";
                break;
        }
        std::cout << prefix << message << std::endl;
    }

    // Template function to support multiple parameters
    template <typename... Args>
    static void Log(Level level, Args&&... args)
    {
        std::stringstream ss;
        (ss << ... << args);  // Fold expression to concatenate all arguments
        Log(ss.str(), level);
    }

    static void Debug(const std::string& message)
    {
        Log(message, Level::Debug);
    }

    template <typename... Args>
    static void Debug(Args&&... args)
    {
        Log(Level::Debug, std::forward<Args>(args)...);
    }

    static void Info(const std::string& message)
    {
        Log(message, Level::Info);
    }

    template <typename... Args>
    static void Info(Args&&... args)
    {
        Log(Level::Info, std::forward<Args>(args)...);
    }

    static void Warning(const std::string& message)
    {
        Log(message, Level::Warning);
    }

    template <typename... Args>
    static void Warning(Args&&... args)
    {
        Log(Level::Warning, std::forward<Args>(args)...);
    }

    static void Error(const std::string& message)
    {
        Log(message, Level::Error);
    }

    template <typename... Args>
    static void Error(Args&&... args)
    {
        Log(Level::Error, std::forward<Args>(args)...);
    }
};

// Convenient macro for quick logging
#define LOG(...) Logger::Info(__VA_ARGS__)
#define LOG_DEBUG(...) Logger::Debug(__VA_ARGS__)
#define LOG_WARNING(...) Logger::Warning(__VA_ARGS__)
#define LOG_ERROR(...) Logger::Error(__VA_ARGS__)


//#define CF(...) std::cout << a << b << <<std::endl;
