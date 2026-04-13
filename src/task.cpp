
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

TaskError_t Task::addTask(std::string description)
{
    TaskError_t ret = TaskError_t::E_FAILURE;

    return ret;
}

TaskError_t Task::updateTask(int id, std::string description)
{
    TaskError_t ret = TaskError_t::E_FAILURE;

    return ret;
}

TaskError_t Task::deleteTask(int id)
{
    TaskError_t ret = TaskError_t::E_FAILURE;

    return ret;
}

void Task::listAllTasks()
{
}


void Task::listAllTasks(TaskStatus_t taskStatus)
{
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