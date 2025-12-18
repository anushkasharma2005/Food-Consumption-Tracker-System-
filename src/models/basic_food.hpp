#ifndef BASIC_FOOD_HPP
#define BASIC_FOOD_HPP

#include "food.hpp"
#include <string>
#include <vector>

class BasicFood : public Food
{
public:
    BasicFood(const std::string &id, const std::vector<std::string> &keywords, double calories);
    // Constructor
    
    // override destructor
    // Destructor
    virtual ~BasicFood() override;

    // Override virtual methods from Food class
    virtual void displayInfo() const override;
    virtual double calculateTotalCalories() const override;

    // Extra method for BasicFood specific functionality
    virtual const std::vector<std::string> &getKeywords() const override;
};

#endif // BASIC_FOOD_HPP