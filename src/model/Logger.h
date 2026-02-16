#pragma once
#include <string>
#include <vector>
#include <mutex>
#include <deque>
#include <sstream>
#include <chrono>
#include <iomanip>

namespace restaurant {

/**
 * @brief Types of log events in the simulation.
 */
enum class LogType {
    INFO,
    CUSTOMER,
    KITCHEN,
    ORDER,
    SCHEDULER,
    SYNC
};

inline const char* logTypeToString(LogType t) {
    switch (t) {
        case LogType::INFO:      return "[INFO]";
        case LogType::CUSTOMER:  return "[CUSTOMER]";
        case LogType::KITCHEN:   return "[KITCHEN]";
        case LogType::ORDER:     return "[ORDER]";
        case LogType::SCHEDULER: return "[SCHEDULER]";
        case LogType::SYNC:      return "[SYNC]";
        default:                 return "[UNKNOWN]";
    }
}

struct LogEntry {
    double      simTime;
    LogType     type;
    std::string message;
};

/**
 * @brief Thread-safe logger for simulation events.
 */
class Logger {
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }

    void log(LogType type, double simTime, const std::string& msg) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_entries.push_back({simTime, type, msg});
        if (m_entries.size() > 500) {
            m_entries.pop_front();
        }
    }

    std::vector<LogEntry> getEntries() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return std::vector<LogEntry>(m_entries.begin(), m_entries.end());
    }

    void clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_entries.clear();
    }

private:
    Logger() = default;
    mutable std::mutex      m_mutex;
    std::deque<LogEntry>    m_entries;
};

} // namespace restaurant
