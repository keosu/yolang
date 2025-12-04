#include "logger.h"

std::shared_ptr<spdlog::logger> Logger::logger;

void Logger::init(spdlog::level::level_enum level) {
    if (!logger) {
        logger = spdlog::stdout_color_mt("yolang");
        logger->set_level(level);
        logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
    }
}

std::shared_ptr<spdlog::logger>& Logger::getLogger() {
    if (!logger) {
        init();
    }
    return logger;
}

void Logger::setLevel(spdlog::level::level_enum level) {
    if (logger) {
        logger->set_level(level);
    }
}

