#version 440

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;

layout(location = 0) out vec3 fragColor;

layout(std140, binding = 0) uniform Matrices {
    mat4 model;
    mat4 view;
    mat4 proj;
} ubo;

// out gl_PerVertex { vec4 gl_Position; };

#extension GL_EXT_debug_printf : enable

void main()
{
  if (gl_VertexIndex == 0) {
//	  debugPrintfEXT("/%f %f %f %f\\\n|%f %f %f %f|", ubo.view(0, 0), ubo.view(0, 1), ubo.view(0, 2), ubo.view(0, 3), ubo.view(1, 0), ubo.view(1, 1), ubo.view(1, 2), ubo.view(1, 3));
  }
    fragColor = inColor;
//    gl_Position = matrices.mvp * vec4(inPosition, 1.0);
    vec4 pos = /**/ubo.proj * ubo.view * ubo.model * vec4(inPosition, 1.0);
    gl_Position = pos / pos.w;
//    gl_CullDistance = 0.f;
//    gl_ClipDistance[0] = 1.f;//vec1(1.f);
}
