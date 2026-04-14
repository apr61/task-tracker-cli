
#ifndef TASK_H
#define TASK_H

#include "task_types.h"
#include <map>

class Task{
public:
	Task();
	~Task();

	void addTask(std::string description);
	TaskError_t updateTask(int id, std::string description);
	TaskError_t deleteTask(int id);

	void listAllTasks();
	void listAllTasks(TaskStatus_t taskStatus);
	void getLastTaskId(int & taskId);

	static std::string taskStatusStr(const TaskStatus_t & taskStatus);
	static TaskStatus_t taskStatusStrToEnum(const std::string & taskStatus);


private:
	std::map<int, Task_t> m_tasks;
};

#endif /* TASK_H */
