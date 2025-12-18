#include "cli_manager.hpp"
#include "../models/basic_food.hpp"
#include "../models/composite_food.hpp"
#include "../services/log_commands.hpp"
#include "../services/undo_manager.hpp"
#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>

CLIManager::CLIManager()
{
    dbService = new DatabaseService(foodFilePath, logFilePath);
    logService = new FoodLogService(logFilePath);
    userProfile = new UserProfile("male", 175.0f, 30, 70.0f, "sedentary");
    
    try {
        userProfile->loadFromFile("../data/user_profile.txt");
        std::cout << "User profile loaded successfully." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Could not load user profile, using default values." << std::endl;
    }
    
    calorieSummaryService = new CalorieSummaryService(*logService, *userProfile);
        
    // Set current date
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(now, "%Y-%m-%d");
    currentDate = oss.str();
}

CLIManager::~CLIManager()
{
    // Clean up allocated Food objects
    for (auto food : foods) {
        delete food;
    }
    delete dbService;
    delete logService;
    delete userProfile;
    delete calorieSummaryService;
}

void CLIManager::displayWelcomeMessage()
{
    std::cout << "Welcome to the Food Tracker CLI!" << std::endl;
    std::cout << "Track your food intake and manage your diet goals." << std::endl;
    std::cout << "Current date: " << currentDate << std::endl;
}

void CLIManager::displayMenu()
{
    std::cout << "\nMenu Options:" << std::endl;
    std::cout << "1. Add Basic Food" << std::endl;
    std::cout << "2. Add Composite Food" << std::endl;
    std::cout << "3. Log Food Consumption" << std::endl;
    std::cout << "4. View Daily Log" << std::endl;
    std::cout << "5. Remove Food from Log" << std::endl;
    std::cout << "6. Clear Daily Log" << std::endl;
    std::cout << "7. Select Date" << std::endl;
    std::cout << "8. Search Foods by Keywords" << std::endl;
    std::cout << "9. Undo Last Action" << std::endl;
    std::cout << "10. Redo Last Action" << std::endl;
    std::cout << "11. View Calorie Summary" << std::endl;
    std::cout << "12. Update User Profile" << std::endl;
    std::cout << "13. Save Database" << std::endl;
    std::cout << "14. Save Log" << std::endl;
    std::cout << "15. Exit" << std::endl;
}

void CLIManager::run()
{
    displayWelcomeMessage();
    int choice;
    do
    {
        displayMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        // Clear the input buffer in case of invalid input
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = 0;  // Set to invalid choice
        }
        
        handleUserChoice(choice);
    } while (choice != 15);
}

void CLIManager::handleUserChoice(int choice)
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    switch (choice)
    {
    case 1:
        addBasicFood();
        break;
    case 2:
        addCompositeFood();
        break;
    case 3:
        logFoodConsumption();
        break;
    case 4:
        viewDailyLog();
        break;
    case 5:
        removeFoodFromLog();
        break;
    case 6:
        clearDailyLog();
        break;
    case 7:
        selectDate();
        break;
    case 8:
        searchFoodsByKeywords();
        break;
    case 9:
        undoLastAction();
        break;
    case 10:
        redoLastAction();
        break;
    case 11:
        viewCalorieSummary();
        break;
    case 12:
        updateUserProfile();
        break;
    case 13:
        saveDatabase();
        break;
    case 14:
        saveLog();
        break;
    case 15:
        std::cout << "Saving database and log before exit..." << std::endl;
        saveDatabase();
        saveLog();
        try {
            userProfile->saveToFile("../data/user_profile.txt");
            std::cout << "User profile saved successfully." << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Failed to save user profile: " << e.what() << std::endl;
        }
        std::cout << "Exiting the Food Tracker. Goodbye!" << std::endl;
        break;
    default:
        std::cout << "Invalid choice. Please try again." << std::endl;
        break;
    }
}
void CLIManager::initialize()
{
    // Load foods from database
    std::cout << "Loading food database..." << std::endl;
    if (dbService->loadFoods(foods)) {
        std::cout << foods.size() << " food items loaded successfully." << std::endl;
        
        // Set food database in log service
        logService->setFoodDatabase(foods);
        
        // Load log entries
        logService->loadLog();
        std::cout << "Food log loaded successfully." << std::endl;
    } else {
        std::cout << "Failed to load food database or database is empty." << std::endl;
    }
}

