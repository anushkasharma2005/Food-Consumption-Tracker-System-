// food_log_service.cpp
#include "food_log_service.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <set>
#include <map>

// Delimiters for the log file format
const char FOOD_SERVINGS_DELIMITER = ',';    // Between food and servings
const char ENTRY_DELIMITER = ';';            // Between food-servings pairs

// constructor
FoodLogService::FoodLogService(const std::string &logFilePath)
    : logFilePath(logFilePath)
{
    loadLog();
}

// load the log entries from the file
void FoodLogService::loadLog()
{
    std::ifstream file(logFilePath);
    if (!file.is_open())
    {
        std::cerr << "Warning: Log file does not exist or cannot be opened: " << logFilePath << std::endl;
        std::cerr << "A new file will be created when entries are saved." << std::endl;
        return;
    }

    logEntries.clear();
    std::string line;
    
    // Read the entire file line by line
    while (std::getline(file, line))
    {
        // Skip empty lines or comments
        if (line.empty() || line[0] == '/' || line[0] == '#')
            continue;
        
        // Format: date entry1;entry2;entry3...
        // Where each entry is: foodIdentifier,servings
        
        std::istringstream lineStream(line);
        std::string date;
        
        // First token in the line is the date
        if (!(lineStream >> date)) {
            std::cerr << "Error reading date from log line: " << line << std::endl;
            continue;
        }
        
        // Read the rest of the line
        std::string remainder;
        std::getline(lineStream, remainder);
        
        // Split the remainder by entry delimiter
        size_t pos = 0;
        size_t lastPos = 0;
        
        while ((pos = remainder.find(ENTRY_DELIMITER, lastPos)) != std::string::npos) {
            std::string entry = remainder.substr(lastPos, pos - lastPos);
            
            // Skip leading spaces
            size_t entryStart = 0;
            while (entryStart < entry.length() && std::isspace(entry[entryStart])) {
                entryStart++;
            }
            
            if (entryStart < entry.length()) {
                entry = entry.substr(entryStart);
                
                // Split food and servings
                size_t delimPos = entry.find(FOOD_SERVINGS_DELIMITER);
                if (delimPos != std::string::npos) {
                    std::string foodId = entry.substr(0, delimPos);
                    std::string servingsStr = entry.substr(delimPos + 1);
                    
                    try {
                        int servings = std::stoi(servingsStr);
                        LogEntry logEntry(date, foodId, servings);
                        logEntries.push_back(logEntry);
                    } catch (const std::exception& e) {
                        std::cerr << "Error parsing servings: " << servingsStr << std::endl;
                    }
                }
            }
            
            lastPos = pos + 1;
        }
        
        // Process the last entry if there is one
        if (lastPos < remainder.length()) {
            std::string entry = remainder.substr(lastPos);
            
            // Skip leading spaces
            size_t entryStart = 0;
            while (entryStart < entry.length() && std::isspace(entry[entryStart])) {
                entryStart++;
            }
            
            if (entryStart < entry.length()) {
                entry = entry.substr(entryStart);
                
                // Split food and servings
                size_t delimPos = entry.find(FOOD_SERVINGS_DELIMITER);
                if (delimPos != std::string::npos) {
                    std::string foodId = entry.substr(0, delimPos);
                    std::string servingsStr = entry.substr(delimPos + 1);
                    
                    try {
                        int servings = std::stoi(servingsStr);
                        LogEntry logEntry(date, foodId, servings);
                        logEntries.push_back(logEntry);
                    } catch (const std::exception& e) {
                        std::cerr << "Error parsing servings: " << servingsStr << std::endl;
                    }
                }
            }
        }
    }

    file.close();
    
    // Sort entries by date for easier access
    sortEntriesByDate();
}

// save the log entries to the file
void FoodLogService::saveLog()
{
    std::ofstream file(logFilePath);
    if (!file.is_open())
    {
        std::cerr << "Error opening log file for writing: " << logFilePath << std::endl;
        return;
    }

    // Group entries by date and food identifier
    std::map<std::string, std::map<std::string, int>> consolidatedEntries;
    
    for (const auto &entry : logEntries)
    {
        consolidatedEntries[entry.getDate()][entry.getFoodIdentifier()] += entry.getServings();
    }
    
    // Write consolidated entries to file
    for (const auto &dateEntry : consolidatedEntries)
    {
        file << dateEntry.first; // Write date
        
        bool isFirst = true;
        for (const auto &foodEntry : dateEntry.second)
        {
            // Format: date food1,servings1;food2,servings2;...
            if (isFirst) {
                file << " " << foodEntry.first << FOOD_SERVINGS_DELIMITER << foodEntry.second;
                isFirst = false;
            } else {
                file << ENTRY_DELIMITER << foodEntry.first << FOOD_SERVINGS_DELIMITER << foodEntry.second;
            }
        }
        
        file << std::endl;
    }

    file.close();
}

