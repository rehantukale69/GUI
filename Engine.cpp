#include "Engine.h"
#include "Basic.h"
#include "Include/glad.h"
#include <cstddef>
#define STB_IMAGE_IMPLEMENTATION
#include FT_FREETYPE_H
#include "Include/glm/glm.hpp"
#include "Include/glm/gtc/matrix_transform.hpp"
#include "Include/glm/gtc/type_ptr.hpp"
#include "Include/stb_image.h"
#include "Shader.h"
#include "msdfgen-ext.h"
#include "msdfgen.h"
#include "msdfgen/ext/import-font.h"
#include <freetype2/ft2build.h>
#include <iostream>
#define GLEW_STATIC
#include FT_FREETYPE_H
#include <GLFW/glfw3.h>
#include <map>
#include <stdio.h>
#include <vector>
using namespace std;
using namespace msdfgen;

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  // Function to Setup the Viewport of Opengl *(Extremely Important While
  // Initializing OpenGL and Glad)
  glViewport(0, 0, width, height);
};

void LoadTexture(GLuint *Texture, string *Path, int *Slot) {

  // Generating Textures
  glGenTextures(1, Texture);
  glActiveTexture(GL_TEXTURE0 + *(Slot));
  glBindTexture(GL_TEXTURE_2D, *(Texture));

  // Setting up Texture Parameters
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  // Loading image Data
  int width, height, nrChannels;
  unsigned char *Data =
      stbi_load((*Path).c_str(), &width, &height, &nrChannels, 0);

  if (Data) {
    // Assign Image Data to the Texture
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, Data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    cout << "Failed to load texture" << endl;
  }

  // Free Image Data
  stbi_image_free(Data);
}

void Engine::Initailize() {

  // glfw: initialize and configure

  if (!glfwInit()) {
    fprintf(stderr, "Failed to initialize GLFW\n");
  };
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // glfw window creation
  window =
      glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", nullptr, nullptr);

  if (window == NULL) {
    cout << "Failed to create GLFW window\n" << endl;
    glfwTerminate();
  }

  glfwMakeContextCurrent(window);

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // glad: load all OpenGL function pointers
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    cout << "Failed to initialize GLAD" << endl;
  }
}

void Engine::CreateEditWindow() {

  editwindow =
      glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Edit", nullptr, nullptr);

  if (editwindow == NULL) {
    cout << "Failed to create Edit window\n" << endl;
    glfwTerminate();
  }

  glfwSetFramebufferSizeCallback(editwindow, framebuffer_size_callback);

  // glad: load all OpenGL function pointers
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    cout << "Failed to initialize GLAD" << endl;
  }
}

void Engine::CreateBasicShaders(string VertexShaderPath,
                                string FragmentShaderPath,
                                string FinalVertexShaderPath,
                                string FinalFragmentShaderPath) {

  BasicShaderProgram.Initialize("Basic Vertex Shader", VertexShaderPath.c_str(),
                                FragmentShaderPath.c_str(), nullptr);
  RenderProgram.Initialize("Final Render Program",
                           FinalVertexShaderPath.c_str(),
                           FinalFragmentShaderPath.c_str(), nullptr);
}

void Engine::LoadAllTextures(string Path) {

  BasicShaderProgram.Use();

  stbi_set_flip_vertically_on_load(true);

  string FinalPath;

  for (int i = 1; (i < Number + 1); i++) {

    FinalPath = Path + to_string(i) + ".jpg";

    LoadTexture(&Textures[i], &FinalPath, &ActivetextureSlot);
    ++ActivetextureSlot;

    /* GLint tex;
     glGetIntegerv(GL_TEXTURE_BINDING_2D, &tex);
     std::cout << "Unit " << i << ": texture " << tex << "\n";
     */
  }

  int TextureMap[Number + 1];

  for (int i = 0; i < Number + 1; i++) {
    TextureMap[i] = i;
  }

  glUniform1iv(glGetUniformLocation(BasicShaderProgram.ReturnShaderProgramID(),
                                    "Texture"),
               Number, TextureMap);
}

