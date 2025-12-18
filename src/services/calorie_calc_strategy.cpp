#include "calorie_calc_strategy.hpp"
#include "../models/user_profile.hpp"
#include <algorithm>

// Initialize static map for the factory
std::map<std::string, std::shared_ptr<CalorieCalculationStrategy>> 
    CalorieCalculationStrategyFactory::strategies;

// Static helper method for activity multipliers
double CalorieCalculationStrategy::getActivityMultiplier(const std::string& activityLevel) {
    if (activityLevel == "sedentary") {
        return 1.2;  // Little or no exercise
    } else if (activityLevel == "active") {
        return 1.55; // Moderate exercise (3-5 days a week)
    } else if (activityLevel == "very active") {
        return 1.725; // Heavy exercise (6-7 days a week)
    } else {
        return 1.375; // Default to light exercise (1-3 days a week)
    }
}

// Harris-Benedict implementation
double HarrisBenedictStrategy::calculateCalories(const UserProfile& profile) const {
    double bmr;
    
    if (profile.getGender() == "male") {
        // Original Harris-Benedict Equation for men
        bmr = 66 + (13.7 * profile.getWeight()) + (5 * profile.getHeight()) - (6.8 * profile.getAge());
    } else {
        // Original Harris-Benedict Equation for women
        bmr = 655 + (9.6 * profile.getWeight()) + (1.8 * profile.getHeight()) - (4.7 * profile.getAge());
    }
    
    // Adjust BMR based on activity level
    return bmr * getActivityMultiplier(profile.getActivityLevel());
}

// Mifflin-St Jeor implementation
double MifflinStJeorStrategy::calculateCalories(const UserProfile& profile) const {
    double bmr;
    
    if (profile.getGender() == "male") {
        bmr = (10 * profile.getWeight()) + (6.25 * profile.getHeight()) - (5 * profile.getAge()) + 5;
    } else {
        bmr = (10 * profile.getWeight()) + (6.25 * profile.getHeight()) - (5 * profile.getAge()) - 161;
    }
    
    // Adjust BMR based on activity level
    return bmr * getActivityMultiplier(profile.getActivityLevel());
}

// Factory method to create strategies
std::shared_ptr<CalorieCalculationStrategy> 
CalorieCalculationStrategyFactory::createStrategy(const std::string& strategyName) {
    // Convert to lowercase for case-insensitive comparison
    std::string name = strategyName;
    std::transform(name.begin(), name.end(), name.begin(), ::tolower);
    
    // Check if we have this strategy registered
    if (strategies.empty()) {
        // Register built-in strategies on first use
        strategies["harris-benedict"] = std::make_shared<HarrisBenedictStrategy>();
        strategies["harris"] = strategies["harris-benedict"]; // Alias
        
        strategies["mifflin-st jeor"] = std::make_shared<MifflinStJeorStrategy>();
        strategies["mifflin"] = strategies["mifflin-st jeor"]; // Alias
    }
    
    auto it = strategies.find(name);
    if (it != strategies.end()) {
        return it->second;
    }
    
    throw std::invalid_argument("Unknown calorie calculation strategy: " + strategyName);
}

// Register a new strategy
void CalorieCalculationStrategyFactory::registerStrategy(
    const std::string& name, std::shared_ptr<CalorieCalculationStrategy> strategy) {
    
    // Convert to lowercase for case-insensitive comparison
    std::string lowerName = name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
    
    strategies[lowerName] = strategy;
}