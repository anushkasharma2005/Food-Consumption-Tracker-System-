#include "file_handler.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include "../models/food.hpp" // Include Food class definition

FileHandler::FileHandler(const std::string &filePath) : filePath(filePath) {}

bool FileHandler::loadData(std::vector<Food> &foods)
{
    if (!fileExists(filePath))
    {
        std::cerr << "File does not exist: " << filePath << std::endl;
        return false;
    }

    std::vector<std::string> lines = readFile(filePath);
    for (const auto &line : lines)
    {
        std::istringstream iss(line);
        std::string identifier, keyword;
        double calories;

        if (!(iss >> identifier >> keyword >> calories))
        {
            std::cerr << "Error parsing line: " << line << std::endl;
            continue;
        }

        std::vector<std::string> keywords;
        keywords.push_back(keyword);
        foods.emplace_back(identifier, keywords, calories);
    }

    return true;
}

bool FileHandler::saveData(const std::vector<Food> &foods)
{
    std::vector<std::string> lines;
    for (const auto &food : foods)
    {
        std::string keyword;
        if (!food.getKeywords().empty())
        {
            keyword = food.getKeywords()[0];
        }

        std::ostringstream oss;
        oss << food.getIdentifier() << " " << keyword << " " << food.getCalories();
        lines.push_back(oss.str());
    }

    writeFile(filePath, lines);
    return true;
}

std::vector<std::string> FileHandler::readFile(const std::string &filePath)
{
    std::vector<std::string> lines;
    std::ifstream file(filePath);

    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            lines.push_back(line);
        }
        file.close();
    }

    return lines;
}

void FileHandler::writeFile(const std::string &filePath, const std::vector<std::string> &data)
{
    std::ofstream file(filePath);

    if (file.is_open())
    {
        for (const auto &line : data)
        {
            file << line << std::endl;
        }
        file.close();
    }
    else
    {
        std::cerr << "Unable to open file for writing: " << filePath << std::endl;
    }
}

void FileHandler::appendToFile(const std::string &filePath, const std::string &data)
{
    std::ofstream file(filePath, std::ios::app);

    if (file.is_open())
    {
        file << data << std::endl;
        file.close();
    }
    else
    {
        std::cerr << "Unable to open file for appending: " << filePath << std::endl;
    }
}

bool FileHandler::fileExists(const std::string &filePath)
{
    std::ifstream file(filePath);
    return file.good();
}