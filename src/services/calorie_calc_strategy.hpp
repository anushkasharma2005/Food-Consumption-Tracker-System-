#ifndef CALORIE_CALC_STRATEGY_HPP
#define CALORIE_CALC_STRATEGY_HPP

#include <string>
#include <memory>
#include <stdexcept>
#include <map>

// Forward declaration
class UserProfile;

/**
 * Abstract strategy interface for calorie calculation methods
 */
class CalorieCalculationStrategy {
public:
    virtual ~CalorieCalculationStrategy() = default;
    
    // Calculate target calories based on user profile
    virtual double calculateCalories(const UserProfile& profile) const = 0;
    
    // Get the name of this calculation strategy
    virtual std::string getName() const = 0;
    
    // Helper method for activity multipliers - can be used by any strategy
    static double getActivityMultiplier(const std::string& activityLevel);
};

// Implementation of Harris-Benedict equation
class HarrisBenedictStrategy : public CalorieCalculationStrategy {
public:
    double calculateCalories(const UserProfile& profile) const override;
    std::string getName() const override { return "Harris-Benedict"; }
};

// Implementation of Mifflin-St Jeor equation
class MifflinStJeorStrategy : public CalorieCalculationStrategy {
public:
    double calculateCalories(const UserProfile& profile) const override;
    std::string getName() const override { return "Mifflin-St Jeor"; }
};

// Factory for creating strategy objects
class CalorieCalculationStrategyFactory {
public:
    static std::shared_ptr<CalorieCalculationStrategy> createStrategy(const std::string& strategyName);
    
    // Register a new strategy (useful for plugins or extensions)
    static void registerStrategy(const std::string& name, std::shared_ptr<CalorieCalculationStrategy> strategy);
    
private:
    static std::map<std::string, std::shared_ptr<CalorieCalculationStrategy>> strategies;
};

#endif // CALORIE_CALCULATION_STRATEGY_HPP