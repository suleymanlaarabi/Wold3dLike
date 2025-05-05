# The Wolf3D

Welcome to **The Wolf3D**, an immersive project built as part of the Epitech curriculum. This project is inspired by classic first-person shooters like Wolfenstein 3D, showcasing fundamental concepts in 3D rendering, raycasting, and game development.

## Table of Contents
- [About the Project](#about-the-project)
- [Features](#features)
- [Installation](#installation)
- [Usage](#usage)
- [Controls](#controls)
- [Technologies Used](#technologies-used)
- [Project Structure](#project-structure)
- [Credits](#credits)

---

## About the Project

The Wolf3D project is a lightweight 3D renderer that uses raycasting to simulate a 3D environment from a 2D map. The primary goal of this project is to provide an introduction to basic rendering techniques and game mechanics.

This project is not only a technical challenge but also a creative opportunity to explore the development of a simple game engine from scratch.

---

## Features

- **Raycasting Engine**: Render a pseudo-3D world using 2D maps.
- **Player Controls**: Move through the environment with smooth navigation.
- **Simple Enemies and Obstacles**: Basic map objects to interact with.
- **Customizable Maps**: Create your own levels using map files.
- **Lightweight and Fast**: Optimized for performance in C.

---

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/Akinator31/The-Wolf3D.git
   cd The-Wolf3D
   ```

2. Build the project using the provided `Makefile`:
   ```bash
   make
   ```

3. Run the executable:
   ```bash
   ./wolf3d
   ```

---

## Usage

After launching the program, you'll be able to explore the 3D environment. The map file determines the layout of the world, and you can load custom maps by placing them in the appropriate directory.

To customize the game, edit the map files located in the `maps/` directory.

---

## Controls

- **W/A/S/D**: Move forward, left, backward, and right
- **Arrow Keys**: Rotate the player's view
- **ESC**: Quit the game

---

## Technologies Used

- **C Language**: Core programming language for the project.
- **Raycasting Algorithm**: To simulate 3D perspectives.
- **Makefile**: For building the project efficiently.
- **Simple Graphics Library**: Lightweight rendering for 2D and 3D visuals.

---

## Project Structure

```
The-Wolf3D/
│
├── src/                # Source files for the engine and game logic
├── include/            # Header files
├── assets/             # Textures, sprites, and other assets
├── maps/               # Customizable map files
├── Makefile            # Build automation
└── README.md           # Project documentation
```

---

## Credits

This project was developed as part of the **Epitech curriculum** by [@Akinator31](https://github.com/Akinator31), [@suleymanlaarabi](https://github.com/suleymanlaarabi) et [@Nogo4](https://github.com/Nogo4).
