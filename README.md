<div align="center">

# C++ Projects

**Capstone projects for the C++ module — Year 2, Semester 1**
Computer Engineering · University of Rwanda, College of Science and Technology (UR-CST)

</div>

## Description

This repository contains our first set of projects completed at the end of the **C++ module** (Year 2, Semester 1). Each project applies the core ideas from the course (object-oriented design, data structures, file handling, and control flow) to a small, self-contained console application: a **Hangman Game**, **Tic-Tac-Toe**, a **Library Management** system, and **MALWARE-X**, a harmless educational simulation.

<div align="center">

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)
![Type](https://img.shields.io/badge/type-Console%20Applications-blue)
![Status](https://img.shields.io/badge/status-Completed-success)

</div>

---

## Table of Contents

- [Description](#description)
- [Projects](#projects)
- [Concepts Demonstrated](#concepts-demonstrated)
- [Repository Structure](#repository-structure)
- [Getting Started](#getting-started)
- [Running a Project](#running-a-project)
- [Authors](#authors)
- [Acknowledgements](#acknowledgements)
- [License](#license)

---

## Projects

| # | Project | Description | Folder |
|---|---------|-------------|--------|
| 1 | **Hangman Game** | A word-guessing game played in the console. The player guesses letters one at a time before the allowed number of attempts runs out. | [`HANGMAN GAME`](./HANGMAN%20GAME) |
| 2 | **Tic-Tac-Toe** | A two-player 3×3 grid game with turn handling, move validation, and win/draw detection. | [`TIC-TAC-TOE`](./TIC-TAC-TOE) |
| 3 | **Library Management** | A console system for managing a library's books and members: adding, searching, borrowing, and returning. | [`LIBRARY MANAGEMENT`](./LIBRARY%20MANAGEMENT) |
| 4 | **MALWARE-X** | A harmless, console-based **simulation** built for learning. It only imitates how malware behaves on screen and does not modify, damage, or transmit anything on your system. | [`MALWARE-X`](./MALWARE-X) |

### 1. Hangman Game
- Random or predefined word selection
- Tracks correct and incorrect guesses
- Displays the word's progress after each turn
- Win and lose conditions with replay option

### 2. Tic-Tac-Toe
- Two players alternate turns on a 3×3 board
- Rejects invalid or already-occupied moves
- Detects wins (rows, columns, diagonals) and draws
- Redraws the board after every move

### 3. Library Management
- Add, view, and search books
- Register library members
- Issue and return books
- Keeps track of availability

### 4. MALWARE-X (Simulation)
- Console-only demonstration for educational purposes
- Simulated output only: no real system changes, file access, or network activity
- Safe to run on any machine
- Intended to help understand, at a high level, how threats appear and how to recognize them

> **Disclaimer:** MALWARE-X is a harmless simulation created for a university course. It contains no functional malicious code and must not be modified or used to harm any system, network, or person.

> Feature lists above describe the intended scope of each project. See the source in each folder for the exact behavior.

---

## Concepts Demonstrated

- Classes, objects, encapsulation, and constructors
- Arrays, vectors, and strings from the Standard Template Library (STL)
- Loops, conditionals, and functions
- Input handling and validation
- Basic file I/O and data persistence
- Program structure and separation of responsibilities

---

## Repository Structure

```text
CPP-projects/
├── HANGMAN GAME/
│   └── HANGMAN GAME/        # Source files
├── LIBRARY MANAGEMENT/      # Source files
├── MALWARE-X/               # Source files
├── TIC-TAC-TOE/
│   └── TIC-TAC-TOE/         # Source files
└── README.md
```

---

## Getting Started

### Prerequisites

You need a C++ compiler that supports **C++11 or later**:

| Platform | Recommended option |
|----------|--------------------|
| Windows  | [Visual Studio](https://visualstudio.microsoft.com/) (Desktop development with C++) or MinGW-w64 |
| Linux    | `g++` (`sudo apt install build-essential`) |
| macOS    | Xcode Command Line Tools (`xcode-select --install`) |

### Clone the repository

```bash
git clone https://github.com/Manzi-ol/CPP-projects.git
cd CPP-projects
```

---

## Running a Project

### Option A: Command line (g++)

Move into the project's source folder, compile every `.cpp` file, and run the result.

```bash
# Example: Tic-Tac-Toe
cd "TIC-TAC-TOE/TIC-TAC-TOE"
g++ -std=c++17 -Wall -Wextra *.cpp -o tictactoe
./tictactoe          # On Windows: tictactoe.exe
```

Use the same steps for the other projects, changing the folder name and output name:

```bash
cd "HANGMAN GAME/HANGMAN GAME"
g++ -std=c++17 -Wall -Wextra *.cpp -o hangman
./hangman
```

```bash
cd "LIBRARY MANAGEMENT"
g++ -std=c++17 -Wall -Wextra *.cpp -o library
./library
```

### Option B: Visual Studio

1. Open the project's `.sln` file (or use **File → Open → Folder**).
2. Set the configuration to **Debug** or **Release**.
3. Press **Ctrl + F5** to build and run without debugging.

---

## Authors

**Manzi Olivier**
Computer Engineering student, UR-CST
GitHub: [@Manzi-ol](https://github.com/Manzi-ol)



**Izihirwe Arcade**
Computer Engineering student, UR-CST
GitHub: [@...](https://github.com/yvan2580)


**Abijuru Yvan**
Computer Engineering student, UR-CST
GitHub: [@...](https://github.com/...)

---

## Acknowledgements

- University of Rwanda, College of Science and Technology (UR-CST), for the C++ module
- Our lecturers and classmates for guidance and feedback

---

## License

Released for educational purposes. If you reuse any part of this work, please credit the authors.