void Engine::BloomShader(string VertexShaderPath,
                         string FragmentShaderPathHorizontal,
                         string FragmentShaderPathVertical,
                         string BrightPassVertexShaderPath,
                         string BrightPassFragmentShaderPath,
                         string EmissiveVertexShaderPath,
                         string EmissiveFragmentShaderPath) {

  BrightPassProgram.Initialize("Bright Pass Program",
                               BrightPassVertexShaderPath.c_str(),
                               BrightPassFragmentShaderPath.c_str(), nullptr);
  EmissiveProgram.Initialize("Emissive Program",
                             EmissiveVertexShaderPath.c_str(),
                             EmissiveFragmentShaderPath.c_str(), nullptr);

  BloomShaderProgram[0].Initialize(
      "Bloom Horizontal Pass Program", VertexShaderPath.c_str(),
      FragmentShaderPathHorizontal.c_str(), nullptr);

  BloomShaderProgram[1].Initialize("Bloom Vertical Pass Program",
                                   VertexShaderPath.c_str(),
                                   FragmentShaderPathVertical.c_str(), nullptr);

  EmissiveProgram.Use();

  glm::mat4 projection;
  projection = glm::perspective(glm::radians(FOV), (float)(1920.0f / 1080.0f),
                                0.1f, 1000.0f);

  GLint ProjectionMatrixLocation = glGetUniformLocation(
      EmissiveProgram.ReturnShaderProgramID(), "Projection");

  glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE,
                     glm::value_ptr(projection));

  glm::vec3 cameraPos = glm::vec3(CameraPos.x, CameraPos.y, CameraPos.z);
  glm::vec3 cameraForward = glm::vec3(0.0f, 0.0f, -1.0f);

  glm::mat4 view = glm::lookAt(cameraPos,
                               cameraPos + cameraForward, // ✅ THIS IS CRITICAL
                               glm::vec3(0.0f, 1.0f, 0.0f));

  GLint ViewMatrixLocation =
      glGetUniformLocation(EmissiveProgram.ReturnShaderProgramID(), "View");

  if (ViewMatrixLocation == -1) {
    std::cout << "ERROR: View uniform not found or optimized out\n";
  } else {
    glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(view));
  }

  if (!EmissiveVertices.Vertices) {
    EmissiveVertices.size = 800;
    EmissiveVertices.count = 0;
    EmissiveVertices.Vertices =
        (float *)malloc(sizeof(float) * EmissiveVertices.size);
  }

  float z0 = -700.0f;

  float aspect = (float)SCR_WIDTH / (float)SCR_HEIGHT;
  float fov = glm::radians(FOV);
  float y0 = -z0 * tan(fov * 0.5f);
  float x0 = y0 * aspect;

  // Bottom-left
  *(EmissiveVertices.Vertices + EmissiveVertices.count) = -x0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 1) = -y0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 2) = z0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 3) = 0.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 4) = 0.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 5) = -1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 6) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 7) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 8) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 9) = 1.0f;

  // Bottom-right

  *(EmissiveVertices.Vertices + EmissiveVertices.count + 10) = x0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 11) = -y0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 12) = z0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 13) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 14) = 0.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 15) = -1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 16) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 17) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 18) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 19) = 1.0f;

  // Top-right

  *(EmissiveVertices.Vertices + EmissiveVertices.count + 20) = x0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 21) = y0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 22) = z0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 23) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 24) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 25) = -1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 26) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 27) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 28) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 29) = 1.0f;

  // Top-left

  *(EmissiveVertices.Vertices + EmissiveVertices.count + 30) = -x0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 31) = y0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 32) = z0;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 33) = 0.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 34) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 35) = -1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 36) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 37) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 38) = 1.0f;
  *(EmissiveVertices.Vertices + EmissiveVertices.count + 39) = 1.0f;

  EmissiveVertices.count += 40;

  int TextureMap[Number + 1];

  for (int i = 0; i < Number + 1; i++) {
    TextureMap[i] = i;
  }

  glUniform1iv(
      glGetUniformLocation(EmissiveProgram.ReturnShaderProgramID(), "Texture"),
      20, TextureMap);
}

