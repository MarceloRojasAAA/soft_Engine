#version 330 core


#define MAX_POINT_LIGHTS 16
#define MAX_SPOT_LIGHTS 16


out vec4 FragColor;


in vec2 TexCoords;
in vec3 FragPos;
in mat3 TBN;


// ============================================================
// Material textures
// ============================================================

uniform sampler2D texture_basecolor;
uniform sampler2D texture_ao;
uniform sampler2D texture_metallic;
uniform sampler2D texture_normal;
uniform sampler2D texture_roughness;

uniform bool hasBaseColorMap;
uniform bool hasAOMap;
uniform bool hasMetallicMap;
uniform bool hasNormalMap;
uniform bool hasRoughnessMap;


// ============================================================
// Directional light
// ============================================================

struct DirectionalLight
{
    vec3 direction;
    vec3 color;

    float intensity;
};


uniform DirectionalLight sun;


// ============================================================
// Point lights
// ============================================================

struct PointLight
{
    vec3 position;
    vec3 color;

    float intensity;
    float range;
};


uniform PointLight pointLights[MAX_POINT_LIGHTS];

uniform int pointLightCount;


// ============================================================
// Spot lights
// ============================================================

struct SpotLight
{
    vec3 position;
    vec3 direction;
    vec3 color;

    float intensity;
    float range;
    float innerCutoff;
    float outerCutoff;
};


uniform SpotLight spotLights[MAX_SPOT_LIGHTS];

uniform int spotLightCount;


// ============================================================
// Material
// ============================================================

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};


uniform Material material;


// ============================================================
// Scene uniforms
// ============================================================

uniform vec3 ambientColor;

uniform vec3 cameraPosition;


// ============================================================
// Directional light calculation
// ============================================================

vec3 CalculateDirectionalLight(
    vec3 normal,
    vec3 directionToCamera,
    vec3 baseColor,
    float metallic,
    float roughness
)
{
    vec3 directionToLight =
        normalize(
            -sun.direction
        );


    float diffuseStrength =
        max(
            dot(
                normal,
                directionToLight
            ),
            0.0
        );


    vec3 halfwayDirection =
        normalize(
            directionToLight +
            directionToCamera
        );


    float shininess =
        mix(
            256.0,
            2.0,
            roughness
        );


    float specularAmount =
        0.0;


    if (
        diffuseStrength > 0.0
    )
    {
        specularAmount =
            pow(
                max(
                    dot(
                        normal,
                        halfwayDirection
                    ),
                    0.0
                ),
                shininess
            );
    }


    vec3 dielectricSpecular =
        vec3(
            0.04
        );


    vec3 specularColor =
        mix(
            dielectricSpecular,
            baseColor,
            metallic
        );


    vec3 diffuse =
        material.diffuse *
        baseColor *
        diffuseStrength *
        sun.color *
        sun.intensity *
        (
            1.0 -
            metallic
        );


    vec3 specular =
        material.specular *
        specularColor *
        specularAmount *
        sun.color *
        sun.intensity;


    return
        diffuse +
        specular;
}


// ============================================================
// Point light calculation
// ============================================================

vec3 CalculatePointLight(
    PointLight light,
    vec3 normal,
    vec3 directionToCamera,
    vec3 baseColor,
    float metallic,
    float roughness
)
{
    if (
        light.range <= 0.0 ||
        light.intensity <= 0.0
    )
    {
        return vec3(
            0.0
        );
    }


    vec3 offsetToLight =
        light.position -
        FragPos;


    float distanceToLight =
        length(
            offsetToLight
        );


    if (
        distanceToLight >= light.range
    )
    {
        return vec3(
            0.0
        );
    }


    vec3 directionToLight =
        offsetToLight /
        max(
            distanceToLight,
            0.0001
        );


    float diffuseStrength =
        max(
            dot(
                normal,
                directionToLight
            ),
            0.0
        );


    // Smooth range-based attenuation.
    float normalizedDistance =
        distanceToLight /
        light.range;


    float attenuation =
        1.0 -
        normalizedDistance;


    attenuation *=
        attenuation;


    vec3 halfwayDirection =
        normalize(
            directionToLight +
            directionToCamera
        );


    float shininess =
        mix(
            256.0,
            2.0,
            roughness
        );


    float specularAmount =
        0.0;


    if (
        diffuseStrength > 0.0
    )
    {
        specularAmount =
            pow(
                max(
                    dot(
                        normal,
                        halfwayDirection
                    ),
                    0.0
                ),
                shininess
            );
    }


    vec3 dielectricSpecular =
        vec3(
            0.04
        );


    vec3 specularColor =
        mix(
            dielectricSpecular,
            baseColor,
            metallic
        );


    vec3 diffuse =
        material.diffuse *
        baseColor *
        diffuseStrength *
        light.color *
        light.intensity *
        attenuation *
        (
            1.0 -
            metallic
        );


    vec3 specular =
        material.specular *
        specularColor *
        specularAmount *
        light.color *
        light.intensity *
        attenuation;


    return
        diffuse +
        specular;
}


// ============================================================
// Spot light calculation
// ============================================================

