#include "logger.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {
    try {
        fs::create_directories("logs");
    } catch (...) {
        std::cerr << "Logger: unable to create logs directory" << std::endl;
    }

    file_.open("logs/server.log", std::ios::app | std::ios::out);
    if (!file_.is_open()) {
        std::cerr << "Logger: unable to open logs/server.log" << std::endl;
    }
}

Logger::~Logger() {
    if (file_.is_open()) {
        file_.close();
    }
}

std::string Logger::levelToString(Level level) {
    switch (level) {
        case Level::INFO:
            return "INFO";
        case Level::WARNING:
            return "WARNING";
        case Level::ERROR_:
            return "ERROR";
    }
    return "UNKNOWN";
}

std::string Logger::formatMessage(Level level, const std::string& message) const {
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm localTime;
    localtime_s(&localTime, &tt);

    std::ostringstream formatted;
    formatted << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S")
              << " [" << levelToString(level) << "] "
              << message;
    return formatted.str();
}

void Logger::log(Level level, const std::string& message) {
    std::string output = formatMessage(level, message);
    std::lock_guard<std::mutex> lock(mutex_);
    std::cout << output << std::endl;
    if (file_.is_open()) {
        file_ << output << std::endl;
        file_.flush();
    }
}

void Logger::info(const std::string& message) {
    log(Level::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(Level::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(Level::ERROR_, message);
}
