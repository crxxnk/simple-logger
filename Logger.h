#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <mutex>

class Logger
{
public:
    enum Level { INFO, WARNING, ERROR, DEBUG, NONE };
private:
    std::ofstream logfile;
    std::mutex log_mutex;

    Logger(const std::string &file);
    std::string get_timestamp();
    std::string level_to_string(Level level);

    int warnings, errors, debug_messages, info_messages;
public:
    static Logger &get_instance(const std::string &file = "log.txt");
    void log(const std::string &message, Level level = INFO);
    void log_finish();
    ~Logger();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    int get_warnings() { return warnings; }
    int get_errors() { return errors; }
    int get_debug_messages() { return debug_messages; }
    int get_info_messages() { return info_messages; }
};