vec3 CalculateSpotLight(
    SpotLight light,
    vec3 normal,
    vec3 directionToCamera,
    vec3 baseColor,
    float metallic,
    float roughness
)
{
    if (
        light.range <= 0.0 ||
        light.intensity <= 0.0
    )
    {
        return vec3(
            0.0
        );
    }


    vec3 offsetToLight =
        light.position -
        FragPos;


    float distanceToLight =
        length(
            offsetToLight
        );


    if (
        distanceToLight >= light.range
    )
    {
        return vec3(
            0.0
        );
    }


    vec3 directionToLight =
        offsetToLight /
        max(
            distanceToLight,
            0.0001
        );


    // Vector travelling outward from the spotlight toward this fragment.
    vec3 directionFromLight =
        -directionToLight;


    float coneAlignment =
        dot(
            directionFromLight,
            normalize(
                light.direction
            )
        );


    float coneStrength =
        smoothstep(
            light.outerCutoff,
            light.innerCutoff,
            coneAlignment
        );


    if (
        coneStrength <= 0.0
    )
    {
        return vec3(
            0.0
        );
    }


    float diffuseStrength =
        max(
            dot(
                normal,
                directionToLight
            ),
            0.0
        );


    float normalizedDistance =
        distanceToLight /
        light.range;


    float attenuation =
        1.0 -
        normalizedDistance;


    attenuation *=
        attenuation;


    attenuation *=
        coneStrength;


    vec3 halfwayDirection =
        normalize(
            directionToLight +
            directionToCamera
        );


    float shininess =
        mix(
            256.0,
            2.0,
            roughness
        );


    float specularAmount =
        0.0;


    if (
        diffuseStrength > 0.0
    )
    {
        specularAmount =
            pow(
                max(
                    dot(
                        normal,
                        halfwayDirection
                    ),
                    0.0
                ),
                shininess
            );
    }


    vec3 dielectricSpecular =
        vec3(
            0.04
        );


    vec3 specularColor =
        mix(
            dielectricSpecular,
            baseColor,
            metallic
        );


    vec3 diffuse =
        material.diffuse *
        baseColor *
        diffuseStrength *
        light.color *
        light.intensity *
        attenuation *
        (
            1.0 -
            metallic
        );


    vec3 specular =
        material.specular *
        specularColor *
        specularAmount *
        light.color *
        light.intensity *
        attenuation;


    return
        diffuse +
        specular;
}


// ============================================================
// Main
// ============================================================

void main()
{
    vec4 sampledBaseColor;


    if (
        hasBaseColorMap
    )
    {
        sampledBaseColor =
            texture(
                texture_basecolor,
                TexCoords
            );
    }
    else
    {
        // Missing base-color textures become magenta.
        sampledBaseColor =
            vec4(
                1.0,
                0.0,
                1.0,
                1.0
            );
    }


    vec3 baseColor =
        sampledBaseColor.rgb;


    // ========================================================
    // Material data maps
    // ========================================================

    float ambientOcclusion =
        1.0;


    if (
        hasAOMap
    )
    {
        ambientOcclusion =
            clamp(
                texture(
                    texture_ao,
                    TexCoords
                ).r,
                0.0,
                1.0
            );
    }


    float metallic =
        0.0;


    if (
        hasMetallicMap
    )
    {
        metallic =
            clamp(
                texture(
                    texture_metallic,
                    TexCoords
                ).r,
                0.0,
                1.0
            );
    }


    float roughness =
        0.65;


    if (
        hasRoughnessMap
    )
    {
        roughness =
            clamp(
                texture(
                    texture_roughness,
                    TexCoords
                ).r,
                0.04,
                1.0
            );
    }


    vec3 normal =
        normalize(
            TBN[2]
        );


    if (
        hasNormalMap
    )
    {
        vec3 tangentSpaceNormal =
            texture(
                texture_normal,
                TexCoords
            ).rgb;


        tangentSpaceNormal =
            tangentSpaceNormal *
            2.0 -
            1.0;


        normal =
            normalize(
                TBN *
                tangentSpaceNormal
            );
    }


    vec3 directionToCamera =
        normalize(
            cameraPosition -
            FragPos
        );


    // ========================================================
    // Ambient light
    // ========================================================

    vec3 ambientLighting =
        material.ambient *
        ambientColor *
        baseColor *
        ambientOcclusion;


    // ========================================================
    // Sun
    // ========================================================

    vec3 directionalLighting =
        CalculateDirectionalLight(
            normal,
            directionToCamera,
            baseColor,
            metallic,
            roughness
        );


    // ========================================================
    // Point lights
    // ========================================================

    vec3 pointLighting =
        vec3(
            0.0
        );


    int activePointLightCount =
        min(
            pointLightCount,
            MAX_POINT_LIGHTS
        );


    for (
        int index = 0;
        index < activePointLightCount;
        ++index
    )
    {
        pointLighting +=
            CalculatePointLight(
                pointLights[index],
                normal,
                directionToCamera,
                baseColor,
                metallic,
                roughness
            );
    }


    // ========================================================
    // Spot lights
    // ========================================================

    vec3 spotLighting =
        vec3(
            0.0
        );


    int activeSpotLightCount =
        min(
            spotLightCount,
            MAX_SPOT_LIGHTS
        );


    for (
        int index = 0;
        index < activeSpotLightCount;
        ++index
    )
    {
        spotLighting +=
            CalculateSpotLight(
                spotLights[index],
                normal,
                directionToCamera,
                baseColor,
                metallic,
                roughness
            );
    }


    // ========================================================
    // Final lighting
    // ========================================================

    vec3 finalColor =
        ambientLighting +
        directionalLighting +
        pointLighting +
        spotLighting;


    FragColor =
        vec4(
            finalColor,
            sampledBaseColor.a
        );
}
