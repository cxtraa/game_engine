#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoords;
layout (location = 2) in ivec4 boneIds;
layout (location = 3) in vec4 weights;

const int MAX_BONES_INFLUENCE = 4;
const int MAX_BONES = 100;
uniform mat4 finalBonesMatrices[MAX_BONES];

out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 finalPosition = vec4(0.0f);
    bool hasBones = false;
    for (int i = 0; i < MAX_BONES_INFLUENCE; ++i) {
        if (boneIds[i] == -1)
            continue;
        if (boneIds[i] >= MAX_BONES) {
            finalPosition = vec4(aPos, 1.0f);
            break;
        }
        hasBones = true;
        finalPosition += weights[i] * finalBonesMatrices[boneIds[i]] * vec4(aPos, 1.0f);
    }
    if (!hasBones) {
        finalPosition = vec4(aPos, 1.0f);
    }
    TexCoords = aTexCoords;
    gl_Position = projection * view * model * finalPosition;
}