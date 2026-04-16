
#include "json.h"
#include <sstream>
#include <iostream>
#include "task.h"

Json::Json()
{
}

Json::~Json()
{   
}

int Json::convertStrToInt(std::string value)
{
    int num = 1;
    try{
        num = std::stoi(value);
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "[" << __FUNCTION__ << "] :: Caught invalid argument exception while converting string to int" << e.what() << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << "[" << __FUNCTION__ << "] :: Caught exception while converting string to int" << e.what() << std::endl;
    }
    return num;
}

std::string Json::convertTaskToJson(const Task_t & task)
{
    std::stringstream ss;

    ss << "\t{\n";
    ss << "\t\t" << "\"id\": \"" << task.id << "\",\n";
    ss << "\t\t" << "\"description\": \"" << task.description << "\",\n";
    ss << "\t\t" << "\"status\": \"" << Task::taskStatusStr(task.status) << "\",\n";
    ss << "\t\t" << "\"createdAt\": \"" << task.createdAt << "\",\n";
    ss << "\t\t" << "\"updatedAt\": \"" << task.updatedAt << "\"\n";
    ss << "\t}";
    
    return ss.str();
}

std::string Json::convertTaskToJsonStr(const std::vector<Task_t> & tasks)
{
    TaskError_t err = TaskError_t::E_FAILURE;

    size_t totalTasks = tasks.size();

    std::stringstream ss;
    ss << "[\n";
    for(size_t i = 0; i < totalTasks; i++)
    {
        ss << convertTaskToJson(tasks[i]);
        
        if(i != tasks.size() - 1)
        {
            ss << ",";
        }
        ss << "\n";
    }
    ss << "]";

    return ss.str();
}

void Json::convertJsonStrToTasks(std::string jsonStr, std::vector<Task_t> & tasks)
{
    Task_t taskFromJson = {0, "", TaskStatus_t::TODO, "", ""};
    
    bool keyCompleted = false;
    bool inQuotes = false;
    
    bool gotKey = false;
    bool gotValue = false;
    
    std::string key = "";
    std::string value = "";
    
    bool inJsonOb = false;
    
    for(int i = 0; i < jsonStr.size(); i++)
    {
        char c = jsonStr[i];
        // 1. Find start and end of the key
        // 2. get the key
        // 3. Find start and end of value
        // 4. get the value
        
        if(c == '{')
        {
            inJsonOb = true;
        }
        if(c == '}')
        {
            inJsonOb = false;
            
            tasks.push_back(taskFromJson);
            taskFromJson = {0, "", TaskStatus_t::TODO, "", ""};
        }
        
        if(inJsonOb && gotKey && gotValue)
        {
            
            if(key == "id")
            {
                taskFromJson.id = Json::convertStrToInt(value);
            }
            else if(key == "description")
            {
                taskFromJson.description = value;
            }
            else if(key == "status")
            {
                taskFromJson.status = Task::taskStatusStrToEnum(value);
            }
            else if(key == "createdAt")
            {
                taskFromJson.createdAt = value;
            }
            else if(key == "updatedAt")
            {
                taskFromJson.updatedAt = value;
            }
            else
            {
                //error, invalid json
                break;
            }
            
            keyCompleted = false;
            gotKey = false;
            gotValue = false;
            key = "";
            value = "";
        }
        
        if(inJsonOb)
        {
            if(c == '"')
            {
                inQuotes = !inQuotes;
                
                if(!inQuotes)
                {
                    if(!keyCompleted)
                    {
                        gotKey = true;
                    }
                    else
                    {
                        gotValue = true;    
                    }
                }
                
                continue;
            }
            
            if(!inQuotes && c == ':')
            {
                keyCompleted = true;
                continue;
            }
            
            if(inQuotes)
            {
                if(!keyCompleted)
                {
                    key += c;
                }
                else
                {
                    value += c;
                }
            }
        }
    }
}