
#ifndef TASK_H
#define TASK_H

#include "task_types.h"
#include <map>
#include <vector>

class Task{
public:
	Task();
	~Task();

	void addTask(std::string description);
	TaskError_t updateTask(int id, std::string description);
	TaskError_t updateTask(int id, TaskStatus_t newTaskStatus);
	TaskError_t deleteTask(int id);

	void listAllTasks();
	void listAllTasks(TaskStatus_t taskStatus);

	void addTasks(const std::vector<Task_t> & tasks);

	const std::vector<Task_t> getAllTasks() const;

	static std::string taskStatusStr(const TaskStatus_t & taskStatus);
	static TaskStatus_t taskStatusStrToEnum(const std::string & taskStatus);


private:
	std::map<int, Task_t> m_tasks;

	void getLastTaskId(int & taskId);
	void printTask(const Task_t & task);
};

#endif /* TASK_H */
