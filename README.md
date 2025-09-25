# Hospital Discrete Event Simulation

A comprehensive discrete event simulation system modeling hospital patient flow with priority-based queuing and doctor examination scheduling.

## Overview

This project implements a hospital simulation system using **Discrete Event Simulation (DES)** principles. The system models patient registration, priority-based examination queuing, and doctor scheduling with realistic timing constraints.

### Key Features

- **Custom Data Structures**: FCFS (First Come First Serve) and Sorted List implementations
- **Priority-Based Queuing**: Patients are processed based on priority levels (0 = highest priority)
- **Event-Driven Architecture**: Discrete events drive the simulation timeline
- **Doctor Scheduling**: Two doctors with different baseline examination times
- **Realistic Timing**: Examination time depends on patient priority and doctor baseline

## Data Structures Implemented

### FCFSList (Singly Linked List)
- **Purpose**: Registration queue (first come, first served)
- **Implementation**: Singly linked list with dummy head node
- **Operations**: Enqueue (add to end), Dequeue (remove from front)

### SortedList (Doubly Linked List)
- **Purpose**: Priority-based examination queue
- **Implementation**: Doubly linked list with heap-allocated items
- **Operations**: Insert, Remove, Priority changes, Split, Merge
- **Sorting**: Ascending order by priority (0 = highest priority)

## System Components

### Actors
- **Patient**: ID and priority level (0-4, where 0 is highest priority)
- **Doctor**: Baseline examination time, calculates actual time based on patient priority
- **Event**: Timestamped events driving the simulation

### Event Types
1. **RegistrationQueueEntrance**: Patient enters registration
2. **RegistrationEnd**: Patient moves to examination queue
3. **DoctorQueueCheck**: Doctor checks for available patients
4. **ExaminationEnd**: Patient examination completed

### Hospital Class
- Manages two doctors with different examination times
- Handles patient flow through registration → examination → completion
- Maintains event queue for simulation timeline

## Algorithm Details

### Examination Time Calculation
```
examination_time = (MAX_PRIORITY - patient_priority + 1) × doctor_baseline_time
```
- Higher priority patients (lower numbers) take longer to examine
- Reflects that serious conditions require more time

### Event Processing
1. Process events in chronological order
2. Each event may trigger new events
3. System advances through discrete time steps
4. Patients flow: Registration → Examination → Completion

## Build and Run

### Prerequisites
- C++11 compatible compiler (g++, clang++)
- Make (optional)

### Compilation
```bash
# Using Make
make clean && make

# Or compile directly
g++ -std=c++11 -g -Wall -pedantic-errors -O0 main.cpp Hospital.cpp -o hospital_sim
```

### Running the Simulation
```bash
./hospital_sim
```

### Sample Output
```
=== Basic Registration Test ===
----------------------------------------
Initial state:
***Reg Queue***
Empty

***Exam Queue***
Empty

***Events***
Empty

***Patients under Exam***
Empty
--
Empty

Adding Patient(1, 2)
After adding patient:
***Reg Queue***
P[1, 2] ->

***Exam Queue***
Empty

***Events***
E[0, RegEnter, P[1, 2]] ->

***Patients under Exam***
Empty
--
Empty

Iteration 0:
E[0, RegEnter, P[1, 2]]
Hospital state:
***Reg Queue***
Empty

***Exam Queue***
P[1, 2] ->

***Events***
E[4, RegEnd, P[1, 2]] ->

***Patients under Exam***
Empty
--
Empty
```

## Project Structure

```
hospital-simulation/
├── README.md                 # This file
├── Makefile                  # Build configuration
├── main.cpp                  # Test driver and simulation runner
├── Hospital.h/.cpp           # Main hospital simulation class
├── Actors.h                  # Patient, Doctor, Event definitions
├── FCFSList.h/.h            # First Come First Serve queue
└── SortedList.h/.h          # Priority-based sorted list
```

## Technical Highlights

- **Memory Management**: Proper RAII with custom destructors
- **Template Programming**: Generic data structures for reusability
- **Exception Safety**: Robust error handling throughout
- **Performance**: O(log n) insertion in sorted list, O(1) queue operations
- **Design Patterns**: Observer pattern for event handling

## Academic Context

*This project was developed as part of METU CENG213 (Data Structures) coursework, Fall 2024. It demonstrates advanced C++ programming, custom data structure implementation, and discrete event simulation principles.*

## Related Projects

- [DSW TreeMap & Inverted Index](../dsw-treemap-invertedindex) - Self-balancing BST and text indexing
- [Social Graph with Hash Table](../social-graph-hashtable) - Graph algorithms and hash table implementation

## License

This project is for educational purposes. Please respect academic integrity policies.