void CLIManager::addBasicFood()
{
    std::string identifier;
    std::vector<std::string> keywords;
    double calories;
    
    // Get food identifier
    std::cout << "Enter food identifier (name): ";
    std::getline(std::cin, identifier);
    
    // Get keywords
    std::string keywordInput;
    std::cout << "Enter search keywords (comma-separated): ";
    std::getline(std::cin, keywordInput);
    
    // Parse keywords
    std::istringstream keywordStream(keywordInput);
    std::string keyword;
    while (std::getline(keywordStream, keyword, ',')) {
        // Trim whitespace
        keyword.erase(0, keyword.find_first_not_of(" \t\n\r"));
        keyword.erase(keyword.find_last_not_of(" \t\n\r") + 1);
        
        if (!keyword.empty()) {
            keywords.push_back(keyword);
        }
    }
    
    // Get calories
    while (true) {
        std::cout << "Enter calories per serving: ";
        std::string caloriesInput;
        std::getline(std::cin, caloriesInput);
        
        try {
            calories = std::stod(caloriesInput);
            if (calories < 0) {
                std::cout << "Calories cannot be negative. Please try again." << std::endl;
                continue;
            }
            break;
        }
        catch (const std::exception&) {
            std::cout << "Invalid input. Please enter a valid number." << std::endl;
        }
    }
    
    // Create and add the new food
    BasicFood* newFood = new BasicFood(identifier, keywords, calories);
    foods.push_back(newFood);
    
    std::cout << "Basic food added successfully:" << std::endl;
    newFood->displayInfo();
}

void CLIManager::saveDatabase()
{
    if (dbService->saveFoods(foods)) {
        std::cout << "Database saved successfully." << std::endl;
    } else {
        std::cout << "Failed to save database." << std::endl;
    }
}

void CLIManager::addCompositeFood()
{
    if (foods.empty()) {
        std::cout << "No foods available to create a composite food. Please add some basic foods first." << std::endl;
        return;
    }
    
    std::string identifier;
    std::vector<std::string> keywords;
    std::vector<std::pair<Food*, double>> components;
    
    // Get composite food identifier
    std::cout << "Enter composite food identifier (name): ";
    std::getline(std::cin, identifier);
    
    // Get keywords
    std::string keywordInput;
    std::cout << "Enter search keywords (comma-separated): ";
    std::getline(std::cin, keywordInput);
    
    // Parse keywords
    std::istringstream keywordStream(keywordInput);
    std::string keyword;
    while (std::getline(keywordStream, keyword, ',')) {
        // Trim whitespace
        keyword.erase(0, keyword.find_first_not_of(" \t\n\r"));
        keyword.erase(keyword.find_last_not_of(" \t\n\r") + 1);
        
        if (!keyword.empty()) {
            keywords.push_back(keyword);
        }
    }
    
    // Display available foods
    std::cout << "\nAvailable foods for creating composite food:" << std::endl;
    for (size_t i = 0; i < foods.size(); i++) {
        std::cout << i + 1 << ". " << foods[i]->getIdentifier() 
                  << " (" << foods[i]->calculateTotalCalories() << " calories)" << std::endl;
    }
    
    // Get components until user is done
    bool addingComponents = true;
    while (addingComponents) {
        // Get component selection
        int componentIndex;
        std::cout << "\nSelect a food component (enter index, 0 to finish): ";
        std::string indexInput;
        std::getline(std::cin, indexInput);
        
        try {
            componentIndex = std::stoi(indexInput);
            
            if (componentIndex == 0) {
                // User is done adding components
                addingComponents = false;
                continue;
            }
            
            if (componentIndex < 1 || componentIndex > static_cast<int>(foods.size())) {
                std::cout << "Invalid index. Please try again." << std::endl;
                continue;
            }
            
            // Get servings
            double servings;
            std::cout << "Enter number of servings: ";
            std::string servingsInput;
            std::getline(std::cin, servingsInput);
            
            try {
                servings = std::stod(servingsInput);
                if (servings <= 0) {
                    std::cout << "Servings must be positive. Please try again." << std::endl;
                    continue;
                }
                
                // Add component to the list
                components.push_back(std::make_pair(foods[componentIndex - 1], servings));
                std::cout << "Added " << servings << " serving(s) of " 
                          << foods[componentIndex - 1]->getIdentifier() << std::endl;
                
            } catch (const std::exception&) {
                std::cout << "Invalid servings input. Please try again." << std::endl;
            }
        } catch (const std::exception&) {
            std::cout << "Invalid index input. Please try again." << std::endl;
        }
    }
    
    if (components.empty()) {
        std::cout << "Cannot create a composite food with no components. Operation cancelled." << std::endl;
        return;
    }
    
    // Create the composite food
    CompositeFood* newFood = new CompositeFood(identifier, keywords);
    
    // Add all components
    for (const auto& comp : components) {
        newFood->addComponent(comp.first, comp.second);
    }
    
    // Add to foods list
    foods.push_back(newFood);
    
    std::cout << "\nComposite food added successfully:" << std::endl;
    newFood->displayInfo();
}

