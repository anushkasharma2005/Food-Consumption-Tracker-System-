// food_source_factory.hpp
#ifndef FOOD_SOURCE_FACTORY_HPP
#define FOOD_SOURCE_FACTORY_HPP

#include "food_data_source.hpp"
#include <string>
#include <memory>

class FoodSourceFactory {
public:
    static std::unique_ptr<FoodDataSource> createDataSource(const std::string& sourceType);
};

#endif // FOOD_SOURCE_FACTORY_HPP