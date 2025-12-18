#ifndef FILE_HANDLER_HPP
#define FILE_HANDLER_HPP

#include <string>
#include <vector>

// Forward declaration
class Food;

class FileHandler
{
public:
    // Constructor
    FileHandler(const std::string &filePath);

    // Data operations
    bool loadData(std::vector<Food> &foods);
    bool saveData(const std::vector<Food> &foods);

    // File operations
    static std::vector<std::string> readFile(const std::string &filePath);
    static void writeFile(const std::string &filePath, const std::vector<std::string> &data);
    static void appendToFile(const std::string &filePath, const std::string &data);
    static bool fileExists(const std::string &filePath);

private:
    std::string filePath;
};

#endif // FILE_HANDLER_HPP