void CLIManager::logFoodConsumption()
{
    // First check if we have any foods in the database
    if (foods.empty()) {
        std::cout << "No foods available to log. Please add some foods first." << std::endl;
        return;
    }
    
    // Ask user if they want to search for a specific food
    std::cout << "Do you want to search for a specific food? (y/n): ";
    std::string searchChoice;
    std::getline(std::cin, searchChoice);
    
    std::vector<Food*> foodsToDisplay;
    
    if (searchChoice == "y" || searchChoice == "Y") {
        // Get search keywords
        std::vector<std::string> keywords;
        std::string keywordInput;
        
        std::cout << "Enter search keywords (comma-separated): ";
        std::getline(std::cin, keywordInput);
        
        // Parse keywords
        std::istringstream keywordStream(keywordInput);
        std::string keyword;
        while (std::getline(keywordStream, keyword, ',')) {
            // Trim whitespace
            keyword.erase(0, keyword.find_first_not_of(" \t\n\r"));
            keyword.erase(keyword.find_last_not_of(" \t\n\r") + 1);
            
            if (!keyword.empty()) {
                keywords.push_back(keyword);
            }
        }
        // Ask for search type
        std::cout << "Match all keywords or any keyword? (all/any): ";
        std::string matchChoice;
        std::getline(std::cin, matchChoice);
        bool matchAll = (matchChoice == "all");
        
        // Perform simple search matching keywords
        for (const auto& food : foods) {
            bool match = false;
            
            if (matchAll) {
                // Food must match all keywords
                match = true;
                for (const auto& kw : keywords) {
                    bool hasKeyword = false;
                    for (const auto& foodKw : food->getKeywords()) {
                        if (foodKw == kw) {
                            hasKeyword = true;
                            break;
                        }
                    }
                    if (!hasKeyword) {
                        match = false;
                        break;
                    }
                }
            } else {
                // Food must match any keyword
                for (const auto& kw : keywords) {
                    for (const auto& foodKw : food->getKeywords()) {
                        if (foodKw == kw) {
                            match = true;
                            break;
                        }
                    }
                    if (match) break;
                }
            }
            
            if (match) {
                foodsToDisplay.push_back(food);
            }
        }
    } else {
        // Display all foods
        foodsToDisplay = foods;
    }
    
    // Display food choices
    if (foodsToDisplay.empty()) {
        std::cout << "No matching foods found." << std::endl;
        return;
    }
    
    std::cout << "\nAvailable foods:" << std::endl;
    for (size_t i = 0; i < foodsToDisplay.size(); i++) {
        std::cout << i + 1 << ". " << foodsToDisplay[i]->getIdentifier() 
                  << " (" << foodsToDisplay[i]->calculateTotalCalories() << " calories)" << std::endl;
    }
    
    // Select food
    int foodIndex;
    std::cout << "Select a food to log (enter index): ";
    std::string indexInput;
    std::getline(std::cin, indexInput);
    
    try {
        foodIndex = std::stoi(indexInput);
        
        if (foodIndex < 1 || foodIndex > static_cast<int>(foodsToDisplay.size())) {
            std::cout << "Invalid index. Operation cancelled." << std::endl;
            return;
        }
        // Get number of servings
        int servings;
        std::cout << "Enter number of servings: ";
        std::string servingsInput;
        std::getline(std::cin, servingsInput);
        
        try {
            servings = std::stoi(servingsInput);
            if (servings <= 0) {
                std::cout << "Servings must be positive. Operation cancelled." << std::endl;
                return;
            }
            
            // Create and execute command to add food to log
            Food* selectedFood = foodsToDisplay[foodIndex - 1];
            std::shared_ptr<Command> cmd = std::make_shared<AddFoodCommand>(
                *logService, 
                *selectedFood,
                servings, 
                currentDate
            );
            
            undoManager.executeCommand(cmd);
            
            std::cout << "Added " << servings << " serving(s) of " 
                      << selectedFood->getIdentifier() 
                      << " to log for " << currentDate << std::endl;
            
        } catch (const std::exception&) {
            std::cout << "Invalid servings input. Operation cancelled." << std::endl;
        }
    } catch (const std::exception&) {
        std::cout << "Invalid index input. Operation cancelled." << std::endl;
    }
}

