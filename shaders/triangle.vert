#version 330 core

layout(location = 0) in vec2 aPos;

uniform mat3 u_model;
uniform mat3 u_view;
uniform mat3 u_projection;

void main() {
    vec3 localPosition = vec3(aPos, 1.0);

    vec3 clipPosition =
        u_projection * u_view * u_model * localPosition;

    gl_Position = vec4(clipPosition.xy, 0.0, 1.0);
}