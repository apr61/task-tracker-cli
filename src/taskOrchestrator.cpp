
#include "taskOrchestrator.h"
#include <iostream>

TaskOrchestrator::TaskOrchestrator(const std::string taskJsonFile) : m_fileSystem{FileSystem(taskJsonFile)}
{
    m_taskFileName = taskJsonFile;
}

TaskOrchestrator::~TaskOrchestrator()
{
}

void TaskOrchestrator::start()
{
    if(!m_fileSystem.fileExists())
    {
        std::cerr << "File " << m_taskFileName << " doesnot exists" << std::endl;
    }
    else
    {
        std::string tasksJsonString = "";
        size_t tasksJsonStringLen = 0U;
        
        if(!m_fileSystem.readFromFile(tasksJsonString, tasksJsonStringLen))
        {
            std::cerr << "unable to read from file '" << m_taskFileName << "'" << std::endl;
        }
        else
        {
            std::vector<Task_t> tasks = {};
            m_json.convertJsonStrToTasks(tasksJsonString, tasks);

            m_taskObj.addTasks(tasks);
        }
    }
}


void TaskOrchestrator::executeCommand(const std::string task_id, const TaskOrchestratorActions_t action, const std::string description)
{
    if(TaskOrchestratorActions_t::ADD_TASK == action)
    {
        if(description.size() == 0)
        {
            std::cerr << "ADD_TASK - received empty description" << std::endl;
        }
        else
        {
            m_taskObj.addTask(description);
        }
    }
    else if(TaskOrchestratorActions_t::UPDATE_TASK == action)
    {
        int taskId = Json::convertStrToInt(task_id);

        if(description.size() == 0)
        {
            std::cerr << "UPDATE_TASK - received empty description" << std::endl;
        }
        else
        {
            m_taskObj.updateTask(taskId, description);
        }
    }
    else if(TaskOrchestratorActions_t::MARK_TASK_DONE == action)
    {
        int taskId = Json::convertStrToInt(task_id);

        m_taskObj.updateTask(taskId, TaskStatus_t::DONE);
    }
    else if(TaskOrchestratorActions_t::MARK_TASK_IN_PROGRESS == action)
    {
        int taskId = Json::convertStrToInt(task_id);

        m_taskObj.updateTask(taskId, TaskStatus_t::IN_PROGESS);
    }
    else if(TaskOrchestratorActions_t::DELETE_TASK == action)
    {
        int taskId = Json::convertStrToInt(task_id);
        m_taskObj.deleteTask(taskId);
    }
    else if(TaskOrchestratorActions_t::LIST_ALL_TASKS == action)
    {
        m_taskObj.listAllTasks();
    }
    else if(TaskOrchestratorActions_t::LIST_DONE_TASKS == action)
    {
        m_taskObj.listAllTasks(TaskStatus_t::DONE);
    }
    else if(TaskOrchestratorActions_t::LIST_TODO_TASKS == action)
    {
        m_taskObj.listAllTasks(TaskStatus_t::TODO);
    }
    else if(TaskOrchestratorActions_t::LIST_IN_PROGESS_TASKS == action)
    {
        m_taskObj.listAllTasks(TaskStatus_t::IN_PROGESS);
    }
    

    std::string tasksJsonString =  m_json.convertTaskToJsonStr(m_taskObj.getAllTasks());

    m_fileSystem.writeToFile(tasksJsonString, tasksJsonString.size());
}