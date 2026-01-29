#include "Logger.hpp"

#include <cstdio>

namespace hrsk {
    void Logger::log(const std::string &message, const LogLevel level, const std::string &tag) {
        auto levelString = "[UNKNOWN]";
        switch (level) {
            case LogLevel::VERBOSE:
                levelString = "[VERBOSE]";
                break;
            case LogLevel::DEBUG:
                levelString = "  [DEBUG]";
                break;
            case LogLevel::INFO:
                levelString = "   [INFO]";
                break;
            case LogLevel::WARNING:
                levelString = "[WARNING]";
                break;
            case LogLevel::ERROR:
                levelString = "  [ERROR]";
                break;
        }

        printf("%s %s %s\n", tag.c_str(), levelString, message.c_str());
    }

    void Logger::logVerbose(const std::string &message, const std::string &tag) {
        log(message, LogLevel::VERBOSE, tag);
    }

    void Logger::logDebug(const std::string &message, const std::string &tag) {
        log(message, LogLevel::DEBUG, tag);
    }

    void Logger::logInfo(const std::string &message, const std::string &tag) {
        log(message, LogLevel::INFO, tag);
    }

    void Logger::logWarning(const std::string &message, const std::string &tag) {
        log(message, LogLevel::WARNING, tag);
    }

    void Logger::logError(const std::string &message, const std::string &tag) {
        log(message, LogLevel::ERROR, tag);
    }
} // hrsk
