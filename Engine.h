#pragma once
#include "Basic.h"
#include "Include/glad.h"
#include "Include/stb_image.h"
#include "Object.h"
#include "Shader.h"
#include <GLFW/glfw3.h>
#include <freetype2/ft2build.h>
#include <iostream>
#include <map>
#include <stdio.h>
#include <vector>
using namespace std;

const int NumberofRects = 100;

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void LoadTexture(GLuint *Texture, string *Path, int *Slot);

class Engine {

private:
  GLFWwindow *window;
  GLFWwindow *editwindow;

  // Main Basic Shader 0
  Shader BasicShaderProgram;

  // Bloom Shader Passes 3 & 4
  Shader BloomShaderProgram[2];

  // Final Render Shader 7
  Shader RenderProgram;

  // Bright Pass 1 & Emissive Pass 2
  Shader BrightPassProgram;
  Shader EmissiveProgram;

  // God Shader Pass 5 & 6
  Shader GodBrightPassProgram;
  Shader GodBlurProgram;

  unsigned int FrameBufferObject[7];
  unsigned int DepthTexture[7];
  unsigned int SceneTexture[7];

  int ActivetextureSlot = 1;
  int ExtraSlot = 0;
  GLuint Textures[30];
  const int Number = 22; // Total Number of Textures to be Assigned int the
                         // TextureSlots of Shaders

  unsigned int VBO[3], VAO[3], IBO;
  const float StandardData[16] = {-1, 1,  0, 1, 1,  1,  1, 1,
                                  1,  -1, 1, 0, -1, -1, 0, 0};

  VerticesSystem BasicVertices;
  VerticesSystem EmissiveVertices;
  unsigned int Indices[6 * NumberofRects];

  std::map<char, Glyph> Glyphs;
  vec3 LightLocation = {SCR_WIDTH / 2, SCR_HEIGHT / 2, -150.0f};
  vec3 LightColor = {1.0f, 1.0f, 1.0f};
  vec3 CameraPos = {0, 0, 0};
  float Radius = 10;
  float GodRaysDensity = 1;

  float Radi = 100;

  GLuint LightShaderLocation;
  GLuint ColorShaderLocation;

  GLuint TexelFactorLocation;
  GLuint BloomStrengthLocation;
  GLuint BrightnessThreesholdLocation;
  GLuint TimeFragmentShaderLocation;
  GLuint NoiseLocation;
  GLuint FOVLocation;

  GLenum drawBuffers[1] = {GL_COLOR_ATTACHMENT0};

public:
  void Initailize();
  void CreateEditWindow();
  void InitializeFont(string Path, int Fontsize, vec3 color);
  void RenderText(string Text, vec3 Location, vec4 Color, float Scale);

  // TopRight ->BottomRight ->BottomLeft ->TopLeft
  void RenderTexture(vec3 Location, vec2 Dimension, vec4 color, int TexSlot,
                     float theta, vec2 PivotData, const vec2 TexCoords[4]);

  void AddLayout(vec3 Location, vec2 Dimension, vec4 color, float radi);

  void CreateBasicShaders(string VertexShaderPath = nullptr,
                          string FragmentShaderPath = nullptr,
                          string FinalVertexShaderPath = nullptr,
                          string FinalFragmentShaderPath = nullptr);

  void BloomShader(string VertexShaderPath = nullptr,
                   string FragmentShaderPathHorizontal = nullptr,
                   string FragmentShaderPathVertical = nullptr,
                   string BrightPassVertexShaderPath = nullptr,
                   string BrightPassFragmentShaderPath = nullptr,
                   string EmissiveVertexShaderPath = nullptr,
                   string EmissiveFragmentShaderPath = nullptr);

  void GodShader(string GodBrightVertexShaderPath = nullptr,
                 string GodBrightFragmentShaderPath = nullptr,
                 string GodBlurVertexShaderPath = nullptr,
                 string GodBlurFragmentShaderPath = nullptr);

  void CreateFrameBufferObject(unsigned int *framebuffer,
                               unsigned int *scenetex,
                               unsigned int *depthbuffer, int ID);
  void SetupFrameBufferObject();
  void LoadAllTextures(string Path);
  void CreateBuffers();
  void CreateShadowMap();
  void PassShadowMap();
  void Update(vec3 color);
  void SetObjectVertices(Vertex (*vertexes)[4]);
  void SetEmissiveObjectVertices(Vertex (*vertexes)[4]);
  void Render(vec3 color);
  void Delete();

  GLFWwindow *GetWindow();
  GLFWwindow *GetEditWindow();
  vec3 *ReturnLightLocation() { return &LightLocation; };
  vec3 *ReturnLightColor() { return &LightColor; };
  vec3 *ReturnCameraPos() { return &CameraPos; };
  float *ReturnGodRaysDensity() { return &GodRaysDensity; }

  vec3 ScreentoWorldPoint(vec2 location, float z0);
  vec2 ScreentoWorldDimension(vec2 dimension, float z0);

  float TexelFactor = 1;
  float BloomStrength = 1;
  float BrightnessThreeshold = 1.0f;
  float EmissiveStrength = 1;
  float noise = 0.1f;
  float FOV = 45.0f;
};
