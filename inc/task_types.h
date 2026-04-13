
#ifndef TASK_TYPES_H
#define TASK_TYPES_H

#include <string>

enum class TaskStatus_t{
	TODO = 1,
	IN_PROGESS,
	DONE
};

struct Task_t{
	std::string id;
	std::string description;
	TaskStatus_t status;
	std::string createdAt;
	std::string updatedAt;
};

enum class TaskError_t{
	E_OK = 0,
	E_FAILURE
};

#endif /* TASK_TYPES_H */