void Engine::GodShader(string GodBrightVertexShaderPath,
                       string GodBrightFragmentShaderPath,
                       string GodBlurVertexShaderPath,
                       string GodBlurFragmentShaderPath) {

  GodBrightPassProgram.Initialize("God BrightPass",
                                  GodBrightVertexShaderPath.c_str(),
                                  GodBrightFragmentShaderPath.c_str(), nullptr);

  GodBlurProgram.Initialize("God Blur Program", GodBlurVertexShaderPath.c_str(),
                            GodBlurFragmentShaderPath.c_str(), nullptr);
};

void Engine::CreateBuffers() {

  int x = 0;

  for (int i = 0; i < (NumberofRects * 6); i += 6) {

    Indices[i] = x;
    Indices[i + 1] = x + 1;
    Indices[i + 2] = x + 3;
    Indices[i + 3] = x + 1;
    Indices[i + 4] = x + 2;
    Indices[i + 5] = x + 3;

    x += 4;
  }

  BasicVertices.count = 0;
  BasicVertices.size = 400;
  BasicVertices.Vertices = (float *)malloc(sizeof(float) * BasicVertices.size);

  BasicShaderProgram.Use();

  glGenVertexArrays(1, &VAO[0]);
  glGenBuffers(1, &VBO[0]);
  glGenBuffers(1, &IBO);

  glBindVertexArray(VAO[0]);

  glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
  glBufferData(GL_ARRAY_BUFFER, 0, NULL, GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(Indices), Indices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float),
                        (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 10 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 10 * sizeof(float),
                        (void *)(5 * sizeof(float)));
  glEnableVertexAttribArray(2);

  glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, 10 * sizeof(float),
                        (void *)(6 * sizeof(float)));
  glEnableVertexAttribArray(3);

  GLuint DimensionLocation = glGetUniformLocation(
      BasicShaderProgram.ReturnShaderProgramID(), "Dimensions");
  glUniform2f(DimensionLocation, SCR_WIDTH, SCR_HEIGHT);

  LightShaderLocation = glGetUniformLocation(
      BasicShaderProgram.ReturnShaderProgramID(), "LightLocation");
  glUniform3f(LightShaderLocation, LightLocation.x, LightLocation.y,
              LightLocation.z);

  ColorShaderLocation = glGetUniformLocation(
      BasicShaderProgram.ReturnShaderProgramID(), "LightColor");
  glUniform3f(ColorShaderLocation, LightColor.x, LightColor.y, LightColor.z);

  glm::mat4 projection;
  projection = glm::perspective(glm::radians(FOV), (float)(1920.0f / 1080.0f),
                                0.1f, 1000.0f);

  GLint ProjectionMatrixLocation = glGetUniformLocation(
      BasicShaderProgram.ReturnShaderProgramID(), "Projection");

  if (ProjectionMatrixLocation == -1) {
    std::cout << "ERROR: Projection uniform not found or optimized out\n";
  } else {
    glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE,
                       glm::value_ptr(projection));
  }

  glm::vec3 cameraPos = glm::vec3(CameraPos.x, CameraPos.y, CameraPos.z);
  glm::vec3 cameraForward = glm::vec3(0.0f, 0.0f, -1.0f);

  glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraForward,
                               glm::vec3(0.0f, 1.0f, 0.0f));

  GLint ViewMatrixLocation =
      glGetUniformLocation(BasicShaderProgram.ReturnShaderProgramID(), "View");

  if (ViewMatrixLocation == -1) {
    std::cout << "ERROR: View uniform not found or optimized out\n";
  } else {
    glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(view));
  }

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  // Second Vertex Array Object / Layout
  glGenVertexArrays(1, &VAO[2]);
  glGenBuffers(1, &VBO[2]);

  glBindVertexArray(VAO[2]);

  glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(StandardData), StandardData,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

void Engine::CreateFrameBufferObject(unsigned int *framebuffer,
                                     unsigned int *scenetex,
                                     unsigned int *depthbuffer, int ID) {
  glGenTextures(1, scenetex);
  glBindTexture(GL_TEXTURE_2D, (*scenetex));

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGBA,
               GL_FLOAT, NULL);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glGenFramebuffers(1, framebuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, *framebuffer);

  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         *scenetex, 0);

  glDrawBuffers(1, drawBuffers);

  glGenRenderbuffers(1, depthbuffer);
  glBindRenderbuffer(GL_RENDERBUFFER, *depthbuffer);

  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, SCR_WIDTH,
                        SCR_HEIGHT);

  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                            GL_RENDERBUFFER, *depthbuffer);

  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    std::cout << "Framebuffer " << ID << " NOT COMPLETE! " << std::endl;
}

