#pragma once


#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>

using namespace std;

const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1080;

struct vec2 {
  float x, y;
};

struct vec3 {
  float x, y, z;
};

struct vec4 {
  float x, y, z, w;
};

struct Vertex {
  // Data Container of Single Vertex Point for 1st VAO (Basic Shader Program)
  vec3 Coordinates;
  vec2 TextureCoordinates;
  vec4 Color;
  float TextureSlot;
};

struct rect {
  // Data Structure for Object's Location ad Dimension
  vec3 Coordinates;
  vec2 Dimensions;
};

struct Glyph {
  // Data Container for Storing the Alphabets Data in the Font Texture Present
  // in the TextureSlot 0
  vec2 TextureCoordinates[4];
  char C;
  vec2 Bearing;
  int Advance;
  vec2 Dimensions;
};

struct Line {
  string Text;
  vec3 Location;
  vec4 Color;
  float Scale;

  bool Editable = 0;
};

struct VerticesSystem {
  float *Vertices = NULL;
  int size;
  int count = 0;
};

float DegreeToRad(float theta);

vec2 RadtoVec2(float theta);