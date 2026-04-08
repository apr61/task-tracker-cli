
#ifndef TASK_TYPES_H
#define TASK_TYPES_H

#include <string>

enum class taskStatus_t{
	TODO = 1,
	IN_PROGESS,
	DONE
};

struct{
	int id;
	std::string description;
	taskStatus_t status;
	std::string createdAt;
	std::string updatedAt;
} task_t;

enum class taskError_t{
	E_OK = 0,
	E_FAILURE
};

#endif /* TASK_TYPES_H */
