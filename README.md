# Cookie Crush - Word Shooter Game

A 2D word puzzle game built with C++ and GLUT graphics library. Players shoot alphabet cookies onto a board to form words. Matching valid words from the dictionary causes them to burst and awards points.

## Requirements

This game runs only on Ubuntu Linux systems.

### Dependencies

- C++ compiler (g++)
- GLUT (OpenGL Utility Toolkit)
- OpenGL libraries
- FreeImage library
- OpenAL (Open Audio Library) and ALUT
- X11 libraries

## Installation

### Install Required Libraries

Run the provided installation script:

```bash
chmod +x install-libraries.sh
./install-libraries.sh
```

Or manually install dependencies:

```bash
sudo apt-get install freeglut3-dev glew-utils libglew1.6-dev libfreeimage-dev libopenal-dev libalut-dev
```

## Building the Game

Compile the game using the provided Makefile:

```bash
make
```

This will create an executable named `word-shooter`.

## Running the Game

Execute the compiled binary:

```bash
./word-shooter
```

## Gameplay

- **Objective**: Form valid words by shooting alphabet cookies onto the game board
- **Controls**:
  - **Mouse Click**: Shoot the current cookie towards the clicked position
  - **Arrow Keys**: Move the shooter horizontally (left/right) and vertically (up/down)
  - **Spacebar**: Move shooter upward
  - **ESC**: Exit the game
- **Scoring**: 
  - 3-letter words: 3 points
  - 4-letter words: 4 points
  - 5-letter words: 5 points
- **Timer**: The game has a time limit (120 seconds)
- **Word Detection**: The game automatically detects valid words from a dictionary of 370,099 words

## Project Structure

- `wordshooter.cpp` - Main game implementation
- `Board.cpp` / `Board.h` - Board logic (partially implemented)
- `util.cpp` / `util.h` - Utility functions and graphics helpers
- `words_alpha.txt` - Dictionary file containing valid words
- `image-data.bin` - Pre-compiled image data for alphabet textures
- `music.wav` - Background music file
- `Makefile` - Build configuration

## Development Status

This project is not fully developed. Some features may be incomplete or non-functional.

## Author

Original code by Sibt ul Hussain. Modified by Laraib as semester project of PF.

## License

Copyright (c) Reserved
