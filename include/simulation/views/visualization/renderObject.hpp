#pragma once

#include "meshWithNormals.hpp"

#include "shaders/phongShader.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/mat4x4.hpp"
#include "glm/vec4.hpp"
#include "glm/gtx/matrix_transform_2d.hpp"
#include <glm/gtx/euler_angles.hpp>


class RenderObject {
public:
    RenderObject();

    void UpdateMesh(
        const std::vector<float>& vertices,
        const std::vector<uint32_t>& indices
    );

    void UseMesh() const
        { mesh.Use(); }

    [[nodiscard]]
    int MeshElements() const
        { return mesh.GetElementsCnt(); }

    void Render(const glm::mat4& model, const PhongShader& shader) const;

    void SetColor(const glm::vec4& c)
        { color = c; }

    void SetColor(const float r, const float g, const float b)
        { color = glm::vec4(r, g, b, 1.0f); }

private:
    MeshWithNormals mesh;
    glm::vec4 color;
};
