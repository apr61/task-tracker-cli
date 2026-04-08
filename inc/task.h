
#ifndef TASK_H
#define TASK_H

#include "task_types.h"

class Task{
public:
	Task();
	~Task();

	taskError_t addTask(std::string description);
	taskError_t updateTask(int id, std::string description);
	taskError_t deleteTask(int id);

	void listAllTasks();
	void listAllTasks(taskStatus_t taskStatus);
};

#endif /* TASK_H */
