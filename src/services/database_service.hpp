#ifndef DATABASE_SERVICE_HPP
#define DATABASE_SERVICE_HPP

#include <string>
#include <vector>
#include "../models/food.hpp"
#include "../models/log_entry.hpp"

class DatabaseService
{
public:
    DatabaseService(const std::string &foodFile, const std::string &logFile);
    bool loadFoods(std::vector<Food *> &foods);
    bool saveFoods(const std::vector<Food *> &foods);

private:
    std::string foodFile;
    std::string logFile;
};

#endif // DATABASE_SERVICE_HPP