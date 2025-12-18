// food_source_factory.cpp
#include "food_source_factory.hpp"
// Add other adapters as they are implemented
// #include "mcdonalds_data_adapter.hpp"
// #include "nutritionix_adapter.hpp"

std::unique_ptr<FoodDataSource> FoodSourceFactory::createDataSource(const std::string& sourceType) 
{
    /* 
    if (sourceType == "mcdonalds") {
        return std::make_unique<McDonaldsDataAdapter>();
    }
    else if (sourceType == "nutritionix") {
        return std::make_unique<NutritionixAdapter>();
    }
    */
    
    // Default case
    return nullptr;
}