void Engine::SetupFrameBufferObject() {

  // Creating All Seven FBO

  for (int i = 0; i < 7; i++) {
    CreateFrameBufferObject(&FrameBufferObject[i], &SceneTexture[i],
                            &DepthTexture[i], i);
  }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLFWwindow *Engine::GetWindow() { return window; }
GLFWwindow *Engine::GetEditWindow() { return editwindow; }

void Engine::SetObjectVertices(Vertex (*vertexes)[4]) {

  if (!BasicVertices.Vertices) {
    BasicVertices.size = 400;
    BasicVertices.count = 0;
    BasicVertices.Vertices =
        (float *)malloc(sizeof(float) * BasicVertices.size);
  }

  for (int i = 0; i < 4; i++) {

    if (BasicVertices.count + 10 > BasicVertices.size) {
      BasicVertices.size *= 2;
      float *newPtr = (float *)realloc(BasicVertices.Vertices,
                                       sizeof(float) * BasicVertices.size);
      if (!newPtr) {
        std::cerr << "Realloc failed\n";
        return;
      }
      BasicVertices.Vertices = newPtr;
    }

    float *v = BasicVertices.Vertices + BasicVertices.count;

    v[0] = (*vertexes)[i].Coordinates.x;
    v[1] = (*vertexes)[i].Coordinates.y;
    v[2] = (*vertexes)[i].Coordinates.z;
    v[3] = (*vertexes)[i].TextureCoordinates.x;
    v[4] = (*vertexes)[i].TextureCoordinates.y;
    v[5] = (*vertexes)[i].TextureSlot;
    v[6] = (*vertexes)[i].Color.x;
    v[7] = (*vertexes)[i].Color.y;
    v[8] = (*vertexes)[i].Color.z;
    v[9] = (*vertexes)[i].Color.w;

    BasicVertices.count += 10;
  }
};

void Engine::SetEmissiveObjectVertices(Vertex (*vertexes)[4]) {

  for (int i = 0; i < 4; i++) {

    if (EmissiveVertices.count + 10 > EmissiveVertices.size) {
      EmissiveVertices.size *= 2;
      float *newPtr = (float *)realloc(EmissiveVertices.Vertices,
                                       sizeof(float) * EmissiveVertices.size);

      if (!newPtr) {
        std::cerr << "Realloc failed\n";
        return;
      }
      EmissiveVertices.Vertices = newPtr;
    }

    float *v = EmissiveVertices.Vertices + EmissiveVertices.count;

    v[0] = (*vertexes)[i].Coordinates.x;
    v[1] = (*vertexes)[i].Coordinates.y;
    v[2] = (*vertexes)[i].Coordinates.z;
    v[3] = (*vertexes)[i].TextureCoordinates.x;
    v[4] = (*vertexes)[i].TextureCoordinates.y;
    v[5] = (*vertexes)[i].TextureSlot;
    v[6] = (*vertexes)[i].Color.x;
    v[7] = (*vertexes)[i].Color.y;
    v[8] = (*vertexes)[i].Color.z;
    v[9] = (*vertexes)[i].Color.w;

    EmissiveVertices.count += 10;
  }
};

void Engine::Update(vec3 color) {

  glBindFramebuffer(GL_FRAMEBUFFER, FrameBufferObject[0]);
  glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

  glDisable(GL_BLEND);

  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);
  glDepthMask(GL_TRUE);

  glClearColor(color.x, color.y, color.z, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  BasicShaderProgram.Use();

  GLuint RadiShaderLocation =
      glGetUniformLocation(BasicShaderProgram.ReturnShaderProgramID(), "radi");
  glUniform1f(RadiShaderLocation, Radi);

  ColorShaderLocation = glGetUniformLocation(
      BasicShaderProgram.ReturnShaderProgramID(), "LightColor");
  glUniform3f(ColorShaderLocation, LightColor.x, LightColor.y, LightColor.z);
}

void Engine::Render(vec3 color = {0.0, 0.0, 0.0}) {

  // glfwMakeContextCurrent(window);

  // ==== 1. Scene to FBO 0 ====

  ExtraSlot = 0;

  glm::mat4 projection;
  projection = glm::perspective(glm::radians(FOV), (float)(1920.0f / 1080.0f),
                                0.1f, 1000.0f);

  GLuint ProjectionMatrixLocation = glGetUniformLocation(
      BasicShaderProgram.ReturnShaderProgramID(), "Projection");

  if (ProjectionMatrixLocation == -1) {
    std::cout << "ERROR: Projection uniform not found or optimized out\n";
  } else {
    glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE,
                       glm::value_ptr(projection));
  }

  glm::vec3 cameraPos = glm::vec3(CameraPos.x, CameraPos.y, CameraPos.z);
  glm::vec3 cameraForward = glm::vec3(0.0f, 0.0f, -1.0f);

  glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraForward,
                               glm::vec3(0.0f, 1.0f, 0.0f));

  GLint ViewMatrixLocation =
      glGetUniformLocation(BasicShaderProgram.ReturnShaderProgramID(), "View");

  if (ViewMatrixLocation == -1) {
    std::cout << "ERROR: View uniform not found or optimized out\n";
  } else {
    glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(view));
  }

  glBindVertexArray(VAO[0]);
  glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);

  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * BasicVertices.count, nullptr,
               GL_DYNAMIC_DRAW);
  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * BasicVertices.count,
                  BasicVertices.Vertices);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);

  glDrawElements(GL_TRIANGLES, (NumberofRects * 6), GL_UNSIGNED_INT, 0);

  // ==== 6. Final composite to default framebuffer ====
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  RenderProgram.Use();
  glClearColor(color.x, color.y, color.z, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  glEnable(GL_BLEND);
  glBlendFunc(GL_ONE, GL_ONE);

  glActiveTexture(GL_TEXTURE0 + ActivetextureSlot + ExtraSlot);
  glBindTexture(GL_TEXTURE_2D, SceneTexture[0]);
  GLuint SceneTexLocation = glGetUniformLocation(
      RenderProgram.ReturnShaderProgramID(), "SceneTexture");
  glUniform1i(SceneTexLocation, ActivetextureSlot + ExtraSlot);

  ++ExtraSlot;

  glBindVertexArray(VAO[2]);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

  // Clearing Vertices Buffer

  glfwSwapBuffers(window);
  glfwPollEvents();

  BasicVertices.count = 0;
  EmissiveVertices.count = 40;
}

void Engine::InitializeFont(string Path, int FontSize, vec3 color) {

  FT_Library FT;
  if (FT_Init_FreeType(&FT)) {
    std::cerr << "Could not init FreeType Library\n";
  }

  FT_Face Face;
  if (FT_New_Face(FT, Path.c_str(), 0, &Face)) {
    std::cerr << "Failed to load font\n";
  }

  FT_Set_Pixel_Sizes(Face, 0, FontSize);

  glGenTextures(1, (&Textures[0]));
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, Textures[0]);
  // set the texture wrapping/filtering options (on the currently bound texture
  // object)

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  int CanvasWidth = 512 * 10;
  int CanvasHeight = 256;

  vec2 Offset = {0, 0};
  int RowHeight = 0;

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, CanvasWidth, CanvasHeight, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, nullptr);
  glGenerateMipmap(GL_TEXTURE_2D);

  // ++ActivetextureSlot;

  for (unsigned char c = 32; c < 128; c++) {
    if (FT_Load_Char(Face, c, FT_LOAD_NO_BITMAP | FT_LOAD_NO_HINTING)) {
      std::cerr << "Failed to load Glyph: " << c << std::endl;
      continue;
    }

    FT_Outline &outline = Face->glyph->outline;
    FT_Bitmap &bmp = Face->glyph->bitmap;

    Shape shape;
    Bitmap<float, 3> bitmap(bmp.width, bmp.rows);

    msdfgen::readFreetypeOutline(shape, &outline);
    shape.normalize();

    edgeColoringSimple(shape, 3.0);

    Projection projection(Vector2(1.0), Vector2(0.0));
    Range range(4.0);

    generateMSDF(bitmap, shape, projection, range);

    unsigned char *Data = new unsigned char[bmp.width * bmp.rows * 4];

    for (int i = 0; i < (bmp.width * bmp.rows); ++i) {

      int x = i % bmp.width;
      int y = i / bmp.width;

      float *px = bitmap(x, y);
      float r = px[0];
      float g = px[1];
      float b = px[2];

      Data[(i * 4)] = glm::clamp(r * 255.0f, 0.0f, 255.0f);
      Data[(i * 4) + 1] = glm::clamp(g * 255.0f, 0.0f, 255.0f);
      Data[(i * 4) + 2] = glm::clamp(b * 255.0f, 0.0f, 255.0f);
      Data[(i * 4) + 3] = 255.0f;
    }

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    // upload glyph bitmap into atlas at (Offset.x, Offset.y)
    glTexSubImage2D(GL_TEXTURE_2D, 0, Offset.x, Offset.y, bmp.width, bmp.rows,
                    GL_RGBA, GL_UNSIGNED_BYTE, Data);

    // store glyph info
    Glyph glyph;
    glyph.TextureCoordinates[1].x = (float)(Offset.x + bmp.width) / CanvasWidth;
    glyph.TextureCoordinates[1].y = (float)(Offset.y) / CanvasHeight;

    glyph.TextureCoordinates[0].x = (float)(Offset.x + bmp.width) / CanvasWidth;
    glyph.TextureCoordinates[0].y = (float)(Offset.y + bmp.rows) / CanvasHeight;

    glyph.TextureCoordinates[3].x = (float)(Offset.x) / CanvasWidth;
    glyph.TextureCoordinates[3].y = (float)(Offset.y + bmp.rows) / CanvasHeight;

    glyph.TextureCoordinates[2].x = (float)(Offset.x) / CanvasWidth;
    glyph.TextureCoordinates[2].y = (float)(Offset.y) / CanvasHeight;

    glyph.Dimensions.x = bmp.width;
    glyph.Dimensions.y = bmp.rows;
    glyph.Bearing.x = Face->glyph->bitmap_left;
    glyph.Bearing.y = Face->glyph->bitmap_top;
    glyph.Advance = (Face->glyph->advance.x >> 6);

    Glyphs[c] = glyph;

    // advance offsets
    Offset.x += bmp.width;
    //   RowHeight = max(RowHeight, (int)bmp.rows);
  }
}

