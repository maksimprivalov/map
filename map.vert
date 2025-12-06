#version 330 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTex;

out vec2 TexCoord;

uniform vec2 uOffset;   // camera center
uniform float uZoom;

void main()
{
    TexCoord = uOffset + (aTex - vec2(0.5)) * uZoom;

    gl_Position = vec4(aPos, 0.0, 1.0);
}