void CLIManager::viewDailyLog()
{
    // Get log entries for current date
    std::vector<LogEntry> entries = logService->viewLog(currentDate);
    
    // Display the entries
    std::cout << "\nFood log for " << currentDate << ":" << std::endl;
    displayLogEntries(entries);
}

void CLIManager::removeFoodFromLog()
{
    // First check if we have any entries for the current date
    std::vector<LogEntry> entries = logService->viewLog(currentDate);
    
    if (entries.empty()) {
        std::cout << "No food entries for " << currentDate << "." << std::endl;
        return;
    }
    
    // Display current log entries
    std::cout << "Food log entries for " << currentDate << ":" << std::endl;
    for (size_t i = 0; i < entries.size(); ++i) {
        std::shared_ptr<Food> food = logService->getFood(entries[i].getFoodIdentifier());
        std::cout << i + 1 << ". " << entries[i].getFoodIdentifier() 
                  << " (Servings: " << entries[i].getServings() << ")";
                  
        if (food) {
            std::cout << " - " << food->calculateTotalCalories() * entries[i].getServings() << " calories";
        }
        
        std::cout << std::endl;
    }
    
    // Get entry to remove
    int entryIndex;
    std::cout << "Select entry to remove (enter index): ";
    std::string indexInput;
    std::getline(std::cin, indexInput);
    
    try {
        entryIndex = std::stoi(indexInput);
        
        if (entryIndex < 1 || entryIndex > static_cast<int>(entries.size())) {
            std::cout << "Invalid index. Operation cancelled." << std::endl;
            return;
        }
        
        // Create and execute command to remove food from log
        const LogEntry& entryToRemove = entries[entryIndex - 1];
        std::shared_ptr<Command> cmd = std::make_shared<RemoveFoodCommand>(*logService, 
                                                     entryToRemove.getFoodIdentifier(), 
                                                     entryToRemove.getServings(), 
                                                     currentDate);
        
        undoManager.executeCommand(cmd);
        
        std::cout << "Removed " << entryToRemove.getServings() << " serving(s) of " 
                  << entryToRemove.getFoodIdentifier() << " from log for " << currentDate << std::endl;
        
    } catch (const std::exception&) {
        std::cout << "Invalid index input. Operation cancelled." << std::endl;
    }
}

void CLIManager::clearDailyLog()
{
    std::cout << "Are you sure you want to clear all entries for " << currentDate << "? (y/n): ";
    std::string confirmation;
    std::getline(std::cin, confirmation);
    
    if (confirmation == "y" || confirmation == "Y") {
        // Create and execute command to clear log for current date
        std::shared_ptr<Command> cmd = std::make_shared<ClearLogCommand>(*logService, currentDate);
        undoManager.executeCommand(cmd);
        
        std::cout << "Cleared all entries for " << currentDate << "." << std::endl;
    } else {
        std::cout << "Operation cancelled." << std::endl;
    }
}

void CLIManager::selectDate()
{
    std::cout << "Current date: " << currentDate << std::endl;
    std::cout << "Enter new date (YYYY-MM-DD): ";
    std::string newDate;
    std::getline(std::cin, newDate);
    
    // Validate date format (basic validation)
    if (newDate.length() != 10 || newDate[4] != '-' || newDate[7] != '-') {
        std::cout << "Invalid date format. Please use YYYY-MM-DD." << std::endl;
        return;
    }
    
    // Update current date
    currentDate = newDate;
    std::cout << "Date updated to: " << currentDate << std::endl;
}