// add food to the log
void FoodLogService::addFood(const Food &food, int servings, const std::string &date)
{
    std::string entryDate = date.empty() ? getCurrentDateString() : date;
    
    // Check if the food already exists for this date
    bool found = false;
    for (auto &entry : logEntries)
    {
        if (entry.getDate() == entryDate && entry.getFoodIdentifier() == food.getIdentifier())
        {
            // Add servings to existing entry
            entry.setServings(entry.getServings() + servings);
            found = true;
            break;
        }
    }
    
    // If the food doesn't exist for this date, add a new entry
    if (!found)
    {
        LogEntry entry(entryDate, food.getIdentifier(), servings);
        logEntries.push_back(entry);
    }
    
    sortEntriesByDate();
    saveLog();
}

// remove food from the log
bool FoodLogService::removeFood(const std::string &foodIdentifier, int servings, const std::string &date)
{
    std::string entryDate = date.empty() ? getCurrentDateString() : date;
    
    // Find all entries for this food on this date
    std::vector<std::vector<LogEntry>::iterator> matchingEntries;
    int totalServings = 0;
    
    for (auto it = logEntries.begin(); it != logEntries.end(); ++it)
    {
        if (it->getDate() == entryDate && it->getFoodIdentifier() == foodIdentifier)
        {
            matchingEntries.push_back(it);
            totalServings += it->getServings();
        }
    }
    
    if (matchingEntries.empty())
    {
        std::cerr << "Food with identifier " << foodIdentifier << " not found in log for date " 
                  << entryDate << std::endl;
        return false;
    }
    
    if (totalServings < servings)
    {
        std::cerr << "Cannot remove " << servings << " servings when only " 
                 << totalServings << " are logged for date " << entryDate << std::endl;
        return false;
    }
    
    // Since we're consolidating entries, we only need to update the first entry
    if (!matchingEntries.empty())
    {
        auto firstEntry = matchingEntries[0];
        int newServings = firstEntry->getServings() - servings;
        
        if (newServings <= 0)
        {
            // Remove the entry entirely
            logEntries.erase(firstEntry);
        }
        else
        {
            // Update the servings count
            firstEntry->setServings(newServings);
        }
    }
    
    saveLog();
    return true;
}

// view the log for a specific date
std::vector<LogEntry> FoodLogService::viewLog(const std::string &date) const
{
    std::string targetDate = date.empty() ? getCurrentDateString() : date;
    std::vector<LogEntry> dateEntries;
    
    for (const auto &entry : logEntries)
    {
        if (entry.getDate() == targetDate)
        {
            dateEntries.push_back(entry);
        }
    }
    
    return dateEntries;
}

// clear the log for a specific date
void FoodLogService::clearLog(const std::string &date)
{
    std::string targetDate = date.empty() ? getCurrentDateString() : date;
    
    auto it = std::remove_if(logEntries.begin(), logEntries.end(),
                            [&targetDate](const LogEntry &entry) {
                                return entry.getDate() == targetDate;
                            });
    
    if (it != logEntries.end()) {
        logEntries.erase(it, logEntries.end());
        saveLog();
    }
}

// clear all logs
void FoodLogService::clearAllLogs()
{
    logEntries.clear();
    saveLog();
}

// get food by identifier
std::shared_ptr<Food> FoodLogService::getFood(const std::string &foodIdentifier) const
{
    for (const auto &food : foodDatabase)
    {
        if (food->getIdentifier() == foodIdentifier)
        {
            return food;
        }
    }
    return nullptr;
}

// get entries for a specific date
std::vector<LogEntry> FoodLogService::getEntriesForDate(const std::string &date) const
{
    return viewLog(date);
}

