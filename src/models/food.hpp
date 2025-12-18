#ifndef FOOD_HPP
#define FOOD_HPP

#include <string>
#include <vector>

class Food
{
public:
    Food(const std::string &id, const std::vector<std::string> &keywords, double calories); // Fixed signature

    // Make destructor virtual for proper inheritance
    virtual ~Food();

    // Getters
    const std::string &getIdentifier() const;
    virtual const std::vector<std::string> &getKeywords() const;
    double getCalories() const;

    // Setters
    void setIdentifier(const std::string &id);
    void setKeywords(const std::vector<std::string> &keywords);
    void setCalories(double calories);

    // Virtual methods that can be overridden by derived classes
    virtual void displayInfo() const;
    virtual double calculateTotalCalories() const;

protected:
    std::string identifier;
    std::vector<std::string> searchKeywords;
    double calorieCount;
};

#endif // FOOD_HPP