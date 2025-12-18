#include "database_service.hpp"
#include "../models/basic_food.hpp"
#include "../models/composite_food.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>

// Constructor
DatabaseService::DatabaseService(const std::string &foodFile, const std::string &logFile)
    : foodFile(foodFile), logFile(logFile) {}

// load the foods from the file
bool DatabaseService::loadFoods(std::vector<Food *> &foods)
{
    std::ifstream file(foodFile);
    if (!file.is_open())
    {
        std::cerr << "Error opening food file: " << foodFile << std::endl;
        return false;
    }

    // Clear existing foods to avoid memory leaks
    for (auto food : foods)
    {
        delete food;
    }
    foods.clear();

    // First pass: Create all basic foods
    std::map<std::string, Food*> foodMap; // For looking up foods by identifier
    std::vector<std::pair<std::string, std::vector<std::pair<std::string, double>>>> compositeFoods;

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string type, identifier;
        std::vector<std::string> tokens;
        
        // Tokenize the CSV line
        std::string token;
        while (std::getline(iss, token, ','))
        {
            tokens.push_back(token);
        }
        
        if (tokens.size() < 3) // Minimum: type,id,calories or type,id,component
        {
            std::cerr << "Invalid format in line: " << line << std::endl;
            continue;
        }
        
        type = tokens[0];
        identifier = tokens[1];
        
        if (type == "B") // Basic Food
        {
            // Last token is calories, everything else is keywords
            double calories;
            try {
                calories = std::stod(tokens.back());
                
                // Create keywords vector (excluding type, id, and calories)
                std::vector<std::string> keywords(tokens.begin() + 2, tokens.end() - 1);
                
                // Create and add basic food
                BasicFood* food = new BasicFood(identifier, keywords, calories);
                foods.push_back(food);
                foodMap[identifier] = food;
            } 
            catch (const std::exception& e) {
                std::cerr << "Error parsing calories in line: " << line << std::endl;
                continue;
            }
        }
        else if (type == "C") // Composite Food
        {
            // Parse keywords (tokens 2 to n-1) and components (last token)
            std::vector<std::string> keywords(tokens.begin() + 2, tokens.end() - 1);
            
            // Create composite food
            CompositeFood* food = new CompositeFood(identifier, keywords);
            foods.push_back(food);
            foodMap[identifier] = food;
            
            // Parse components (format: "food1:amount1;food2:amount2;...")
            std::vector<std::pair<std::string, double>> components;
            std::istringstream componentStream(tokens.back());
            std::string component;
            
            while (std::getline(componentStream, component, ';'))
            {
                std::istringstream componentParts(component);
                std::string foodId;
                double amount;
                
                if (std::getline(componentParts, foodId, ':') && 
                    (componentParts >> amount))
                {
                    components.push_back(std::make_pair(foodId, amount));
                }
            }
            
            // Store for second pass
            compositeFoods.push_back(std::make_pair(identifier, components));
        }
        else
        {
            std::cerr << "Unknown food type in line: " << line << std::endl;
        }
    }
    
    file.close();
    
    // Second pass: Add components to composite foods
    for (const auto& compositeInfo : compositeFoods)
    {
        const std::string& compositeFoodId = compositeInfo.first;
        const auto& componentsList = compositeInfo.second;
        
        // Find the composite food in the map
        auto it = foodMap.find(compositeFoodId);
        if (it == foodMap.end()) {
            std::cerr << "Composite food not found: " << compositeFoodId << std::endl;
            continue;
        }
        
        CompositeFood* compositeFood = dynamic_cast<CompositeFood*>(it->second);
        if (!compositeFood) {
            std::cerr << "Invalid food type for: " << compositeFoodId << std::endl;
            continue;
        }
        
        // Add each component
        for (const auto& component : componentsList)
        {
            const std::string& componentFoodId = component.first;
            double servings = component.second;
            
            auto componentIt = foodMap.find(componentFoodId);
            if (componentIt == foodMap.end()) {
                std::cerr << "Component food not found: " << componentFoodId << std::endl;
                continue;
            }
            
            compositeFood->addComponent(componentIt->second, servings);
        }
    }

    return true;
}

// Save the foods to the file
bool DatabaseService::saveFoods(const std::vector<Food *> &foods)
{
    std::ofstream file(foodFile);
    if (!file.is_open())
    {
        std::cerr << "Error opening food file for writing: " << foodFile << std::endl;
        return false;
    }

    for (const auto &food : foods)
    {
        // Try to cast to CompositeFood
        const CompositeFood* compositeFood = dynamic_cast<const CompositeFood*>(food);
        
        if (compositeFood) {
            // Write composite food format: C,id,keyword1,keyword2,...,component1:amount1;component2:amount2
            file << "C," << food->getIdentifier();
            
            // Write keywords
            for (const auto& keyword : food->getKeywords()) {
                file << "," << keyword;
            }
            
            // Write components
            file << ",";
            const auto& components = compositeFood->getComponents();
            bool isFirst = true;
            for (const auto& comp : components) {
                if (!isFirst) file << ";";
                file << comp.first->getIdentifier() << ":" << comp.second;
                isFirst = false;
            }
            
            file << "\n";
        } 
        else {
            // Write basic food format: B,id,keyword1,keyword2,...,calories
            file << "B," << food->getIdentifier();
            
            // Write keywords
            for (const auto& keyword : food->getKeywords()) {
                file << "," << keyword;
            }
            
            // Write calories
            file << "," << food->getCalories() << "\n";
        }
    }

    file.close();
    return true;
}