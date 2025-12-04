#include "camera.h"

static const float YAW = -90.0f;
static const float PITCH = -15.0f;
static const float SPEED = 22.5f;
static const float SENSITIVITY = 0.1f;

void update_camera_vectors(Camera *camera)
{
    vec3 front;
    front[0] = cos(glm_rad(camera->Yaw)) * cos(glm_rad(camera->Pitch));
    front[1] = sin(glm_rad(camera->Pitch));
    front[2] = sin(glm_rad(camera->Yaw)) * cos(glm_rad(camera->Pitch));
    glm_vec3_normalize_to(front, camera->Front);
    glm_vec3_crossn(camera->Front, camera->WorldUp, camera->Right);
    glm_vec3_crossn(camera->Right, camera->Front, camera->Up);
}

Camera *create_camera()
{
    Camera *camera = (Camera *)malloc(sizeof(Camera));

    if (camera == NULL)
    {
        return NULL;
    }
    glm_vec3_copy((vec3){0.0f, 5.0f, 15.0f}, camera->Position);
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, camera->WorldUp);
    glm_vec3_copy((vec3){0.0f, 0.0f, -1.0f}, camera->Front);
    camera->Yaw = YAW;
    camera->Pitch = PITCH;
    camera->MovementSpeed = SPEED;
    camera->MouseSensitivity = SENSITIVITY;
    update_camera_vectors(camera);
    return camera;
}

void get_view_matriz(Camera *camera, mat4 dest)
{
    vec3 center;
    glm_vec3_add(camera->Position, camera->Front, center);
    glm_lookat(camera->Position, center, camera->Up, dest);
}

void process_keyboard(Camera *camera, Camera_Movement direction, float deltaTime)
{
    float velocity = deltaTime * camera->MovementSpeed;

    if (direction == FORWARD)
        glm_vec3_muladds(camera->Front, velocity, camera->Position);
    if (direction == BACKWARD)
        glm_vec3_mulsubs(camera->Front, velocity, camera->Position);
    if (direction == LEFT)
        glm_vec3_mulsubs(camera->Right, velocity, camera->Position);
    if (direction == RIGHT)
        glm_vec3_muladds(camera->Right, velocity, camera->Position);
}

void process_mouse_movement(Camera *camera, float xoffset, float yoffset, GLboolean constrainPitch)
{
    xoffset *= camera->MouseSensitivity;
    yoffset *= camera->MouseSensitivity;

    camera->Yaw += xoffset;
    camera->Pitch += yoffset;

    if (constrainPitch)
    {
        if (camera->Pitch > 89.0f)
            camera->Pitch = 89.0f;
        if (camera->Pitch < -89.0f)
            camera->Pitch = -89.0f;
    }

    update_camera_vectors(camera);
}

void destroy_camera(Camera *camera)
{
    free(camera);
}

void update_camera(Camera *camera, GLuint view_loc, GLuint view_pos_loc){
    mat4 view = GLM_MAT4_IDENTITY_INIT;
    get_view_matriz(camera, view);
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, (const float *)view);
    glUniform3fv(view_pos_loc, 1, (float *)camera->Position);
}

void setup_ambient(){
    
}