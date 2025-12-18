#ifndef USER_PROFILE_HPP
#define USER_PROFILE_HPP

#include <string>
#include <memory>
#include "../services/calorie_calc_strategy.hpp"

// Forward declaration
class CalorieCalculationStrategy;

class UserProfile
{
public:
    UserProfile(const std::string &gender, float height, int age, float weight, const std::string &activityLevel);

    // Getters
    const std::string &getGender() const;
    float getHeight() const;
    int getAge() const;
    float getWeight() const;
    const std::string &getActivityLevel() const;

    // Setters
    void setGender(const std::string &gender);
    void setHeight(float height);
    void setAge(int age);
    void setWeight(float weight);
    void setActivityLevel(const std::string &activityLevel);

    // Calorie calculation
    double calculateTargetCalories() const;
    
    // Set calculation strategy by name
    void setCalculationMethod(const std::string& methodName);
    
    // Set calculation strategy directly
    void setCalculationStrategy(std::shared_ptr<CalorieCalculationStrategy> strategy);
    
    // Get current calculation method name
    std::string getCalculationMethod() const;

    void loadFromFile(const std::string &filename);
    void saveToFile(const std::string &filename) const;

private:
    std::string gender;
    float height;
    int age;
    float weight;
    std::string activityLevel;
    
    // Strategy for calorie calculation
    std::shared_ptr<CalorieCalculationStrategy> calculationStrategy;
};

#endif // USER_PROFILE_HPP