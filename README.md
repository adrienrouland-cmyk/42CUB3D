*This project has been created as part of the 42 curriculum by arouland, hbrunet.*

## Description

Cub3D is a first-person 3D renderer based on raycasting technique popularized by Wolfenstein 3D, built in C using the MiniLibX.

The objective is to render a dynamic first-person view of a maze using only a 2D map description and mathematical projections.

The project parses a `.cub` configuration file containing:

- Wall textures (North, South, East, West)
- Floor and ceiling colors
- A map layout
- The player's initial position and orientation

After validating the scene, the engine generates a pseudo-3D view of the map using raycasting and displays it in a MiniLibX window.

For each vertical column of the window, a ray is projected into the map. A DDA (Digital Differential Analyzer) traversal algorithm is then used to detect the first wall hit by the ray. The distance to the wall is converted into a projected wall height, creating the illusion of depth and producing a real-time pseudo-3D environment.

The final result is an interactive first-person exploration engine where the player can move through a maze and observe textured walls rendered from a dynamic point of view.

## Instructions

- Install the Minilibx library
```shell
git clone git@github.com:42paris/minilibx-linux.git includes/minilibx-linux
```
- Compilation
```shell
make
```
- Execution
```shell
./cub3D [map]
```
- Controls :
	- W : move forward
	- S : move backward
	- A : move to the left
	- D : move to the right
	- Right arrow : rotate right
	- Left arrow : rotate left
	- ESC : exit

## Resources

- [Raycasting](https://lodev.org/cgtutor/raycasting.html)
- MiniLibx documentation :https://harm-smits.github.io/42docs/libs/minilibx
- Use of AI : we used AI sparingly as a socratic teacher when looking for concepts' explanation (such as DDA).
