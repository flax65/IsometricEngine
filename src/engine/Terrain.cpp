#include "engine/Terrain.h"
#include "engine/Noise.h"
#include <cmath>
#include <algorithm>

Terrain::Terrain(float size, int resolution, float maxHeight, uint32_t seed)
    : size_(size), resolution_(resolution), maxHeight_(maxHeight), seed_(seed) {
    Build();
}

float Terrain::SampleHeight(float x, float z) const {
    // Normalize world coords to noise space
    float sx = (x / size_) * 2.5f + 50.0f;
    float sz = (z / size_) * 2.5f + 50.0f;

    // fBm multi-octave terrain
    float n = Noise::Fbm(sx, sz, 5, 0.5f, 2.0f, seed_);

    // Ridge-like shaping for more interesting terrain (hills + valleys)
    n = std::pow(n, 1.3f);

    // Flatten near edges for a clean border (falloff)
    float edgeX = std::abs(x) / (size_ * 0.5f);
    float edgeZ = std::abs(z) / (size_ * 0.5f);
    float edge = std::max(edgeX, edgeZ);
    float t = std::clamp((edge - 0.7f) / 0.3f, 0.0f, 1.0f);
    float falloff = 1.0f - (t * t * (3.0f - 2.0f * t));

    return n * maxHeight_ * falloff;
}

glm::vec3 Terrain::ColorForHeight(float h, float slope) const {
    float t = h / maxHeight_; // 0..1 normalized height

    // Color stops
    glm::vec3 sand   (0.76f, 0.70f, 0.50f); // low
    glm::vec3 grass  (0.35f, 0.55f, 0.25f);
    glm::vec3 forest (0.22f, 0.42f, 0.18f);
    glm::vec3 rock   (0.45f, 0.42f, 0.38f);
    glm::vec3 snow   (0.92f, 0.94f, 0.97f); // high

    glm::vec3 col;
    if (t < 0.12f) {
        col = sand;
    } else if (t < 0.45f) {
        float f = (t - 0.12f) / 0.33f;
        col = glm::mix(sand, grass, f);
    } else if (t < 0.68f) {
        float f = (t - 0.45f) / 0.23f;
        col = glm::mix(grass, forest, f);
    } else if (t < 0.85f) {
        float f = (t - 0.68f) / 0.17f;
        col = glm::mix(forest, rock, f);
    } else {
        float f = (t - 0.85f) / 0.15f;
        col = glm::mix(rock, snow, f);
    }

    // Steep slopes show rock regardless of height
    if (slope > 0.55f) {
        float f = std::min((slope - 0.55f) / 0.35f, 1.0f);
        col = glm::mix(col, rock, f);
    }

    return col;
}

void Terrain::Build() {
    int N = resolution_;
    float half = size_ * 0.5f;
    float cell = size_ / static_cast<float>(N);

    // Compute heights on grid (N+1) x (N+1)
    int G = N + 1;
    heights_.assign(G * G, 0.0f);

    for (int j = 0; j < G; j++) {
        for (int i = 0; i < G; i++) {
            float x = -half + i * cell;
            float z = -half + j * cell;
            heights_[j * G + i] = SampleHeight(x, z);
        }
    }

    auto H = [&](int i, int j) -> float {
        i = std::clamp(i, 0, G - 1);
        j = std::clamp(j, 0, G - 1);
        return heights_[j * G + i];
    };

    std::vector<float> vertices;
    vertices.reserve(G * G * 9);

    for (int j = 0; j < G; j++) {
        for (int i = 0; i < G; i++) {
            float h = H(i, j);
            // Finite-difference normal
            float hL = H(i - 1, j);
            float hR = H(i + 1, j);
            float hD = H(i, j - 1);
            float hU = H(i, j + 1);

            glm::vec3 normal = glm::normalize(glm::vec3(
                (hL - hR), 2.0f * cell, (hD - hU)
            ));

            // Slope magnitude (0 = flat, 1 = vertical)
            float slope = 1.0f - normal.y;

            glm::vec3 color = ColorForHeight(h, slope);

            float x = -half + i * cell;
            float z = -half + j * cell;

            vertices.push_back(x);
            vertices.push_back(h);
            vertices.push_back(z);
            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
            vertices.push_back(color.r);
            vertices.push_back(color.g);
            vertices.push_back(color.b);
        }
    }

    // Indices (two triangles per cell)
    std::vector<GLuint> indices;
    indices.reserve(N * N * 6);
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {
            GLuint a = j * G + i;
            GLuint b = j * G + (i + 1);
            GLuint c = (j + 1) * G + i;
            GLuint d = (j + 1) * G + (i + 1);

            indices.push_back(a);
            indices.push_back(c);
            indices.push_back(b);

            indices.push_back(b);
            indices.push_back(c);
            indices.push_back(d);
        }
    }

    mesh_ = std::make_unique<TerrainMesh>(vertices, indices);
}

float Terrain::GetHeightAt(float x, float z) const {
    int G = resolution_ + 1;
    float half = size_ * 0.5f;
    float cell = size_ / static_cast<float>(resolution_);

    float fx = (x + half) / cell;
    float fz = (z + half) / cell;

    int ix = static_cast<int>(std::floor(fx));
    int iz = static_cast<int>(std::floor(fz));
    float tx = fx - ix;
    float tz = fz - iz;

    auto H = [&](int i, int j) -> float {
        i = std::clamp(i, 0, G - 1);
        j = std::clamp(j, 0, G - 1);
        return heights_[j * G + i];
    };

    float h00 = H(ix, iz);
    float h10 = H(ix + 1, iz);
    float h01 = H(ix, iz + 1);
    float h11 = H(ix + 1, iz + 1);

    float h0 = h00 + (h10 - h00) * tx;
    float h1 = h01 + (h11 - h01) * tx;
    return h0 + (h1 - h0) * tz;
}
