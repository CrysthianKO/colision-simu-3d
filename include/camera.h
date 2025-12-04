#ifndef __CAMERA_H__
#define __CAMERA_H__

#include <glad/glad.h>
#include <cglm/cglm.h>

typedef struct {
    vec3 Position;
    vec3 Front;
    vec3 Up;
    vec3 Right;
    vec3 WorldUp;
    // euler Angles
    float Yaw;
    float Pitch;
    // camera options
    float MovementSpeed;
    float MouseSensitivity;
} Camera;

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
}Camera_Movement;

Camera* create_camera();
void get_view_matriz(Camera* camera, mat4 dest);
void process_keyboard(Camera *camera,Camera_Movement direction,float deltaTime);
void destroy_camera(Camera *camera);
void process_mouse_movement(Camera *camera, float xoffset, float yoffset, GLboolean constrainPitch);
void update_camera(Camera *camera, GLuint view_loc, GLuint view_pos_loc);
#endif