
#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>

namespace logger {

inline void write(const std::string& level,
                  const std::string& message) {

    std::ofstream file("logs/sis.log", std::ios::app);

    if (!file) {
        std::cerr << "Warning: Unable to open log file!\n";
        return;
    }

    std::time_t now = std::time(nullptr);

    file << std::put_time(
                std::localtime(&now),
                "%Y-%m-%d %H:%M:%S")
         << " [" << level << "] "
         << message << '\n';
}

inline void info(const std::string& message) {
    write("INFO", message);
}

inline void warning(const std::string& message) {
    write("WARNING", message);
}

inline void error(const std::string& message) {
    write("ERROR", message);
}

}

#endif
