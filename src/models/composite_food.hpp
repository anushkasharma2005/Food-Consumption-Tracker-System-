#ifndef COMPOSITE_FOOD_HPP
#define COMPOSITE_FOOD_HPP

#include "food.hpp"
#include <string>
#include <vector>
#include <utility>

class CompositeFood : public Food
{
public:
    CompositeFood(const std::string &id, const std::vector<std::string> &keywords);
    virtual ~CompositeFood() override;

    void addComponent(Food* food, double amount);
    const std::vector<std::pair<Food*, double>>& getComponents() const;

    // Override virtual methods from Food class
    virtual void displayInfo() const override;
    virtual double calculateTotalCalories() const override;
    virtual const std::vector<std::string>& getKeywords() const override { return Food::getKeywords(); }

private:
    std::vector<std::pair<Food*, double>> components;
};

#endif // COMPOSITE_FOOD_HPP