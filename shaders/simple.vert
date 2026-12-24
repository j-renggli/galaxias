#version 440

// Uniforms
layout(std140, binding = 0) uniform Camera
{
    mat4 view;
    mat4 proj;
}
cam;

layout(std140, binding = 1) uniform Model { mat4 model; }
model;

// Vertex inputs
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;

// Fragment output
layout(location = 0) out vec3 fragColor;

#extension GL_EXT_debug_printf : enable

void main()
{
    fragColor = inColor;

    vec4 pos = cam.proj * cam.view * model.model * vec4(inPosition, 1.0);
    gl_Position = pos / pos.w;
    //    gl_CullDistance = 0.f;
    //    gl_ClipDistance[0] = 1.f;//vec1(1.f);
}
