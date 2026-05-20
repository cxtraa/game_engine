#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

#define MAX_TEXTURES 5

uniform sampler2D textures[MAX_TEXTURES];

uniform int numTextures;

void main() {
    vec4 color = vec4(0.0f);
    for (int i = 0; i < numTextures; ++i) {
        color += texture(textures[i], TexCoords);
    }
    FragColor = color / float(numTextures);
}