// add a log entry
void FoodLogService::addLogEntry(const LogEntry &entry)
{
    // Check if the food already exists for this date
    bool found = false;
    for (auto &existingEntry : logEntries)
    {
        if (existingEntry.getDate() == entry.getDate() && 
            existingEntry.getFoodIdentifier() == entry.getFoodIdentifier())
        {
            // Add servings to existing entry
            existingEntry.setServings(existingEntry.getServings() + entry.getServings());
            found = true;
            break;
        }
    }
    
    // If the food doesn't exist for this date, add a new entry
    if (!found)
    {
        logEntries.push_back(entry);
    }
    
    sortEntriesByDate();
    saveLog();
}

// get available dates
std::vector<std::string> FoodLogService::getAvailableDates() const
{
    std::set<std::string> uniqueDates;
    
    for (const auto &entry : logEntries)
    {
        uniqueDates.insert(entry.getDate());
    }
    
    return std::vector<std::string>(uniqueDates.begin(), uniqueDates.end());
}

// get consolidated entries for a specific date
// This function returns a map of food identifiers and their total servings for the specified date
std::map<std::string, int> FoodLogService::getConsolidatedEntriesForDate(const std::string &date) const
{
    std::map<std::string, int> consolidatedEntries;
    std::string targetDate = date.empty() ? getCurrentDateString() : date;
    
    for (const auto &entry : logEntries)
    {
        if (entry.getDate() == targetDate)
        {
            consolidatedEntries[entry.getFoodIdentifier()] += entry.getServings();
        }
    }
    
    return consolidatedEntries;
}

// find foods by keywords
std::vector<std::shared_ptr<Food>> FoodLogService::findFoodsByKeywords(
    const std::vector<std::string> &keywords, bool matchAll) const
{
    if (keywords.empty()) {
        // Return all foods if no keywords are provided
        return foodDatabase;
    }
    
    std::vector<std::shared_ptr<Food>> results;
    
    for (const auto &food : foodDatabase)
    {
        const std::vector<std::string> &foodKeywords = food->getKeywords();
        
        if (matchAll) {
            // All keywords must match
            bool allMatch = true;
            for (const auto &keyword : keywords)
            {
                bool found = false;
                for (const auto &foodKeyword : foodKeywords)
                {
                    // Case-insensitive comparison (simplified)
                    std::string keyword_lower = keyword;
                    std::string foodKeyword_lower = foodKeyword;
                    std::transform(keyword_lower.begin(), keyword_lower.end(), keyword_lower.begin(), ::tolower);
                    std::transform(foodKeyword_lower.begin(), foodKeyword_lower.end(), foodKeyword_lower.begin(), ::tolower);
                    
                    if (foodKeyword_lower.find(keyword_lower) != std::string::npos) {
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    allMatch = false;
                    break;
                }
            }
            
            if (allMatch) {
                results.push_back(food);
            }
        }
        else {
            // Any keyword matches
            for (const auto &keyword : keywords)
            {
                bool found = false;
                for (const auto &foodKeyword : foodKeywords)
                {
                    // Case-insensitive comparison (simplified)
                    std::string keyword_lower = keyword;
                    std::string foodKeyword_lower = foodKeyword;
                    std::transform(keyword_lower.begin(), keyword_lower.end(), keyword_lower.begin(), ::tolower);
                    std::transform(foodKeyword_lower.begin(), foodKeyword_lower.end(), foodKeyword_lower.begin(), ::tolower);
                    
                    if (foodKeyword_lower.find(keyword_lower) != std::string::npos) {
                        results.push_back(food);
                        found = true;
                        break;
                    }
                }
                
                if (found) {
                    break;
                }
            }
        }
    }
    
    return results;
}

// get all foods in the database
void FoodLogService::setFoodDatabase(const std::vector<Food*> &foods)
{
    foodDatabase.clear();
    for (const auto &food : foods) {
        // Create a shared_ptr from the Food* instead of calling clone()
        foodDatabase.push_back(std::shared_ptr<Food>(food, [](Food*) {})); // Empty deleter to avoid double delete
    }
}

std::string FoodLogService::getCurrentDateString() const
{
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    
    std::ostringstream oss;
    oss << std::put_time(now, "%Y-%m-%d");
    return oss.str();
}

void FoodLogService::sortEntriesByDate()
{
    std::sort(logEntries.begin(), logEntries.end(), 
        [](const LogEntry &a, const LogEntry &b) {
            return a.getDate() < b.getDate();
        });
}