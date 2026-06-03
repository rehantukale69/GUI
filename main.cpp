#include "Basic.h"
#include "Engine.h"
#include "Include/glad.h"
#include "Object.h"
#include "System.h"
#include <GLFW/glfw3.h>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <string>
#include <vector>
using namespace std;

Engine Render;
bool Run = true;

vector<Line> Lines;
vec2 Shift = {0, 0};

int main() {

  Render.Initailize();

  Render.CreateBasicShaders(
      "Shaders/VertexShader.txt", "Shaders/FragmentShader.txt",
      "Shaders/RenderVertexShader.txt", "Shaders/RenderFragmentShader.txt");

  Render.InitializeFont("Resources/Fonts/font7.ttf", 128, {1.0f, 1.0f, 1.0f});
  Render.LoadAllTextures("Resources/Images/");
  Render.CreateBuffers();

  Render.SetupFrameBufferObject();

  System GUI(&Render);

  GUI.addlayout(0, (vec4){1, 1, 1, 1});

  while (Run) {

    if (glfwGetKey(Render.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(Render.GetWindow(), true);
      Run = false;
    }

    /*  Render.RenderText("Hemloo", (vec3){0, 0, -400}, (vec4){0, 0, 0, 1},
      .25f);

      Render.RenderTexture((vec3){0, 0, -400}, (vec2){10, 10},
                           (vec4){1.0, 1.0, 1.0, 1.0}, 1.0f, 0.0f,
                           (vec2){0.0f, 0.0f}, nullptr);

      Render.AddLayout((vec3){0, 0, -400}, (vec2){100, 100},
                       (vec4){1.0, 1.0, 1.0, 1.0}, 0.0f); */

    GUI.update();
    GUI.render();

    Render.Update({0.0f, 0.0f, 0.0f});

    Render.Render({0.0f, 0.0f, 0.0f});
  }

  Render.Delete();

  return 0;
}