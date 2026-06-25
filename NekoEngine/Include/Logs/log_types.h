#pragma once

#define logTemp Logger::LogLevel::LOG_TEMP
#define logInfo Logger::LogLevel::LOG_INFO
#define logDebug Logger::LogLevel::LOG_DEBUG
#define logWarning Logger::LogLevel::LOG_WARNING
#define logError Logger::LogLevel::LOG_ERROR
#define logFatal Logger::LogLevel::LOG_FATAL

namespace Logger
{
    enum class LogLevel
    {
        LOG_TEMP,
        LOG_INFO,
        LOG_DEBUG,
        LOG_WARNING,
        LOG_ERROR,
        LOG_FATAL
    };

    struct LogCategory
    {
        const char* Name;
        bool Enabled = true;
        const char* ColorCode = nullptr;
    };
} // namespace Loggers
