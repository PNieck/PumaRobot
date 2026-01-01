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

    [[nodiscard]]
    glm::mat4 ModelMatrix() const;

    [[nodiscard]]
    glm::mat4 InverseModelMatrix() const;

    void Rotate(const glm::mat4& mat)
        { rotationMatrix *= mat; }

    void RotateX(const float angle)
        { rotationMatrix = glm::rotate(rotationMatrix, angle, glm::vec3(1.0f, 0.0f, 0.0f)); }

    void RotateY(const float angle)
        { rotationMatrix = glm::rotate(rotationMatrix, angle, glm::vec3(0.0f, 1.0f, 0.0f)); }

    void RotateZ(const float angle)
        { rotationMatrix = glm::rotate(rotationMatrix, angle, glm::vec3(0.0f, 0.0f, 1.0f)); }

    void SetRotation(const glm::mat4& mat)
        { rotationMatrix = mat; }

    void SetRotation(const float yaw, const float pitch, const float roll)
        { rotationMatrix = glm::yawPitchRoll(yaw, pitch, roll); }

    void ResetRotation()
        { rotationMatrix = glm::mat4(1.0f); }

    void SetPosition(const glm::vec3& position)
        { translation = position; }

    void SetColor(const glm::vec4& newColor)
        { color = newColor; }

    void SetScale(const glm::vec3& newScale)
        { scale = newScale; }

    void SetScale(const float s)
        { scale = glm::vec3(s); }

    void SetScale(const float x, const float y, const float z)
        { scale = glm::vec3(x, y, z); }

    void SetScaleX(const float x)
        { scale.x = x; }

    void SetScaleY(const float y)
        { scale.y = y; }

    void SetScaleZ(const float z)
        { scale.z = z; }

    void TranslateX(const float x)
        { translation.x += x; }

    void TranslateY(const float y)
        { translation.y += y; }

    void TranslateZ(const float z)
        { translation.z += z; }

    void ResetTranslation()
        { translation = glm::vec3(0.0f); }

    void UpdateMesh(
        const std::vector<float>& vertices,
        const std::vector<uint32_t>& indices
    );

    void UseMesh() const
        { mesh.Use(); }

    [[nodiscard]]
    int MeshElements() const
        { return mesh.GetElementsCnt(); }

    void Render(const PhongShader& shader) const;

    void Render(const glm::mat4& model, const PhongShader& shader) const;

private:
    MeshWithNormals mesh;
    glm::vec4 color;
    glm::vec3 scale;
    glm::vec3 translation;
    glm::mat4 rotationMatrix;
};