void Engine::RenderText(string Text, vec3 Location, vec4 Color,
                        float Scale = 1.0f) {

  for (char c : Text) {

    Vertex Vertexes[4];
    vec2 Position;
    Position.x = Location.x + (Glyphs[c].Bearing.x * Scale);
    Position.y =
        Location.y + ((Glyphs[c].Bearing.y - Glyphs[c].Dimensions.y) * Scale);

    Vertexes[0].Coordinates.x = Position.x + ((Glyphs[c].Dimensions.x * Scale));

    Vertexes[0].Coordinates.y = Position.y + ((Glyphs[c].Dimensions.y * Scale));
    Vertexes[0].Coordinates.z = Location.z;
    Vertexes[0].TextureCoordinates.x = Glyphs[c].TextureCoordinates[0].x;
    Vertexes[0].TextureCoordinates.y = Glyphs[c].TextureCoordinates[0].y;
    Vertexes[0].TextureSlot = 0.0f;
    Vertexes[0].Color.x = Color.x;
    Vertexes[0].Color.y = Color.y;
    Vertexes[0].Color.z = Color.z;
    Vertexes[0].Color.w = Color.w;

    Vertexes[1].Coordinates.x = Position.x + ((Glyphs[c].Dimensions.x * Scale));
    Vertexes[1].Coordinates.y = Position.y;
    Vertexes[1].Coordinates.z = Location.z;
    Vertexes[1].TextureCoordinates.x = Glyphs[c].TextureCoordinates[1].x;
    Vertexes[1].TextureCoordinates.y = Glyphs[c].TextureCoordinates[1].y;
    Vertexes[1].TextureSlot = 0.0f;
    Vertexes[1].Color.x = Color.x;
    Vertexes[1].Color.y = Color.y;
    Vertexes[1].Color.z = Color.z;
    Vertexes[1].Color.w = Color.w;

    Vertexes[2].Coordinates.x = Position.x;
    Vertexes[2].Coordinates.y = Position.y;
    Vertexes[2].Coordinates.z = Location.z;
    Vertexes[2].TextureCoordinates.x = Glyphs[c].TextureCoordinates[2].x;
    Vertexes[2].TextureCoordinates.y = Glyphs[c].TextureCoordinates[2].y;
    Vertexes[2].TextureSlot = 0.0f;
    Vertexes[2].Color.x = Color.x;
    Vertexes[2].Color.y = Color.y;
    Vertexes[2].Color.z = Color.z;
    Vertexes[2].Color.w = Color.w;

    Vertexes[3].Coordinates.x = Position.x;
    Vertexes[3].Coordinates.y = Position.y + ((Glyphs[c].Dimensions.y * Scale));
    Vertexes[3].Coordinates.z = Location.z;
    Vertexes[3].TextureCoordinates.x = Glyphs[c].TextureCoordinates[3].x;
    Vertexes[3].TextureCoordinates.y = Glyphs[c].TextureCoordinates[3].y;
    Vertexes[3].TextureSlot = 0.0f;
    Vertexes[3].Color.x = Color.x;
    Vertexes[3].Color.y = Color.y;
    Vertexes[3].Color.z = Color.z;
    Vertexes[3].Color.w = Color.w;

    SetObjectVertices(&Vertexes);

    Location.x += (Glyphs[c].Advance) * Scale;
  }
};

