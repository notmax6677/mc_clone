#ifndef WORLD_H
#define WORLD_H

#include "../include/GLAD33/glad.h"
#include "../include/GLFW/glfw3.h"

#include "chunk.h"

// toggles whether or not to draw water
void toggle_drawing_water();

// getter for world size
int get_world_size();

// getter for the value of the world atlas
unsigned int get_world_atlas();

// gets the chunk object based on the snapped chunks position
struct Chunk* get_chunk(int xPos, int yPos);

// gets the index of a chunk based on the snapped chunks position
int get_chunk_index(int xPos, int yPos);

// sets an indexed chunk to an inserted chunk object
void set_chunk(int index, struct Chunk* chunk);

// changes a block anywhere in the world
void set_block(int x, int y, int z, int type);

// initiate world
void init_world();

// update world
void update_world(GLFWwindow* window, float deltaTime);

// draw world
void draw_world(GLFWwindow* window);

// terminate stuff from world
void terminate_world();

// getters

// gets the current wireframe mode
bool get_wireframe_mode();

// setters

// sets the wireframe mode
void set_wireframe_mode(bool setting);

#endif
