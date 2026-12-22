# Linux System Administration and Process Management Toolkit

A menu-driven Linux System Administration Toolkit developed using **C++** for the Operating Systems course at City University of Science & Information Technology (CUSIT).

## Overview

This project integrates essential Linux system administration and Operating Systems concepts into a single application. It provides a menu-driven interface for monitoring system resources, managing files and directories, creating and executing processes, synchronizing processes, and controlling file permissions.

## Features

### Core Modules
1. System Information
2. Process Monitoring
3. File and Directory Management
4. Process Creation using `fork()`
5. Process Execution using `execlp()`
6. Process Termination and Synchronization
7. File Permissions Management

### Advanced Features
- System Health Report
- Automatic Backup
- Execution Logging

### Integration Challenge
Combines directory creation, file management, permission control, process creation, program execution, synchronization, and backup operations into one workflow.

## Technologies Used

- C++
- Ubuntu Linux
- G++ Compiler
- Linux System Calls

## System Calls Implemented

| System Call | Purpose |
|---|---|
| `fork()` | Creates a child process |
| `execlp()` | Executes another program |
| `wait()` | Waits for a child process |
| `waitpid()` | Waits for a specific child |
| `exit()` | Terminates a process |
| `kill()` | Sends a signal to a process |
| `chmod()` | Changes file permissions |
| `stat()` | Retrieves file information |

## Installation and Execution

### 1. Clone the repository

```bash
git clone https://github.com/YOUR-USERNAME/linux-system-administration-toolkit.git
```

### 2. Enter the project directory

```bash
cd linux-system-administration-toolkit
```

### 3. Install the compiler

```bash
sudo apt update
sudo apt install build-essential
```

### 4. Compile the program

```bash
g++ main.cpp -o toolkit
```

### 5. Run the application

```bash
./toolkit
```

## Operating Environment

- Operating System: Ubuntu Linux
- Compiler: G++
- Language: C++

## Project Team

**City University of Science & Information Technology**

Department of Computer Science

Course: Operating Systems


- Naqia Firdous
- Kashmala Khan
- Nisa Nayab

Section: L

## Learning Outcomes

- Understanding Linux system administration.
- Practical implementation of process management.
- Understanding parent-child process relationships.
- Applying process synchronization.
- Managing files, directories, and permissions.
- Working with Linux system calls through C++.

---

**Academic Project | Operating Systems | CUSIT | 2026**
