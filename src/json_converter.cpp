
#include <iostream>

#include <string>
#include <sstream>
#include <vector>

struct task{
    std::string id;
    std::string description;
    std::string status;
};

std::string createJsonObj(task & t)
{
    std::stringstream ss;
    ss << "\t{\n";
    ss << "\t\t" << "\"id\": \"" << t.id << "\",\n";
    ss << "\t\t" << "\"description\": \"" << t.description << "\",\n";
    ss << "\t\t" << "\"status\": \"" << t.status << "\"\n";
    ss << "\t}";
    
    return ss.str();
}

std::string convertToJson(std::vector<task> & tasks)
{
    std::stringstream ss;
    ss << "[\n";
    for(int i = 0; i < tasks.size(); i++)
    {
        ss << createJsonObj(tasks[i]);
        
        if(i != tasks.size() - 1)
        {
            ss << ",";
        }
        ss << "\n";
    }
    ss << "]";
    
    std::cout << ss.str() << std::endl;
    
    return ss.str();
}

void jsonStrToObj(std::string jsonStr, std::vector<task> & p_task)
{
    std::cout << "len :: " << jsonStr.size() << std::endl;
    
    task taskFromJson = {"", "", ""};
    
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
            
            p_task.push_back(taskFromJson);
            taskFromJson = {"", "", ""};
        }
        
        if(inJsonOb && gotKey && gotValue)
        {
            std::cout << "key :: " << key << ", value :: " << value << std::endl;
            
            if(key == "id")
            {
                taskFromJson.id = value;
            }
            else if(key == "description")
            {
                taskFromJson.description = value;
            }
            else if(key == "status")
            {
                taskFromJson.status = value;
            }
            else
            {
                //
            }
            
            //newLine = true;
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

int main()
{
    std::vector<task> tasks = {
        {"101", "Task1", "todo"},
        {"102", "Task2", "todo"},
        {"103", "Task3", "todo"},
        {"104", "Task4", "todo"},
        {"105", "Task5", "todo"},
    };
    
    //convertToJson(tasks);
    
    std::string str = R"([
        {
                "id": "101",
                "description": "Task1",
                "status": "todo"
        },
        {
                "id": "102",
                "description": "Task2",
                "status": "done"
        },
        {
                "id": "103",
                "description": "Task3",
                "status": "todo"
        }
])";
    
    std::vector<task> tasks_from_json_string = {};
    
    jsonStrToObj(str, tasks_from_json_string);
    
    convertToJson(tasks_from_json_string);

    return 0;
}