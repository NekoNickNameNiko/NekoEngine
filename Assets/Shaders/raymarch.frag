#version 450

layout(location = 0) out vec4 FragColor;

layout(location = 0) in vec2 vUV;

// Uniforms
layout(push_constant) uniform PushConstants {
    vec2  uResolution;
    float uTime;
};

float sdSphere(vec3 p, float r)
{
  return length(p) - r;
}

// -----------------------------------------
// SCENE
// -----------------------------------------

float map(vec3 p)
{
    // Empty scene for now.
    // Try returning sdSphere(p, 1.0);

    return sdSphere(p, 1.0);
}

// -----------------------------------------
// RAY MARCHING
// -----------------------------------------

float rayMarch(vec3 ro, vec3 rd)
{
    const int MAX_STEPS = 100;
    const float MAX_DIST = 100.0;
    const float SURFACE_DIST = 0.001;

    float distanceTravelled = 0.0;

    for (int i = 0; i < MAX_STEPS; i++)
    {
        vec3 p = ro + rd * distanceTravelled;

        float distanceToScene = map(p);

        if (distanceToScene < SURFACE_DIST)
            return distanceTravelled;

        distanceTravelled += distanceToScene;

        if (distanceTravelled > MAX_DIST)
            break;
    }

    return -1.0;
}

vec3 calcNormal(vec3 p) // for function f(p)
{
    const float h = 0.0001; // replace by an appropriate value
    const vec2 k = vec2(1,-1);
    return normalize( k.xyy*map( p + k.xyy*h) + 
                      k.yyx*map( p + k.yyx*h) + 
                      k.yxy*map( p + k.yxy*h) + 
                      k.xxx*map( p + k.xxx*h) );
}

vec3 render(vec3 rayOrigin, vec3 rayDirection)
{
    // Ray marching
    float distance = rayMarch(rayOrigin, rayDirection);

    // Background
    vec3 color = vec3(0.02, 0.02, 0.025);

    vec3 pos = rayOrigin + rayDirection * distance;
    vec3 normal = calcNormal(pos);

    // Simple hit visualization
    if (distance > 0.0)
    {
        color = normal * 0.5 + 0.5;
    }

    return color;
}


// -----------------------------------------
// MAIN
// -----------------------------------------

void main()
{
    // UV coordinates: [0, 1]
    vec2 uv = vUV;

    // Center coordinates: [-1, 1]
    vec2 screenUV = uv * 2.0 - 1.0;

    // Correct aspect ratio
    screenUV.x *= uResolution.x / uResolution.y;

    // Camera position
    vec3 rayOrigin = vec3(-3.0 * sin(uTime), 0.0, -3.0 + cos(uTime));

    // Ray direction
    vec3 rayDirection = normalize(vec3(screenUV, 1.0));

    // Render using ray marching
    vec3 color = render(rayOrigin, rayDirection);

    FragColor = vec4(color, 1.0);
}