#include "calorie_summary_service.hpp"
#include "../models/user_profile.hpp"
#include <ctime>
#include <sstream>
#include <iomanip>

// Constructor
CalorieSummaryService::CalorieSummaryService(const FoodLogService &logService, const UserProfile &userProfile)
    : logService(logService), userProfile(userProfile) {}

// Get summary for a specific date
CalorieSummaryService::CalorieSummary CalorieSummaryService::getCalorieSummary(const std::string &date) const
{
    CalorieSummary summary;

    // Get consumed calories
    summary.consumed = getCaloriesConsumed(date);

    // Get target calories
    summary.target = userProfile.calculateTargetCalories();

    // Calculate difference (positive = excess, negative = available)
    summary.difference = summary.consumed - summary.target;

    return summary;
}

// Calculate calories consumed on a specific date
double CalorieSummaryService::getCaloriesConsumed(const std::string &date) const
{
    std::string targetDate = date.empty() ? getCurrentDateString() : date;

    // Get all entries for the date
    std::vector<LogEntry> entries = logService.getEntriesForDate(targetDate);

    double total = 0.0;

    // Sum up calories from all entries
    for (const auto &entry : entries)
    {
        std::shared_ptr<Food> food = logService.getFood(entry.getFoodIdentifier());
        if (food)
        {
            total += food->calculateTotalCalories() * entry.getServings();
        }
    }

    return total;
}

// Get the current date as a string
std::string CalorieSummaryService::getCurrentDateString() const
{
    std::time_t t = std::time(nullptr);
    std::tm *now = std::localtime(&t);

    std::ostringstream oss;
    oss << std::put_time(now, "%Y-%m-%d");
    return oss.str();
}