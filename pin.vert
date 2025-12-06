#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTex;

out vec2 TexCoord;

uniform vec2 uPos;
uniform vec2 uSize;

void main() {
    vec2 pos = aPos * uSize + uPos;
    TexCoord = aTex;
    gl_Position = vec4(pos, 0.0, 1.0);
}
