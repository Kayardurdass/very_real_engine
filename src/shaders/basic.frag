#version 450

layout (location = 0) in vec3 fragNormal;
layout (location = 1) in vec2 fragUv;
layout (location = 3) in mat4 view;
layout (location = 2) in vec3 fragPos;

layout (set = 2, binding = 1) uniform sampler2DArray texSampler;

layout (location = 0) out vec4 outColor;

void main() {
	outColor = vec4(1.0,1.0,1.0, 1.0);
}
