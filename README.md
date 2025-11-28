# Qt 15-Puzzle Game

A desktop implementation of the classic 15-puzzle game using Qt.

## Features
- Interactive 4x4 sliding puzzle grid
- Shuffle and reset functionality
- Move counter
- Win detection
- Simple, intuitive UI

## Getting Started

### Prerequisites
- Qt 6 (Qt Creator recommended)
- C++ compiler (e.g., MinGW, MSVC, GCC)

### Build Instructions
1. Open `puzzle15.pro` in Qt Creator.
2. Configure the project for your compiler.
3. Build and run the project.

Alternatively, from the command line:
```bash
qmake puzzle15.pro
make
./qt-game
```

## Usage
- Click tiles adjacent to the empty space to slide them.
- Arrange tiles in order from 1 to 15 to win.
- Use the shuffle button to start a new game.

## Project Structure
- `main.cpp`: Application entry point
- `mainwindow.cpp` / `mainwindow.h`: Main window logic and UI
- `mainwindow.ui`: UI layout (Qt Designer)
- `puzzle15.pro`: Qt project file

## License
This project is for educational purposes.

## Credits
Developed by [Your Name].

---
Feel free to contribute or modify for your needs.
