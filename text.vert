#version 330 core
layout(location = 0) in vec2 aPos;

uniform vec2 uScreenSize;

void main() {
    vec2 clip = vec2(
        (aPos.x / uScreenSize.x) * 4.0 - 1.0,
        1.0 - (aPos.y / uScreenSize.y) * 4.0
    );
    gl_Position = vec4(clip, 0.0, 1.0);
}
