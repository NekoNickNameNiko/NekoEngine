#include <Logs/log.h>

// forward declaration for default log categories
ENGINE_API Logger::LogConfig& Logger::GetLogConfig()
{
    static Logger::LogConfig instance;
    return instance;
}
