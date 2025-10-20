# AI Maze Pathfinder

**Author:** Mpho Mogase
**Module:** CMPG121 - Object-Oriented Programming
**Language:** C++
**Project Type:** Console-Based AI Simulation
**Status:** Final Version with Effects


## Overview

The **AI Maze Pathfinder** is a **text-based simulation** of an intelligent robot navigating a maze using **recursion** and **backtracking**.
It combines core programming concepts such as **functions**, **control structures**, **structs**, **pointers**, **file I/O**, and **dynamic effects** - all wrapped in an interactive menu-driven interface.

The program visualizes how an AI explorees possible paths, detects dead ends, and find its way to the exit, all while providing **coloured animations**, **sound-like text effects**, and a clean **terminal UI**.

---

## Key Features

- **Recursion Maze Solving** using backtracking logic
- **Coloured Output** for different maze elements (walls, path, start, exit)
- **Interactive Menu System**
- **Step Counter** showing how many moves the AI takes
- **Adjustable Animation Speed** (Slow, Medium, Fast)
- **Maze File Loader** with validation
- **Replay Option** to solve multiple mazes
- **Side Effects and Visual Feedback**
  - *Normal movement effect*
  - *Dead-end detection animation*
  - *Exit celebration message*
- **Welcome & Goodbye ASCII Graphics** for an engaging experience

---

## How It Works

1. The program loads a maze from a text file (e.g. maze1.txt).
2. Each maze must include:
   - 'S' -> **Start**
   - 'E' -> **End**
   - '#' -> **Wall**
   - '.' -> **Open path**
3. The AI ('@') starts at 'S' and recursively explores adjacent paths.
4. When a path leads to 'E', the maze is solved.
   If not, the AI backtracks until it finds a valid route.
5. The process is animated in real-time with colour-code updates.
