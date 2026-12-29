#version 460 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D ourTexture;
uniform vec4 tintColor;
uniform vec2 TexOffset;
uniform vec2 TexSize;

void main() {

    vec2 TexCoordScaled = vec2(TexCoord.x * TexSize.x + TexOffset.x, TexCoord.y * TexSize.y + TexOffset.y);
    vec4 text = texture(ourTexture, TexCoordScaled);
    FragColor = vec4(vec3(text) * vec3(tintColor), text.a);
}