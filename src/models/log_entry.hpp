#ifndef LOG_ENTRY_HPP
#define LOG_ENTRY_HPP

#include <string>

// This class represents a single entry in the food log.
// It contains the date, food identifier, and number of servings.
class LogEntry
{
public:
   LogEntry(const std::string &date, const std::string &foodId, int servings)
       : date(date), foodIdentifier(foodId), servings(servings) {}

   const std::string &getDate() const { return date; } // Get the date of the log entry
   const std::string &getFoodIdentifier() const { return foodIdentifier; } // Get the food identifier
   int getServings() const { return servings; } // Get the number of servings
   void setServings(int newServings) { servings = newServings; } // Set the number of servings

private:
   std::string date;
   std::string foodIdentifier;
   int servings;
};

#endif // LOG_ENTRY_HPP