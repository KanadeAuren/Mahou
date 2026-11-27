#pragma once

#include <cmath>

struct Vector2
{
    float x = 0.f;
    float y = 0.f;
};

constexpr float productoEscalar(Vector2 a, Vector2 b)
{
    return a.x * b.x + a.y * b.y;
}

constexpr float longitudCuadrada(Vector2 vector)
{
    return productoEscalar(vector, vector);
}

inline float longitud(Vector2 vector)
{
    return std::sqrt(longitudCuadrada(vector));
}

constexpr Vector2 sumarVectores(Vector2 a, Vector2 b)
{
    return {a.x + b.x, a.y + b.y};
}

constexpr Vector2 restarVectores(Vector2 a, Vector2 b)
{
    return {a.x - b.x, a.y - b.y};
}

constexpr Vector2 escalarVector(Vector2 vector, float factor)
{
    return {vector.x * factor, vector.y * factor};
}

constexpr Vector2 dividirVector(Vector2 vector, float divisor)
{
    return {vector.x / divisor, vector.y / divisor};
}
