#include  <simulation/views/visualization/renderObject.hpp>

#include <glm/gtc/matrix_transform.hpp>


RenderObject::RenderObject():
    color(1.f)          // white color
{
}


void RenderObject::UpdateMesh(const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
{
    mesh.Update(vertices, indices);
}


void RenderObject::Render(const glm::mat4 &model, const PhongShader &shader) const
{
    shader.SetColor(color);
    shader.SetModelMatrix(model);
    shader.SetModelMatrixInverse(glm::inverse(model));

    UseMesh();

    glDrawElements(GL_TRIANGLES, mesh.GetElementsCnt(), GL_UNSIGNED_INT, nullptr);
}
