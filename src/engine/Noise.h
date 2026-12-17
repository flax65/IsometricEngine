#pragma once
#include <vector>
#include <cmath>
#include <cstdint>
#include <glm/glm.hpp>

// Simple value noise + fBm for terrain heightmap generation.
class Noise {
public:
    static float Value2D(float x, float y, uint32_t seed = 1337) {
        int xi = (int)std::floor(x);
        int yi = (int)std::floor(y);
        float xf = x - xi;
        float yf = y - yi;

        // Smoothstep interpolation
        float u = xf * xf * (3.0f - 2.0f * xf);
        float v = yf * yf * (3.0f - 2.0f * yf);

        float a = Hash(xi, yi, seed);
        float b = Hash(xi + 1, yi, seed);
        float c = Hash(xi, yi + 1, seed);
        float d = Hash(xi + 1, yi + 1, seed);

        float ab = a + (b - a) * u;
        float cd = c + (d - c) * u;
        return ab + (cd - ab) * v; // [0,1]
    }

    static float Fbm(float x, float y, int octaves, float persistence, float lacunarity, uint32_t seed = 1337) {
        float total = 0.0f;
        float amplitude = 1.0f;
        float frequency = 1.0f;
        float maxValue = 0.0f;

        for (int i = 0; i < octaves; i++) {
            total += Value2D(x * frequency, y * frequency, seed + i * 1013) * amplitude;
            maxValue += amplitude;
            amplitude *= persistence;
            frequency *= lacunarity;
        }
        return total / maxValue; // [0,1]
    }

private:
    static float Hash(int x, int y, uint32_t seed) {
        uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + seed * 2246822519u;
        h = (h ^ (h >> 13)) * 1274126177u;
        h = h ^ (h >> 16);
        return (float)(h & 0xFFFFFF) / (float)0xFFFFFF;
    }
};
