
#ifndef TASK_H
#define TASK_H

#include "task_types.h"

class Task{
public:
	Task();
	~Task();

	TaskError_t addTask(std::string description);
	TaskError_t updateTask(int id, std::string description);
	TaskError_t deleteTask(int id);

	void listAllTasks();
	void listAllTasks(TaskStatus_t taskStatus);

	static std::string taskStatusStr(const TaskStatus_t & taskStatus);
	static TaskStatus_t taskStatusStrToEnum(const std::string & taskStatus);
};

#endif /* TASK_H */
