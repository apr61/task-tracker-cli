
#ifndef TASK_ORCHESTRATOR_H
#define TASK_ORCHESTRATOR_H

#include "task.h"
#include "json.h"
#include "fileSystem.h"

enum class TaskOrchestratorActions_t
{
    ADD_TASK = 0,
    UPDATE_TASK,
    DELETE_TASK,
    LIST_ALL_TASKS,
    LIST_DONE_TASKS,
    LIST_IN_PROGESS_TASKS,
    LIST_TODO_TASKS,
    MARK_TASK_DONE,
    MARK_TASK_IN_PROGRESS,
    NONE
};

class TaskOrchestrator
{
private:
    Json m_json;
    FileSystem m_fileSystem;
    Task m_taskObj;

    std::string m_taskFileName = "";

public:
    TaskOrchestrator(const std::string taskJsonFile);
    ~TaskOrchestrator();

    void start();
    void executeCommand(const std::string task_id, const TaskOrchestratorActions_t action, const std::string description);
};


#endif