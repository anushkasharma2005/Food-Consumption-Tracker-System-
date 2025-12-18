#include "basic_food.hpp"
#include <iostream>

BasicFood::BasicFood(const std::string &id, const std::vector<std::string> &keywords, double calories)
    : Food(id, keywords, calories) {} // constructor

BasicFood::~BasicFood() {}  // destructor

void BasicFood::displayInfo() const // displays food information
{
    std::cout << "Basic Food: " << getIdentifier() << std::endl;
    std::cout << "Keywords: ";
    for (const auto &keyword : getKeywords())
    {
        std::cout << keyword << " ";
    }
    std::cout << std::endl;
    std::cout << "Calories: " << getCalories() << std::endl;
}

double BasicFood::calculateTotalCalories() const // calculates total calories
{
    return getCalories();
}

const std::vector<std::string> &BasicFood::getKeywords() const // returns keywords
{
    return Food::getKeywords();
}