void CLIManager::searchFoodsByKeywords()
{
    // Get search keywords
    std::vector<std::string> keywords;
    std::string keywordInput;
    
    std::cout << "Enter search keywords (comma-separated): ";
    std::getline(std::cin, keywordInput);
    
    // Parse keywords
    std::istringstream keywordStream(keywordInput);
    std::string keyword;
    while (std::getline(keywordStream, keyword, ',')) {
        // Trim whitespace
        keyword.erase(0, keyword.find_first_not_of(" \t\n\r"));
        keyword.erase(keyword.find_last_not_of(" \t\n\r") + 1);
        
        if (!keyword.empty()) {
            keywords.push_back(keyword);
        }
    }
    
    // Ask for search type
    std::cout << "Match all keywords or any keyword? (all/any): ";
    std::string matchChoice;
    std::getline(std::cin, matchChoice);
    bool matchAll = (matchChoice == "all");
    
    // Perform search by creating a vector of raw Food pointers to pass to the log service
    std::vector<Food*> tempFoodPtrs;
    for (const auto& food : foods) {
        tempFoodPtrs.push_back(food);
    }
    logService->setFoodDatabase(tempFoodPtrs);
    
    // Get search results
    std::vector<std::shared_ptr<Food>> results = logService->findFoodsByKeywords(keywords, matchAll);
    
    // Display results
    std::cout << "\nSearch results:" << std::endl;
    displayFoodList(results);
}

void CLIManager::undoLastAction()
{
    if (undoManager.canUndo()) {
        undoManager.undo();
        std::cout << "Last action undone." << std::endl;
    } else {
        std::cout << "Nothing to undo." << std::endl;
    }
}

void CLIManager::redoLastAction()
{
    if (undoManager.canRedo()) {
        undoManager.redo();
        std::cout << "Action redone." << std::endl;
    } else {
        std::cout << "Nothing to redo." << std::endl;
    }
}

