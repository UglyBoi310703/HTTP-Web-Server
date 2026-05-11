#pragma once

#include <fstream>
#include <mutex>
#include <string>

class Logger {
public:
    enum class Level {
        INFO,
        WARNING,
        ERROR_
    };

    static Logger& instance();

    void log(Level level, const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::ofstream file_;
    std::mutex mutex_;

    static std::string levelToString(Level level);
    std::string formatMessage(Level level, const std::string& message) const;
};
