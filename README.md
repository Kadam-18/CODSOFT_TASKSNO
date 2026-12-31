<div align="center">

# CodSoft C++ Tasks

**Three command-line C++ projects: an unbeatable Tic-Tac-Toe, a persistent To-Do manager and a PPM image editor.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Interface](https://img.shields.io/badge/interface-command--line-2ea44f)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen)
![License](https://img.shields.io/badge/license-MIT-blue)

</div>

---

## Overview

This repository holds my C++ programming tasks for the **CodSoft internship**. Each task is a self-contained console program written in standard C++17, with **no external libraries**. Every project focuses on a different core skill: game logic and recursion, file handling, and low-level image processing.

| Task | Project | Key concepts |
|------|---------|--------------|
| 3 | [Tic-Tac-Toe with Minimax AI](#task-3--tic-tac-toe) | Recursion, game trees, input validation |
| 4 | [To-Do List Manager](#task-4--to-do-list-manager) | File I/O, structs, vectors, data persistence |
| 5 | [PPM Image Editor](#task-5--ppm-image-editor) | Pixel manipulation, convolution kernels, value clamping |

## Repository Structure

```
CODSOFT_TASKSNO/
├── task3_tictactoe/
│   ├── tictactoe_1.cpp     # Full game: Minimax AI + two-player mode
│   └── tictactoe.cpp       # Early minimal two-player prototype
├── task4_todolist/
│   └── todolist.cpp        # To-do manager with file persistence
├── task5_image/
│   ├── imagetool.cpp       # PPM (P3) image editor
│   ├── test.ppm            # Sample input image (4x4)
│   └── output.ppm          # Sample output image
├── LICENSE
└── README.md
```

## Prerequisites

- A C++17 compiler: **g++** 7+ , **clang++** 5+ or **MSVC** 2017+
- A terminal (Command Prompt, PowerShell, Bash or similar)

## Build and Run

Clone the repository and move into it:

```bash
git clone https://github.com/Kadam-18/CODSOFT_TASKSNO.git
cd CODSOFT_TASKSNO
```

Compile and run any task with `g++`:

```bash
# Task 3: Tic-Tac-Toe
g++ -std=c++17 -Wall -Wextra -O2 task3_tictactoe/tictactoe_1.cpp -o tictactoe
./tictactoe

# Task 4: To-Do List
g++ -std=c++17 -Wall -Wextra -O2 task4_todolist/todolist.cpp -o todolist
./todolist

# Task 5: Image Editor
g++ -std=c++17 -Wall -Wextra -O2 task5_image/imagetool.cpp -o imagetool
./imagetool
```

> On Windows, run the programs as `tictactoe.exe`, `todolist.exe` and `imagetool.exe`.

---

## Task 3 | Tic-Tac-Toe

A console Tic-Tac-Toe game with two modes: play against an **unbeatable AI** or against a friend.

**Features**

- **Minimax AI** that searches the full game tree, so the best you can do against it is a draw
- Depth-aware scoring, so the AI prefers faster wins and delays losses
- **Two-player mode** on the same keyboard
- Numbered cells (1 to 9) shown on the board for easy selection
- Input validation: rejects non-numeric input, out-of-range numbers and occupied cells
- Detects all 8 winning lines and draws

**Usage**

```
1. Vs Unbeatable AI (Minimax)
2. Two Players
Mode: 2
```

**Sample output**

```
 X | X | X
---+---+---
 O | O | 6
---+---+---
 7 | 8 | 9

Winner: X
```

> `tictactoe.cpp` is the first, minimal prototype (two players, no AI). `tictactoe_1.cpp` is the complete version and the one to use.

---

## Task 4 | To-Do List Manager

A menu-driven task manager whose data **survives between runs** because it is saved to a text file.

**Features**

- Add, view, complete and delete tasks
- Automatic saving to `tasks.txt` after every change
- Simple, readable storage format: `id|completed|title`
- Guards against bad data: empty titles are ignored, `|` characters in titles are sanitized, unknown task IDs are reported
- Menu input validation

**Menu**

```
1. Add Task
2. View Tasks
3. Mark Completed
4. Delete Task
5. Exit
```

**Sample output**

```
ID  | Status    | Task
----+-----------+------------------------------
1   | [DONE]    | Buy milk
2   | [PENDING] | Write report
```

**How it works:** on startup the program loads `tasks.txt` into a `vector<Task>` in memory. Add, complete and delete change that vector and then write it back to the file. `tasks.txt` is created on first use and is listed in `.gitignore`, so your personal tasks are never committed.

---

## Task 5 | PPM Image Editor

An image editor built from scratch that reads and writes the plain-text **PPM (P3)** format, with no image libraries.

**Features**

| Operation | Description |
|-----------|-------------|
| Grayscale | Converts each pixel to its luminance |
| Invert | Replaces each value with `maxval - value` |
| Brightness | Adds or subtracts a fixed amount |
| Contrast | Scales values around the mid-point by a factor (for example 1.3) |
| Box Blur (3x3) | Averages each pixel with its neighbours using a kernel |
| Crop | Keeps a rectangular region |
| Resize | Nearest-neighbour scaling to any size |

Other details:

- Parses P3 files, including comments and flexible whitespace
- Every result is **clamped** to the valid range `0 .. maxval`
- Chain as many edits as you like, then save to a new file

**Usage**

```
Input PPM (P3) path: task5_image/test.ppm

1. Grayscale
2. Invert
3. Brightness
4. Contrast
5. Box Blur (3x3)
6. Crop
7. Resize (Nearest)
8. Save & Exit
Choice: 1
Applied grayscale.
```

A 4x4 test image (`test.ppm`) is included so you can try it right away. To view a `.ppm` file, open it in an editor such as GIMP, IrfanView or VS Code with a PPM extension, or convert it with an online PPM viewer.

---

## What I Learned

- Designing a recursive **Minimax** search and scoring it by depth
- Persisting data with **file streams** and a custom text format
- Parsing a file format by hand and operating directly on pixel data
- Writing safer console programs with **input validation**
- Structuring C++ code with structs, vectors and small single-purpose functions

## Author

**Kadam Mehta**
GitHub: [@Kadam-18](https://github.com/Kadam-18)

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.
