// food_data_source.hpp
#ifndef FOOD_DATA_SOURCE_HPP
#define FOOD_DATA_SOURCE_HPP

#include "basic_food.hpp"
#include <vector>
#include <string>
#include <memory>

class FoodDataSource {
public:
    virtual ~FoodDataSource() = default;
    
    // Main method to import foods from the source
    virtual std::vector<std::unique_ptr<BasicFood>> importFoods() = 0;
    
    // Optional method to specify source connection details
    virtual void configure(const std::string& sourceUrl, const std::string& apiKey = "") = 0;
    
    // Method to check if the source is available
    virtual bool isAvailable() const = 0;
};

#endif // FOOD_DATA_SOURCE_HPP