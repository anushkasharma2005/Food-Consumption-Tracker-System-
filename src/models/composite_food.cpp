#include "composite_food.hpp"
#include <iostream>
#include <numeric>

CompositeFood::CompositeFood(const std::string &id, const std::vector<std::string> &keywords)
    : Food(id, keywords, 0.0), components() {} // constructor

CompositeFood::~CompositeFood() {} // destructor

void CompositeFood::addComponent(Food* food, double amount) // adds a component to the composite food
{
    components.push_back(std::make_pair(food, amount));
}

const std::vector<std::pair<Food*, double>>& CompositeFood::getComponents() const // returns components
{
    return components;
}

void CompositeFood::displayInfo() const // displays composite food information
{
    std::cout << "Composite Food: " << getIdentifier() << std::endl;
    std::cout << "Keywords: ";
    for (const auto &keyword : getKeywords())
    {
        std::cout << keyword << " ";
    }
    std::cout << std::endl;
    std::cout << "Total Calories: " << calculateTotalCalories() << std::endl;

    std::cout << "Components:" << std::endl;
    for (const auto &comp : components)
    {
        double componentCaloriesPerServing = comp.first->calculateTotalCalories();
        double totalComponentCalories = componentCaloriesPerServing * comp.second;
        
        std::cout << "  - " << comp.first->getIdentifier()
                  << " (Amount: " << comp.second
                  << ", Calories per serving: " << componentCaloriesPerServing
                  << ", Total: " << totalComponentCalories << ")" << std::endl;
        
        // Check if this is a composite food component
        const CompositeFood* compositeComponent = dynamic_cast<const CompositeFood*>(comp.first);
        if (compositeComponent) {
            std::cout << "    (Composite food with " 
                      << compositeComponent->getComponents().size() << " components)" << std::endl;
        }
    }
}

double CompositeFood::calculateTotalCalories() const // calculates total calories
{
    double total = 0.0;
    for (const auto &comp : components)
    {
        total += comp.first->calculateTotalCalories() * comp.second;
    }
    return total;
}