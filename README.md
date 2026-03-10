# Synchronization of 3D Glasses for Movie Watching

This project implements a multi-threaded C program to solve a classic synchronization problem using POSIX semaphores and threads. 

## Problem Description

The scenario involves a set number of students and a limited number of 3D glasses. To watch a movie, a student must obtain a pair of 3D glasses. Each student is represented by a separate thread. Access to the limited 3D glasses is managed using a semaphore to ensure that only the available number of glasses are in use at any given time.

## Key Features

- **Multithreading**: Utilizes the `pthread` library to simulate concurrent students.
- **Resource Management**: Uses POSIX semaphores (`sem_t`) to control access to a finite number of resources (3D glasses).
- **Dynamic Input**: Allows users to specify the number of students and the number of available glasses.
- **Thread Synchronization**: Ensures students wait if no glasses are available and correctly return them after use.

## Prerequisites

- **GCC Compiler** (or any C compiler with `pthread` support)
- **Linux/Unix Environment** (for `pthread` and `semaphore` support)

## Compilation

To compile the program, use the following command:

```bash
gcc "os project.c" -o os_project -lpthread
```

## Usage

Run the compiled executable:

```bash
./os_project
```

Upon execution, the program will prompt for:
1. **Number of students**: The total number of threads to create.
2. **Number of 3D glasses**: The initial value of the semaphore.

### Example Output

```text
Enter the number of students: 5
Enter the number of 3D glasses: 2
Creating thread for Student 1
Creating thread for Student 2
Student 1 got a pair of 3D glasses and is watching the movie. Glasses in use: 1
Student 2 got a pair of 3D glasses and is watching the movie. Glasses in use: 2
...
```

## Implementation Details

- **`student_thread`**: The main function for each thread. It waits on the semaphore, simulates watching a movie using `sleep(1)`, and then posts to the semaphore to release the glasses.
- **`sem_init`**: Initialized with the user-defined number of glasses.
- **`pthread_join`**: Ensures the main thread waits for all students to finish before exiting.
