# 🐍 Snake Game in C

A simple console-based Snake Game developed in **C** during my first semester. The game runs entirely in the Windows terminal using standard C along with Windows-specific libraries.

## 📌 Features

- Classic Snake gameplay
- Real-time keyboard controls (W, A, S, D)
- Random food generation
- Snake grows after eating food
- Score tracking
- High score saved in a text file
- Collision detection
  - Wall collision
  - Self collision
- Console-based graphics

---

## 🛠 Technologies Used

- C Programming Language
- Standard C Libraries
- Windows API
- Console I/O

Libraries used:

```c
stdio.h
stdlib.h
conio.h
windows.h
time.h
```

---

## 🎮 Controls

| Key | Action |
|------|--------|
| W | Move Up |
| A | Move Left |
| S | Move Down |
| D | Move Right |

---

## 📷 Game Symbols

| Symbol | Meaning |
|---------|----------|
| @ | Snake Head |
| O | Snake Body |
| * | Food |
| # | Wall |
| Space | Empty Cell |

---

## 📂 Project Structure

```
Snake-Game/
│
├── snake.c
├── highscore.txt
└── README.md
```

---

## 🚀 How to Run

### Using GCC (MinGW)

Compile

```bash
gcc snake.c -o snake
```

Run

```bash
snake.exe
```

---

## 📈 Game Logic

1. Initialize the snake.
2. Spawn food at a random position.
3. Read keyboard input.
4. Move the snake.
5. Check if food is eaten.
6. Increase score and snake length.
7. Update high score.
8. Detect wall or self collision.
9. Continue until Game Over.

---

## 💾 High Score

The game stores the highest score inside:

```
highscore.txt
```

If the file does not exist, a default high score is used.

---

## ⚠ Current Limitations

- Windows-only (`conio.h` and `windows.h`)
- Fixed board size (20 × 20)
- Food may occasionally spawn on the snake's body
- Maximum snake length is limited by the array size (`MAX = 100`)
- No pause or restart option
- No difficulty levels

---

## 🔮 Possible Improvements

- Colored console graphics
- Better food spawning logic
- Pause and resume feature
- Restart without closing the game
- Multiple difficulty levels
- Speed increases as the score grows
- Sound effects
- Leaderboard with player names
- Portable version for Linux/macOS

---

## 📚 Concepts Practiced

- Arrays
- Functions
- Loops
- Conditional statements
- File handling
- Random number generation
- Collision detection
- Game loop
- Keyboard input handling
- Basic game development in C

---

## 👨‍💻 Author

**Mohammed Ibrahim**

Developed as a first-semester C programming project to practice problem-solving, arrays, functions, file handling, and console-based game development.