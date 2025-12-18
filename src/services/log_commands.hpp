#ifndef LOG_COMMANDS_HPP
#define LOG_COMMANDS_HPP

#include "undo_manager.hpp"
#include "food_log_service.hpp"
#include "../models/food.hpp"
#include <string>
#include <memory>

class AddFoodCommand : public Command {
public:
    AddFoodCommand(FoodLogService& logService, const Food& food, int servings, const std::string& date)
        : logService(logService), food(food), servings(servings), date(date) {}

    void execute() override {
        logService.addFood(food, servings, date);
    }

    void undo() override {
        logService.removeFood(food.getIdentifier(), servings, date);
    }

    std::string description() const override {
        return "Add " + std::to_string(servings) + " servings of " + food.getIdentifier() + " on " + date;
    }

private:
    FoodLogService& logService;
    Food food;
    int servings;
    std::string date;
};

class RemoveFoodCommand : public Command {
public:
    RemoveFoodCommand(FoodLogService& logService, const std::string& foodId, int servings, const std::string& date)
        : logService(logService), foodId(foodId), servings(servings), date(date) {
        // Store the complete food object before removal for potential undo
        food = logService.getFood(foodId);
    }

    void execute() override {
        success = logService.removeFood(foodId, servings, date);
    }

    void undo() override {
        if (success && food) {
            logService.addFood(*food, servings, date);
        }
    }

    std::string description() const override {
        return "Remove " + std::to_string(servings) + " servings of " + foodId + " on " + date;
    }

private:
    FoodLogService& logService;
    std::string foodId;
    int servings;
    std::string date;
    std::shared_ptr<Food> food;
    bool success = false;
};

class ClearLogCommand : public Command {
public:
    ClearLogCommand(FoodLogService& logService, const std::string& date)
        : logService(logService), date(date) {
        // Save the current log for that date before clearing
        entries = logService.getEntriesForDate(date);
    }

    void execute() override {
        logService.clearLog(date);
    }

    void undo() override {
        // Restore all entries
        for (const auto& entry : entries) {
            logService.addLogEntry(entry);
        }
    }

    std::string description() const override {
        return "Clear log for " + date;
    }

private:
    FoodLogService& logService;
    std::string date;
    std::vector<LogEntry> entries;
};

#endif // LOG_COMMANDS_HPP