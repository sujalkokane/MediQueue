# MediQueue

MediQueue is a C++ and Qt desktop application for managing hospital patient queues. It helps hospital staff add patients, assign urgency levels, view the waiting queue, search records, remove patients, and serve the most urgent patient first.

The core queue logic is built using a C++ priority queue, while the Qt user interface provides an easier and cleaner way to interact with the system.

## Features

- Qt-based desktop interface
- Add patients with name, age, and medical problem
- Automatically assign priority based on medical condition
- Serve the highest-priority patient first
- Preserve arrival order when two patients have the same priority
- Display all waiting patients in priority order
- Search patients by name
- Remove patients from the queue
- Show clear success, error, and confirmation messages

## Priority Rules

Lower priority numbers are more urgent.

| Problem | Priority |
| --- | --- |
| heart attack | 1 |
| stroke | 1 |
| accident | 1 |
| fracture | 2 |
| burn | 2 |
| infection | 3 |
| fever | 4 |
| headache | 5 |
| cold | 5 |
| checkup | 6 |
| unknown problem | 10 |

If two patients have the same priority, the patient who arrived first is served first.

## User Interface

The Qt UI provides a simple workflow for managing patients:

- Patient form for entering name, age, and problem
- Queue table for viewing all waiting patients
- Serve button for handling the next highest-priority patient
- Search field for finding a patient by name
- Remove action for deleting patient entries
- Priority information to help understand urgency levels

## Screenshots

![MediQueue patient form and queue table](<Screenshot 2026-07-11 at 9.26.55 AM.png>)

![MediQueue search and queue management view](<Screenshot 2026-07-11 at 9.27.07 AM.png>)

## How It Works

MediQueue stores each patient with:

- Name
- Age
- Medical problem
- Priority value
- Arrival order

Patients are arranged using a priority queue. The most urgent case is served first. When two patients have the same urgency level, the one who arrived earlier is served first.

The project separates logic from interface:

- `patient_queue.h` and `patient_queue.cpp` contain the queue logic
- `main.cpp` provides a console interface
- `mediqueue_ui.cpp` provides a Qt graphical interface

## Requirements

- C++ compiler with C++17 support
- Qt 5 or Qt 6
- Qt Creator, CMake, or qmake

## Project Structure

```text
MediQueue/
├── patient_queue.h    # Shared queue logic declarations
├── patient_queue.cpp  # Shared queue logic implementation
├── main.cpp           # Console interface
├── mediqueue_ui.cpp   # Qt desktop interface
├── CMakeLists.txt     # CMake build file for Qt UI
├── MediQueue.pro      # qmake build file for Qt UI
└── README.md
```

## Build and Run

Open the project in Qt Creator, configure a Qt kit, and run the application.

If using CMake:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

If using qmake:

```bash
qmake
make
```

The console version can also be compiled directly:

```bash
g++ main.cpp patient_queue.cpp -std=c++17 -Wall -Wextra -pedantic -o mediqueue
./mediqueue
```

## Example Flow

```text
Add Patient: Amit, 45, fever
Add Patient: Riya, 60, heart attack
Add Patient: Sam, 30, fever

Serve Patient -> Riya is served first because heart attack has priority 1.
Serve Patient -> Amit is served before Sam because both have fever, but Amit arrived first.
```

## Future Improvements

- Add unique patient IDs
- Make problem matching case-insensitive
- Store patient records in a file or database
- Add separate waiting, served, and removed patient views
- Export queue data as CSV
- Add login support for hospital staff
- Add unit tests for priority ordering

## License

This project is for learning and demonstration purposes.
