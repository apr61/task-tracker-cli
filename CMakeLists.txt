project("task-cli")
cmake_minimum_required(VERSION 3.10)

set(${PROJECT_NAME}_SRC_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/task.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/json.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/fileSystem.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/taskOrchestrator.cpp
)

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}/inc/
)

add_executable(${PROJECT_NAME}
	${${PROJECT_NAME}_SRC_FILES}
)

