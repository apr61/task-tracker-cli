
#include "task.h"
#include <iostream>

Task::Task()
{
    std::cout << "Enter Task::Task()" << std::endl;
}

Task::~Task()
{
    std::cout << "Enter Task::~Task()" << std::endl;
}

taskError_t Task::addTask(std::string description)
{
    taskError_t ret = taskError_t::E_FAILURE;

    return ret;
}

taskError_t Task::updateTask(int id, std::string description)
{
    taskError_t ret = taskError_t::E_FAILURE;

    return ret;
}

taskError_t Task::deleteTask(int id)
{
    taskError_t ret = taskError_t::E_FAILURE;

    return ret;
}

void Task::listAllTasks()
{
}


void Task::listAllTasks(taskStatus_t taskStatus)
{
}