#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;
layout (location = 3) in vec3 aTangent;
layout (location = 4) in vec3 aBitangent;

out vec2 TexCoords;
out vec3 FragPos;
out mat3 TBN;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 worldPosition =
        model * vec4(aPos, 1.0);

    FragPos =
        worldPosition.xyz;

    TexCoords =
        aTexCoords;

    mat3 normalMatrix =
        mat3(
            transpose(
                inverse(model)
            )
        );

    vec3 N =
        normalize(
            normalMatrix * aNormal
        );

    vec3 T =
        normalize(
            normalMatrix * aTangent
        );

    T =
        normalize(
            T -
            dot(T, N) * N
        );

    vec3 B =
        normalize(
            normalMatrix * aBitangent
        );

    TBN =
        mat3(
            T,
            B,
            N
        );

    gl_Position =
        projection *
        view *
        worldPosition;
}
