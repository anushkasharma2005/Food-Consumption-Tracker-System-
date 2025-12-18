# Food Tracker CLI

## Overview
The Food Tracker CLI is a command-line application designed to help users maintain a database of foods, track daily food consumption, and manage dietary goals. The application allows users to create and manage both basic and composite foods, log daily food intake, and compute target calorie intake based on user profiles.

## Features
- Maintain a database of basic foods with identifiers, keywords, and calorie information.
- Create composite foods from basic foods.
- Log daily food consumption with the ability to add, delete, and view logs.
- Compute target calorie intake based on user profile data.
- Undo actions in the food log.
- User-friendly command-line interface.

## Project Structure
```
food-tracker
├── src
│   ├── main.cpp
│   ├── models
│   ├── services
│   ├── utils
│   └── cli
├── data
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Setup Instructions
1. Clone the repository:
   ```
   git clone <repository-url>
   cd food-tracker
   ```

2. Build the project using CMake:
   ```
   mkdir build
   cd build
   cmake ..
   make
   ```

3. Run the application:
   ```
   ./food-tracker
   ```

## Usage
- Start the application and follow the on-screen prompts to manage your food database and logs.
- Use commands to add, delete, and view foods and logs.
- Access user profile settings to manage dietary goals.

## single file database
- database service handles both basic and composite food in a single file, with a type indicator in each record
`[type],[identifier],[keyword1],[keyword2],...,[last field - either calories or component foods]`
where type is either "B"(basic) or "C"(composite)
- for basic foods, last field is calories
- for composite foods, last field are component pairs (food_id:servings)


# (1. New ways of computing target calories)
Implementation Guide for Calorie Calculation Strategy Pattern
Benefits of This Design

Open/Closed Principle: The code is open for extension but closed for modification. You can add new calculation methods without modifying existing code.
Single Responsibility Principle: Each strategy handles one specific calculation method.
Runtime Flexibility: Users can switch between different calculation methods at runtime.
Easy to Extend: Adding a new method is as simple as creating a new class and registering it with the factory.
Eliminates Ripple Effects: Changes to one calculation method don't affect others, and adding new methods doesn't require changes to other parts of the codebase.

Steps to Add a New Calculation Method

Create a New Strategy Class:

Inherit from CalorieCalculationStrategy
Implement calculateCalories() and getName() methods


Register the Strategy with the Factory:

Call CalorieCalculationStrategyFactory::registerStrategy()
Consider adding aliases for convenient access


No Other Changes Required:

The UserProfile class already knows how to use any strategy
The CalorieSummaryService doesn't need to change at all

# (2. How our design can be expanded to include other nutritional information)
## Design Extensibility

Our diet assistant implementation follows the Composite design pattern with a strong object-oriented architecture. Here's why it's well-positioned for expansion to include additional nutritional information:

## Key Extensibility Features

1. **Extensible Base Class:** The `Food` class has a clean design with core attributes and virtual methods. To add nutritional information like protein or carbohydrates, we would:
   - Add new private/protected member variables in the `Food` class
   - Add corresponding getters/setters
   - Update constructor parameters

2. **Inheritance Structure:** With `BasicFood` and `CompositeFood` inheriting from `Food`, any additions to the base class will automatically propagate to derived classes.

3. **Calculation Method Pattern:** The `calculateTotalCalories()` method shows the pattern for computing nutritional values. Similar methods could be added for other nutrients:
   ```cpp
   double calculateTotalProtein() const;
   double calculateTotalCarbs() const;
   ```

4. **Component Aggregation:** In `CompositeFood`, the components are stored as pairs of pointers and amounts. This already handles the proportional calculation needed for composite foods.

5. **Display Method Framework:** The `displayInfo()` method is already well-structured to add additional nutrition information in the output.

## Implementation Strategy

To implement the expansion, we would:

1. Add the new nutritional fields to `Food`
2. Update constructors in both `Food` and derived classes
3. Implement calculation methods for each nutrient in both `BasicFood` and `CompositeFood`
4. Update the display methods to show the new information

The existing composite pattern will handle the calculations automatically - when you ask for total protein in a composite food, it would sum up the protein from all components multiplied by their amounts, just as our calorie calculation already does.

# (3. External source of food info)
# Adding New Food Information Sources

Our diet assistant app supports importing food information from external sources through a flexible adapter system. Below are the steps to implement a new food source adapter:

## 1. Create a new adapter class

Create two new files for your adapter (.hpp and .cpp file)

**fitness_pal_adapter.hpp**:
```cpp
#ifndef FITNESS_PAL_ADAPTER_HPP
#define FITNESS_PAL_ADAPTER_HPP

#include "food_data_source.hpp"
#include <string>

class FitnessPalAdapter : public FoodDataSource {
public:
    FitnessPalAdapter(const std::string& apiUrl = "https://api.fitnesspal.com/foods");
    virtual ~FitnessPalAdapter() override;

