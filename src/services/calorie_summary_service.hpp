#ifndef CALORIE_SUMMARY_SERVICE_HPP
#define CALORIE_SUMMARY_SERVICE_HPP

#include "food_log_service.hpp"
#include <string>
#include <map>
#include <memory>

class UserProfile; // Forward declaration

class CalorieSummaryService {
public:
    struct CalorieSummary {
        double consumed;
        double target;
        double difference;  // positive = excess, negative = available
    };
    
    CalorieSummaryService(const FoodLogService& logService, const UserProfile& userProfile);
    
    // Get summary for a specific date
    CalorieSummary getCalorieSummary(const std::string& date = "") const;
    
    // Calculate calories consumed on a specific date
    double getCaloriesConsumed(const std::string& date = "") const;
    
private:
    const FoodLogService& logService;
    const UserProfile& userProfile;
    
    std::string getCurrentDateString() const;
};

#endif // CALORIE_SUMMARY_SERVICE_HPP