void Engine::RenderTexture(vec3 Location, vec2 Dimension, vec4 color,
                           int TexSlot, float theta = 0.0f,
                           vec2 PivotData = (vec2){0.0f, 0.0f},
                           const vec2 TexCoords[4] = nullptr) {

  vec2 Orientation = RadtoVec2(theta);

  static const vec2 DefaultTexCoords[4] = {
      {0.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}};

  if (TexCoords == nullptr)
    TexCoords = DefaultTexCoords;

  Vertex Vertexes[4];

  Vertexes[0].Coordinates.x =
      (Location.x + (PivotData.x) +

       ((((Dimension.x / 2) - PivotData.x) * (Orientation.y)) -
        (((Dimension.y / 2) - PivotData.y) * (Orientation.x))));

  Vertexes[0].Coordinates.y = (

      Location.y + (PivotData.y) +
      ((((Dimension.x / 2) - PivotData.x) * (Orientation.x)) +
       (((Dimension.y / 2) - PivotData.y) * (Orientation.y))));

  Vertexes[0].Coordinates.z = Location.z;
  Vertexes[0].TextureCoordinates = TexCoords[0];
  Vertexes[0].TextureSlot = (float)TexSlot;
  Vertexes[0].Color = color;

  Vertexes[1].Coordinates.x =
      (Location.x + PivotData.x +
       ((((Dimension.x / 2) - PivotData.x) * Orientation.y) -
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.x)));

  Vertexes[1].Coordinates.y =
      (Location.y + PivotData.y +
       ((((Dimension.x / 2) - PivotData.x) * Orientation.x) +
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.y)));

  Vertexes[1].Coordinates.z = Location.z;
  Vertexes[1].TextureCoordinates = TexCoords[1];
  Vertexes[1].TextureSlot = (float)TexSlot;
  Vertexes[1].Color = color;

  Vertexes[2].Coordinates.x =
      (Location.x + PivotData.x +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.y) -
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.x)));

  Vertexes[2].Coordinates.y =
      (Location.y + PivotData.y +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.x) +
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.y)));

  Vertexes[2].Coordinates.z = Location.z;
  Vertexes[2].TextureCoordinates = TexCoords[2];
  Vertexes[2].TextureSlot = (float)TexSlot;
  Vertexes[2].Color = color;

  Vertexes[3].Coordinates.x =
      (Location.x + PivotData.x +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.y) -
        (((Dimension.y / 2) - PivotData.y) * Orientation.x)));

  Vertexes[3].Coordinates.y =
      (Location.y + PivotData.y +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.x) +
        (((Dimension.y / 2) - PivotData.y) * Orientation.y)));

  Vertexes[3].Coordinates.z = Location.z;
  Vertexes[3].TextureCoordinates = TexCoords[3];
  Vertexes[3].TextureSlot = (float)TexSlot;
  Vertexes[3].Color = color;

  SetObjectVertices(&Vertexes);
};

