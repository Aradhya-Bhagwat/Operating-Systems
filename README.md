# 💻 Operating Systems (OS) - C / Shell Programs

This repository contains my collection of **C programming language** implementations and **Shell Scripts** for fundamental operating system concepts, completed as part of my **Engineering Semester 5** course on **Operating Systems (OS)**.

These programs focus on applying core system-level techniques—such as **Process Management**, **CPU Scheduling**, **Deadlock Handling**, **Memory Management**, and **Inter-Process Communication (IPC)**—to understand the internal working of modern computing systems.

## ✨ Key Focus Areas

* **Process Management:** Creation, termination, and handling of special process states (Zombie, Orphan).
* **CPU Scheduling:** Implementation of algorithms like FCFS and SRTF to optimize processor usage.
* **Concurrency & Synchronization:** Solving classical problems like Reader-Writer and handling Deadlocks (Banker's Algorithm).
* **Memory Management:** Simulation of Page Replacement algorithms (FIFO, LRU).
* **Shell Scripting:** Basic automation and utility creation using Bash.

## 📂 Repository Contents

The table below provides details on the concepts implemented in each source file:

| Filename | Concept / Category | Detailed Description |
| :--- | :--- | :--- |
| **bankers.c** | Deadlock Avoidance | Implementation of **Banker's Algorithm** to determine if a system is in a safe state and avoid deadlocks. |
| **calculator.sh** | Shell Scripting | A basic **Calculator** script written in Bash to perform arithmetic operations. |
| **child.c** | Process Management | Demonstration of process creation using the `fork()` system call to create child processes. |
| **dualpipe.c** | IPC (Pipes) | Implementation of **Two-Way Communication** between processes using two separate pipes. |
| **fcfs.c** | CPU Scheduling | Implementation of **First-Come, First-Served (FCFS)** non-preemptive CPU scheduling algorithm. |
| **orphan.c** | Process Management | Demonstration of an **Orphan Process** (a child process that continues running after the parent has finished). |
| **page_fifo.c** | Memory Management | Simulation of **First-In, First-Out (FIFO)** Page Replacement algorithm. |
| **page_lru.c** | Memory Management | Simulation of **Least Recently Used (LRU)** Page Replacement algorithm. |
| **pipe.c** | IPC (Pipes) | Basic implementation of **Inter-Process Communication** using a single pipe for one-way data flow. |
| **reader-writer.c** | Synchronization | Solution to the classical **Reader-Writer Problem** using semaphores/mutex to manage concurrent access. |
| **srtf.c** | CPU Scheduling | Implementation of **Shortest Remaining Time First (SRTF)**, the preemptive version of SJF scheduling. |
| **zombie.c** | Process Management | Demonstration of a **Zombie Process** (a process that has completed execution but remains in the process table). |

## 🛠️ Getting Started

These programs are written in standard C and Shell (Bash). They are best run in a **Linux/Unix** environment (like Ubuntu or WSL) due to the use of system calls like `fork()`.

### Prerequisites

You will need a C compiler and a terminal.
* **Recommended:** `gcc` (GNU Compiler Collection)

### Compiling and Running

**For C Programs:**
Follow these steps using `bankers.c` as an example:

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/Aradhya-Bhagwat/Operating-Systems.git
    ```

2.  **Compile the file:**
    ```bash
    gcc bankers.c -o bankers
    ```
    *(Note: For programs using threads like reader-writer, you may need the `-pthread` flag: `gcc reader-writer.c -pthread -o rw`)*

3.  **Run the executable:**
    ```bash
    ./bankers
    ```

**For Shell Scripts:**
1.  **Give execution permission:**
    ```bash
    chmod +x calculator.sh
    ```

2.  **Run the script:**
    ```bash
    ./calculator.sh
    ```

## 🧑‍💻 Author

**Aradhya Bhagwat**