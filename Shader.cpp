#include "Include/glad.h"
#define GLEW_STATIC
#include "Basic.h"
#include "Shader.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <string>
using namespace std;

// Function to Load Shaders Data from the text file
string LoadShaderData(const char *Path, string *ID, char *Buffer,
                      string ShaderName) {

  string Data, Line;
  ifstream inFile(Path, std::ifstream::in);
  if (inFile.is_open()) {
    while (getline(inFile, Line)) {
      Data += Line;
      Data += "\n";
    }
    inFile.close();
  } else {
    cout << "Unable to Open Shader File:\tShader Name ->" << (ShaderName)
         << "Program Name" << (*ID) << endl;
  }

  return Data;
};

// Initializer

void Shader::Initialize(const char *ID, const char *VertexShaderPath,
                        const char *FragmentShaderPath, char *Buffer) {

  Name = (ID);

  unsigned int VertexShader = glCreateShader(GL_VERTEX_SHADER);
  unsigned int FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  ShaderProgram = glCreateProgram();

  string VertexShaderSrc =
      LoadShaderData((VertexShaderPath), &Name, Buffer, "Vertex Shader");
  string FragmentShaderSrc =
      LoadShaderData((FragmentShaderPath), &Name, Buffer, "Fragment Shader");

  const char *VertexShaderData = VertexShaderSrc.c_str();
  const char *FragmentShaderData = FragmentShaderSrc.c_str();

  glShaderSource(VertexShader, 1, &VertexShaderData, NULL);
  glCompileShader(VertexShader);

  glShaderSource(FragmentShader, 1, &FragmentShaderData, NULL);
  glCompileShader(FragmentShader);

  glAttachShader(ShaderProgram, VertexShader);
  glAttachShader(ShaderProgram, FragmentShader);
  glLinkProgram(ShaderProgram);

  glDeleteShader(VertexShader);
  glDeleteShader(FragmentShader);

  glUseProgram(ShaderProgram);

  int success;
  char infoLog[512];

  glGetShaderiv(VertexShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(VertexShader, 512, NULL, infoLog);
    cout << "Vertex shader compilation failed:\n" << infoLog << endl;
  }

  glGetShaderiv(FragmentShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(FragmentShader, 512, NULL, infoLog);
    cout << "Fragment shader compilation failed:\n" << infoLog << endl;
  }

  glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(ShaderProgram, 512, NULL, infoLog);
    cout << "Shader linking failed:\n" << infoLog << endl;
  }
}

void Shader::Use() { glUseProgram(ShaderProgram); }

void Shader::Delete() { glDeleteProgram(ShaderProgram); }

unsigned int Shader::ReturnShaderProgramID() { return ShaderProgram; }