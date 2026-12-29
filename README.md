# mc_clone - A Minecraft clone written in pure C and OpenGL
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/title.gif" alt="Flying over the world" width="400"/>
 
<b>[Features:](https://github.com/notmax6677/mc_clone?tab=readme-ov-file#features)</b>
- Procedural World Generation
- Distance-Based Fog
- Block Variation
- Day/Night Cycle
- Dynamic Water-Levels
- Fully Breakable/Buildable World
 
## Small Description
So this project was mainly a product of my own curiosity that was heavily inspired by [JDH's Minecraft series](https://github.com/jdah/minecraft-weekend),
I already attempted something like this with C++ a bit more than a year before and failed massively, so in the summer of 2024 I had another go at it after taking a long break from OpenGL,
which I admit wasn't much of an efficient choice, as I had to kinda re-learn some elements and concepts on-the-go. In the end though, it did work out, so enjoy :)
 
## Building
 
You'll need git, a C compiler and [CMake](https://cmake.org/download/) 3.28.3 or newer. It runs on macOS and Linux, I haven't tested it on Windows.
 
```bash
git clone --depth 1 https://github.com/notmax6677/mc_clone
cd mc_clone
sh install_deps.sh
sh build_run.sh
```
 
`install_deps.sh` downloads GLFW and cglm, so you only need to run it once. After that, `build_run.sh` builds the game and starts it.
 
On Ubuntu/Debian, GLFW also needs a few packages to build:
 
```bash
sudo apt install xorg-dev libwayland-dev libxkbcommon-dev
```
 
### Downloading the GIFs
 
The `git clone` above only downloads the game, which is about 3 MB. If you want the GIFs from this README as well, run this too:
 
```bash
git clone --depth 1 --branch gifs https://github.com/notmax6677/mc_clone mc_clone_gifs
```
 
I put them on a second branch because the GIFs alone take up about 75 MB, and I didn't want to make it an inconvenience for anyone who just wants to try out the game.
 
## Controls
 
Press `F` first to lock your mouse to the window, otherwise you can't look around.
 
| Key | What it does |
| --- | --- |
| `WASD` | Movement |
| `SPACE` | Move Up |
| `SHIFT` | Move Down |
| `LCTRL` | Sprint |
| `1`-`9`, `0` | Select Block Type |
| `LCLICK` | Break Block |
| `RCLICK` | Place Block |
| `F` | Toggle Mouse Lock |
| `C` | Toggle Zoom |
| `N` | Toggle Day/Night Cycle |
| `V` | Toggle Fog |
| `T` | Toggle Water |
| `X` | Toggle X-Ray/Wireframe Mode |
 
## Features
 
### Procedural World Generation
 
The world is different every time you start the game. The height of the ground comes from 2D Perlin noise, which gives you random numbers that change smoothly, so you get hills instead of a complete mess. Then the blocks get picked based on how high up they are: sand at the bottom, stone at the very top, and grass and dirt in between. Every grass block also has a small chance of growing a tree.
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/1-world_generation.gif" alt="Three different generated worlds" width="400"/>
 
### Distance-Based Fog
 
The further away a block is from you, the more see-through it gets, until it completely fades into the sky. It looks nice, but it also hides the fact that the world only gets drawn a few chunks away from you lol
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/2-fog.gif" alt="Turning the fog off and on" width="400"/>
 
### Block Variation
 
There are 10 different blocks to choose from: grass, dirt, stone, sand, logs, leaves, planks, bricks, diamond and... a smiley face. All of the textures are in a single image, and every block just uses its own little part of it. I drew them all myself, in case you couldn't tell lol
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/3-blocks.gif" alt="Placing all 10 blocks" width="400"/>
 
### Day/Night Cycle
 
The sun and the moon go around the world, and the sky and the blocks get brighter or darker along with them. The stars also fade in when it's night.
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/4-day_night_cycle.gif" alt="A whole day and night, sped up" width="400"/>
 
### Dynamic Water-Levels
 
At night the water slowly rises by up to a block, kinda like a tide being pulled by the moon, and then it goes back down again. If you go under the water, everything gets darker and more blue.
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/5-water.gif" alt="Water rising at night, then going under it" width="400"/>
 
*(the night part of this gif is sped up and brightened, otherwise you can barely see it)*
 
### Fully Breakable/Buildable World
 
You can break and place blocks anywhere in the world. To find out which block you're looking at, the game moves a point forward from the camera in small steps until it hits something. The last empty spot before that is where a new block would go.
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/6-building.gif" alt="Digging a hole and building something" width="400"/>
 
## How it works
 
The world is made out of 100 chunks, and each chunk is 32x32x32 blocks. All a chunk really is, is a big array with a number for every block, where 0 is air, 1 is grass, 2 is dirt and so on.
 
The graphics card doesn't know what a block is though, it only draws triangles. So every chunk also needs a **mesh**, which is a list of all the triangles to draw:
 
1. Go through every block in the chunk and look at what's next to each of its 6 sides. If there's another block there, nobody can ever see that side, so skip it.
2. Count how many sides are left, and allocate exactly enough memory for them.
3. Go through the blocks again and fill that memory with the corners of every visible side. Each side is 2 triangles.
4. Send it all to the graphics card and free the memory.
 
When you break or place a block, only one number in the array changes. Then the mesh of that chunk gets thrown away and built again from scratch, which sounds slow but takes about a millisecond at most. If the block was at the edge of a chunk, the chunk next to it gets rebuilt too, because one of its sides might've just become visible.
 
<img src="https://raw.githubusercontent.com/notmax6677/mc_clone/gifs/gifs/7-wireframe.gif" alt="Wireframe mode" width="400"/>
 
## 2 years later
 
At the end of 2026 I was going back through all of my old projects, and found out that this one had a few bugs and was really badly optimized. Every chunk was reserving enough memory for all 6 sides of all 32,768 of its blocks, even though you can only see around 1,900 of those sides.
 
So I changed how the chunks are built to what's described above, and only the memory that's actually needed gets used now:
 
| | Before | After |
| --- | --- | --- |
| Memory (on my Mac) | ~3 GB | ~200 MB |
| Lines in `chunk.c` | 2,090 | 993 |
 
It also starts a lot quicker and runs way smoother. I fixed the window only filling a quarter of the screen on Macs while I was at it.
 
## Credits
 
- [JDH's Minecraft series](https://github.com/jdah/minecraft-weekend) for the inspiration
- [GLFW](https://github.com/glfw/glfw), [cglm](https://github.com/recp/cglm), [glad](https://github.com/Dav1dde/glad) and [stb_image](https://github.com/nothings/stb)
- noise1234 by Stefan Gustavson for the Perlin noise
 
