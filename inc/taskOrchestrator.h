
#ifndef TASK_ORCHESTRATOR_H
#define TASK_ORCHESTRATOR_H

#include "task.h"
#include "json.h"
#include "fileSystem.h"


class TaskOrchestrator
{
private:
    Json m_json;
    FileSystem m_fileSystem;
    Task m_taskObj;

public:
    TaskOrchestrator(const std::string taskJsonFile);
    ~TaskOrchestrator();
};


#endif