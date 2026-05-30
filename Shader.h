#pragma once
#define GLEW_STATIC
#include "Basic.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <string>
using namespace std;

string LoadShaderData(const char *Path, string *ID, char *Buffer,
                      string *ShaderName);

class Shader {
private:
  unsigned int ShaderProgram;
  string Name;
  char *LogDataPointer;

public:
  void Initialize(const char *ID, const char *VertexShaderPath,
                  const char *FragmentShaderPath, char *Buffer);
  void Use();
  void Delete();
  unsigned int ReturnShaderProgramID();
};
