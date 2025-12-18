#ifndef FOOD_LOG_SERVICE_HPP
#define FOOD_LOG_SERVICE_HPP

#include <vector>
#include <string>
#include <memory>
#include <map>
#include <functional>
#include "../models/food.hpp"
#include "../models/log_entry.hpp"
#include "database_service.hpp"

class FoodLogService
{
public:
    FoodLogService(const std::string &logFilePath);
    void loadLog();
    void saveLog();
    
    // Log management functions
    void addFood(const Food &food, int servings, const std::string &date = "");
    bool removeFood(const std::string &foodIdentifier, int servings, const std::string &date = "");
    std::vector<LogEntry> viewLog(const std::string &date = "") const;
    void clearLog(const std::string &date = "");
    void clearAllLogs();
    
    // Helper functions
    std::shared_ptr<Food> getFood(const std::string &foodIdentifier) const;
    std::vector<LogEntry> getEntriesForDate(const std::string &date) const;
    std::map<std::string, int> getConsolidatedEntriesForDate(const std::string &date = "") const;
    void addLogEntry(const LogEntry &entry);
    std::vector<std::string> getAvailableDates() const;
    
    // Food search functions
    std::vector<std::shared_ptr<Food>> findFoodsByKeywords(
        const std::vector<std::string> &keywords, 
        bool matchAll = true) const;
    
    void setFoodDatabase(const std::vector<Food*> &foods);

private:
    std::string logFilePath;
    std::vector<LogEntry> logEntries;
    std::vector<std::shared_ptr<Food>> foodDatabase;
    
    std::string getCurrentDateString() const;
    void sortEntriesByDate();
};

#endif // FOOD_LOG_SERVICE_HPP