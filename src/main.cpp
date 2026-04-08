

#include <iostream>
#include "task.h"
#include <cstring>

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

	std::string action = "";
	std::string description = "";
	std::string task_id = "";
	taskStatus_t queryTaskStatus = taskStatus_t::TODO;

	if(strcmp("add", argv[1]) == 0 && argc == 3)
	{
		action = "add";
		description = argv[2];
	}
	else if(strcmp("update", argv[1]) == 0 && argc == 4)
	{
		action = "update";
		task_id = argv[2];
		description = argv[3];
	}
	else if(strcmp("delete", argv[1]) == 0 && argc == 3)
	{
		action = "delete";
		task_id = argv[2];
	}
	else if(strcmp("mark-in-progress", argv[1]) == 0 && argc == 3)
	{
		action = "mark-in-progress";
		task_id = argv[2];
	}
	else if(strcmp("mark-done", argv[1]) == 0 && argc == 3)
	{
		action = "mark-done";
		task_id = argv[2];
	}
	else if(strcmp("list", argv[1]) == 0 && argc == 2)
	{
		action = "list-all";
	}
	else if(strcmp("list", argv[1]) == 0 && argc == 3)
	{
		action = "list";

		if(strcmp(argv[2], "done") == 0)
		{
			queryTaskStatus = taskStatus_t::DONE;
		}
		else if(strcmp(argv[2], "in-progress") == 0)
		{
			queryTaskStatus = taskStatus_t::IN_PROGESS;
		}
		else if(strcmp(argv[2], "todo") == 0)
		{
			queryTaskStatus = taskStatus_t::TODO;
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
		std::cout << "action :: " << action << std::endl;
		std::cout << "description :: " << description << std::endl;
		std::cout << "task_id :: " << task_id << std::endl;
		std::cout << "queryTaskStatus :: " << static_cast<int>(queryTaskStatus) << std::endl;
	}
	else
	{
		printHelp();
	}

	return 0;
}