void CLIManager::displayFood(const Food* food) const
{
    std::cout << food->getIdentifier() << " (" << food->calculateTotalCalories() << " calories)" << std::endl;
    
    // Display keywords
    std::cout << "  Keywords: ";
    const auto& keywords = food->getKeywords();
    for (size_t i = 0; i < keywords.size(); i++) {
        std::cout << keywords[i];
        if (i < keywords.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
    
    // If it's a composite food, display components
    const CompositeFood* compositeFood = dynamic_cast<const CompositeFood*>(food);
    if (compositeFood) {
        std::cout << "  Components:" << std::endl;
        for (const auto& component : compositeFood->getComponents()) {
            std::cout << "    " << component.second << " serving(s) of " 
                      << component.first->getIdentifier() << std::endl;
        }
    }
}

void CLIManager::displayFoodList(const std::vector<std::shared_ptr<Food>>& foodList) const
{
    if (foodList.empty()) {
        std::cout << "No foods to display." << std::endl;
        return;
    }
    
    for (size_t i = 0; i < foodList.size(); i++) {
        std::cout << i + 1 << ". ";
        displayFood(foodList[i].get());
    }
}

void CLIManager::saveLog()
{
    logService->saveLog();
    std::cout << "Log saved successfully." << std::endl;
}

void CLIManager::viewCalorieSummary()
{
    auto summary = calorieSummaryService->getCalorieSummary(currentDate);
    
    std::cout << "\nCalorie Summary for " << currentDate << ":" << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    std::cout << "Calories consumed: " << std::fixed << std::setprecision(1) << summary.consumed << std::endl;
    std::cout << "Target calories:   " << std::fixed << std::setprecision(1) << summary.target << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    
    if (summary.difference < 0) {
        std::cout << "Calories available: " << std::fixed << std::setprecision(1) 
                  << -summary.difference << std::endl;
    } else if (summary.difference > 0) {
        std::cout << "Excess calories:   " << std::fixed << std::setprecision(1) 
                  << summary.difference << std::endl;
    } else {
        std::cout << "You've hit your calorie target exactly!" << std::endl;
    }
}

void CLIManager::updateUserProfile()
{
    std::cout << "\nCurrent User Profile:" << std::endl;
    std::cout << "Gender: " << userProfile->getGender() << std::endl;
    std::cout << "Height (cm): " << userProfile->getHeight() << std::endl;
    std::cout << "Age (years): " << userProfile->getAge() << std::endl;
    std::cout << "Weight (kg): " << userProfile->getWeight() << std::endl;
    std::cout << "Activity Level: " << userProfile->getActivityLevel() << std::endl;
    
    std::cout << "\nUpdate User Profile:" << std::endl;
    
    // Age
    std::cout << "Enter age in years [" << userProfile->getAge() << "]: ";
    std::string ageStr;
    std::getline(std::cin, ageStr);
    if (!ageStr.empty()) {
        try {
            int age = std::stoi(ageStr);
            if (age > 0) {
                userProfile->setAge(age);
            } else {
                std::cout << "Age must be positive. Using previous value." << std::endl;
            }
        } catch (const std::exception&) {
            std::cout << "Invalid age value. Using previous value." << std::endl;
        }
    }
    
    // Weight
    std::cout << "Enter weight in kg [" << userProfile->getWeight() << "]: ";
    std::string weightStr;
    std::getline(std::cin, weightStr);
    if (!weightStr.empty()) {
        try {
            float weight = std::stof(weightStr);
            if (weight > 0) {
                userProfile->setWeight(weight);
            } else {
                std::cout << "Weight must be positive. Using previous value." << std::endl;
            }
        } catch (const std::exception&) {
            std::cout << "Invalid weight value. Using previous value." << std::endl;
        }
    }
    
    // Activity level
    std::cout << "Enter activity level (sedentary/active/very active) [" 
              << userProfile->getActivityLevel() << "]: ";
    std::string activityLevel;
    std::getline(std::cin, activityLevel);
    if (!activityLevel.empty()) {
        if (activityLevel == "sedentary" || activityLevel == "active" || activityLevel == "very active") {
            userProfile->setActivityLevel(activityLevel);
        } else {
            std::cout << "Invalid activity level. Using previous value." << std::endl;
        }
    }
    std::cout << "Enter calculation method (harris/mifflin) [" 
              << userProfile->getCalculationMethod() << "]: ";
    std::string method;
    std::getline(std::cin, method);
    if (!method.empty()) {
        if (method == "harris" || method == "mifflin") {
        userProfile->setCalculationMethod(method);
        } else {
            std::cout << "Invalid calculation method. Using previous value." << std::endl;
        }
    }
    
    // Save the updated profile
    try {
        userProfile->saveToFile("../data/user_profile.txt");
        std::cout << "User profile updated and saved successfully." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Failed to save user profile: " << e.what() << std::endl;
    }
    
    // Display the calculated target calories
    std::cout << "\nYour target calorie intake: " 
              << std::fixed << std::setprecision(1) 
              << userProfile->calculateTargetCalories() << " calories per day" << std::endl;
}

// Update the displayLogEntries method to show calorie summary at the bottom
void CLIManager::displayLogEntries(const std::vector<LogEntry>& entries) const
{
    if (entries.empty()) {
        std::cout << "No entries for this date." << std::endl;
        return;
    }
    
    double totalCalories = 0.0;
    
    for (const auto& entry : entries) {
        std::shared_ptr<Food> food = logService->getFood(entry.getFoodIdentifier());
        std::cout << "- " << entry.getFoodIdentifier() 
                  << " (Servings: " << entry.getServings() << ")";
                  
        if (food) {
            double calories = food->calculateTotalCalories() * entry.getServings();
            totalCalories += calories;
            std::cout << " - " << calories << " calories";
        } else {
            std::cout << " - Unknown food";
        }
        
        std::cout << std::endl;
    }
    
    // Add calorie target info at the end
    auto summary = calorieSummaryService->getCalorieSummary(currentDate);
    
    std::cout << "\nTotal calories for " << currentDate << ": " << totalCalories << std::endl;
    std::cout << "Target calories: " << summary.target << std::endl;
    
    double difference = summary.difference;
    
    if (difference < 0) {
        std::cout << "Calories available: " << -difference << std::endl;
    } else if (difference > 0) {
        std::cout << "Excess calories: " << difference << std::endl;
    } else {
        std::cout << "You've hit your calorie target exactly!" << std::endl;
    }
}