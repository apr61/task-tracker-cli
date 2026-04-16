
#ifndef JSON_H
#define JSON_H

#include "task_types.h"
#include <vector>

class Json
{
private:
    std::string convertTaskToJson(const Task_t & task);

public:
    Json(/* args */);
    ~Json();

    std::string convertTaskToJsonStr(const std::vector<Task_t> & tasks);
    void convertJsonStrToTasks(std::string jsonStr, std::vector<Task_t> & tasks);
    static int convertStrToInt(std::string value);
};


#endif