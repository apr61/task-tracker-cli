

#include <iostream>
#include "task.h"
#include <cstring>
#include "taskOrchestrator.h"

const std::string TASK_FILE_NAME = "./mytasks.json";

void printHelp()
{
	std::cout << "task-cli [option]" << std::endl;
	std::cout << "option"<< std::endl;
	std::cout << "\t add [task description]" << std::endl;
	std::cout << "\t update task-id [task description]" << std::endl;
	std::cout << "\t delete task-id" << std::endl;
	std::cout << "\t mark-in-progress task-id" << std::endl;
	std::cout << "\t mark-done task-id" << std::endl;
	std::cout << "\t list" << std::endl;
	std::cout << "\t list done" << std::endl;
	std::cout << "\t list todo" << std::endl;
	std::cout << "\t list in-progress" << std::endl;
	std::cout << "--help" << std::endl;
}

int main(int argc, char ** argv)
{
	if(argc < 2)
	{
		printHelp();
		return -1;
	}

	bool canPrintHelp = false;

	TaskOrchestratorActions_t action = TaskOrchestratorActions_t::NONE;
	std::string description = "";
	std::string task_id = "";

	if(strcmp("add", argv[1]) == 0 && argc == 3)
	{
		action = TaskOrchestratorActions_t::ADD_TASK;
		description = argv[2];
	}
	else if(strcmp("update", argv[1]) == 0 && argc == 4)
	{
		action = TaskOrchestratorActions_t::UPDATE_TASK;
		task_id = argv[2];
		description = argv[3];
	}
	else if(strcmp("delete", argv[1]) == 0 && argc == 3)
	{
		action = TaskOrchestratorActions_t::DELETE_TASK;
		task_id = argv[2];
	}
	else if(strcmp("mark-in-progress", argv[1]) == 0 && argc == 3)
	{
		action = TaskOrchestratorActions_t::MARK_TASK_IN_PROGRESS;
		task_id = argv[2];
	}
	else if(strcmp("mark-done", argv[1]) == 0 && argc == 3)
	{
		action = TaskOrchestratorActions_t::MARK_TASK_DONE;
		task_id = argv[2];
	}
	else if(strcmp("list", argv[1]) == 0 && argc == 2)
	{
		action = TaskOrchestratorActions_t::LIST_ALL_TASKS;
	}
	else if(strcmp("list", argv[1]) == 0 && argc == 3)
	{
		if(strcmp(argv[2], "done") == 0)
		{
			action = TaskOrchestratorActions_t::LIST_DONE_TASKS;
		}
		else if(strcmp(argv[2], "in-progress") == 0)
		{
			action = TaskOrchestratorActions_t::LIST_IN_PROGESS_TASKS;
		}
		else if(strcmp(argv[2], "todo") == 0)
		{
			action = TaskOrchestratorActions_t::LIST_TODO_TASKS;
		}
		else
		{
			canPrintHelp = true;
		}
	}
	else
	{
		canPrintHelp = true;
	}

	if(!canPrintHelp)
	{	
		TaskOrchestrator taskOrchestrator(TASK_FILE_NAME);

		taskOrchestrator.start();

		taskOrchestrator.executeCommand(task_id, action, description);
	}
	else
	{
		printHelp();
	}

	return 0;
}
