[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Ln_b0EEu)
# S26 Computer Graphics Assignment 1

## Build and Run Instructions

### Prerequisites
To compile this project, you will need a C++ compiler (`g++`), `make`, and the development libraries for **GLFW** and **OpenGL**. 

If you are on a Debian/Ubuntu-based Linux system, you can install the required dependencies using:
```bash
sudo apt update
sudo apt install build-essential libglfw3-dev libgl1-mesa-dev
```

### Compilation
The project uses a Makefile to handle compilation. To build the project, open your terminal in the root directory of the project (where the Makefile is located) and run:

```bash
make
```
This will compile all source files into the obj directory and generate the main executable.

### Running the Game
Once compiled, you can run the game directly using the Makefile command:

```bash
make run
```
Alternatively, you can manually execute the binary by running `./main`.

### Cleaning Up
To remove all compiled object files (.o) and the executable, run:

```bash
make clean
```