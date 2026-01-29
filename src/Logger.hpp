#pragma once

#include <string>

namespace hrsk {
    class Logger {
    public:
        static void logVerbose(const std::string &message, const std::string &tag = "Application");

        static void logDebug(const std::string &message, const std::string &tag = "Application");

        static void logInfo(const std::string &message, const std::string &tag = "Application");

        static void logWarning(const std::string &message, const std::string &tag = "Application");

        static void logError(const std::string &message, const std::string &tag = "Application");

        enum class LogLevel {
            VERBOSE,
            DEBUG,
            INFO,
            WARNING,
            ERROR
        };

    private:
        static void log(const std::string &message,
                        LogLevel level,
                        const std::string &tag);
    };
} // hrsk