    // Implementation of FoodDataSource interface
    std::vector<std::unique_ptr<BasicFood>> importFoods() override;
    void configure(const std::string& sourceUrl, const std::string& apiKey = "") override;
    bool isAvailable() const override;

private:
    std::string apiUrl;
    std::string apiKey;
    
    // Helper methods specific to FitnessPal's data format
    std::unique_ptr<BasicFood> parseFitnessPalFoodItem(const std::string& jsonData);
};

#endif // FITNESS_PAL_ADAPTER_HPP
```

**fitness_pal_adapter.cpp**:
```cpp
#include "fitness_pal_adapter.hpp"
#include <iostream>
// Include any libraries needed for HTTP requests and data parsing
// #include <curl/curl.h>
// #include <nlohmann/json.hpp>

FitnessPalAdapter::FitnessPalAdapter(const std::string& apiUrl)
    : apiUrl(apiUrl), apiKey("")
{
}

FitnessPalAdapter::~FitnessPalAdapter() 
{
}

std::vector<std::unique_ptr<BasicFood>> FitnessPalAdapter::importFoods() 
{
    std::vector<std::unique_ptr<BasicFood>> foods;
    
    // Implementation specific to FitnessPal's API:
    // 1. Make HTTP request to the API
    // 2. Parse the response format (JSON, XML, etc.)
    // 3. Convert each food item to a BasicFood object
    
    std::cout << "Fetching food data from FitnessPal: " << apiUrl << std::endl;
    
    // Example food creation from parsed data
    auto oatmeal = std::make_unique<BasicFood>(
        "oatmeal", 
        std::vector<std::string>{"breakfast", "grain", "fiber"}, 
        150.0);  // 150 calories per serving
        
    foods.push_back(std::move(oatmeal));
    
    return foods;
}

void FitnessPalAdapter::configure(const std::string& sourceUrl, const std::string& apiKey) 
{
    this->apiUrl = sourceUrl;
    this->apiKey = apiKey;
}

bool FitnessPalAdapter::isAvailable() const 
{
    // Check connectivity to the FitnessPal API
    // For a real implementation, you would test the connection
    return true;
}

std::unique_ptr<BasicFood> FitnessPalAdapter::parseFitnessPalFoodItem(const std::string& jsonData) 
{
    // Parse FitnessPal's specific format
    // This implementation would depend on their API structure
    return nullptr;
}
```

## 2. Register the adapter in the factory

Update **food_source_factory.cpp** to include your new adapter:

```cpp
// food_source_factory.cpp
#include "food_source_factory.hpp"
#include "fitness_pal_adapter.hpp"
// Other adapters

std::unique_ptr<FoodDataSource> FoodSourceFactory::createDataSource(const std::string& sourceType) 
{
    if (sourceType == "fitnesspal") {
        return std::make_unique<FitnessPalAdapter>();
    }
    /* 
    else if (sourceType == "mcdonalds") {
        return std::make_unique<McDonaldsDataAdapter>();
    }
    else if (sourceType == "nutritionix") {
        return std::make_unique<NutritionixAdapter>();
    }
    */
    
    // Default case
    return nullptr;
}
```

## 3. Use the adapter in your application

```cpp
#include "food_source_factory.hpp"
#include <iostream>

void importFoodsFromFitnessPal() {
    // Create the FitnessPal adapter through the factory
    auto fitnesspalSource = FoodSourceFactory::createDataSource("fitnesspal");
    
    if (!fitnesspalSource) {
        std::cout << "Failed to create FitnessPal adapter." << std::endl;
        return;
    }
    
    // Configure with your API credentials if needed
    fitnesspalSource->configure("https://api.fitnesspal.com/v2/foods", "your-api-key");
    
    // Check availability
    if (!fitnesspalSource->isAvailable()) {
        std::cout << "FitnessPal API is currently unavailable." << std::endl;
        return;
    }
    
    // Import the foods
    auto importedFoods = fitnesspalSource->importFoods();
    
    // Process the imported foods
    std::cout << "Imported " << importedFoods.size() << " foods from FitnessPal" << std::endl;
    
    // Add to your food database
    for (auto& food : importedFoods) {
        // Add the food to your database
        foodDatabase.addFood(std::move(food));
    }
}
```

## 4. Implement source-specific parsing logic

Each adapter should handle the specific format and quirks of its data source:

- Parse JSON, XML, CSV, or other formats as provided by the source
- Map external fields to your internal food properties
- Handle any unit conversions (e.g., if the source uses different calorie measurements)
- Extract relevant keywords from food descriptions
- Implement error handling specific to the source's API

## Adding Additional Nutritional Information

The adapter pattern is especially powerful when extending the system to include more nutritional information. If a data source provides additional data (like protein, carbs, fat, etc.):

1. Update your `Food` and `BasicFood` classes to store the new nutritional data
2. In your adapter's parsing logic, extract and map these values to your food objects

The core system remains unchanged while each adapter handles the specific details of its data source.