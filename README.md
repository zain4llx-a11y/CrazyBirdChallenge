
# Crazy Bird Challenge

## Project Information
- Course: Programming II
- Project: Semester Project 2
- Student: Zainab
- Project Type: Individual
- Programming Language: C++
- Library: Raylib 5.5
- IDE: Visual Studio

## Game Description

Crazy Bird Challenge is a simple slingshot game. The player pulls the bird backwards and releases it to destroy blocks and targets.

The player has three attempts to destroy all three targets. Gravity affects the movement of the bird during flight.

## How to Run

1. Clone or download the repository.
2. Make sure Raylib 5.5 is installed and configured.
3. Open Raylib55Test--.slnx in Visual Studio.
4. Select Release and x64.
5. Click Local Windows Debugger to run the game.

## Game Controls

| Control | Action |
|---|---|
| Enter | Start the game |
| Left Mouse Button | Drag and launch the bird |
| Space | Activate Speed Boost |
| P | Pause or resume |
| R | Restart the game |
| Esc | Exit the game |

## Game Rules

- The player has three attempts.
- Each destroyed block gives 10 points.
- Each destroyed target gives 100 points.
- The player wins when all three targets are destroyed.
- The player loses when all attempts end with targets remaining.

## Game Configuration

- Window size: 1000 x 600
- Frame rate: 60 FPS
- Gravity: 450
- Maximum pull distance: 100
- Launch strength: 8
- Shot timeout: 5 seconds
- Blocks: 5
- Targets: 3
- Speed Boost multiplier: 1.5

## OOP Concepts

The project uses classes, objects, encapsulation, inheritance, abstraction and polymorphism.

Main classes:
- GameObject
- Bird
- Slingshot
- Block
- Target
- Level
- Game

## Special Feature - Speed Boost

I added a Speed Boost ability that allows the player to increase the bird's speed by pressing Space during flight.

The ability can only be used once per shot. The bird changes from red to orange when the ability is activated.

## Development Checkpoints

| Checkpoint | Description | Commit ID |
|---|---|---|
| 1 | Bird, slingshot, gravity and collision | f3a3465 |
| 2 | Complete core game | 83799a5 |
| 3 | Final game with Speed Boost | 1ced755 |

Core game version: 83799a5

Final game code: 1ced755

Merge commit: 0d65065

## Known Issues and Limitations

- The game contains one level.
- Blocks remain stationary until destroyed.
- Raylib must be configured correctly before building.
- The downloaded project should be tested on a fresh copy before submission.

## Credits and AI Use

- Raylib library for graphics, input and collision detection.
- Programming II course materials.
- ChatGPT was used for code generation, explanations and debugging support.

The project was completed individually with the instructor's permission.

## GitHub Repository

https://github.com/zain4llx-a11y/CrazyBirdChallenge
