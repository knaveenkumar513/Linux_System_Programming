#include "../inc/Logger.h"
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>
#include <unistd.h>     // readlink
#include <climits>      // PATH_MAX
#include <libgen.h>     // dirname
#include <cstring>

// Static member definitions
Logger*    Logger::instance = nullptr;
std::mutex Logger::mtx;

// ── resolveDataDir ────────────────────────────────────────────────────────────
// Finds the directory of the running executable via /proc/self/exe, then
// navigates one level up to reach <project>/data/.
// This makes the log path absolute and independent of CWD.
std::string Logger::resolveDataDir() {
    char exePath[PATH_MAX] = {};
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    if (len <= 0) {
        // Fallback: relative path (original behaviour)
        return "../data";
    }
    exePath[len] = '\0';

    // dirname() may modify the buffer — work on a copy
    char pathCopy[PATH_MAX];
    strncpy(pathCopy, exePath, sizeof(pathCopy) - 1);
    std::string binDir = dirname(pathCopy);   // e.g.  /home/user/vinayaka/bin

    // Go one level up from bin/ to project root, then into data/
    std::string dataDir = binDir + "/../data";
    return dataDir;
}

Logger::Logger() {
    std::string dataDir = resolveDataDir();

    // Create data/ directory if it does not exist
    mkdir(dataDir.c_str(), 0755);

    std::string logPath = dataDir + "/cpee.log";
    logFile.open(logPath, std::ios::app);

    if (!logFile.is_open()) {
        // Print to stderr so the problem is immediately visible
        std::cerr << "[Logger] ERROR: Cannot open log file at: "
                  << logPath << "\n"
                  << "[Logger] Check directory permissions. "
                     "Console logging only.\n";
    } else {
        // Write a session separator so each server run is clearly marked
        std::time_t now = std::time(nullptr);
        std::tm*    tm  = std::localtime(&now);
        std::ostringstream oss;
        oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
        logFile << "\n========== SESSION START: " << oss.str()
                << " ==========\n";
        logFile.flush();
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile << "========== SESSION END ==========\n";
        logFile.close();
    }
}

Logger* Logger::getInstance() {
    std::lock_guard<std::mutex> lock(mtx);
    if (!instance)
        instance = new Logger();
    return instance;
}

std::string Logger::timestamp() {
    std::time_t now = std::time(nullptr);
    std::tm*    tm  = std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string Logger::levelTag(Level lvl) {
    switch (lvl) {
        case Level::DEBUG: return "[DEBUG]";
        case Level::INFO:  return "[INFO ]";
        case Level::WARN:  return "[WARN ]";
        case Level::FATAL: return "[FATAL]";
    }
    return "[?????]";
}

std::string Logger::levelColor(Level lvl) {
    switch (lvl) {
        case Level::DEBUG: return "\033[36m"; // cyan
        case Level::INFO:  return "\033[32m"; // green
        case Level::WARN:  return "\033[33m"; // yellow
        case Level::FATAL: return "\033[31m"; // red
    }
    return "\033[0m";
}

void Logger::log(Level lvl, const std::string& module, const std::string& msg) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string ts  = timestamp();
    std::string tag = levelTag(lvl);
    std::string col = levelColor(lvl);

    // Console: coloured output
    std::cout << ts << " " << col << tag << "\033[0m"
              << " [\033[1m" << module << "\033[0m] "
              << msg << "\n";
    std::cout.flush();

    // File: plain text — CPEE_FR_09 auditability
    if (logFile.is_open()) {
        logFile << ts << " " << tag << " [" << module << "] " << msg << "\n";
        logFile.flush();   // FIX: flush after every write so data reaches disk immediately
    }
}

void Logger::info (const std::string& m, const std::string& msg) { log(Level::INFO,  m, msg); }
void Logger::warn (const std::string& m, const std::string& msg) { log(Level::WARN,  m, msg); }
void Logger::debug(const std::string& m, const std::string& msg) { log(Level::DEBUG, m, msg); }
void Logger::fatal(const std::string& m, const std::string& msg) { log(Level::FATAL, m, msg); }
