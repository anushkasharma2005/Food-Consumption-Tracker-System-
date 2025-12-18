#ifndef CLI_MANAGER_HPP
#define CLI_MANAGER_HPP

#include <string>
#include <vector>
#include <memory>
#include "../models/food.hpp"
#include "../services/database_service.hpp"
#include "../services/food_log_service.hpp"
#include "../services/undo_manager.hpp"
#include "../models/user_profile.hpp"
#include "../services/calorie_summary_service.hpp"
#include "../services/calorie_calc_strategy.hpp"


// Command line interface for food tracking application

class CLIManager
{
public:
    CLIManager(); // Constructor - initializes services and sets current date
    ~CLIManager(); // Destructor - cleans up allocated resources
    
    void initialize(); // Loads food database and log entries
    void run(); // Main loop for user interaction

private:
    // Database and log paths
    std::string foodFilePath = "../data/foods.txt";
    std::string logFilePath = "../data/daily_logs.txt";
    
    // Services
    DatabaseService* dbService;
    FoodLogService* logService;
    UserProfile* userProfile;
    CalorieSummaryService* calorieSummaryService;
    
    // Undo manager for command history
    UndoManager undoManager;
    
    // Food database
    std::vector<Food*> foods;
    
    // Current date for logging
    std::string currentDate;
    
    // UI methods
    void displayWelcomeMessage();
    void displayMenu();
    void handleUserChoice(int choice);
    
    // Food management methods
    void addBasicFood();
    void addCompositeFood();
    void saveDatabase();
    
    // Log management methods
    void logFoodConsumption();
    void viewDailyLog();
    void removeFoodFromLog();
    void clearDailyLog();
    void selectDate();
    void searchFoodsByKeywords();
    void saveLog();
    
    // Command history methods
    void undoLastAction();
    void redoLastAction();
    
    // Helper methods
    void displayFood(const Food* food) const;
    void displayFoodList(const std::vector<std::shared_ptr<Food>>& foodList) const;
    void displayLogEntries(const std::vector<LogEntry>& entries) const;

    // user profile methods
    void viewCalorieSummary();
    void updateUserProfile();
};

#endif // CLI_MANAGER_HPP