void Engine::AddLayout(vec3 Location, vec2 Dimension, vec4 color,
                       float radi = 0.0) {

  vec2 Orientation = RadtoVec2(0.0);
  vec2 PivotData = (vec2){0.0f, 0.0f};

  Vertex Vertexes[4];

  Vertexes[0].Coordinates.x =
      (Location.x + (PivotData.x) +

       ((((Dimension.x / 2) - PivotData.x) * (Orientation.y)) -
        (((Dimension.y / 2) - PivotData.y) * (Orientation.x))));

  Vertexes[0].Coordinates.y = (

      Location.y + (PivotData.y) +
      ((((Dimension.x / 2) - PivotData.x) * (Orientation.x)) +
       (((Dimension.y / 2) - PivotData.y) * (Orientation.y))));

  Vertexes[0].Coordinates.z = Location.z;
  Vertexes[0].TextureCoordinates = (vec2){0.0f, 1.0f};
  Vertexes[0].TextureSlot = -1.0f;
  Vertexes[0].Color = color;

  Vertexes[1].Coordinates.x =
      (Location.x + PivotData.x +
       ((((Dimension.x / 2) - PivotData.x) * Orientation.y) -
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.x)));

  Vertexes[1].Coordinates.y =
      (Location.y + PivotData.y +
       ((((Dimension.x / 2) - PivotData.x) * Orientation.x) +
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.y)));

  Vertexes[1].Coordinates.z = Location.z;
  Vertexes[1].TextureCoordinates = (vec2){1.0f, 1.0f};
  Vertexes[1].TextureSlot = -1.0f;
  Vertexes[1].Color = color;

  Vertexes[2].Coordinates.x =
      (Location.x + PivotData.x +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.y) -
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.x)));

  Vertexes[2].Coordinates.y =
      (Location.y + PivotData.y +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.x) +
        ((-(Dimension.y / 2) - PivotData.y) * Orientation.y)));

  Vertexes[2].Coordinates.z = Location.z;
  Vertexes[2].TextureCoordinates = (vec2){1.0f, 0.0f};
  Vertexes[2].TextureSlot = -1.0f;
  Vertexes[2].Color = color;

  Vertexes[3].Coordinates.x =
      (Location.x + PivotData.x +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.y) -
        (((Dimension.y / 2) - PivotData.y) * Orientation.x)));

  Vertexes[3].Coordinates.y =
      (Location.y + PivotData.y +
       (((-(Dimension.x / 2) - PivotData.x) * Orientation.x) +
        (((Dimension.y / 2) - PivotData.y) * Orientation.y)));

  Vertexes[3].Coordinates.z = Location.z;
  Vertexes[3].TextureCoordinates = (vec2){0.0f, 0.0f};
  Vertexes[3].TextureSlot = -1.0f;
  Vertexes[3].Color = color;

  SetObjectVertices(&Vertexes);
};

vec3 Engine::ScreentoWorldPoint(vec2 location, float z0) {
  vec3 final;

  final.x = (-1) * z0 * tan(FOV / 2) * (SCR_WIDTH / SCR_HEIGHT) *
            (2 / SCR_WIDTH) * location.x;

  final.y = (-1) * z0 * tan(FOV / 2) * (2 / SCR_HEIGHT) * location.y;

  final.z = z0;

  return final;
};

vec2 Engine::ScreentoWorldDimension(vec2 dimension, float z0) {
  vec3 final = ScreentoWorldPoint(dimension, z0);

  return (vec2){final.x, final.y};
};

void Engine::Delete() {

  glDeleteVertexArrays(1, &VAO[0]);
  glDeleteBuffers(1, &VBO[0]);

  glDeleteVertexArrays(1, &VAO[1]);
  glDeleteBuffers(1, &VBO[1]);

  BasicShaderProgram.Delete();
  BrightPassProgram.Delete();
  EmissiveProgram.Delete();
  BloomShaderProgram[0].Delete();
  BloomShaderProgram[1].Delete();
  RenderProgram.Delete();
  // ------------------------------------------------------------------
  glfwTerminate();
};
