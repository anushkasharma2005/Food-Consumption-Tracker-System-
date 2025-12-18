#include "food.hpp"
#include <iostream>

// Constructor
Food::Food(const std::string &id, const std::vector<std::string> &keywords, double calories) // Fixed signature
    : identifier(id), searchKeywords(keywords), calorieCount(calories)
{
}

Food::~Food() {}

// Get the identifier of the food
const std::string &Food::getIdentifier() const // Fixed return type
{
    return identifier;
}

// Get the keywords associated with the food
const std::vector<std::string> &Food::getKeywords() const // Fixed return type
{
    return searchKeywords;
}

// Get the calories per serving
double Food::getCalories() const // Fixed return type
{
    return calorieCount;
}

// Set the identifier of the food
void Food::setIdentifier(const std::string &id) // Fixed signature
{
    identifier = id;
}

// Set the keywords associated with the food
void Food::setKeywords(const std::vector<std::string> &keywords) // Fixed signature
{
    searchKeywords = keywords;
}

// Set the calories per serving
void Food::setCalories(double calories) // Fixed signature
{
    calorieCount = calories;
}

// Display food information
void Food::displayInfo() const
{
    std::cout << "Food: " << identifier << std::endl;
    std::cout << "Keywords: ";
    for (const auto &keyword : searchKeywords)
    {
        std::cout << keyword << " ";
    }
    std::cout << std::endl;
    std::cout << "Calories: " << calorieCount << std::endl;
}

// Calculate total calories
double Food::calculateTotalCalories() const
{
    return calorieCount;
}