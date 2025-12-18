#include "user_profile.hpp"
#include <fstream>   // For file operations
#include <stdexcept> // For exceptions
#include "../services/calorie_calc_strategy.hpp"

// Constructor
UserProfile::UserProfile(const std::string &gender, float height, int age, float weight, const std::string &activityLevel)
    : gender(gender), height(height), age(age), weight(weight), activityLevel(activityLevel)
{
    // Set default calculation strategy
    setCalculationMethod("mifflin");
}

// Getters
const std::string &UserProfile::getGender() const // get gender of the user
{
    return gender;
}

float UserProfile::getHeight() const // get height of the user
{
    return height;
}

int UserProfile::getAge() const // get age of the user
{
    return age;
}

float UserProfile::getWeight() const // get weight of the user
{
    return weight;
}

const std::string &UserProfile::getActivityLevel() const // get activity level of the user
{
    return activityLevel;
}

// Get the current calculation method name
std::string UserProfile::getCalculationMethod() const {
    return calculationStrategy ? calculationStrategy->getName() : "Unknown";
}

// Setters
// Set the calculation method by name
void UserProfile::setCalculationMethod(const std::string& methodName) {
    try {
        calculationStrategy = CalorieCalculationStrategyFactory::createStrategy(methodName);
    } catch (const std::invalid_argument& e) {
        // Fall back to default strategy
        calculationStrategy = CalorieCalculationStrategyFactory::createStrategy("mifflin");
    }
}

// Set the calculation strategy directly
void UserProfile::setCalculationStrategy(std::shared_ptr<CalorieCalculationStrategy> strategy) {
    if (strategy) {
        calculationStrategy = strategy;
    }
}

// Setters for user profile attributes
void UserProfile::setGender(const std::string &gender)
{
    this->gender = gender;
}

void UserProfile::setHeight(float height)
{
    this->height = height;
}

void UserProfile::setAge(int age)
{
    this->age = age;
}

void UserProfile::setWeight(float weight)
{
    this->weight = weight;
}

void UserProfile::setActivityLevel(const std::string &activityLevel)
{
    this->activityLevel = activityLevel;
}

// Calculate target calories using the current strategy
double UserProfile::calculateTargetCalories() const {
    if (!calculationStrategy) {
        throw std::runtime_error("No calorie calculation strategy set");
    }
    
    return calculationStrategy->calculateCalories(*this);
}

// loadFromFile method
void UserProfile::loadFromFile(const std::string &filename) {
    std::ifstream file(filename);
    if (!file)
        throw std::runtime_error("Unable to open file");

    std::string calculationMethodName;
    file >> gender >> height >> age >> weight >> activityLevel >> calculationMethodName;
    file.close();
    
    // Set the calculation method using the loaded name
    setCalculationMethod(calculationMethodName);
}

// saveToFile method
void UserProfile::saveToFile(const std::string &filename) const {
    std::ofstream file(filename);
    if (!file)
        throw std::runtime_error("Unable to open file");

    file << gender << " " << height << " " << age << " " << weight << " " 
         << activityLevel << " " << getCalculationMethod();
    file.close();
}