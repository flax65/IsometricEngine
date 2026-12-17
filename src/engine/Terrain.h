#pragma once
#include <vector>
#include <memory>
#include <glm/glm.hpp>
#include "renderer/TerrainMesh.h"

// Procedural terrain generator using fBm noise.
// Produces a mesh with height-based coloring (sand -> grass -> rock -> snow).
class Terrain {
public:
    Terrain(float size = 40.0f, int resolution = 128, float maxHeight = 4.0f, uint32_t seed = 1337);

    void Build();

    TerrainMesh& GetMesh() { return *mesh_; }

    // Sample terrain height at world XZ (for placing objects on the ground)
    float GetHeightAt(float x, float z) const;

    float GetSize() const { return size_; }
    float GetMaxHeight() const { return maxHeight_; }

private:
    float size_;
    int resolution_;
    float maxHeight_;
    uint32_t seed_;
    std::unique_ptr<TerrainMesh> mesh_;

    // Height cache for GetHeightAt (resolution x resolution grid of heights)
    std::vector<float> heights_;

    float SampleHeight(float x, float z) const;
    glm::vec3 ColorForHeight(float h, float slope) const;
};
