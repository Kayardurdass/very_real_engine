#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inUv;

// layout(set = 0, binding = 0) uniform in_global_ubo
// {
//     mat4 view;
//     mat4 proj;
// } global_ubo;
//
// layout(set = 2, binding = 0) uniform in_mesh_ubo
// {
//     mat4 transform;
// } mesh_ubo;
//
// struct light_point
// {
//     vec3 pos;
//     vec3 color;
//     float strength;
// };
//
// layout(set = 1, binding = 0) uniform in_model_ubo
// {
//     int nb_light;
//     light_point lights[10];
// } model_ubo;
//
layout(location = 0) out vec3 fragNormal;
layout(location = 1) out vec2 fragUv;
layout(location = 2) out vec3 fragPos;
layout(location = 3) out mat4 view;

void main() {
    gl_Position = vec4(inPosition, 1.0);
}
