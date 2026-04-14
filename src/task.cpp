
#include "task.h"
#include <iostream>
#include <sstream>
#include <ctime>
#include <iomanip>

Task::Task()
{
    std::cout << "Enter Task::Task()" << std::endl;
}

Task::~Task()
{
    std::cout << "Enter Task::~Task()" << std::endl;
}

std::string getCurrentTimeStr()
{
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);

    std::stringstream oss;

    oss << std::put_time(&tm, "%d-%m-%Y %H:%M:%S");

    return oss.str();
}

void Task::addTask(std::string description)
{
    int taskId;

    getLastTaskId(taskId);

    Task_t newTask = {taskId, description, TaskStatus_t::TODO, getCurrentTimeStr(), getCurrentTimeStr()};

    m_tasks.insert({taskId, newTask});

    std::cout << "Task added successfully (ID: " << taskId << ")" << std::endl;
}

TaskError_t Task::updateTask(int id, std::string description)
{
    TaskError_t ret = TaskError_t::E_FAILURE;

    auto taskItr = m_tasks.find(id);

    if(taskItr == m_tasks.end())
    {
        std::cout << "[" << __FUNCTION__ << "] :: Task with ID " << id << " is not available" << std::endl;
    }
    else
    {
        taskItr->second.description = description;
        taskItr->second.updatedAt = getCurrentTimeStr();
        std::cout << "Task updated successfully with (ID: " << id << ")" << std::endl;
        ret = TaskError_t::E_OK;
    }

    return ret;
}

TaskError_t Task::deleteTask(int id)
{
    TaskError_t ret = TaskError_t::E_FAILURE;

    auto taskItr = m_tasks.find(id);

    if(taskItr == m_tasks.end())
    {
        std::cout << "[" << __FUNCTION__ << "] :: Task with ID " << id << " is not available" << std::endl;
    }
    else
    {
        m_tasks.erase(taskItr);
        ret = TaskError_t::E_OK;
        std::cout << "Task deleted successfully with (ID: " << id << ")" << std::endl;
    }

    return ret;
}

void Task::listAllTasks()
{
    for(const auto & t : m_tasks)
    {
        std::cout << "ID: " << t.second.id;
        std::cout << ", Description: " << t.second.description;
        std::cout << ", Status: " << Task::taskStatusStr(t.second.status);
        std::cout << ", Created At: " << t.second.createdAt;
        std::cout << ", Updated At: " << t.second.updatedAt << std::endl;
    }
}


void Task::listAllTasks(TaskStatus_t taskStatus)
{
    for(const auto & t : m_tasks)
    {
        if(taskStatus == t.second.status)
        {
            std::cout << "ID: " << t.second.id;
            std::cout << ", Description: " << t.second.description;
            std::cout << ", Status: " << Task::taskStatusStr(t.second.status);
            std::cout << ", Created At: " << t.second.createdAt;
            std::cout << ", Updated At: " << t.second.updatedAt << std::endl;
        }
    }
}

void Task::getLastTaskId(int & taskId)
{
    if(!m_tasks.empty())
    {
        auto itr = m_tasks.rbegin();

        taskId = itr->first + 1;
    }
    else
    {
        taskId = 1;
    }
}

std::string Task::taskStatusStr(const TaskStatus_t & taskStatus)
{
    std::string taskStatusStr = "todo";

    if(taskStatus == TaskStatus_t::DONE)
    {
        taskStatusStr = "done";
    }
    else if(taskStatus == TaskStatus_t::IN_PROGESS)
    {
        taskStatusStr = "in-progress";
    }
    else
    {
        taskStatusStr = "todo";
    }

    return taskStatusStr;
}

TaskStatus_t Task::taskStatusStrToEnum(const std::string & taskStatus)
{
    TaskStatus_t status = TaskStatus_t::TODO;

    if("done" == taskStatus)
    {
        status = TaskStatus_t::DONE;
    }
    else if("in-progress" == taskStatus)
    {
        status = TaskStatus_t::IN_PROGESS;
    }
    else
    {
        status = TaskStatus_t::TODO;
    }

    return status;
}