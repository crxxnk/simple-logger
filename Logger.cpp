#include "Logger.h"

Logger::Logger(const std::string &file)
{
    logfile.open(file, std::ios::out | std::ios::app);
    if(!logfile.is_open())
        throw std::runtime_error("Could not open log file.");
}

std::string Logger::get_timestamp()
{
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string Logger::level_to_string(Level level)
{
    switch (level)
    {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        case DEBUG: return "DEBUG";
        case NONE: return "";
        default: return "UNKNOWN";
    }
}

Logger &Logger::get_instance(const std::string &file)
{
    static Logger instance(file);
    return instance;
}

void Logger::log(const std::string &message, Level level)
{
    std::lock_guard<std::mutex> guard(log_mutex);
    std::string log_entry;

    if(level != NONE)
        log_entry = "[" + get_timestamp() + "] [" + level_to_string(level) + "] " + message;
    else
        log_entry = message;
    
    if(level == ERROR)
        errors++;
    else if(level == WARNING)
        warnings++;
    else if(level == DEBUG)
        debug_messages++;
    else if(level == INFO)
        info_messages++;

    std::cout << log_entry << std::endl;
    
    logfile << log_entry << std::endl;
}

void Logger::log_finish()
{
    log("Compilation finished with " + std::to_string(get_errors()) + " errors, " + std::to_string(get_warnings()) + " warnings, "
    + std::to_string(get_debug_messages()) + " debug messages, " + std::to_string(get_info_messages()) + " info messages.", NONE);
}

Logger::~Logger()
{
    if (logfile.is_open())
        logfile.close();
}