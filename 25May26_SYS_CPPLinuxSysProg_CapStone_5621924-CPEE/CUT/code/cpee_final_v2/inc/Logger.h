#ifndef LOGGER_H
#define LOGGER_H

// CPEE_FR_09: Multi-tiered diagnostic logging
// Levels  : FATAL, INFO, WARNING, DEBUG
// Format  : timestamp | severity | source module | message
// Output  : coloured console + cpee.log (plain text, auditability)
//
// FIX: Uses absolute path resolved from /proc/self/exe so the log file
//      always lands in <project>/data/cpee.log regardless of CWD.

#include <string>
#include <mutex>
#include <fstream>

class Logger {
public:
    static Logger* getInstance();

    // CPEE_FR_09 log methods
    void info (const std::string& module, const std::string& msg);
    void warn (const std::string& module, const std::string& msg);
    void debug(const std::string& module, const std::string& msg);
    void fatal(const std::string& module, const std::string& msg);

    ~Logger();

    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger();

    enum class Level { DEBUG, INFO, WARN, FATAL };

    void        log(Level lvl, const std::string& module, const std::string& msg);
    std::string timestamp();
    std::string levelTag(Level lvl);
    std::string levelColor(Level lvl);

    // Resolves <exe_dir>/../data/ so the path is absolute and CWD-independent
    static std::string resolveDataDir();

    static Logger*    instance;
    static std::mutex mtx;

    std::ofstream logFile;
};

#endif // LOGGER_H
