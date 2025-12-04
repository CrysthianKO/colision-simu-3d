#define GLAD_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "camera.h"
#include "mesh.h"
#include "physics.h"
#include "shader.h"
#include "stb_image.h"
#include "texture.h"
#include "graphics.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window, float deltaTime);
void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);

const unsigned int SCR_WIDTH = 2000;
const unsigned int SCR_HEIGHT = 1000;

float lastX = SCR_WIDTH / 2, lastY = SCR_HEIGHT / 2;
bool firstMouse = true;

int main(int argc, char *argv[])
{
  srand(time(NULL));
  if (argc < 3)
  {
    printf("Erro! Uso correto: ./run.sh <numero_de_esferas> <tamanho_caixa>\n");
    return 1;
  }

  int number_of_spheres = atof(argv[1]);
  int box_size = atof(argv[2]);

  printf("\n ==== Projeto de física ====\n");
  printf("\n COLISOR DE PARTÍCULAS \n");

  glfwInit();
  glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Particle Collision", NULL, NULL);

  Camera *camera = create_camera();

  if (window == NULL)
  {
    printf("Failed to create GLFW window\n");
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    printf("Failed to initialize GLAD\n");
    return -1;
  }

  glfwSetWindowUserPointer(window, camera);
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetCursorPosCallback(window, mouse_callback);
  glfwSetScrollCallback(window, scroll_callback);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_DEPTH_TEST);
  glCullFace(GL_BACK);
  glFrontFace(GL_CCW);
  glDisable(GL_CULL_FACE);

  unsigned int shader_program =
      create_shader("shaders/ball.vert", "shaders/ball.frag");
  glUseProgram(shader_program);

  stbi_set_flip_vertically_on_load(true);
  GLuint texture_basquete, texture_grid;
  texture_basquete = create_texture("basquete.jpg");
  texture_grid = create_texture("black.jpg");

  shader_set_int(shader_program, "texture1", 0);
  shader_set_int(shader_program, "texture2", 1);

  unsigned int ligh_pos_loc = glGetUniformLocation(shader_program, "lightPos");
  unsigned int view_pos_loc = glGetUniformLocation(shader_program, "viewPos");
  unsigned int light_color_loc =
      glGetUniformLocation(shader_program, "lightColor");
  glUniform3f(light_color_loc, 1.0f, 1.0f, 1.0f);
  glUniform3f(ligh_pos_loc, 20.0f, 20.0f, 20.0f);

  Mesh *sphere_mesh = create_sphere_mesh(20, 20);
  Mesh *cube_mesh = create_cube_mesh();

  Game_world world = create_game_world(number_of_spheres, box_size);

  printf("\n numero objetos: %d\n", world.number_of_objects);
  mat4 projection = GLM_MAT4_IDENTITY_INIT;
  glm_perspective(glm_rad(45), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f,
                  100.0f, projection);
  GLuint projection_loc =
      glGetUniformLocation(shader_program, "projection");
  GLuint model_loc = glGetUniformLocation(shader_program, "model");
  GLuint view_loc = glGetUniformLocation(shader_program, "view");
  glUniformMatrix4fv(projection_loc, 1, GL_FALSE, (const float *)projection);

  double delta_time = 0.0;
  double last_frame = 0.0;
  while (!glfwWindowShouldClose(window))
  {
    double current_frame = glfwGetTime();
    delta_time = current_frame - last_frame;
    last_frame = current_frame;

    glClearColor(0.4f, 0.4f, 0.4f, 0.2f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    processInput(window, delta_time);
    update_world_state(&world);
    update_physics(&world, delta_time);

    glUseProgram(shader_program);
    update_camera(camera, view_loc, view_pos_loc);
    draw_spheres(shader_program, texture_basquete, model_loc, sphere_mesh, &world);
    draw_cube(shader_program, texture_grid, model_loc, cube_mesh, &world);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  destroy_world(&world);
  destroy_shader(shader_program);
  destroy_camera(camera);
  destroy_mesh(sphere_mesh);
  destroy_mesh(cube_mesh);
  glfwDestroyWindow(window);
  glfwTerminate();
  printf("\n");
  return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
  // make sure the viewport matches the new window dimensions; note that width
  // and height will be significantly larger than specified on retina displays.
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window, float deltaTime)
{
  Camera *cam = (Camera *)glfwGetWindowUserPointer(window);
  Camera_Movement movement = STOP;

  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
  if (glfwGetKey(window, GLFW_KEY_Q))
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    movement = FORWARD;
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    movement = BACKWARD;
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    movement = RIGHT;
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    movement = LEFT;

  process_keyboard(cam, movement, deltaTime);
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
  Camera *cam = (Camera *)glfwGetWindowUserPointer(window);

  if (firstMouse)
  {
    lastX = (float)xpos;
    lastY = (float)ypos;
    firstMouse = false;
  }

  float xoffset = (float)xpos - lastX;
  float yoffset = (float)lastY - ypos;

  lastX = (float)xpos;
  lastY = (float)ypos;

  process_mouse_movement(cam, xoffset, yoffset, GL_TRUE);
}
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {}