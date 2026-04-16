
# Task Tracker CLI application in CPP

This is a simple task tracker application, that helps to track and manage your task.

Thank you for [Roadmap.sh](https://roadmap.sh/) for providing such amazing project ideas.

More details on project - [Task Tracker](https://roadmap.sh/projects/task-tracker)

## Steps to build
1. Clone the repo from URL - [task-tracker-cli](https://github.com/apr61/task-tracker-cli.git)

```sh
git clone https://github.com/apr61/task-tracker-cli.git
```

2. Enter into the repo

```sh
cd /your_workspace/task-tracker-cli
```

3. Make a build directory to save the build artifacts

```sh
mkdir build
cd build
```

4. Build the application

```sh
cmake ..
make
```

5. Run the `task-tracker-cli` application

```sh
# Adding a new task
./task-cli add "Buy groceries"
# Output: Task added successfully (ID: 1)

# Updating and deleting tasks
./task-cli update 1 "Buy groceries and cook dinner"
./task-cli delete 1

# Marking a task as in progress or done
./task-cli mark-in-progress 1
./task-cli mark-done 1

# Listing all tasks
./task-cli list

# Listing tasks by status
./task-cli list done
./task-cli list todo
./task-cli list in-progress
```

Happy coding!